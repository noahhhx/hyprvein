# The window

`hyprvein gui` is a second way to do what the command line does. It is in the same binary, and nothing of it runs unless you ask. It adds no library.

## A separate process

The window is its own process. The sharing process never waits for it, so a window that is slow, stuck or closed can't delay input. Closing it leaves sharing as it is, and a window opened later shows what is running, however it was started.

There is no command socket.

- **Settings and computers.** The window edits [`config.toml`](config.md), keeping comments and layout. A running hyprvein [applies the change](config.md#applying-changes) as it does any other edit. The window writes through a symlink to the real file, and doesn't replace the link.
- **Start.** The window runs `hyprvein share` in a session of its own, so it outlives the window. With `[service] enabled = true` it starts the systemd unit instead. With `--config`, or if the unit doesn't start, it runs `hyprvein service`.
- **Stop.** It sends SIGTERM to the process ID in the status file.
- **Pairing.** The window does it itself, with the same code as `hyprvein pair`. Both use the same port, so it stops sharing first and starts it again after.

## The status file

`share` and `service` write their state to `$XDG_RUNTIME_DIR/hyprvein/status`, which is in memory. It holds the process ID and, for each computer, its edge, its state and the last latency measured.

The process holds an exclusive lock on the file while it lives. The kernel drops the lock however the process ends, so a file left by a dead process is never read as a live one.

It writes only when the state changes, with one `pwrite`, and never for each packet. During a crossing, a new latency is written at most once a second. The first and last lines carry the same sequence number, so a reader can tell when it caught half a write.

The window watches the directory with inotify: a change is news, and a close after writing means the process may be gone.

## Drawing

The window draws with the CPU into shared memory.

1. A pure function turns the state and the window size into a flat list of shapes and text.
2. Comparing the list with the last one gives the rectangles that changed.
3. Only those are repainted, into a canvas, then copied to one of two buffers, and reported to the compositor as damage.

There is no animation, so an idle window draws nothing. It sleeps in `poll` and sets a timer only while it waits for something: a held key, a start, or a pairing.

The text is a subset of IBM Plex Mono built into the binary. The [Open Font License](https://github.com/noahhhx/hyprvein/blob/main/src/gui/font-license.txt) reserves the name, so the subset is called Hyprvein Mono. `packaging/font` makes `src/gui/font.blood` again from the font in nixpkgs.

## Why not Blood's `ui` package

Blood has a GUI package. We measured a small window made with it before writing our own.

| | `ui` package | `hyprvein gui` |
|---|---|---|
| Time to a window | about 90 ms | 3 to 5 ms |
| Memory (RSS) | 69 MB | 15 MB at 1280x800 |
| Libraries | 27, and a Vulkan driver | glibc and libxkbcommon |
| Builds on NixOS | no | yes |

All figures come from one Ryzen AI 9 HX 370 laptop running NixOS, on headless sway at 1280x800.

- **Memory** is `VmRSS` of the running process. **Libraries** are what `ldd` lists.
- **Our time** is from `execve` to the first `sendmsg`, which carries the first frame, read from `strace -f -ttt`. Medians of 11 to 21 runs came out between 3.0 and 5.4 ms at different times on the same machine.
- **The `ui` time** is from launch until sway listed the window, asked every 20 ms. The two methods differ, but not by nearly enough to explain the gap.
- `blood build` refuses `ui` on NixOS, because headers in `/nix/store` are outside the package. We built it in a sandbox laid out like other distributions.

An idle window wakes 0 times in 10 seconds on sway, counted by `voluntary_ctxt_switches`. Hyprland pings each window every 1.5 seconds, and those are its only wakeups there.

## Wayland

The window has its own connection, through the same [`src/conn.blood`](wayland.md) as sharing. It uses `xdg-shell`, and where the compositor has them, server-side decorations, fractional scale, cursor shapes and the clipboard.

| File | Holds |
|---|---|
| `src/gui/app.blood` | The loop, and everything that touches files, processes or the network |
| `src/gui/state.blood` | What the window shows, and how it answers input. Pure |
| `src/gui/view.blood` | The state as shapes and text. Pure |
| `src/gui/paint.blood` | The canvas, and what changed between two frames |
| `src/gui/glyphs.blood` | Text |
| `src/gui/window.blood` | The Wayland window |
| `src/gui/keyboard.blood` | Keys in your layout, and key repeat |
| `src/status.blood` | The status file |
| `src/edit.blood` | Edits to the config file |
| `src/control.blood` | Starting and stopping the sharing process |

## Known limits

- Screen readers can't read it. The command line can do everything the window does.
- No compose or dead keys.
- Text fields take ASCII only.
- Ctrl shortcuts, paste included, need a Latin keyboard layout.
