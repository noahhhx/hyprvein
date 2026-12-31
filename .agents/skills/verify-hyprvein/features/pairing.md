# Pairing and encryption

A computer accepts input only from computers it is paired with, and the input is
encrypted on the network.

Status: hyprvein not built. Refusal proven with lan-mouse; encryption not checked.

## Sub-features

- `pair-refuse` ignores input from an unpaired computer.
- `pair-accept` accepts it after pairing.
- `pair-encrypt` keeps input unreadable on the LAN.

## How to get to it (user POV)

- Push the cursor towards a computer before and after pairing with it. hyprvein's pairing step is not designed yet.

## Driving it with vm/lab

Preconditions: both VMs run the program with no pairing. Start a capture with `vm/lab start b tcpdump sudo tcpdump -i eth1 -U -w /tmp/lan.pcap`.

- **Refuse.** Note `vm/lab cursor b`, then run `vm/lab move a 2000 0`. `b` does not move, and the logs show a refused connection.
- **Accept.** Pair the VMs, then follow Enter in [Cross between screens](./cross-screens.md). `b` moves.
- **Encrypt.** Run `vm/lab ssh b sudo cat /tmp/lan.pcap > lan.pcap`. Repeat one identical move several times and compare payloads. No payload repeats, and none contains the deltas in the plaintext message layout.

## Gotchas

- `b` not moving also happens when nothing is running. Require the refusal in the logs, and show that pairing then makes the same push work.
- Restarting the VMs erases pairings.
