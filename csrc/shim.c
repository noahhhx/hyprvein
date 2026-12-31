#include "shim.h"

#include <arpa/inet.h>
#include <errno.h>
#include <libei-1.0/libei.h>
#include <poll.h>
#include <signal.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/signalfd.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <time.h>
#include <unistd.h>
#include <wayland-client.h>
#include <xkbcommon/xkbcommon.h>

#include "protocol/hyprland-input-capture-v1.h"
#include "protocol/virtual-keyboard-unstable-v1.h"
#include "protocol/wlr-virtual-pointer-unstable-v1.h"

uint64_t hv_now_us(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (uint64_t)t.tv_sec * 1000000 + (uint64_t)t.tv_nsec / 1000;
}

// Wall clock, so crossing numbers keep rising across restarts.
uint64_t hv_epoch(void) {
    struct timespec t;
    clock_gettime(CLOCK_REALTIME, &t);
    return (uint64_t)t.tv_sec * 1000000 + (uint64_t)t.tv_nsec / 1000;
}

// Bind the one global named `iface->name`.
struct want {
    const struct wl_interface *iface;
    uint32_t version;
    void *bound;
};

static void on_global(void *data, struct wl_registry *reg, uint32_t name, const char *iface, uint32_t version) {
    struct want *w = data;
    if (!w->bound && strcmp(iface, w->iface->name) == 0)
        w->bound = wl_registry_bind(reg, name, w->iface, version < w->version ? version : w->version);
}
static void on_global_remove(void *data, struct wl_registry *reg, uint32_t name) {}
static const struct wl_registry_listener registry_listener = {on_global, on_global_remove};

static void *bind_global(struct wl_display *dpy, const struct wl_interface *iface, uint32_t version) {
    struct want w = {iface, version, NULL};
    struct wl_registry *reg = wl_display_get_registry(dpy);
    wl_registry_add_listener(reg, &registry_listener, &w);
    wl_display_roundtrip(dpy);
    wl_registry_destroy(reg);
    if (!w.bound) fprintf(stderr, "hyprvein: compositor lacks %s\n", iface->name);
    return w.bound;
}

// One Wayland connection both captures and injects, so Hyprland sees our requests in order.

#define QUEUE 256

struct hv_session {
    struct wl_display *dpy;
    struct hyprland_input_capture_v1 *session;
    struct zwlr_virtual_pointer_v1 *vp;
    struct zwp_virtual_keyboard_v1 *vk;
    struct xkb_state *xstate; // what the virtual keyboard's modifiers are, by our own count
    uint32_t mods[4];         // the last `modifiers` sent: depressed, latched, locked, group
    struct ei *ei;
    int eis_fd;
    int sigfd;
    int udp;       // -1 without a peer
    uint32_t edge; // 0 left, 1 right, 2 top, 3 bottom
    bool armed;    // crossing the barrier captures
    bool emulating; // a capture is under way
    bool dead;
    double scroll_x, scroll_y; // scroll waiting for its frame
    bool scrolled, wheel;
    struct hv_event queue[QUEUE];
    uint32_t head, tail;
};

static void push(struct hv_session *c, struct hv_event ev) {
    if (c->tail - c->head == QUEUE) {
        c->dead = true; // the reader stopped reading; never drop a button release silently
        return;
    }
    ev.recv_us = hv_now_us();
    c->queue[c->tail++ % QUEUE] = ev;
}

static void on_eis_fd(void *data, struct hyprland_input_capture_v1 *s, int32_t fd) {
    struct hv_session *c = data;
    if (c->eis_fd >= 0) close(c->eis_fd);
    c->eis_fd = fd;
}
static void on_disabled(void *data, struct hyprland_input_capture_v1 *s) {}
// Hyprland (0.57.2) puts whole pixels in this protocol's fixed-point coordinates, both ways,
// without scaling them by 256. So neither `activated` nor `release` converts here.
static void on_activated(void *data, struct hyprland_input_capture_v1 *s, uint32_t id, wl_fixed_t x, wl_fixed_t y,
                         uint32_t barrier) {
    push(data, (struct hv_event){.kind = HV_ORIGIN, .code = id, .x = x, .y = y});
}
static void on_deactivated(void *data, struct hyprland_input_capture_v1 *s, uint32_t id) {
    push(data, (struct hv_event){.kind = HV_LEAVE, .code = id});
}
static const struct hyprland_input_capture_v1_listener capture_listener = {
    .eis_fd = on_eis_fd,
    .disabled = on_disabled,
    .activated = on_activated,
    .deactivated = on_deactivated,
};

// The pointer device lists every monitor, and Hyprland recreates it (dropping all barriers)
// when the layout changes. So placing the barrier here is enough to follow layout changes.
static void place_barrier(struct hv_session *c, struct ei_device *dev) {
    bool found = false;
    int32_t x = 0, y = 0, w = 0, h = 0;
    struct ei_region *r;
    for (size_t i = 0; (r = ei_device_get_region(dev, i)); i++) {
        int32_t rx = (int32_t)ei_region_get_x(r), ry = (int32_t)ei_region_get_y(r);
        int32_t rw = (int32_t)ei_region_get_width(r), rh = (int32_t)ei_region_get_height(r);
        bool better = !found || (c->edge == 0 && rx < x) || (c->edge == 1 && rx + rw > x + w) ||
                      (c->edge == 2 && ry < y) || (c->edge == 3 && ry + rh > y + h);
        if (better) x = rx, y = ry, w = rw, h = rh;
        found = true;
    }
    if (!found) return;
    int32_t x1 = x, y1 = y, x2 = x + w - 1, y2 = y + h - 1;
    if (c->edge == 0) x2 = x1;
    if (c->edge == 1) x1 = x2 = x + w;
    if (c->edge == 2) y2 = y1;
    if (c->edge == 3) y1 = y2 = y + h;
    hyprland_input_capture_v1_clear_barriers(c->session);
    hyprland_input_capture_v1_add_barrier(c->session, 0, 1, (uint32_t)x1, (uint32_t)y1, (uint32_t)x2, (uint32_t)y2);
    if (c->armed) hyprland_input_capture_v1_enable(c->session);
    if (wl_display_roundtrip(c->dpy) < 0) c->dead = true; // ready means Hyprland has the barrier
    push(c, (struct hv_event){.kind = HV_READY, .code = (uint32_t)(c->edge < 2 ? h : w), .x = x1, .y = y1});
}

static void on_ei(struct hv_session *c, struct ei_event *e) {
    struct hv_event ev = {0};
    switch (ei_event_get_type(e)) {
    case EI_EVENT_DISCONNECT: c->dead = true; return;
    case EI_EVENT_SEAT_ADDED:
        ei_seat_bind_capabilities(ei_event_get_seat(e), EI_DEVICE_CAP_POINTER, EI_DEVICE_CAP_BUTTON,
                                  EI_DEVICE_CAP_SCROLL, EI_DEVICE_CAP_KEYBOARD, NULL);
        return;
    case EI_EVENT_DEVICE_ADDED:
        if (!ei_device_has_capability(ei_event_get_device(e), EI_DEVICE_CAP_KEYBOARD)) {
            place_barrier(c, ei_event_get_device(e));
            return;
        }
        if (!c->emulating) return;
        ev.kind = HV_KEYS_LOST;
        break;
    case EI_EVENT_DEVICE_STOP_EMULATING:
        if (ei_device_has_capability(ei_event_get_device(e), EI_DEVICE_CAP_POINTER)) c->emulating = false;
        return;
    case EI_EVENT_DEVICE_START_EMULATING:
        // The keyboard starts too, but only the pointer says which activation this is.
        if (!ei_device_has_capability(ei_event_get_device(e), EI_DEVICE_CAP_POINTER)) return;
        c->emulating = true;
        ev.kind = HV_ENTER;
        ev.code = ei_event_emulating_get_sequence(e);
        break;
    case EI_EVENT_POINTER_MOTION:
        ev.kind = HV_MOTION;
        ev.x = ei_event_pointer_get_dx(e);
        ev.y = ei_event_pointer_get_dy(e);
        ev.sent_us = ei_event_get_time(e);
        break;
    case EI_EVENT_BUTTON_BUTTON:
        ev.kind = HV_BUTTON;
        ev.code = ei_event_button_get_button(e);
        ev.x = ei_event_button_get_is_press(e);
        ev.sent_us = ei_event_get_time(e);
        break;
    case EI_EVENT_KEYBOARD_KEY:
        ev.kind = HV_KEY;
        ev.code = ei_event_keyboard_get_key(e);
        ev.x = ei_event_keyboard_get_key_is_press(e);
        ev.sent_us = ei_event_get_time(e);
        break;
    // Hyprland sends a wheel step as a delta plus a discrete event; only the wheel has the latter.
    case EI_EVENT_SCROLL_DELTA:
        c->scroll_x += ei_event_scroll_get_dx(e);
        c->scroll_y += ei_event_scroll_get_dy(e);
        c->scrolled = true;
        return;
    case EI_EVENT_SCROLL_DISCRETE: c->wheel = true; return;
    case EI_EVENT_SCROLL_STOP:
        c->scrolled = false; // the delta before a stop is zero
        ev.kind = HV_SCROLL_STOP;
        ev.x = ei_event_scroll_get_stop_x(e);
        ev.y = ei_event_scroll_get_stop_y(e);
        ev.sent_us = ei_event_get_time(e);
        break;
    case EI_EVENT_FRAME:
        if (!c->scrolled) return;
        ev.kind = HV_SCROLL;
        ev.code = c->wheel;
        ev.x = c->scroll_x;
        ev.y = c->scroll_y;
        ev.sent_us = ei_event_get_time(e);
        c->scroll_x = c->scroll_y = 0;
        c->scrolled = c->wheel = false;
        break;
    default: return;
    }
    push(c, ev);
}

// Take the first keymap: the layout Hyprland is configured with, since our virtual keyboard was just
// made. It gets the same one back, so keys mean what they mean to the rest of this computer.
static void on_keymap(void *data, struct wl_keyboard *kb, uint32_t format, int32_t fd, uint32_t size) {
    struct hv_session *c = data;
    struct xkb_context *xkb = xkb_context_new(XKB_CONTEXT_NO_FLAGS);
    char *text = xkb && !c->xstate && format == WL_KEYBOARD_KEYMAP_FORMAT_XKB_V1
                     ? mmap(NULL, size, PROT_READ, MAP_PRIVATE, fd, 0)
                     : MAP_FAILED;
    if (text != MAP_FAILED) {
        struct xkb_keymap *map = xkb_keymap_new_from_string(xkb, text, XKB_KEYMAP_FORMAT_TEXT_V1, 0);
        munmap(text, size);
        if (map) {
            c->xstate = xkb_state_new(map);
            zwp_virtual_keyboard_v1_keymap(c->vk, format, fd, size);
            xkb_keymap_unref(map);
        }
    }
    if (xkb) xkb_context_unref(xkb);
    close(fd); // libwayland sends a duplicate
}
static void on_kb_enter(void *data, struct wl_keyboard *kb, uint32_t serial, struct wl_surface *s, struct wl_array *k) {}
static void on_kb_leave(void *data, struct wl_keyboard *kb, uint32_t serial, struct wl_surface *s) {}
static void on_kb_key(void *data, struct wl_keyboard *kb, uint32_t serial, uint32_t t, uint32_t key, uint32_t st) {}
static void on_kb_mods(void *data, struct wl_keyboard *kb, uint32_t serial, uint32_t d, uint32_t l, uint32_t k,
                       uint32_t g) {}
static const struct wl_keyboard_listener keyboard_listener = {on_keymap, on_kb_enter, on_kb_leave, on_kb_key,
                                                              on_kb_mods};

void hv_close(struct hv_session *c) {
    if (c->udp >= 0) close(c->udp);
    if (c->sigfd >= 0) close(c->sigfd);
    if (c->xstate) xkb_state_unref(c->xstate);
    if (c->vk) zwp_virtual_keyboard_v1_destroy(c->vk);
    if (c->ei) ei_unref(c->ei);
    else if (c->eis_fd >= 0) close(c->eis_fd);
    if (c->session) hyprland_input_capture_v1_destroy(c->session);
    if (c->vp) zwlr_virtual_pointer_v1_destroy(c->vp);
    if (c->dpy) {
        wl_display_flush(c->dpy);
        wl_display_disconnect(c->dpy);
    }
    free(c);
}

struct hv_session *hv_open(uint32_t edge) {
    struct hv_session *c = calloc(1, sizeof *c);
    if (!c) return NULL;
    c->eis_fd = c->udp = c->sigfd = -1;
    c->edge = edge;
    if (!(c->dpy = wl_display_connect(NULL))) goto fail;

    // Ctrl+C, kill and a closed terminal arrive through hv_wait, so a crossing can end before we do.
    sigset_t quit;
    sigemptyset(&quit);
    sigaddset(&quit, SIGINT);
    sigaddset(&quit, SIGTERM);
    sigaddset(&quit, SIGHUP);
    sigprocmask(SIG_BLOCK, &quit, NULL);
    if ((c->sigfd = signalfd(-1, &quit, SFD_NONBLOCK | SFD_CLOEXEC)) < 0) goto fail;

    struct zwlr_virtual_pointer_manager_v1 *vpm = bind_global(c->dpy, &zwlr_virtual_pointer_manager_v1_interface, 2);
    if (!vpm) goto fail;
    c->vp = zwlr_virtual_pointer_manager_v1_create_virtual_pointer(vpm, NULL);
    zwlr_virtual_pointer_manager_v1_destroy(vpm);

    // Made before asking for the layout, so there is one even on a computer with no keyboard.
    struct wl_seat *seat = bind_global(c->dpy, &wl_seat_interface, 3);
    struct zwp_virtual_keyboard_manager_v1 *vkm =
        bind_global(c->dpy, &zwp_virtual_keyboard_manager_v1_interface, 1);
    if (!seat || !vkm) goto fail;
    c->vk = zwp_virtual_keyboard_manager_v1_create_virtual_keyboard(vkm, seat);
    zwp_virtual_keyboard_manager_v1_destroy(vkm);
    struct wl_keyboard *kb = wl_seat_get_keyboard(seat);
    wl_keyboard_add_listener(kb, &keyboard_listener, c);
    if (wl_display_roundtrip(c->dpy) < 0 || !c->xstate) {
        fprintf(stderr, "hyprvein: cannot read the keyboard layout\n");
        goto fail;
    }
    wl_keyboard_release(kb);
    wl_seat_destroy(seat);

    struct hyprland_input_capture_manager_v1 *mgr =
        bind_global(c->dpy, &hyprland_input_capture_manager_v1_interface, 2);
    if (!mgr) goto fail;
    // Hyprland looks sessions up by this name, so it must be unique.
    char name[48];
    snprintf(name, sizeof name, "hyprvein-%d-%llu", (int)getpid(), (unsigned long long)hv_now_us());
    c->session = hyprland_input_capture_manager_v1_create_session(mgr, name);
    hyprland_input_capture_v1_add_listener(c->session, &capture_listener, c);
    hyprland_input_capture_manager_v1_destroy(mgr);
    if (wl_display_roundtrip(c->dpy) < 0 || c->eis_fd < 0) goto fail;

    if (!(c->ei = ei_new_receiver(c))) goto fail;
    ei_configure_name(c->ei, "hyprvein");
    int fd = c->eis_fd;
    c->eis_fd = -1; // libei owns it from here, even on failure
    if (ei_setup_backend_fd(c->ei, fd) != 0) goto fail;
    return c;
fail:
    hv_close(c);
    return NULL;
}

// Talk to one peer. Connecting the socket makes the kernel drop packets from anyone else.
int32_t hv_connect(struct hv_session *c, const char *ip, uint16_t port) {
    struct sockaddr_in me = {.sin_family = AF_INET, .sin_port = htons(port), .sin_addr.s_addr = htonl(INADDR_ANY)};
    struct sockaddr_in peer = {.sin_family = AF_INET, .sin_port = htons(port)};
    if (inet_pton(AF_INET, ip, &peer.sin_addr) != 1) return -1;
    c->udp = socket(AF_INET, SOCK_DGRAM | SOCK_NONBLOCK | SOCK_CLOEXEC, 0);
    if (c->udp < 0) return -1;
    int tos = 0xb8; // Expedited Forwarding: Wi-Fi sends it from a high-priority queue
    setsockopt(c->udp, IPPROTO_IP, IP_TOS, &tos, sizeof tos);
    if (bind(c->udp, (struct sockaddr *)&me, sizeof me) < 0) return -1;
    return connect(c->udp, (struct sockaddr *)&peer, sizeof peer);
}

// Best effort: a full buffer or an absent peer is the same as a lost packet.
void hv_send(struct hv_session *c, const uint8_t *buf, size_t len) { (void)!send(c->udp, buf, len, 0); }

// Bytes received, or 0 when nothing is waiting.
uint32_t hv_recv(struct hv_session *c, uint8_t *buf, size_t len) {
    for (;;) {
        ssize_t n = recv(c->udp, buf, len, 0);
        if (n > 0) return (uint32_t)n;
        if (n < 0 && errno != ECONNREFUSED && errno != EINTR) return 0;
    }
}

// Wait for captured input (bit 1), a packet (bit 2), a signal to quit (bit 4, until the process
// ends) or the timeout (0); -1 when Hyprland is gone.
// `spin` polls without sleeping: lowest latency, one busy core.
int32_t hv_wait(struct hv_session *c, int32_t timeout_ms, bool spin) {
    uint64_t deadline = hv_now_us() + (uint64_t)timeout_ms * 1000;
    for (;;) {
        while (wl_display_prepare_read(c->dpy) != 0) wl_display_dispatch_pending(c->dpy);
        if (c->dead || c->head != c->tail) {
            wl_display_cancel_read(c->dpy);
            return c->dead ? -1 : 1;
        }
        wl_display_flush(c->dpy);

        uint64_t now = hv_now_us();
        int left = now >= deadline ? 0 : (int)((deadline - now + 999) / 1000);
        struct pollfd fds[4] = {{ei_get_fd(c->ei), POLLIN, 0},
                                {wl_display_get_fd(c->dpy), POLLIN, 0},
                                {c->udp, POLLIN, 0},
                                {c->sigfd, POLLIN, 0}};
        int n = poll(fds, 4, spin ? 0 : left);
        if (n <= 0) {
            wl_display_cancel_read(c->dpy);
            if (n < 0 && errno != EINTR) return -1;
            if (n == 0 && left == 0) return 0;
            continue;
        }
        if (!fds[1].revents) wl_display_cancel_read(c->dpy);
        else if (wl_display_read_events(c->dpy) < 0) return -1;
        if (wl_display_dispatch_pending(c->dpy) < 0) return -1;
        if (fds[0].revents) {
            ei_dispatch(c->ei);
            struct ei_event *e;
            while ((e = ei_get_event(c->ei))) {
                on_ei(c, e);
                ei_event_unref(e);
            }
        }
        if (c->dead) return -1;
        int ready = (c->head != c->tail ? 1 : 0) | (fds[2].revents ? 2 : 0) | (fds[3].revents ? 4 : 0);
        if (ready) return ready;
    }
}

// Take the next captured event.
bool hv_next(struct hv_session *c, struct hv_event *out) {
    if (c->head == c->tail) return false;
    *out = c->queue[c->head++ % QUEUE];
    return true;
}

// Choose whether crossing the barrier captures. Not for use during a capture.
void hv_arm(struct hv_session *c, bool on) {
    c->armed = on;
    if (on) hyprland_input_capture_v1_enable(c->session);
    else hyprland_input_capture_v1_disable(c->session);
}

// End any capture and put the cursor at x, y. Hyprland moves it even when nothing is captured.
void hv_release(struct hv_session *c, uint32_t id, double x, double y) {
    hyprland_input_capture_v1_release(c->session, id, (wl_fixed_t)x, (wl_fixed_t)y);
}

static uint32_t now_ms(void) { return (uint32_t)(hv_now_us() / 1000); }

// dx, dy in 1/256 px. Injected input is sent by hv_flush or the next hv_wait.
void hv_move(struct hv_session *c, int32_t dx, int32_t dy) {
    zwlr_virtual_pointer_v1_motion(c->vp, now_ms(), dx, dy);
    zwlr_virtual_pointer_v1_frame(c->vp);
}

void hv_button(struct hv_session *c, uint32_t code, bool down) {
    zwlr_virtual_pointer_v1_button(c->vp, now_ms(), code, down);
    zwlr_virtual_pointer_v1_frame(c->vp);
}

// Hyprland applies the source to the axis sent last, so the source must follow each axis.
static void scroll_axis(struct hv_session *c, uint32_t axis, int32_t v, bool wheel) {
    if (!v) return;
    zwlr_virtual_pointer_v1_axis(c->vp, now_ms(), axis, v);
    zwlr_virtual_pointer_v1_axis_source(c->vp, wheel ? WL_POINTER_AXIS_SOURCE_WHEEL : WL_POINTER_AXIS_SOURCE_FINGER);
}
void hv_scroll(struct hv_session *c, int32_t dx, int32_t dy, bool wheel) {
    scroll_axis(c, WL_POINTER_AXIS_HORIZONTAL_SCROLL, dx, wheel);
    scroll_axis(c, WL_POINTER_AXIS_VERTICAL_SCROLL, dy, wheel);
    zwlr_virtual_pointer_v1_frame(c->vp);
}

void hv_scroll_stop(struct hv_session *c, bool x, bool y) {
    for (uint32_t axis = 0; axis < 2; axis++) {
        if (!(axis == WL_POINTER_AXIS_HORIZONTAL_SCROLL ? x : y)) continue;
        zwlr_virtual_pointer_v1_axis_stop(c->vp, now_ms(), axis);
        zwlr_virtual_pointer_v1_axis_source(c->vp, WL_POINTER_AXIS_SOURCE_FINGER);
    }
    zwlr_virtual_pointer_v1_frame(c->vp);
}

int32_t hv_flush(struct hv_session *c) { return wl_display_flush(c->dpy) < 0 ? -1 : 0; }

// Tell the compositor our modifier state, when it differs from what we last said (or `always`).
// A virtual keyboard's keys don't change its modifiers; only this does.
static void send_mods(struct hv_session *c, bool always) {
    uint32_t m[4] = {xkb_state_serialize_mods(c->xstate, XKB_STATE_MODS_DEPRESSED),
                     xkb_state_serialize_mods(c->xstate, XKB_STATE_MODS_LATCHED),
                     xkb_state_serialize_mods(c->xstate, XKB_STATE_MODS_LOCKED),
                     xkb_state_serialize_layout(c->xstate, XKB_STATE_LAYOUT_EFFECTIVE)};
    if (!always && memcmp(m, c->mods, sizeof m) == 0) return;
    memcpy(c->mods, m, sizeof m);
    zwp_virtual_keyboard_v1_modifiers(c->vk, m[0], m[1], m[2], m[3]);
}

// code is an evdev key.
void hv_key(struct hv_session *c, uint32_t code, bool down) {
    zwp_virtual_keyboard_v1_key(c->vk, now_ms(), code, down);
    xkb_state_update_key(c->xstate, code + 8, down ? XKB_KEY_DOWN : XKB_KEY_UP);
    send_mods(c, false);
}

// Bit 0 is Caps Lock, bit 1 is Num Lock. Other modifiers stay as they are.
void hv_set_locks(struct hv_session *c, uint32_t bits) {
    struct xkb_keymap *map = xkb_state_get_keymap(c->xstate);
    uint32_t caps = xkb_keymap_mod_get_mask(map, XKB_MOD_NAME_CAPS);
    uint32_t num = xkb_keymap_mod_get_mask(map, XKB_MOD_NAME_NUM);
    uint32_t locked = xkb_state_serialize_mods(c->xstate, XKB_STATE_MODS_LOCKED) & ~(caps | num);
    if (bits & 1) locked |= caps;
    if (bits & 2) locked |= num;
    xkb_state_update_mask(c->xstate, xkb_state_serialize_mods(c->xstate, XKB_STATE_MODS_DEPRESSED),
                          xkb_state_serialize_mods(c->xstate, XKB_STATE_MODS_LATCHED), locked, 0, 0,
                          xkb_state_serialize_layout(c->xstate, XKB_STATE_LAYOUT_LOCKED));
    send_mods(c, true);
}

// The text after `"key":` in [s, e), or NULL.
static const char *json_field(const char *s, const char *e, const char *key) {
    char pat[24];
    snprintf(pat, sizeof pat, "\"%s\":", key);
    const char *p = memmem(s, e - s, pat, strlen(pat));
    if (!p) return NULL;
    for (p += strlen(pat); p < e && (*p == ' ' || *p == '\n' || *p == '\t'); p++) {}
    return p;
}

// Caps Lock (bit 0) and Num Lock (bit 1) of the keyboard being typed on, from Hyprland's socket.
// It is the main keyboard. While ours is the main one we can't tell, so a lock on any real one counts.
//
// The same request turns on `input-capture:capture_modifiers`. Without it, a modifier pressed on a
// keyboard that isn't the main one makes Hyprland (0.57.2) replace the device we capture keys from,
// and no key reaches us, not even the way home, until the next crossing. A config reload undoes the
// setting, so it is made at every crossing.
uint32_t hv_locks(struct hv_session *c) {
    const char *dir = getenv("XDG_RUNTIME_DIR"), *sig = getenv("HYPRLAND_INSTANCE_SIGNATURE");
    struct sockaddr_un addr = {.sun_family = AF_UNIX};
    // A missing variable gives a path that doesn't exist, so connecting fails below.
    snprintf(addr.sun_path, sizeof addr.sun_path, "%s/hypr/%s/.socket.sock", dir ? dir : "", sig ? sig : "");
    int fd = socket(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0);
    if (fd < 0) return 0;
    struct timeval limit = {0, 100000};
    setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &limit, sizeof limit);
    setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &limit, sizeof limit);
    size_t cap = 1 << 16, len = 0;
    char *reply = malloc(cap);
    const char request[] = "[[BATCH]]eval hl.config({input_capture={capture_modifiers=true}});j/devices";
    if (reply && connect(fd, (struct sockaddr *)&addr, sizeof addr) == 0 && write(fd, request, sizeof request - 1) > 0) {
        for (ssize_t n; (n = read(fd, reply + len, cap - len - 1)) > 0;) {
            len += n;
            if (cap - len < 2 && cap < (1 << 22)) {
                char *bigger = realloc(reply, cap *= 2);
                if (!bigger) break;
                reply = bigger;
            }
        }
    }
    close(fd);
    uint32_t found = 0, any = 0;
    bool have_main = false;
    const char *end = reply ? reply + len : NULL;
    const char *p = reply ? json_field(reply, end, "keyboards") : NULL;
    if (p && (end = memchr(p, ']', end - p)) == NULL) p = NULL;
    // Keyboard objects hold no nested braces, so each is the text between a { and the next }.
    while (p && (p = memchr(p, '{', end - p))) {
        const char *close_at = memchr(p, '}', end - p);
        if (!close_at) break;
        const char *name = json_field(p, close_at, "name"), *main = json_field(p, close_at, "main");
        const char *caps = json_field(p, close_at, "capsLock"), *num = json_field(p, close_at, "numLock");
        bool real = name && strncmp(name, "\"hl-virtual-keyboard", 20) != 0;
        uint32_t bits = (caps && *caps == 't' ? 1 : 0) | (num && *num == 't' ? 2 : 0);
        if (real) any |= bits;
        if (real && main && *main == 't') found = bits, have_main = true;
        p = close_at;
    }
    static bool warned;
    if (!warned && !(reply && json_field(reply, reply + len, "keyboards"))) {
        fprintf(stderr, "hyprvein: cannot ask Hyprland about the keyboard; keys may stop during a crossing\n");
        warned = true;
    }
    free(reply);
    return have_main ? found : any;
}
