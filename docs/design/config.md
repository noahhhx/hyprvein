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

## Reloading

hyprvein applies a change when the file is saved. The design follows from one rule: **the file is read only while nothing crosses.**

- **Why not apply at once.** The hotkey, the timeouts and the list of computers are all used during a crossing. A change in the middle would change the hotkey or a timeout under the user, and could replace a link that the crossing is using. Because nothing reads the file during a crossing, a change waits for its end with no "pending change" to keep.
- **Why poll.** The loop wakes four times a second when idle, and a look is a file read and a comparison. Watching with inotify would not see a file replaced by an editor, or a link into `/nix/store` that now points elsewhere, or a file that appears earlier in the XDG order. Polling sees them all, and needs no other code.
- **Why compare.** A look compares what the file *resolves to*: the settings, or the error text, and the warnings about files skipped. The modification time of a link's target can stay the same across an update, and a change to a comment is no change. Comparing values means both cost nothing.
- **Why two looks.** An editor may truncate the file and then write it. A look in between sees an empty or half written file. Acting only when two looks in a row agree means that moment passes first. It costs up to half a second.
- **Why say once.** A mistake is printed when it settles and not again until the outcome changes. Going back to the settings in use forgets it, so the same mistake later is said again. A change that cannot be made, such as an unpaired computer, is said once and then tried at each look, so it applies when the cause goes away.
- **All or nothing.** Everything that can fail, the channel of each new computer and its socket, comes first. If one fails, the sockets opened so far are closed and nothing else changed. Only then do the links change over.

The interval is not a setting. It only bounds how soon a change shows, 0.25 seconds, and the loop already wakes that often.

## What is not a setting

Both computers rely on some numbers, so changing one on one side would break the connection. These stay in the code:

- The heartbeat, the hello interval, and the 1.5 seconds of silence before a new handshake.
- The packet layout and the cryptography.
- The 1 ms wait that hides [Hyprland's fake key repeat](crossing.md#holding-a-key). It matches what Hyprland does, not what you prefer.

The lower limits on `[timeouts]` come from the heartbeat (100 ms) and the hello interval (1 to 1.5 seconds). A shorter timeout would end a healthy connection. At the lowest `offline_ms`, one lost hello can switch the edge off for a moment.

The keyboard layout comes from Hyprland's own config, so hyprvein has no second place to set it.
