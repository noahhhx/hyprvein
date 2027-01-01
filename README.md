# hyprvein

Share one mouse and keyboard between Hyprland computers. Push the cursor off the
edge of one screen and it appears on the computer next to it, like a
multi-monitor setup. While it is there, everything you type goes to that
computer, shortcuts included.

Read the docs at <https://noahhhx.github.io/hyprvein/>.

> [!WARNING]
> hyprvein is an early prototype. It encrypts everything it sends, but the cryptography comes from
> Blood's standard library, which is pre-alpha and **has not been audited**. Don't rely on it on a
> network you don't trust.

## Install

### Requirements

- Hyprland 0.56 or newer on both computers. Check with `hyprctl version`. Tested with 0.57.2.
- x86_64 Linux
- UDP port 4343 open on both computers

The binary and the .deb also need glibc 2.36 and libxkbcommon 1.10 (1.12.3 for the .deb), or
newer. The .deb and Nix install the library for you.

### Any distribution

```sh
curl -fL -o hyprvein https://github.com/noahhhx/hyprvein/releases/latest/download/hyprvein-linux-x86_64
sudo install -m755 hyprvein /usr/local/bin/hyprvein
```

On NixOS, use the flake instead.

### Debian and Ubuntu

```sh
curl -fLO https://github.com/noahhhx/hyprvein/releases/latest/download/hyprvein_amd64.deb
sudo apt install ./hyprvein_amd64.deb
```

Run the same commands again to update.

### Nix

This builds from source and doesn't use the release files. On NixOS, add the flake as an input:

```nix
inputs.hyprvein = {
  url = "github:noahhhx/hyprvein/v0.0.1"; # a release tag; leave it out to follow main
  inputs.nixpkgs.follows = "nixpkgs";
};
```

Then add `inputs.hyprvein.packages.x86_64-linux.default` to `environment.systemPackages`.

Elsewhere, with flakes enabled: `nix profile install github:noahhhx/hyprvein/v0.0.1`

## Usage

Pair the two computers once. Run this on both, at the same time:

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

Pairing goes by address: if a computer's address changes, pair again.

Press **Ctrl+Super+Escape**, with either left or right Ctrl and Super, to bring
the cursor back to the computer whose mouse and keyboard you are using.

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

Build with `blood build -o target/hyprvein`.

Preview the documentation with `devenv shell -- mkdocs serve`.

See [docs/design](docs/design/index.md) for how it works.

## Releasing

Change `version` in `package.blood`. Rename `Unreleased` in `CHANGELOG.md` to the new version.
Update the release tag in the Nix examples in `README.md` and `docs/install.md`. Commit, then tag
and push:

```sh
git tag v0.0.2
git push origin main v0.0.2
```

CI builds and tests everything, then publishes a release with the binary, the .deb and their
checksums. It fails if the tag is not `v` plus the version. After the release, CI publishes the
docs for it and makes them the default.

## Similar projects

[lan-mouse](https://github.com/feschber/lan-mouse) is an established tool that
does this across several platforms.

## License

[MIT](LICENSE)
