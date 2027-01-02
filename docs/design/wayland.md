# Wayland and EI

hyprvein talks to Hyprland over its Wayland and EI sockets, without libwayland or libei. It also uses Hyprland's own socket, to read Caps Lock and Num Lock and to set `capture_modifiers`.

hyprvein calls libxkbcommon to read the keyboard layout, which keeps a hand-written parser away from real keymaps.

| File | Holds |
|---|---|
| `src/native.blood` | The session: every socket, and the event queue |
| `src/conn.blood` | One Wayland client connection: its socket, buffers, descriptors and objects |
| `src/wayland.blood` | The Wayland wire format |
| `src/ei.blood` | The EI wire format and receiver |
| `src/wire.blood` | The packet layout, before encryption |
| `src/pairing.blood` | Pairing |
| `src/gui/window.blood` | [The GUI's window](gui.md), on a connection of its own |
| `src/noise.blood` | The handshake |
| `src/channel.blood` | The encrypted session |

## Protocols

Capture uses `hyprland_input_capture_v1`, and its events arrive over EI. Injection uses `zwlr_virtual_pointer_v1` and `zwp_virtual_keyboard_v1`, on the same Wayland connection, so requests stay in order.

An opcode is a message's index in its interface. To follow a protocol change, update the constants from these files:

| XML | Source |
|---|---|
| `wayland.xml` | Wayland 1.26 |
| `xdg-shell`, `xdg-decoration`, `viewporter`, `fractional-scale`, `cursor-shape` | wayland-protocols 1.50 |
| `hyprland-input-capture-v1.xml` | hyprland-protocols 0.8.0 |
| `wlr-virtual-pointer-unstable-v1.xml` | wlr-protocols |
| `virtual-keyboard-unstable-v1.xml` | `protocols/` in Hyprland 0.57.2 |
| `proto/protocol.xml` | libei 1.6.0 |

## Matching libei

The EI receiver does what libei 1.6.0 does, so Hyprland sees the same client. It offers the same interface versions, except for the absolute pointer, touchscreen, and text, which hyprvein doesn't use.

Like libei, it holds input until its device's frame and stamps it with the frame's time. It ends the connection on input from a device that isn't emulating.

## Sockets to the peers

Each peer has its own UDP socket, all on the same port and connected to that peer's address. Sharing it takes `SO_REUSEADDR`, which is on only while another of them is being bound. So a second hyprvein, or `hyprvein pair`, finds the port taken.

`wait` polls every socket in one call. It says only that some packet is waiting, and the event loop reads each socket until it is empty, at most 64 packets each.

## Keeping it fast

- Requests queue in one buffer per socket and go out in one `send` per flush.
- `wait` polls once, then reads each ready socket once into a buffer it keeps, and decodes in place.
- Receiving or injecting a motion allocates nothing.

## Object ids

The ids that hyprvein makes count up from 2 and are never reused. libwayland reuses freed ids. libwayland-server, which Hyprland uses, accepts both.
