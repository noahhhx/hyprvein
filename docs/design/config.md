# Configuration format

The settings are in TOML, in `config.toml`. [Configuration](../config.md) lists them.

## Why TOML

| Format | For | Against |
|---|---|---|
| **TOML** | Blood has a full parser. Lists of tables fit several computers. NixOS, home-manager, and editors can write and check it. [lan-mouse](https://github.com/feschber/lan-mouse) uses it too. | It doesn't look like Hyprland's config. |
| Lua | Hyprland has used it [since 0.55](https://hypr.land/news/26_lua/). It can hold logic. | It runs code to read a port number. Blood's interpreter is marked early and speaks Lua 5.1. Other programs can't edit it safely. |
| hyprlang | hyprpaper, hypridle and hyprlock use it. | Hyprland is dropping it. Blood has no parser, so we would write and maintain one. |
| YAML, JSON | Many tools read them. | YAML turns some plain words into other types. JSON has no comments. |

Hyprland moved to Lua for its rules, layouts and events. Its author kept the smaller hypr\* tools on a plain format, because they "do not need a turing-complete scripting language". hyprvein is one of the smaller tools.

## Room to grow

- `[[peers]]` is a list with one table for each computer. Each computer has its own edge, so the list holds four at most.
- Each table covers one subject, so a new feature adds a table or a key and old files still work.
- Unknown names are errors, so a typo can't be ignored.

## What is not a setting

Both computers rely on some numbers, so changing one on one side would break the connection. These stay in the code:

- The heartbeat, the hello interval, and the 1.5 seconds of silence before a new handshake.
- The packet layout and the cryptography.
- The 1 ms wait that hides [Hyprland's fake key repeat](crossing.md#holding-a-key). It matches what Hyprland does, not what you prefer.

- Each edge leads to one computer, and the cursor goes only to a direct neighbour. A mouse that has crossed into one computer can't pass through it to a third. Neither rule changes what the other computers must agree on, but a file that broke the first would leave an edge with two owners. The config refuses it.

The lower limits on `[timeouts]` come from the heartbeat (100 ms) and the hello interval (1 to 1.5 seconds). A shorter timeout would end a healthy connection. At the lowest `offline_ms`, one lost hello can switch the edge off for a moment.

The keyboard layout comes from Hyprland's own config, so hyprvein has no second place to set it.
