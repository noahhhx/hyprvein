# Design

Three things happen when you move the mouse to the next computer.

1. **Capture.** The cursor reaches the edge, and Hyprland hands hyprvein the mouse and keyboard.
2. **Send.** hyprvein encrypts each batch of input and sends it in one UDP packet.
3. **Inject.** The other computer replays it through a virtual mouse and keyboard.

The goal is the [lowest possible latency](latency.md). Packets can go missing, and so can the other computer. [Crossing screens](crossing.md) explains what happens then.

## Choices

**Straight to Hyprland.** hyprvein uses Hyprland's own capture protocol, not the desktop portal. It [speaks Wayland itself](wayland.md), without libwayland or libei, and works around [some Hyprland behaviour](hyprland.md).

**No Hyprland config.** hyprvein spots its hotkey, Ctrl+Super+Escape by default, among the captured keys. You don't need a bind for it. The key that completes it isn't sent to the other computer.

**One plain config file.** Settings are in [TOML](config.md), where the XDG rules say.

**An optional window.** [`hyprvein gui`](gui.md) is a separate process that works through the config file, so it adds nothing to the path of a motion.

**Your layout.** The virtual keyboard uses the layout from the receiving computer's Hyprland config.

**Encryption in Blood.** The cryptography comes from Blood's standard library. It is unaudited, and we took that risk knowingly. [Security](security.md) covers the keys, pairing, and known limits.
