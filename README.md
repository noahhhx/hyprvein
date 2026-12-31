# hyprvein

Share one mouse and keyboard between Hyprland computers. Push the cursor off the
edge of one screen and it appears on the computer next to it, like a
multi-monitor setup. While it is there, everything you type goes to that
computer, shortcuts included.

> [!WARNING]
> hyprvein is an early prototype with **no encryption yet**. Only use it on a network you trust.

## Goals

- Move one mouse and keyboard between two Linux computers running Hyprland
- Choose which screen edge leads to which computer
- Encrypt input sent over the local network, and accept it only from paired computers

## Built with

[Blood](https://github.com/anomalyco/blood), which is pre-alpha, so expect breaking changes.

## Development

`devenv shell` provides the pinned Blood compiler. Optionally run `direnv allow`
to load it automatically when you enter the directory.

`vm/lab up` boots two Hyprland VMs on a private network, for testing without a
second computer. `vm/lab move a 200 0` moves the first one's mouse. See
`vm/lab --help`; it needs Nix and KVM.

Build with `blood build -o target/hyprvein`, then run it on both computers:

```sh
hyprvein share right 192.168.1.20   # on the left computer
hyprvein share left 192.168.1.10    # on the right computer
```

Both need UDP port 4343 open.

Press **Ctrl+Super+Escape**, with either left or right Ctrl and Super, to bring
the cursor back to the computer whose mouse and keyboard you are using.

See [docs/design.md](docs/design.md) for how it works.

## Similar projects

[lan-mouse](https://github.com/feschber/lan-mouse) is an established tool that
does this across several platforms.

## License

[MIT](LICENSE)
