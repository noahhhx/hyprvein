# Keyboard

While the cursor is on the other computer, every key goes there, shortcuts included. Ctrl+Super+Escape brings the cursor back.

Status: verified with hyprvein, including 30% packet loss, connection loss, quitting and a keyboard reconnecting during a crossing. Not driven: a physical keyboard or a non-US layout.

## Sub-features

- `key-forward` delivers letters, modifiers and the numpad, with the sender's Caps Lock and Num Lock.
- `key-shortcuts` sends shortcuts to the other computer only.
- `key-repeat` sends a held key once, not once per repeat.
- `key-hotkey` brings the cursor back with Ctrl+Super+Escape, left or right modifiers.
- `key-drop` releases held keys when the crossing ends, the peer goes quiet or hyprvein quits.

## How to get to it (user POV)

- Cross to the other screen, then type.
- Press Ctrl+Super+Escape to come back.

## Driving it with vm/lab

Preconditions: start `wev` with `vm/lab start b wev stdbuf -oL wev`. Cross to `b` using the Follow step in [Cross between screens](./cross-screens.md).

- **Letter.** `vm/lab key a a`. `vm/lab logs b wev` shows `key: 38` pressed, then released, with `sym: a`.
- **Shift and numpad.** `vm/lab key a shift+b` logs `sym: B`. `vm/lab key a kp_1` logs `KP_1`, not `KP_End`, because `vm/guest.nix` turns Num Lock on.
- **Shortcut.** `vm/lab key a meta_l+t`. `vm/lab ssh b cat /tmp/bind` has one line and `vm/lab ssh a cat /tmp/bind` has none. Delete both files first with `rm -f`.
- **Held key.** `vm/lab keydown a d`, wait a second or two, then `vm/lab keyup a d`. The log has one press and one release. Do the same with `meta_l+t`: `b` still has one line.
- **Hotkey.** `vm/lab key a ctrl+meta_l+esc`, or `ctrl_r+meta_r+esc`. `vm/lab logs a hv` says `came home`, `vm/lab cursor` shows `b` unmoved and no `Escape` is in the `wev` log. `b` logs `the other computer ended the crossing`, and `wev` shows Control and Super released.
- **Quit.** Hold `vm/lab keydown a shift` after crossing, then `vm/lab stop a hv`. `wev` shows Shift released.
- **Held before crossing.** `vm/lab keydown a shift`, cross, `vm/lab keyup a shift`, then the hotkey. A `wev` on `a` shows Shift released after coming home.

## Gotchas

- Test the hotkey first after a fresh `vm/lab up`, before typing anything on `a`. QEMU's keyboard isn't Hyprland's main one then, which once made the first modifier end key capture.
- `wev` only logs while the cursor is over its window, as for buttons.
- Without `stdbuf -oL`, `wev` output arrives late or never.
- Only modifiers pressed after crossing count for the hotkey. Modifiers held before crossing are not sent.
- QEMU qcodes name the keys: `meta_l` is Super, `esc` is Escape, `ctrl_r` is right Ctrl.
