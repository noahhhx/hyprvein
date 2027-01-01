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

The edge can be `left`, `right`, `top` or `bottom`.

To stop typing these, put them in the [config file](config.md). Then run `hyprvein share` alone.

## Bring the cursor back

Press **Ctrl+Super+Escape**, with either left or right Ctrl and Super. The cursor returns to the computer whose mouse and keyboard you are using. Pushing the cursor back through the edge it came in by works too. You can [choose another hotkey](config.md#keys-for-release).

## Reference

```text
hyprvein [--config FILE] pair [PEER_IP]
hyprvein [--config FILE] share [EDGE PEER_IP] [spin] [stats]
hyprvein [--config FILE] config
hyprvein bench N [spin]
```

| Argument | What it does |
|---|---|
| `--config` | Use the settings in `FILE`. |
| `pair` | Pair with the computer at `PEER_IP`, or the one in the config file. Run it on both. |
| `share` | Move the cursor to `PEER_IP` when it goes through `EDGE`. The keyboard follows the cursor. Without them, use the config file. |
| `config` | Check the config file and print the settings in use. |
| `bench` | Time `N` motions on this computer, from the virtual mouse through Hyprland to capture. |
| `spin` | Poll without sleeping. Latency is lower, and one core stays busy. |
| `stats` | Print round-trip times to the peer. |

## When something goes wrong

**The address of a computer changed.** Pairing goes by address. Pair again.

**The peer went silent.** After 0.5 seconds the mouse returns, and held buttons and keys are released. After 3 seconds the edge stops capturing until the peer is back. Both times are [settings](config.md#settings).

**Nothing connects.** Open UDP port 4343 on both computers. If you set another port, set it on both.

**You changed the keyboard layout.** hyprvein reads the layout once, at start. Restart it.
