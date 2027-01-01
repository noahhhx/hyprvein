# Hyprland notes

This is the behaviour in Hyprland 0.57.2 that shapes hyprvein.

## Capture

- Hyprland sends every key to hyprvein and runs only the binds flagged `allow_input_capture`. That is why shortcuts reach the other computer.
- Keys already held when a capture begins are never reported. The hotkey counts only modifiers pressed after crossing.
- `activated` and the EI events use different sockets, so either can arrive first.
- `release` moves the cursor even when nothing is captured. hyprvein uses it to place the cursor on entry.
- `activated` and `release` carry whole pixels in fixed-point fields, without the usual scaling by 256. hyprvein matches this. If Hyprland fixes it, the cursor will return to the wrong place.
- A new monitor layout drops all barriers and recreates the pointer device. hyprvein then places the barrier again.
- If hyprvein dies during capture, Hyprland gives the mouse back. Tested with `kill -9`.

## Keyboards

- When the main keyboard changes, Hyprland replaces the EI keyboard. The new one sends nothing until the next crossing.
- A modifier from another keyboard causes that change unless `input-capture:capture_modifiers` is on. hyprvein turns it on at start and at every crossing, because a config reload turns it off.
- If the keyboard is replaced anyway, for example when you plug one in, the cursor comes home by itself.
- Keys from a virtual keyboard run binds but don't change modifiers. hyprvein tracks and sends modifiers itself.
- A key held by a virtual keyboard stays stuck in the focused app if its program dies. hyprvein releases keys on Ctrl+C, SIGTERM, and SIGHUP, but can't on `kill -9`.

## Scrolling

- A wheel step arrives twice, as a delta of 15 and as a "120ths" value that is also 15. hyprvein uses the second only to tell a wheel from a touchpad.
- Scroll deltas are cut to whole numbers before they reach hyprvein. Slow touchpad scrolling may lose some movement. This comes from reading the source, not from a test.
- A virtual pointer's `axis_source` applies to the axis sent just before it.
