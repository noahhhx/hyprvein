# Several computers

One computer shares its mouse with two others, one on each edge: `a` leads to `b` on the right and to `c` on the left.

Status: verified with `scripts/three-computers`, and takeover by hand. Top and bottom edges, and four peers at once, are covered by tests only.

## Sub-features

- `several-cross` crosses from `a` to `b` and to `c`, and back, each time exactly.
- `several-offline` keeps the other peer working while one is offline, and does not cross to the offline one.
- `several-rejoin` takes a peer back when it returns, even while the cursor is on the other one.
- `several-lost` brings the cursor home when the computer it is on goes down.
- `several-inbound` lets `c`'s own mouse cross into `a`, stops at `a`'s right edge and comes back.
- `several-takeover` gives `a` to whichever computer crossed in last, and lets go of keys held on the one that lost it.
- `several-duplicate` refuses two `[[peers]]` with one address.

## How to get to it (user POV)

- Write two `[[peers]]` in `config.toml`, one per edge, and run `hyprvein share` on all three computers.

## Driving it with vm/lab

Preconditions: `vm/lab up --three`, `bin/hyprvein` copied to all three, and `scripts/pair-vms` run. `scripts/three-computers [EVIDENCE_DIR]` does all of the below and prints PASS or FAIL for each.

- **Config.** `a`: `192.168.77.2` on the right and `192.168.77.3` on the left. `b`: `192.168.77.1` on the left. `c`: `192.168.77.1` on the right. Each logs `connected to IP` for its peers.
- **Cross.** Push `a`'s mouse right, then left. Only the target moves, by exactly the injected amount, and `vm/lab cursor` shows the other two still. Pushing back gives `a` its cursor again.
- **Offline.** `vm/lab ssh c sudo ip link set eth1 down` for more than 4 s. `a` still crosses to `b` and back. Pushing `a`'s left edge does not cross: `a`'s cursor keeps moving.
- **Rejoin.** With `c` offline and `a`'s cursor on `b`, take `eth1` up on `c`. The crossing to `b` goes on, returns, and `c` can then be crossed to.
- **Lost.** Take `c` down while `a`'s cursor is on `c`. `a`'s mouse comes home, `a` logs `lost IP`, and `b` still works.
- **Inbound.** Push `c`'s mouse right into `a`, then keep pushing: it stops at `a`'s right edge, `b` does not move, and pushing left returns to `c`.
- **Takeover.** Not in the script. With `a`'s cursor on `b` and `vm/lab keydown a k`, push `c`'s mouse right. `a` follows `c`'s mouse, and `wev` on `b` shows `k` released. Then push `b`'s mouse left: `a` follows `b`, and `c` has its cursor back.
- **Duplicate.** Two `[[peers]]` with one address: `hyprvein config` exits 1 and says so.

## Gotchas

- `a`'s QEMU is the hub. `eth1` down in a guest stops only that guest; the other two keep talking.
- A long push home doesn't stop at `a`: it crosses `a` and leaves by the other edge. Push no more than about 300 px past the edge.
- Pairing binds the port, so `pair-vms` pairs `a` with `b` and then with `c`, never together.
- Don't use `vm/lab move a -10000 -10000` to home `a`: its left edge leads to `c`.
