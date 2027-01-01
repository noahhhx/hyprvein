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

## Applying changes

hyprvein reads the file again four times a second, but only while no crossing is on. So reading never delays input, and a change made during a crossing waits for its end.

- **Why not inotify.** Many editors save by replacing the file, and home-manager moves a link in `/nix/store`. A new file can also appear earlier in the XDG order. Reading again finds all of these in one way.
- **Why compare settings.** The files in `/nix/store` all have the same modification time. Comparing what the file says also means that editing a comment changes nothing.
- **Why read twice.** An editor may empty the file before it writes it. hyprvein acts only when two reads in a row agree, so a change takes up to half a second.
- **All or nothing.** hyprvein opens every new connection before it closes an old one. If one fails, the old settings stay, and hyprvein tries again at the next read.

SIGHUP doesn't reload. It arrives when you close the terminal, and hyprvein quits.

The time between reads is not a setting, because it changes only how soon a saved file takes effect.

## Starting at login

`[service] enabled` is a setting, not a `systemctl enable`. The package installs the unit already enabled, so nothing has to run after installing it, and the same file that names the computers says whether to share. A dotfiles repo or a NixOS configuration then carries the whole choice. Turning it off in the file stops the service, with no second command to remember. Like the other settings, it waits for a crossing to end.

When the setting is off, `hyprvein service` says so and exits with status 0. It does not idle. People who don't use hyprvein then have no process running, and systemd doesn't restart a clean exit. The unit restarts only on failure, for example a wrong config file or a computer that isn't paired yet, so the service gets going soon after you fix it.

## What is not a setting

Both computers rely on some numbers, so changing one on one side would break the connection. These stay in the code:

- The heartbeat, the hello interval, and the 1.5 seconds of silence before a new handshake.
- The packet layout and the cryptography.
- The 1 ms wait that hides [Hyprland's fake key repeat](crossing.md#holding-a-key). It matches what Hyprland does, not what you prefer.

The lower limits on `[timeouts]` come from the heartbeat (100 ms) and the hello interval (1 to 1.5 seconds). A shorter timeout would end a healthy connection. At the lowest `offline_ms`, one lost hello can switch the edge off for a moment.

The keyboard layout comes from Hyprland's own config, so hyprvein has no second place to set it.
