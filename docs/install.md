# Install

## Requirements

- Hyprland 0.56 or newer on both computers. Check with `hyprctl version`. Tested with 0.57.2.
- x86_64 Linux.
- UDP port 4343 open on both computers. You can [choose another](config.md).

The binary and the .deb also need glibc 2.36 and libxkbcommon 1.10 (1.12.3 for the .deb), or newer. The .deb and Nix install the library for you.

## Install hyprvein

=== "Any distribution"

    ```sh
    curl -fL -o hyprvein https://github.com/noahhhx/hyprvein/releases/latest/download/hyprvein-linux-x86_64
    sudo install -m755 hyprvein /usr/local/bin/hyprvein
    ```

    On NixOS, use the flake instead.

=== "Debian and Ubuntu"

    ```sh
    curl -fLO https://github.com/noahhhx/hyprvein/releases/latest/download/hyprvein_amd64.deb
    sudo apt install ./hyprvein_amd64.deb
    ```

    Run the same commands again to update.

=== "Nix"

    This builds from source and doesn't use the release files. On NixOS, add the flake as an input:

    ```nix
    inputs.hyprvein = {
      url = "github:noahhhx/hyprvein/v0.0.1"; # a release tag; leave it out to follow main
      inputs.nixpkgs.follows = "nixpkgs";
    };
    ```

    Then add `inputs.hyprvein.packages.x86_64-linux.default` to `environment.systemPackages`.

    Elsewhere, with flakes enabled:

    ```sh
    nix profile install github:noahhhx/hyprvein/v0.0.1
    ```

## Check the install

Run `hyprvein` with no arguments. It prints its usage.

Next, [pair your computers](usage.md).
