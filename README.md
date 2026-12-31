# hyprvein

Share one mouse between Hyprland computers. Push the cursor off the edge of one
screen and it appears on the computer next to it, like a multi-monitor setup.

> [!WARNING]
> hyprvein is at the planning stage. There is nothing to install yet.

## Goals

- Move one mouse between two Linux computers running Hyprland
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

## Similar projects

[lan-mouse](https://github.com/feschber/lan-mouse) is an established tool that
does this across several platforms.

## License

[MIT](LICENSE)
