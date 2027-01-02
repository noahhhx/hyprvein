# Configuration

hyprvein reads its settings from `~/.config/hyprvein/config.toml`. The smallest useful file names the other computer and the edge that leads to it:

```toml
[[peers]]
address = "192.168.1.20"
edge = "right"
```

Then `hyprvein pair` and `hyprvein share` need no arguments.

You can [change the file](#changing-the-file) while `hyprvein share` runs.

## Several computers

Write a `[[peers]]` for each computer. Each has its own edge, so you can share with up to four:

```toml
[[peers]]
address = "192.168.1.20"
edge = "right"

[[peers]]
address = "192.168.1.30"
edge = "left"
```

`hyprvein share` connects to all of them. One going offline doesn't affect the others.

- An address or an edge can appear only once. The error names both entries.
- The cursor goes only to the computer next to it. A mouse that has crossed into one computer can't pass through it to a third. Push it back here first.
- Pair with each computer in turn. `hyprvein pair` with no address works only when the file names one computer. With several, name the one: `hyprvein pair 192.168.1.30`.

## Changing the file

Edit the file yourself, or use [the window](usage.md#use-the-window), which writes it for you and keeps your comments.

`hyprvein share` applies changes when you save the file. Every setting changes without a restart, including the computers and their edges. It prints `applied the new settings`.

- During a crossing, the change waits until the cursor is back. The hotkey and the timeouts never change while you use another computer.
- If the file has a mistake, hyprvein prints the same error as `hyprvein config` and keeps the old settings.
- [Words on the command line](#command-line) still win over the file.
- Change `port` on every computer. Computers with different ports can't hear each other.

Pair with a new computer before you add it to the file. `hyprvein pair` and `hyprvein share` use the same port, so stop `hyprvein share` first. If the file names a computer that isn't paired, hyprvein says so and keeps the old settings.

## Starting at login

`[service] enabled = true` makes `hyprvein service` share. It is what the systemd user unit runs when you log in, so you don't start hyprvein yourself. It is off by default. While it is off, `hyprvein service` says so and exits. [Usage](usage.md#start-at-login) has the steps.

The setting is not for `hyprvein share`, which always shares. Setting it to `false` while the service runs stops the service.

## Check the file

```sh
hyprvein config
```

This prints the file in use and every setting, defaults included. A misspelled name or a bad value is an error, and the message names the setting.

## Settings

This example has every setting. All the values are the defaults, except for `[[peers]]`, which has none.

```toml
--8<-- "examples/config.toml"
```

### Keys for `release`

Write modifiers first and one key last, joined with `+`, as in Hyprland's Lua binds. Case doesn't matter. A single key with no modifier also works, for example `release = "Pause"`. That key then never reaches the other computer.

The modifiers are `CTRL`, `SHIFT`, `ALT` and `SUPER`. The keys are the letters, the digits, `F1` to `F24`, and these:

`Escape`, `Esc`, `Minus`, `Equal`, `Backspace`, `Tab`, `BracketLeft`, `BracketRight`, `Return`, `Enter`, `Semicolon`, `Apostrophe`, `Grave`, `Backslash`, `Comma`, `Period`, `Slash`, `KP_Multiply`, `Space`, `Caps_Lock`, `Num_Lock`, `Scroll_Lock`, `KP_7`, `KP_8`, `KP_9`, `KP_Subtract`, `KP_4`, `KP_5`, `KP_6`, `KP_Add`, `KP_1`, `KP_2`, `KP_3`, `KP_0`, `KP_Decimal`, `KP_Enter`, `KP_Divide`, `Print`, `Home`, `Up`, `Page_Up`, `Left`, `Right`, `End`, `Down`, `Page_Down`, `Insert`, `Delete`, `Pause`, `Menu`.

Names go by the key's place on a US keyboard, whatever your layout. On a French keyboard, `Q` is the key that types `a`.

## Where the file can be

hyprvein follows the [XDG Base Directory Specification](https://specifications.freedesktop.org/basedir/latest/). It uses the first of these that it finds:

1. `$XDG_CONFIG_HOME/hyprvein/config.toml`. The default directory is `~/.config`.
2. `hyprvein/config.toml` in each directory of `$XDG_CONFIG_DIRS`, in order. The default is `/etc/xdg`.

It doesn't merge files. A file in your home directory replaces a system one entirely.

To use another file, name it: `hyprvein --config FILE share`.

Keys and pairings are not settings. hyprvein writes them itself, to `$XDG_STATE_HOME/hyprvein`. You can publish your `config.toml` with your dotfiles, but never that directory.

## Command line

Words on the command line win over the file, for that run only:

```sh
hyprvein share left 192.168.1.30   # one computer, instead of all the [[peers]]
hyprvein share stats               # as if stats were true
```
