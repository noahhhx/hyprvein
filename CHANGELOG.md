# Changelog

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

[0.0.2]: https://github.com/noahhhx/hyprvein/releases/tag/v0.0.2
[0.0.1]: https://github.com/noahhhx/hyprvein/releases/tag/v0.0.1
