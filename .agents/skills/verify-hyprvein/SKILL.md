---
name: verify-hyprvein
description: Drive hyprvein for real in two local Hyprland VMs on a private LAN, pushing an emulated hardware mouse from one screen to the other and capturing evidence. Use to verify any change to cursor crossing, input capture or emulation, buttons, scrolling, networking or pairing, or when asked to test hyprvein locally.
---

# Verify hyprvein

`vm/lab` runs two NixOS VMs with Hyprland. `a` is the left computer
(192.168.77.1) and `b` is the right one (192.168.77.2). Each has one 1280x800
screen and its own mouse. Run all commands from the repo root.

hyprvein shares the mouse and keyboard, without encryption or pairing. For those two features
drive lan-mouse, an established equivalent. Never report a lan-mouse pass as a
hyprvein pass.

## Launch

```sh
vm/lab up                      # or: vm/lab up --res-b 1920x1080
```

It is usable when it prints `ready: a and b`; that means doctor passes on both.
The first run downloads and builds the VMs. Every boot starts from a clean disk,
so there is no data to seed. Needs `/dev/kvm`, Nix, `python3` and `ssh`.

`LAB_NAME=other vm/lab ...` runs a second, independent lab. Use one if the
default lab is already up and you did not start it. Each VM has 2 GB of RAM.

## Doctor

```sh
vm/lab doctor                  # read-only; prints ok or the problem, exits 1 if unhealthy
```

It checks our QEMU processes, SSH, Hyprland and its config, the emulated mouse,
and that each VM reaches the other. If it fails, read `console.log` and
`qemu.log` in `$XDG_RUNTIME_DIR/hyprvein-lab/$LAB_NAME/{a,b}/` (`default` when
`LAB_NAME` is unset) before running `down`, which deletes them.

## Drive

| Command | Effect |
|---|---|
| `vm/lab move a 200 -50` | Move a's physical mouse, in 10 px steps. 1 count = 1 px |
| `vm/lab click a right` | Also `press` and `release`, for drags |
| `vm/lab scroll a 3` | Positive is down |
| `vm/lab key a ctrl+meta_l+esc` | Tap a chord, by QEMU qcode. Also `keydown` and `keyup`, for holding |
| `vm/lab cursor` | Print both cursor positions |
| `vm/lab shot b out.png` | Screenshot, cursor included |
| `vm/lab copy a ./hyprvein bin/hyprvein` | Copy a host file into the VM's home |
| `vm/lab ssh a hyprctl layers` | Run a command inside the Hyprland session |
| `vm/lab start a NAME CMD...` | Run in the background; then `logs a NAME`, `stop a NAME` |

- Moving `a`'s mouse is the user action. Never use `hyprctl dispatch` to place a
  cursor: it skips the input path being tested.
- Binaries from `blood build` run in the VMs unchanged, because the host's
  `/nix/store` is mounted read-only. Files outside the store need `copy`.
- See which input apps receive on `b` with
  `vm/lab start b wev stdbuf -oL wev`, then `vm/lab logs b wev`.
- Capture LAN traffic with
  `vm/lab start b tcpdump sudo tcpdump -i eth1 -U -w /tmp/lan.pcap`, then
  `vm/lab ssh b sudo cat /tmp/lan.pcap > lan.pcap`.
- Drop the LAN with `vm/lab ssh b sudo ip link set eth1 down`. Control commands
  use a different interface and keep working. Restore it with `up`.

### Run hyprvein

```sh
devenv shell -- blood build -o target/hyprvein
for v in a b; do vm/lab copy $v target/hyprvein bin/hyprvein; done
vm/lab start b hv stdbuf -oL bin/hyprvein share left 192.168.77.1
vm/lab start a hv stdbuf -oL bin/hyprvein share right 192.168.77.2
```

Both log `connected` within about a second. Crossings log `crossed out`,
`crossed in`, `handed back`, `came back` and `came home` (the hotkey). Add `stats` on `a` for round trips.
For packet loss: `vm/lab ssh a sudo tc qdisc add dev eth1 root netem loss 30%`.

### Prove the lab itself

```sh
.agents/skills/verify-hyprvein/scripts/reference-crossing [EVIDENCE_DIR]
```

Uses lan-mouse to check that an unpaired computer is refused, the cursor crosses
from `a` to `b`, motion is exact, clicks and scrolling arrive, and the cursor
returns. Run it when hyprvein fails and you suspect the lab. If this passes, the
bug is in hyprvein.

## Evidence

Save to `artifacts/verify/<feature>-<timestamp>/` (gitignored). A proof has:

- `vm/lab cursor` before and after each action, for **both** VMs. A crossing
  means `b` moves by the injected amount *and* `a` stays still.
- Screenshots of both screens. The cursor should be on only one.
- For buttons and scrolling, the `wev` log from the receiving VM.
- For network claims, a packet capture. "Encrypted" is not proven by a log line.
- The program's logs from both VMs.

## Cleanup

```sh
vm/lab down
```

Stops only this lab's VMs and deletes their state. Evidence in `artifacts/` stays.
Never kill `qemu` by name: other VMs may be running on this machine.
