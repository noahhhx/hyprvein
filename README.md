# hyprvein

Share one mouse and keyboard between Hyprland computers. Push the cursor off the
edge of one screen and it appears on the computer next to it, like a
multi-monitor setup. While it is there, everything you type goes to that
computer, shortcuts included.

> [!WARNING]
> hyprvein is an early prototype. It encrypts everything it sends, but the cryptography comes from
> Blood's standard library, which is pre-alpha and **has not been audited**. Don't rely on it on a
> network you don't trust.

## Install

hyprvein needs x86_64 and Hyprland 0.56 or newer, and was tested with 0.57.2. Check yours with
`hyprctl version`. Ubuntu 26.04 packages 0.53.3, which is too old. Ubuntu 26.10 packages 0.56.2.

**Ubuntu 26.10 or newer**, or 26.04 with a newer Hyprland. Install the latest release. The same commands update it.

```sh
curl -fLO https://github.com/noahhhx/hyprvein/releases/latest/download/hyprvein_amd64.deb
sudo apt install ./hyprvein_amd64.deb
```

**NixOS.** Add the flake as an input, and follow your nixpkgs:

```nix
inputs.hyprvein = {
  url = "github:noahhhx/hyprvein";
  inputs.nixpkgs.follows = "nixpkgs";
};
```

Then add `inputs.hyprvein.packages.x86_64-linux.default` to `environment.systemPackages`.

**Nix on another system**, with flakes enabled. `nix profile install github:noahhhx/hyprvein`

Both computers need UDP port 4343 open: `sudo ufw allow 4343/udp` on Ubuntu, or
`networking.firewall.allowedUDPPorts = [ 4343 ];` on NixOS. Then pair them, as shown below.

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

Build with `blood build -o target/hyprvein`, then pair the two computers once. Run this on
both, at the same time:

```sh
hyprvein pair 192.168.1.20    # on the left computer
hyprvein pair 192.168.1.10    # on the right computer
```

Each shows a six-digit code. Type the code from the other screen. If the codes differ, someone may
be interfering, so don't pair. Then share:

```sh
hyprvein share right 192.168.1.20   # on the left computer
hyprvein share left 192.168.1.10    # on the right computer
```

Both need UDP port 4343 open. Pairing goes by address: if a computer's address changes, pair again.

Press **Ctrl+Super+Escape**, with either left or right Ctrl and Super, to bring
the cursor back to the computer whose mouse and keyboard you are using.

See [docs/design.md](docs/design.md) for how it works.

## Releasing

Change `version` in `package.blood`, commit, then tag and push:

```sh
git tag v0.1.1
git push origin main v0.1.1
```

CI builds and tests the flake and the .deb, then publishes a release. It fails if the tag
is not `v` plus the version.

## Similar projects

[lan-mouse](https://github.com/feschber/lan-mouse) is an established tool that
does this across several platforms.

## License

[MIT](LICENSE)
