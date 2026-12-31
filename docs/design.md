# Design

The goal is the lowest possible latency. Mouse and keyboard first, encryption later.

## Decisions

- **Capture:** `hyprland_input_capture_v1`, used directly rather than through the desktop portal. Events arrive over libei, from a pointer device and a keyboard device.
- **Injection:** `zwlr_virtual_pointer_v1` and `zwp_virtual_keyboard_v1`, on the same Wayland connection so requests stay in order.
- **Layout:** the virtual keyboard uses the layout from the receiving computer's Hyprland config, read once at start. A layout changed later needs a restart.
- **Hotkey:** Ctrl+Super+Escape, left or right. The sender spots it among the captured keys, so it needs no Hyprland config and can tell the peer at once. The Escape isn't sent.
- **Binding:** a thin C shim (`csrc/shim.c`) over libwayland-client, libei and one UDP socket. Policy stays in Blood.
- **Encryption:** none yet. The socket only takes packets from the configured address, which can be forged. Only use it on a trusted network.

## Protocol

UDP port 4343 on both sides, one datagram per batch of input. `src/wire.blood` has the layout.

- **Motion** is sent as the total since the crossing began, so the next packet makes up for a lost one.
- **Buttons, keys and scrolling** repeat in every packet until acked, each with the position it happened at. Keys are evdev codes, like buttons.
- **Locks:** a crossing starts by sending Caps Lock and Num Lock, read from Hyprland's socket. Without Num Lock the numpad would act as arrow keys.
- **Key repeat:** Hyprland fakes it during capture as a release and a press at the same instant. Forwarding those would run a held shortcut again and again (28 times in 1.5 s when tested). So each key release waits up to 1 ms, and is dropped if the same key goes down again. The other computer repeats held keys itself.
- **Resends** go out after 10 ms without an ack.
- **Coming back:** the computer showing the cursor notices it push back through its own edge, and tells the other to take over.
- **Ending it yourself:** the hotkey, Hyprland taking the mouse back, losing the peer and quitting (Ctrl+C or SIGTERM) all send `BYE` for the crossing. The receiver lets go of every key and button at once. If `BYE` is lost, the silence rule below does it. The cursor lands where it left.
- **Position:** the cursor enters at the same relative height (or width), so screens can differ in size.
- **Lost peer:** after 0.5 s of silence the mouse returns and held buttons and keys are released. After 3 s the edge stops capturing until the peer is back.
- **Held across the edge:** a button or key pressed before crossing isn't sent. Its release reaches the local app when the mouse returns. Until then the app may keep repeating a held key.

## Hyprland behaviour to know about (0.57.2)

- While input is captured, Hyprland sends us every key and runs only the binds flagged `allow_input_capture`. That is why shortcuts reach the other computer.
- Keys already held when a capture begins are never reported, so the hotkey only counts modifiers pressed after crossing.
- When the main keyboard changes, Hyprland replaces the libei keyboard, and the new one sends nothing until the next crossing. A modifier from any other keyboard causes this unless `input-capture:capture_modifiers` is on, so hyprvein turns it on at start and at every crossing (a config reload turns it off). If it happens anyway, for example when a keyboard is plugged in, the cursor comes home by itself.
- A virtual keyboard's keys run binds but don't change modifiers, so the shim tracks and sends those itself.
- A key held by a virtual keyboard stays stuck in the focused app if its program dies. hyprvein releases keys on Ctrl+C, SIGTERM and SIGHUP, but can't on `kill -9`.
- `activated` and `release` carry whole pixels in fixed-point fields, without the usual scaling by 256. The shim matches this. If Hyprland fixes it, the cursor will return to the wrong place.
- A wheel step arrives twice: as a delta of 15 and as a "120ths" value that is also 15, not 120. The shim uses the second only to tell a wheel from a touchpad.
- Scroll deltas are cut to whole numbers before we get them, so slow touchpad scrolling may lose some movement. Read from the source, not tested.
- A virtual pointer's `axis_source` applies to the axis sent just before it.
- `release` moves the cursor even when nothing is captured. We use it to place the cursor on entry.
- `activated` and libei's events use different sockets, so either can arrive first.
- If hyprvein dies during capture, Hyprland gives the mouse back. Tested with `kill -9`.
- Changing the monitor layout drops all barriers and recreates the pointer device. The shim places the barrier again when that happens.

## Latency

Between the two lab VMs, one-pixel steps, 3000 samples each. "Input to ack" runs from just before sending to the ack that follows injection, so it is a round trip. It leaves out capture on the first computer.

| | Median | 99th percentile |
|---|---|---|
| Input to ack | 0.62-0.64 ms | 0.97-1.01 ms |
| Input to ack, `spin` | 0.42-0.53 ms | 0.90-3.46 ms |
| Plain `ping`, for scale | 0.33 ms (mean) | |

`spin` had worse outliers here. It keeps a core busy on each VM, so test it on real hardware before relying on it.

On one VM, `hyprvein bench 3000` before networking was added, two runs each:

| Median | Sleeping | `spin` |
|---|---|---|
| Our write to Hyprland | 17-18 us | 17 us |
| Hyprland to us | 20 us | 9 us |
| Full loop: virtual mouse, Hyprland, capture | 109-117 us | 92 us |

## Regenerating `csrc/protocol`

Run `wayland-scanner client-header` and `wayland-scanner private-code` on `hyprland-input-capture-v1.xml` (hyprland-protocols 0.8.0), `wlr-virtual-pointer-unstable-v1.xml` (wlr-protocols) and `virtual-keyboard-unstable-v1.xml` (`protocols/` in Hyprland 0.57.2's source). `wayland-scanner` is in nixpkgs as `wayland-scanner`.
