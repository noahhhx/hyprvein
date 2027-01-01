# Usage

## Pair the computers

Pair once. Run the command on both computers at the same time, each naming the other:

```sh
hyprvein pair 192.168.1.20    # on the left computer
hyprvein pair 192.168.1.10    # on the right computer
```

Each computer shows a six-digit code. Type the code that the other screen shows.

If the codes differ, someone may be interfering. Don't pair.

## Share the mouse and keyboard

Name the edge that leads to the other computer, and its address:

```sh
hyprvein share right 192.168.1.20   # on the left computer
hyprvein share left 192.168.1.10    # on the right computer
```

Push the cursor through that edge. It appears on the other computer, at the same point along the edge. Everything you type goes there too, shortcuts included. Buttons and scrolling work as well.

![The cursor crosses from the left computer to the right one, types there, and comes back](assets/demo.gif)

The edge can be `left`, `right`, `top` or `bottom`.

To stop typing these, put them in the [config file](config.md). Then run `hyprvein share` alone.

### Several computers

One computer can share with up to four others, one for each edge. Say a laptop sits left of your desktop, and a tablet sits right of it. On the desktop, put a `[[peers]]` for each in the [config file](config.md#several-computers) and pair with each. The laptop and the tablet each name only the desktop, through the edge that faces it. Then run `hyprvein share` on all three.

The cursor moves only between neighbours. Once it is on the laptop, it can't carry on to the tablet through the desktop. Push it back to the desktop first.

If one computer goes offline, its edge stops capturing and the others carry on.

## Start at login

The package installs a systemd user unit that runs `hyprvein service` when you log in. It does nothing until you turn it on:

1. [Pair](#pair-the-computers) the computers.
2. Put the other computers in the [config file](config.md) and add:

    ```toml
    [service]
    enabled = true
    ```

3. Log in again, or start it now with `systemctl --user start hyprvein`.

hyprvein then shares by itself at every login. If the other computer is off, or there is no network yet, it waits quietly and connects when the other one appears. Hyprland and UWSM both start `graphical-session.target`, which starts the service. Tested with Hyprland 0.57.2.

- Read the log with `journalctl --user -u hyprvein`.
- If the file is wrong, or a computer isn't paired, the service stops with an error and tries again a few seconds later. Fix the file and it gets going.
- Turning `enabled` off in the file stops the service, when no crossing is on. A crossing in progress ends first. Turn it on again with `systemctl --user start hyprvein`.
- To pair another computer, stop the service first with `systemctl --user stop hyprvein`. `hyprvein pair` and the service use the same port. Start the service again afterwards.
- Don't run `hyprvein share` beside the service. They use the same port, and the second one stops with an error, unless the service has no route to any computer yet, and so holds no port.

## Bring the cursor back

Press **Ctrl+Super+Escape**, with either left or right Ctrl and Super. The cursor returns to the computer whose mouse and keyboard you are using. Pushing the cursor back through the edge it came in by works too. You can [choose another hotkey](config.md#keys-for-release).

## Reference

```text
hyprvein [--config FILE] pair [PEER_IP]
hyprvein [--config FILE] share [EDGE PEER_IP] [spin] [stats]
hyprvein [--config FILE] service
hyprvein [--config FILE] config
hyprvein bench N [spin]
```

| Argument | What it does |
|---|---|
| `--config` | Use the settings in `FILE`. |
| `pair` | Pair with the computer at `PEER_IP`, or the one in the config file. With several in the file, name one. Run it on both. |
| `share` | Move the cursor to `PEER_IP` when it goes through `EDGE`. The keyboard follows the cursor. Without them, share with every computer in the config file. |
| `service` | Share with every computer in the config file, if it says `[service] enabled = true`. Otherwise say so and exit. The systemd user unit runs it. See [Start at login](#start-at-login). |
| `config` | Check the config file and print the settings in use. |
| `bench` | Time `N` motions on this computer, from the virtual mouse through Hyprland to capture. |
| `spin` | Poll without sleeping. Latency is lower, and one core stays busy. |
| `stats` | Print round-trip times to the peer. |

## When something goes wrong

**The address of a computer changed.** Pairing goes by address. Pair again.

**The peer went silent.** After 0.5 seconds the mouse returns, and held buttons and keys are released. After 3 seconds the edge stops capturing until the peer is back. Both times are [settings](config.md#settings). Each computer has its own timers, so the others aren't affected.

**Nothing connects.** Open UDP port 4343 on every computer. If you set another port, set it on all of them.

**There is no network yet, or it changed.** hyprvein waits for the other computer and connects when it is there, even on a network you weren't on at the start.

**You changed the keyboard layout.** hyprvein reads the layout once, at start. Restart it.
