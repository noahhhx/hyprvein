# Crossing screens

Every computer uses the same UDP port, 4343 unless you change it. Each packet carries one batch of input.

## Arriving

The cursor enters at the same point along the edge, in proportion, so the screens can differ in size.

Caps Lock and Num Lock cross first. Without Num Lock, the numpad would act as arrow keys.

A button or key that you pressed before crossing isn't sent. Its release reaches the local app when the mouse returns. Until then, the app may keep repeating a held key.

## Surviving lost packets

**Motion** is sent as the total since the crossing began. The next packet makes up for a lost one.

**Buttons, keys, and scrolling** repeat in every packet until the other computer acknowledges them. Each carries the position where it happened. Keys and buttons are sent as evdev codes. Without an acknowledgement, hyprvein sends again after 10 ms.

## Holding a key

During capture, Hyprland fakes key repeat as a release and a press at the same instant. Forwarding those would run a held shortcut again and again. In one test it ran 28 times in 1.5 seconds.

So hyprvein holds each release for up to 1 ms, and drops it if the same key goes down again. The other computer repeats held keys itself.

## Coming back

Push the cursor back through the edge, and the computer that shows it tells the other to take over.

A crossing also ends when you press the hotkey, when Hyprland takes the mouse back, or when hyprvein quits. The other computer then releases every key and button at once, and the cursor lands where it left. If that message is lost, the silence rule below does the same.

## Losing the other computer

After 0.5 seconds of silence, the mouse returns, and held buttons and keys are released. After 3 seconds, the edge stops capturing until the other computer is back. Both times, and the 10 ms above, are [settings](../config.md#settings).

## Several computers

One computer can share with up to four, one for each edge. Each has its own connection, so it has its own handshake, its own hello and its own silence timers. One going offline switches off its edge and leaves the others alone.

Each connection has its own UDP socket on the shared port, connected to that computer's address. The kernel then hands every packet to the socket of the computer that sent it, and a computer that is gone can't fill the send buffer of another.

A socket is opened again while its computer is not heard from, at each hello. A connected UDP socket keeps the source address the kernel chose when it was connected. A laptop that started on another network would then never reach the other computer at home. With no route at all, the socket can't even be connected, so the connection has none and waits for the next hello. This costs one socket each second. The keys and the handshake belong to the connection, not the socket, so a handshake goes on across it, and a lost packet is sent again as usual. The new socket is opened before the old one is closed, so the port is never let go in between. That happens before anything is sent, so no handshake message goes out on a socket about to close. A socket is left alone while a crossing is on it.

There is one mouse, so at most one crossing is on at a time. Either our mouse is on one computer, or one computer's mouse is here.

- Acknowledgements, returns and silence count only on the computer the crossing is on. A stray packet from another computer is ignored.
- A crossing in from one computer while another computer's mouse is here, or ours is away, takes over. The other computer is told that its mouse is back, or that we are done. The last to arrive wins, because the computers' clocks may differ. Only when two computers cross the same edge at once do they compare times, and the newer crossing wins.
- While a computer's mouse is here, only its edge captures. The cursor stops at the others.
- The cursor goes only to a direct neighbour. Nothing a computer sends is passed to a third one. A mouse that has crossed in can't carry on through another edge.
- Hyprland captures every armed edge through one session. Each edge has its own barrier, so the activation says which edge was crossed.
- Quitting ends whichever crossing is on, and tells that computer.
