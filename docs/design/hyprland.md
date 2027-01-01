# Hyprland notes

This is the behaviour in Hyprland 0.57.2 that shapes hyprvein.

## Capture

- Hyprland sends every key to hyprvein and runs only the binds flagged `allow_input_capture`. That is why shortcuts reach the other computer.
- Keys already held when a capture begins are never reported. The hotkey counts only modifiers pressed after crossing.
- `activated` and the EI events use different sockets, so either can arrive first.
- `release` moves the cursor even when nothing is captured. hyprvein uses it to place the cursor on entry.
- `activated` and `release` carry whole pixels in fixed-point fields, without the usual scaling by 256. hyprvein matches this. If Hyprland fixes it, the cursor will return to the wrong place.
- A new monitor layout drops all barriers, disables the session and recreates the pointer device. hyprvein then places the barriers of the armed edges again, and enables the session if any edge is armed.
- `activated` carries the id of the barrier that was crossed. hyprvein gives each edge one barrier, and the id is the edge's number plus 1 (left 1, right 2, top 3, bottom 4). An `activated` that names none of ours is released at once, so it can't hold the mouse.
- `clear_barriers` and `add_barrier` don't change whether the session is enabled or active. A barrier that isn't on the edge of a screen is a protocol error, which ends the connection.
- `enable` sets the session to enabled whatever it was. Sent while a capture is on, or while its `activated` is on the way, it makes the later `release` do nothing, and the mouse stays captured for good. So hyprvein sends `enable` only when the first edge is armed, and `disable` only when the last is let go. Any other change swaps the barriers. It never changes the edges during a capture.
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
