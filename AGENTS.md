# Agent instructions

Add every user-visible change to `CHANGELOG.md`, under Unreleased.

## Working with Blood

- Load the `blood` skill before touching `.blood` files, and don't guess syntax
  from Rust. The two look alike, but Blood has no `let mut` or `as` casts, and
  puts `needs` and `fails` after the return type. If the skill is missing, enter
  the devenv shell: it links the skill to `.agents/skills/blood`.
- Run Blood through devenv: `devenv shell -- blood ...`. Never use `blood update`
  or the install script. To change the version, edit `nix/blood.nix`.
- Run `blood check`, `blood lint` and `blood test` before calling work done. Build
  with `blood build -o target/hyprvein`.
- Read `docs/design.md` before changing the capture code: `src/native.blood`, `src/wayland.blood`,
  `src/ei.blood` and `src/xkb.blood`.
- Search with `blood pkg search` and `blood map --sig` before writing a helper.

## Testing in VMs

- Load the `verify-hyprvein` skill to run anything that touches the cursor,
  input or the network. Don't test input capture on the host's own session.
