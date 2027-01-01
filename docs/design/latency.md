# Latency

Between two virtual machines, input is sent, injected, and acknowledged in about 0.4 ms.

| Median | Sleeping | `spin` |
|---|---|---|
| Our write to Hyprland | 13 us | |
| Hyprland to us | 13 us | 4 us |
| Full loop on one computer | 88 us | |
| Input to acknowledgement | 408 us | 311 us |

Each number is the median of the middle run out of 6.

**Full loop** runs from the virtual mouse, through Hyprland, to capture.

**Input to acknowledgement** is a round trip. It runs from just before sending to the reply that follows injection, and leaves out capture on the first computer. The network and the virtual machines take most of it.

## Spin

`spin` polls without sleeping. It lowers the median and keeps one core busy on each computer. In an earlier test its slowest 1% of packets varied more, up to 3.46 ms against 1.01 ms. Test it on your own hardware before you rely on it.

## Encryption

Encryption adds no delay that shows. Medians were 0.47-0.53 ms without it and 0.50-0.54 ms with it, over 6000 samples each. Those runs used larger mouse steps, so don't compare them with the table above.
