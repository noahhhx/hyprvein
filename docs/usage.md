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

## Bring the cursor back

Press **Ctrl+Super+Escape**, with either left or right Ctrl and Super. The cursor returns to the computer whose mouse and keyboard you are using. Pushing the cursor back through the edge it came in by works too.

## Reference

```text
hyprvein pair PEER_IP
hyprvein share EDGE PEER_IP [spin] [stats]
hyprvein bench N [spin]
```

| Argument | What it does |
|---|---|
| `pair` | Pair with the computer at `PEER_IP`. Run it on both. |
| `share` | Move the cursor to `PEER_IP` when it goes through `EDGE`. The keyboard follows the cursor. |
| `bench` | Time `N` motions on this computer, from the virtual mouse through Hyprland to capture. |
| `spin` | Poll without sleeping. Latency is lower, and one core stays busy. |
| `stats` | Print round-trip times to the peer. |

## When something goes wrong

**The address of a computer changed.** Pairing goes by address. Pair again.

**The peer went silent.** After 0.5 seconds the mouse returns, and held buttons and keys are released. After 3 seconds the edge stops capturing until the peer is back.

**Nothing connects.** Open UDP port 4343 on both computers.

**You changed the keyboard layout.** hyprvein reads the layout once, at start. Restart it.
