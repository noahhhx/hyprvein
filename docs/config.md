# Configuration

hyprvein reads its settings from `~/.config/hyprvein/config.toml`. The smallest useful file names the other computer and the edge that leads to it:

```toml
[[peers]]
address = "192.168.1.20"
edge = "right"
```

Then `hyprvein pair` and `hyprvein share` need no arguments.

Save the file while `hyprvein share` runs, and it applies the change. There is no restart. See [Changing the file](#changing-the-file).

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

hyprvein looks at the file a few times a second and applies what it finds. Every setting changes without a restart, the computers and their edges too.

- **It waits for the end of a crossing.** While the cursor is on another computer, or theirs is here, hyprvein doesn't read the file. So the hotkey or a timeout never changes under your hands. The change applies after the crossing ends.
- **It waits for the file to settle.** A change is made when two looks in a row find the same file. An editor that is halfway through saving can't confuse it.
- **A mistake keeps the old settings.** hyprvein prints the error, the same one `hyprvein config` prints, then `keeping the old settings`. It says this once. Fix the file and it carries on.
- **A good change prints `applied the new settings`.** Changing only a comment prints nothing.
- **Words on the command line still win.** If you started with `hyprvein share stats`, or named an edge and an address, they still apply after a change in the file.
- **It finds the file however you change it.** An editor that replaces the file, a link into `/nix/store` that now points elsewhere, and a file that appears earlier in [the search order](#where-the-file-can-be) all count.
- **A computer whose address stays keeps its connection**, even if its edge changes. A computer you add is waited for, as at start. One you remove is let go, and its edge stops capturing.

A new computer must be paired first. `hyprvein pair` can't run while `hyprvein share` runs, because both use the port. So pair before you add the computer to the file: stop `hyprvein share`, pair, and start it again. Or run `hyprvein --config FILE pair` on both computers, with a `FILE` that sets another `port`. If you add a computer that is not paired, hyprvein says `not paired with` that address and keeps the old settings. It tries again at every look, so it applies the change once the pairing exists.

If a change can't be made for another reason, such as a `port` that another program uses, hyprvein says so once in the same way, and keeps trying.

Changing `port` has to happen on both computers. Until both have the same port, they can't hear each other.

Signals are unchanged. `SIGHUP` still ends hyprvein, as `SIGINT` and `SIGTERM` do.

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
