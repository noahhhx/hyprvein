# hyprvein verification map

The maintained list of what to verify. Read this first, then follow the matching
feature file.

## Baseline preconditions

- `vm/lab up` has printed `ready`, and `vm/lab doctor` reports `ok` for both.
- You started this lab. Otherwise use your own `LAB_NAME`.
- The program under test runs on both VMs (all three, for [several computers](./several-computers.md)), with `a`'s right edge leading to `b`
  and `b`'s left edge leading to `a`.

## Driving conventions

- Input always goes in through `a`'s mouse unless a step says otherwise.
- Home `a`'s cursor with `vm/lab move a -10000 -10000`. That is safe because its
  left and top edges lead nowhere.
- Allow about 0.3 s between a move and reading the result, or poll. Don't expect
  the first push to cross: it may only open the connection.

## Proof and skip reporting

- Follow the proof standards in [SKILL.md](../SKILL.md#evidence).
- Say which program was driven: hyprvein or lan-mouse.
- Report anything not driven as not verified, with the reason.

## Feature entry contract

Each file has an H1, one paragraph, a status line, then `Sub-features`,
`How to get to it (user POV)`, `Driving it with vm/lab` and `Gotchas`.

## Features

| Feature | hyprvein | Recipe proven with lan-mouse |
|---|---|---|
| [Cross between screens](./cross-screens.md) | verified | yes |
| [Buttons and scrolling](./buttons-and-scrolling.md) | verified, wheel only | click and scroll; not drags |
| [Pairing and encryption](./pairing.md) | verified | refusal only; not encryption |
| [Choose the edge](./choose-edge.md) | left and right verified | right edge only |
| [Keyboard](./keyboard.md) | verified | no |
| [Config file](./config-file.md) | verified, except some timeouts | no |
| [Several computers](./several-computers.md) | verified, left and right only | no |
