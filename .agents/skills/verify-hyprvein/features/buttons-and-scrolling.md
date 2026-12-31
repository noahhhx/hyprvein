# Buttons and scrolling

While the cursor is on the other computer, clicks, drags and scrolling act there.

Status: hyprvein not built. Click and scroll proven with lan-mouse; drags not driven.

## Sub-features

- `button-click` delivers left, middle and right clicks.
- `button-drag` holds a button while moving.
- `scroll-wheel` delivers both directions.
- `button-drop` releases held buttons if the connection is lost.

## How to get to it (user POV)

- Cross to the other screen, then click, drag or scroll.

## Driving it with vm/lab

Preconditions: start `wev` with `vm/lab start b wev stdbuf -oL wev`, then cross to `b` and place the cursor using the Follow step in [Cross between screens](./cross-screens.md).

- **Click.** Run `vm/lab click a right`. `vm/lab logs b wev` shows `button: 273 (right)` pressed, then released.
- **Scroll.** Run `vm/lab scroll a 1`, then `vm/lab scroll a -1`. The log shows `axis: 0 (vertical)` with a positive value, then a negative one.
- **Drag.** Run `vm/lab press a`, `vm/lab move a 100 0`, `vm/lab release a`. The log shows left pressed, motion, then left released.
- **Connection lost.** Run `vm/lab press a`, then `vm/lab ssh b sudo ip link set eth1 down`. The log shows left released without `vm/lab release a`. Afterwards run `vm/lab release a` and `vm/lab ssh b sudo ip link set eth1 up`.

## Gotchas

- `wev` only logs input while the cursor is over its window, which leaves a 20 px gap at the screen edges.
- Without `stdbuf -oL`, `wev` output arrives late or never.
- What happens to held buttons on connection loss is an open design question. The recipe assumes they are released; update it if the decision differs.
