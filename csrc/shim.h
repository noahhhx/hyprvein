// Thin C layer over libwayland-client and libei. Blood owns all policy.
#pragma once
#include <stdint.h>

enum hv_kind {
    HV_READY = 1,       // barrier placed; x, y: its start; code: its length
    HV_ENTER = 2,       // motion after this belongs to activation `code`; may precede HV_ORIGIN
    HV_LEAVE = 3,       // capture ended; code: activation id
    HV_ORIGIN = 4,      // x, y: capture began, where the cursor crossed; code: activation id
    HV_MOTION = 5,      // x, y: delta
    HV_BUTTON = 6,      // code: evdev button; x: 1 pressed, 0 released
    HV_SCROLL = 7,      // x, y: delta; code: 1 for a wheel
    HV_SCROLL_STOP = 8, // x, y: 1 for each axis that stopped
    HV_KEY = 9,         // code: evdev key; x: 1 pressed, 0 released
    HV_KEYS_LOST = 11,  // Hyprland replaced the keyboard mid-capture: no more keys until the next one
};

struct hv_event {
    uint32_t kind;
    uint32_t code;
    double x, y;
    uint64_t sent_us; // compositor's CLOCK_MONOTONIC stamp; 0 if none
    uint64_t recv_us;
};
