# Config file

Every setting can come from `~/.config/hyprvein/config.toml`, so `pair` and `share` need no arguments.

Status: peer, edge, hotkey, port, DSCP and `return_ms` verified. `resend_ms`, `offline_ms` and `spin` from the file are covered by tests only. Changes to the file while `share` runs are verified.

## Sub-features

- `config-peer` pairs and shares with the `[[peers]]` entry.
- `config-hotkey` comes back with the configured chord, and not with Ctrl+Super+Escape.
- `config-network` uses the configured port and DSCP.
- `config-timeouts` comes home after `return_ms` of silence.
- `config-reload` applies a saved change without a restart, and keeps the old settings if the file is wrong.

## How to get to it (user POV)

- Write the file, run `hyprvein config` to check it, then run `hyprvein pair` and `hyprvein share`.

## Driving it with vm/lab

Preconditions: both VMs have `bin/hyprvein`. Copy a file to each VM's `.config/hyprvein/config.toml` with the other's address, `release = "ALT + F12"`, `port = 5000`, `dscp = 10` and `return_ms = 2000`.

- **Share.** `vm/lab start a hv stdbuf -oL bin/hyprvein share`, and the same on `b`. Both log `connected to IP`.
- **Hotkey.** Cross, then `vm/lab key a ctrl+meta_l+esc`. The log of `a` doesn't change. `vm/lab key a alt+f12` logs `came home`.
- **Network.** A capture on `b` shows only port 5000 and `tos 0x28`.
- **Timeout.** Cross, then take `eth1` down on `b`. After 1 s `a` has logged nothing new. After 2.5 s it has logged `lost IP`.
- **Reload.** `scripts/config-reload [EVIDENCE_DIR]` needs `bin/hyprvein` on both VMs and `scripts/pair-vms` run. It writes each `config.toml` and checks a new hotkey, a change during a crossing, a broken file, a symlink moved to a file with the same size and time, a moved edge, a new port and DSCP, and an unpaired computer.

## Gotchas

- `scripts/pair-vms` names the address. To test `pair` alone, run it without one.
- Run once with no file too. The defaults must still work from the command line.
