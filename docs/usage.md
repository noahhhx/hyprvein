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

## Use the window

You can do all this in a window instead. The command line keeps working beside it. Open hyprvein from your app launcher, or run:

```sh
hyprvein gui
```

![The window while it shares with a computer on the left and one on the right](assets/gui.png){ width="720" }

This computer is in the middle, with its four edges around it.

1. Click the edge that leads to the other computer. Type that computer's IP address and click **Add**.
2. Pairing starts. Do the same on the other computer. Each shows a code: type the code that the other screen shows, and click **Pair**. If the codes differ, don't pair.
3. Click **Start**.

![The window during pairing, with this computer's code and a field for the other's](assets/gui-pairing.png){ width="720" }

- **Start** shares in the background, the same way `hyprvein share` does. With [start at login](#start-at-login) on, it starts that service. Closing the window leaves sharing running.
- **Stop** stops hyprvein, whether the window, a terminal or systemd started it.
- The window shows which computers are connected, where the cursor is, and the latency measured while crossing.
- Click a computer to move it to another edge, pair it again or remove it. Pairing stops sharing for a moment, then starts it again. A new computer is saved only once it is paired, so giving up changes nothing. Removing the last one stops sharing.
- **Settings** are saved to your [config file](config.md), and your comments stay. Press Enter to save a typed value, or Escape to drop it. If the file is read-only, for example because home-manager writes it, the window says so.
- Without a mouse, use Tab, the arrow keys, Enter, Space and Escape. Ctrl+Q closes the window.
- What **Start** prints goes to `$XDG_RUNTIME_DIR/hyprvein/log`. The login service logs to the journal.

The window has no screen reader support, and no compose or dead keys. See the [other limits](design/gui.md#known-limits).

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
hyprvein [--config FILE] gui
hyprvein bench N [spin]
```

| Argument | What it does |
|---|---|
| `--config` | Use the settings in `FILE`. |
| `pair` | Pair with the computer at `PEER_IP`, or the one in the config file. With several in the file, name one. Run it on both. |
| `share` | Move the cursor to `PEER_IP` when it goes through `EDGE`. The keyboard follows the cursor. Without them, share with every computer in the config file. |
| `service` | Share with every computer in the config file, if it says `[service] enabled = true`. Otherwise say so and exit. The systemd user unit runs it. See [Start at login](#start-at-login). |
| `config` | Check the config file and print the settings in use. |
| `gui` | Open [the window](#use-the-window). |
| `bench` | Time `N` motions on this computer, from the virtual mouse through Hyprland to capture. |
| `spin` | Poll without sleeping. Latency is lower, and one core stays busy. |
| `stats` | Print round-trip times to the peer. |

## When something goes wrong

**The address of a computer changed.** Pairing goes by address. Pair again.

**The peer went silent.** After 0.5 seconds the mouse returns, and held buttons and keys are released. After 3 seconds the edge stops capturing until the peer is back. Both times are [settings](config.md#settings). Each computer has its own timers, so the others aren't affected.

**Nothing connects.** Open UDP port 4343 on every computer. If you set another port, set it on all of them.

**There is no network yet, or it changed.** hyprvein waits for the other computer and connects when it is there, even on a network you weren't on at the start.

**You changed the keyboard layout.** hyprvein reads the layout once, at start. Restart it.
