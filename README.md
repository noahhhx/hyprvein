# <img src="docs/assets/logo.svg" height="26" alt=""> hyprvein

Share one mouse and keyboard between Hyprland computers. Push the cursor off the edge of one screen
and it appears on the next. Everything you type follows it, shortcuts included.

![The cursor crosses from the left computer to the right one, types there, and comes back](docs/assets/demo.gif)

Written in [Blood](https://github.com/anomalyco/blood). **[Read the docs](https://noahhhx.github.io/hyprvein/)**

> [!WARNING]
> hyprvein is an early prototype. It encrypts everything it sends, but Blood's cryptography is
> pre-alpha and **has not been audited**. Don't rely on it on a network you don't trust.

## Install

You need x86_64 Linux, Hyprland 0.56 or newer, and UDP port 4343 open on every computer.

```sh
curl -fL -o hyprvein https://github.com/noahhhx/hyprvein/releases/latest/download/hyprvein-linux-x86_64
sudo install -m755 hyprvein /usr/local/bin/hyprvein
```

For NixOS, Debian, Ubuntu, and the libraries it needs, see the
[install guide](https://noahhhx.github.io/hyprvein/latest/install/).

## Use

**Pair once.** Run this on both computers at the same time, each naming the other. Each shows a code
to type into the other. If the codes differ, don't pair.

```sh
hyprvein pair 192.168.1.20    # on the left computer
hyprvein pair 192.168.1.10    # on the right computer
```

**Share.** Name the edge that leads to the other computer.

```sh
hyprvein share right 192.168.1.20   # on the left computer
hyprvein share left 192.168.1.10    # on the right computer
```

**Come back.** Push the cursor back, or press **Ctrl+Super+Escape**.

**Keep it.** Put the other computer in `~/.config/hyprvein/config.toml`. Then `hyprvein share` needs no
arguments. You can also change the hotkey, port, and timeouts there. See
[every setting](https://noahhhx.github.io/hyprvein/latest/config/).

```toml
[[peers]]
address = "192.168.1.20"
edge = "right"
```

To share with more computers, add a `[[peers]]` for each, with its own edge. Up to four fit, and one going
offline doesn't affect the others.

**Or use a window.** `hyprvein gui` does the same in a window: add and pair computers, start and stop,
and change the settings. It is optional, and needs no extra libraries. See
[Use the window](https://noahhhx.github.io/hyprvein/latest/usage/#use-the-window).

<img src="docs/assets/gui.png" width="720" alt="The hyprvein window while it shares with two computers">

**Start at login.** The Debian and Nix packages start hyprvein when you log in. It stays off until you add
`[service] enabled = true` to the config file. If the other computer isn't there yet, it waits and connects
when it appears. See [Start at login](https://noahhhx.github.io/hyprvein/latest/usage/#start-at-login).

The [usage guide](https://noahhhx.github.io/hyprvein/latest/usage/) covers the options and what to do
when something goes wrong.

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md) to build, test, and release hyprvein.

## License

[MIT](LICENSE)
