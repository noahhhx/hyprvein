# Design

The goal is the lowest possible latency.

## Decisions

- **Capture:** `hyprland_input_capture_v1`, used directly rather than through the desktop portal. Events arrive over EI, from a pointer device and a keyboard device.
- **Injection:** `zwlr_virtual_pointer_v1` and `zwp_virtual_keyboard_v1`, on the same Wayland connection so requests stay in order.
- **Layout:** the virtual keyboard uses the layout from the receiving computer's Hyprland config, read once at start. A layout changed later needs a restart.
- **Hotkey:** Ctrl+Super+Escape, left or right. The sender spots it among the captured keys, so it needs no Hyprland config and can tell the peer at once. The Escape isn't sent.
- **Binding:** none. hyprvein speaks Wayland and EI over their sockets itself, and calls libxkbcommon to read the layout, which keeps a hand-written parser away from real keymaps. See [Wayland and EI](#wayland-and-ei).
- **Encryption:** all in Blood, with the primitives in `std.crypto`. They are unaudited, a risk taken knowingly. See [Security](#security).

## Protocol

UDP port 4343 on both sides, one datagram per batch of input. `src/wire.blood` has the layout, which is what gets encrypted.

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

## Security

Someone on the network can read, forge, replay and drop packets. They must not be able to read input or cause any.

- **Keys:** each computer has one X25519 key, in `$XDG_STATE_HOME/hyprvein/key` (default `~/.local/state`). `peers` beside it holds the paired addresses and their public keys. hyprvein refuses the files if others could have read the key or changed either.
- **Pairing** (`src/pairing.blood`): both computers show a six-digit code made from both public keys and two random numbers. Each first sends a hash committing it to its own values, and reveals them only once it has the other's hash. So a computer in the middle can't search for a matching code, and gets one guess in a million per try. A changed hash ends the attempt.
- **Handshake** (`src/noise.blood`): `Noise_KK_25519_ChaChaPoly_SHA256`, tested against published vectors. The computer with the lower public key starts it, and starts again after 1.5 s of silence.
- **Session** (`src/channel.blood`): the answering computer keeps its old keys until a packet arrives under the new ones, because a handshake's first message can be a replay. That message also carries the time, and must be newer than the last one accepted. Otherwise repeating an old one could keep the computers from connecting.
- **Replay:** a packet is dropped unless its counter is higher than any before it. Packets already repeat what may be lost, so a late one is never needed.
- **Forward secrecy:** keys last until a restart or 1.5 s of silence. Stealing the key file later doesn't reveal recorded traffic from finished sessions.

Known limits:

- Packet sizes and timing are visible, which shows when you type and roughly how much, but not what.
- If the clock of the computer that starts handshakes is set back and hyprvein restarts there, the other refuses it until that time passes or hyprvein restarts there too.
- A flood of forged packets can slow or block the connection.
- Keys aren't wiped from memory.

## Hyprland behaviour to know about (0.57.2)

- While input is captured, Hyprland sends us every key and runs only the binds flagged `allow_input_capture`. That is why shortcuts reach the other computer.
- Keys already held when a capture begins are never reported, so the hotkey only counts modifiers pressed after crossing.
- When the main keyboard changes, Hyprland replaces the EI keyboard, and the new one sends nothing until the next crossing. A modifier from any other keyboard causes this unless `input-capture:capture_modifiers` is on, so hyprvein turns it on at start and at every crossing (a config reload turns it off). If it happens anyway, for example when a keyboard is plugged in, the cursor comes home by itself.
- A virtual keyboard's keys run binds but don't change modifiers, so hyprvein tracks and sends those itself.
- A key held by a virtual keyboard stays stuck in the focused app if its program dies. hyprvein releases keys on Ctrl+C, SIGTERM and SIGHUP, but can't on `kill -9`.
- `activated` and `release` carry whole pixels in fixed-point fields, without the usual scaling by 256. hyprvein matches this. If Hyprland fixes it, the cursor will return to the wrong place.
- A wheel step arrives twice: as a delta of 15 and as a "120ths" value that is also 15, not 120. hyprvein uses the second only to tell a wheel from a touchpad.
- Scroll deltas are cut to whole numbers before we get them, so slow touchpad scrolling may lose some movement. Read from the source, not tested.
- A virtual pointer's `axis_source` applies to the axis sent just before it.
- `release` moves the cursor even when nothing is captured. We use it to place the cursor on entry.
- `activated` and EI's events use different sockets, so either can arrive first.
- If hyprvein dies during capture, Hyprland gives the mouse back. Tested with `kill -9`.
- Changing the monitor layout drops all barriers and recreates the pointer device. hyprvein places the barrier again when that happens.

## Latency

The two tables below were measured with the C shim that the Blood code replaced. This one compares the two, alternating the builds on the same VMs, 6 runs each. It shows the median run's p50, with the range over the runs.

| p50 | C shim | Blood |
|---|---|---|
| Our write to Hyprland | 17 us (16-17) | 13 us (13-13) |
| Hyprland to us | 20 us (20-46) | 13 us (13-14) |
| Hyprland to us, `spin` | 8 us (8-9) | 4 us (3-4) |
| Full loop | 100 us (98-119) | 88 us (85-101) |
| Input to ack | 400 us (394-427) | 408 us (377-420) |
| Input to ack, `spin` | 316 us (312-321) | 311 us (288-315) |

Input to ack shows no difference beyond the noise: the network and the VMs dominate it. Capturing a motion takes two system calls instead of three, because libei made an extra `epoll_wait`.

Between the two lab VMs, one-pixel steps, 3000 samples each. "Input to ack" runs from just before sending to the ack that follows injection, so it is a round trip. It leaves out capture on the first computer.

| | Median | 99th percentile |
|---|---|---|
| Input to ack | 0.62-0.64 ms | 0.97-1.01 ms |
| Input to ack, `spin` | 0.42-0.53 ms | 0.90-3.46 ms |
| Plain `ping`, for scale | 0.33 ms (mean) | |

`spin` had worse outliers here. It keeps a core busy on each VM, so test it on real hardware before relying on it.

Encryption makes no difference that shows. Alternating the builds before and after it on the same VMs, 6000 samples each, the medians per 1000 were 0.47-0.53 ms without and 0.50-0.54 ms with. These runs moved in 10-pixel steps, so don't compare them with the table above.

On one VM, `hyprvein bench 3000` before networking was added, two runs each:

| Median | Sleeping | `spin` |
|---|---|---|
| Our write to Hyprland | 17-18 us | 17 us |
| Hyprland to us | 20 us | 9 us |
| Full loop: virtual mouse, Hyprland, capture | 109-117 us | 92 us |

## Wayland and EI

- `src/native.blood` holds the session: the Wayland and EI sockets, the event queue, and the UDP socket to the peer.
- `src/wayland.blood` and `src/ei.blood` hold the wire formats. An opcode is a message's index in its interface. The constants name the XML they come from: `wayland.xml` (1.26), `hyprland-input-capture-v1.xml` (hyprland-protocols 0.8.0), `wlr-virtual-pointer-unstable-v1.xml` (wlr-protocols), `virtual-keyboard-unstable-v1.xml` (`protocols/` in Hyprland 0.57.2's source) and libei 1.6.0's `proto/protocol.xml`. To follow a protocol change, update those constants. `packaging/check-libei` runs weekly in CI and opens an issue when a libei release changes an EI interface hyprvein uses. Nothing watches the Wayland files.
- The EI receiver does what libei 1.6.0 does for a receiver context, so Hyprland sees the same client. It offers the same interface versions, minus the absolute pointer, touchscreen and text, which hyprvein doesn't use. Like libei, it holds input until its device's frame, stamps it with the frame's time, and ends the connection on input from a device that isn't emulating.
- Requests queue in one buffer per socket and go out in one `send` per flush. `wait` polls once, then reads each ready socket once into a buffer it keeps, and decodes in place. A motion in, and one injected, allocate nothing.
- Object ids we make count up from 2 and are never reused. libwayland reuses freed ids. libwayland-server, which Hyprland uses, accepts both.
