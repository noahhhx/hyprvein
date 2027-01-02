# Install

## Requirements

- Hyprland 0.56 or newer on every computer. Check with `hyprctl version`. Tested with 0.57.2.
- x86_64 Linux.
- UDP port 4343 open on every computer. You can [choose another](config.md).

The binary and the .deb also need glibc 2.36 and libxkbcommon 1.10 (1.12.3 for the .deb), or newer. The .deb and Nix install the library for you.

## Install hyprvein

=== "Any distribution"

    ```sh
    curl -fL -o hyprvein https://github.com/noahhhx/hyprvein/releases/latest/download/hyprvein-linux-x86_64
    sudo install -m755 hyprvein /usr/local/bin/hyprvein
    ```

    On NixOS, use the flake instead.

    The binary contains a font, under the [SIL Open Font License](https://github.com/noahhhx/hyprvein/releases/latest/download/font-license.txt). The licence is a file in each release, beside the binary. The .deb and Nix packages install it in `share/doc/hyprvein/`.

    To [start at login](usage.md#start-at-login), install the unit for your user and enable it:

    ```sh
    sudo curl -fL -o /etc/systemd/user/hyprvein.service https://github.com/noahhhx/hyprvein/releases/latest/download/hyprvein.service
    systemctl --user enable hyprvein
    ```

=== "Debian and Ubuntu"

    ```sh
    curl -fLO https://github.com/noahhhx/hyprvein/releases/latest/download/hyprvein_amd64.deb
    sudo apt install ./hyprvein_amd64.deb
    ```

    Run the same commands again to update.

    The package starts hyprvein at login. There is nothing more to do. It also adds [the window](usage.md#use-the-window) to your app launcher.

=== "Nix"

    This builds from source and doesn't use the release files. On NixOS, add the flake as an input:

    ```nix
    inputs.hyprvein = {
      url = "github:noahhhx/hyprvein/v0.0.3"; # a release tag; leave it out to follow main
      inputs.nixpkgs.follows = "nixpkgs";
    };
    ```

    Then add `inputs.hyprvein.packages.x86_64-linux.default` to `environment.systemPackages`. NixOS then starts hyprvein at login, and lists [the window](usage.md#use-the-window) in your app launcher. There is nothing more to do.

    Elsewhere, with flakes enabled:

    ```sh
    nix profile install github:noahhhx/hyprvein/v0.0.3
    ```

## Check the install

Run `hyprvein` with no arguments. It prints its usage.

Installing doesn't share anything yet. The service is off until you [turn it on in the config file](usage.md#start-at-login). Next, [pair your computers](usage.md).
