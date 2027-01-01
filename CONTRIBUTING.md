# Contributing

[The design pages](docs/design/index.md) explain how hyprvein works.

## Build

Work inside `devenv shell`, which provides the pinned Blood compiler. Run `direnv allow` once to load
it whenever you enter the directory. Blood is pre-alpha, so expect breaking changes when you update it.

```sh
blood build -o target/hyprvein
```

Before you open a pull request, run `blood check`, `blood lint`, and `blood test`.

`package.lock` pins the Blood packages. After you change it or the Blood version,
update `outputHash` in `nix/package.nix`.
The comment there says how.

## Test without a second computer

You need Nix and KVM. This boots two Hyprland VMs on a private network, then moves the mouse of the
first one:

```sh
vm/lab up
vm/lab move a 200 0
```

`vm/lab --help` lists the rest.

## Preview the docs

```sh
mkdocs serve
```

## Release

1. Change `version` in `package.blood`.
2. In `CHANGELOG.md`, rename `Unreleased` to the new version.
3. In `docs/install.md`, update the release tag in the Nix examples.
4. Commit, then tag and push:

    ```sh
    git tag v0.0.2
    git push origin main v0.0.2
    ```

CI fails if the tag is not `v` plus the version. Otherwise it builds and tests everything, then
publishes the release with the binary, the .deb, and their checksums. The docs for the release follow
and become the default.
