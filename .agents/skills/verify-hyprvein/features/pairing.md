# Pairing and encryption

A computer accepts input only from computers it is paired with, and the input is
encrypted on the network.

Status: verified in the lab.

## Sub-features

- `pair-refuse` ignores input from an unpaired computer.
- `pair-accept` accepts it after both people confirm the code.
- `pair-encrypt` keeps input unreadable on the LAN.
- `pair-replay` ignores recorded and forged packets.

## How to get to it (user POV)

- Run `hyprvein pair PEER_IP` on both computers and type the code from the other screen. Then `hyprvein share` works.

## Driving it with vm/lab

Preconditions: both VMs have `bin/hyprvein` and no pairing. Start a capture with `vm/lab start b tcpdump sudo tcpdump -i eth1 -U -w /tmp/lan.pcap udp port 4343`.

- **Refuse.** `vm/lab ssh a bin/hyprvein share right 192.168.77.2` exits 1 with `not paired`.
- **Accept.** Run `.agents/skills/verify-hyprvein/scripts/pair-vms`. Both show the same code and print `paired with`. Then follow Enter in [Cross between screens](./cross-screens.md). `b` moves.
- **Encrypt.** Stop the capture, then `vm/lab ssh b sudo cat /tmp/lan.pcap > lan.pcap`. Repeat one identical move several times and compare payloads. None repeats after its 9-byte header, and none contains `HYV1`, which starts every plaintext packet.
- **Replay.** Capture two crossings with typing, wait 4 s, then copy the capture and `scripts/replay` to `a` and run `sudo $(readlink -f $(which python3)) replay lan.pcap` there. `wev` on `b` logs no new keys. Repeat with `fuzz`, then cross again to show the session survived.
- **Wrong key.** Change the end of the key in `a`'s `~/.local/state/hyprvein/peers` and restart `share` on both. Nothing crosses, and one side logs `refused a connection`.

## Gotchas

- `b` not moving also happens when nothing is running. Show that pairing then makes the same push work.
- Replay needs **two** crossings: even the unencrypted version ignored a repeat of the latest one. Commit 92fc413 is the control. The same replay retypes the keys there.
- Changing the start of the key can swap which computer begins the handshake. If both then wait for the other, neither logs a refusal.
- Restarting the VMs erases pairings.
