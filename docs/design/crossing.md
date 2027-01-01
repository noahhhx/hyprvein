# Crossing screens

Both computers use the same UDP port, 4343 unless you change it. Each packet carries one batch of input.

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
