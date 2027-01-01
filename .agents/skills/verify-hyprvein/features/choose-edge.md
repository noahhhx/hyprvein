# Choose the edge

The user picks which screen edge leads to which computer. Other edges behave
normally.

Status: `share EDGE PEER_IP` works for right on `a` with left on `b`. Top and bottom not driven. The edge can also come from the [config file](./config-file.md).

## Sub-features

- `edge-each` crosses from the left, right, top or bottom.
- `edge-others` keeps the cursor on `a` at edges that lead nowhere.

## How to get to it (user POV)

- Set the edge in the configuration, restart, and push the cursor against it.

## Driving it with vm/lab

Preconditions: the VMs are paired and `a`'s configuration names one edge. `b`'s names the opposite one.

- **Configured edge.** From the middle of `a`, push with one of `vm/lab move a 2000 0` (right), `-2000 0` (left), `0 2000` (bottom) or `0 -2000` (top). A small move back towards the middle of `b` then changes `vm/lab cursor b`.
- **Other edges.** Return to `a` and push against each remaining edge. `b` does not move, and `a`'s cursor stops at the edge.

## Gotchas

- The homing move in the index uses the left and top edges. Home towards edges that lead nowhere instead.
- The VMs have one monitor each, so edges between two monitors on one computer are not covered.
