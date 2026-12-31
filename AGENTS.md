# Agent instructions

## Working with Blood

- Load the `blood` skill before touching `.blood` files, and don't guess syntax
  from Rust. The two look alike, but Blood has no `let mut` or `as` casts, and
  puts `needs` and `fails` after the return type. If the skill is missing, enter
  the devenv shell: it links the skill to `.agents/skills/blood`.
- Run Blood through devenv: `devenv shell -- blood ...`. Never use `blood update`
  or the install script. To change the version, edit `nix/blood.nix`.
- Once the repo has a Blood package, run `blood check`, `blood lint` and
  `blood test` before calling work done. There is no package yet.
- Search with `blood pkg search` and `blood map --sig` before writing a helper.

## Testing in VMs

- Load the `verify-hyprvein` skill to run anything that touches the cursor,
  input or the network. Don't test input capture on the host's own session.
