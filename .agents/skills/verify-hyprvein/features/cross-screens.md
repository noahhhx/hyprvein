# Cross between screens

Pushing the cursor off the edge of one computer's screen makes it appear on the
other, and pushing it back returns it.

Status: hyprvein not built. Recipe proven with lan-mouse.

## Sub-features

- `cross-enter` moves the cursor from `a` to `b`.
- `cross-follow` moves `b`'s cursor with `a`'s mouse while `a`'s stays put.
- `cross-return` gives the cursor back to `a`.
- `cross-resolution` works when the screens differ in size.

## How to get to it (user POV)

- Push the mouse against the screen edge that leads to the other computer.

## Driving it with vm/lab

Preconditions: the baseline in the [index](./README.md), with the VMs paired.

- **Approach.** Run `vm/lab move a -10000 -10000`, then `vm/lab move a 600 300`. `vm/lab cursor a` prints `a 600 300`.
- **Enter.** Run `vm/lab move a 1000 0`. If `b` has not moved, back off and push again: `vm/lab move a -100 0`, `vm/lab move a 200 0`.
- **Follow.** Run `vm/lab move a 10000 10000 --step 100`, then `vm/lab move a -600 -400`, to place `b`'s cursor away from every edge. Note `vm/lab cursor`, run `vm/lab move a 200 50`, and read it again. `b` has changed by exactly 200 and 50, and `a` has not changed.
- **Proof.** Take `vm/lab shot` of both. The cursor is on `b` only.
- **Return.** Run `vm/lab move a -3000 0`, note `vm/lab cursor`, then run `vm/lab move a 0 -50`. `a` moves and `b` does not.
- **Resolution.** Repeat in a lab started with `vm/lab up --res-b 1920x1080`.

## Gotchas

- `a`'s cursor rests at x=1279 both when it is captured and when it is merely stuck at the edge. Only movement on `b` proves a crossing.
- Where the cursor should enter `b` when the screens differ in height is an open design question. Record the position; don't call it right or wrong.
