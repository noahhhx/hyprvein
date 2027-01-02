# Changelog

## [Unreleased]

### Added

- `hyprvein gui` opens a window for the same settings and commands. It adds and pairs computers, puts each on a screen edge, starts and stops sharing, shows which computers are connected and where the cursor is, and changes the settings in the config file without losing your comments. A new computer goes into the file only once it is paired. Closing the window leaves sharing as it is. It needs no extra libraries, and you can keep using the command line beside it. The .deb and Nix packages add it to your app launcher. It draws with a built-in subset of IBM Plex Mono, whose licence comes with every download.
- While `hyprvein share` or `hyprvein service` runs, `$XDG_RUNTIME_DIR/hyprvein/status` says for each computer whether it is connected, whether the cursor is there or theirs is here, and the last latency measured while crossing. Read it with `cat`.

## [0.0.3] - 2027-01-01

### Added

- Share one computer's mouse and keyboard with several others, one for each screen edge. Write a `[[peers]]` for each computer in the config file, and `hyprvein share` connects to all of them. One computer going offline doesn't affect the others.
- Each computer's cursor goes only to its neighbours. A mouse that has crossed into one computer can't pass through it to a third.
- Changes to the config file apply when you save it, without a restart. If a crossing is on, they wait for its end. If the file has a mistake, hyprvein prints the error and keeps the old settings.
- `hyprvein share` starts without a network. With no route to another computer it waits, and connects when a route appears, even on another network.
- `hyprvein service` shares like `hyprvein share`, but only if the config file says `[service] enabled = true`. Otherwise it says so and exits. Turning the setting off while it runs stops it.
- A systemd user unit starts `hyprvein service` at login. The .deb and Nix packages install it enabled. With the plain binary, use the `hyprvein.service` release file.

### Changed

- The config file refuses two `[[peers]]` with the same address or the same edge, and says which entries clash.
- `hyprvein pair` with no address needs exactly one `[[peers]]` in the config file. With several, it lists them and asks you to name one.
- `hyprvein share` says which computer each line is about, for example `connected to 192.168.1.20`.
- When `hyprvein bench` times out, it names what it was waiting for instead of printing a number.

## [0.0.2] - 2027-01-01

### Added

- A config file, `~/.config/hyprvein/config.toml`. It sets the other computer, its edge, the hotkey, the port, timeouts and more. With it, `hyprvein pair` and `hyprvein share` need no arguments. See [Configuration](https://noahhhx.github.io/hyprvein/latest/config/).
- `hyprvein config` checks the file and prints every setting in use. `--config FILE` uses another file.
- Documentation at <https://noahhhx.github.io/hyprvein/>, with a version for each release.

### Changed

- `hyprvein share` refuses words it doesn't know. It used to ignore them.
- hyprvein no longer needs libei or libwayland-client. It now talks to Hyprland directly, and all its C code is gone. libxkbcommon is the only library it needs besides glibc.

## [0.0.1] - 2026-12-31

First release.

### Added

- Share one mouse between two Hyprland computers. Push the cursor off a screen edge and it appears on the other computer. Buttons and scrolling work there too.
- Share the keyboard. Every key goes to the computer that shows the cursor, Hyprland shortcuts included.
- Press Ctrl+Super+Escape to bring the cursor back.
- Pair two computers with `hyprvein pair`. You confirm a six-digit code on both.
- Encrypt all shared input, and accept it only from the paired computer. The cryptography has not been audited.
- Install from a plain x86_64 Linux binary, a .deb for Debian and Ubuntu, or a Nix flake.

[0.0.3]: https://github.com/noahhhx/hyprvein/releases/tag/v0.0.3
[0.0.2]: https://github.com/noahhhx/hyprvein/releases/tag/v0.0.2
[0.0.1]: https://github.com/noahhhx/hyprvein/releases/tag/v0.0.1
