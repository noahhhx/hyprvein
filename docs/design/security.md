# Security

Someone on your network can read, forge, replay, and drop packets. They must not be able to read your input or cause any.

!!! warning "Not audited"

    The cryptography comes from Blood's standard library, which is pre-alpha. Don't rely on it on a network you don't trust.

## Keys

Each computer has one X25519 key, in `$XDG_STATE_HOME/hyprvein/key`. The default is `~/.local/state/hyprvein/key`. The `peers` file beside it holds the addresses and public keys of paired computers.

hyprvein refuses these files if anyone else could have read the key or changed either file.

## Pairing

The six-digit code comes from both public keys and two random numbers.

Each computer first sends a hash that commits it to its own values. It reveals them only once it has the other's hash. A computer in the middle can't search for a matching code, so it gets one guess in a million per try. A changed hash ends the attempt.

## Connecting

The handshake is `Noise_KK_25519_ChaChaPoly_SHA256`, tested against published vectors. The computer with the lower public key starts it, and starts again after 1.5 seconds of silence.

With several computers, each has its own handshake and its own session keys. A packet opens only under the keys of the computer whose address it came from, so one computer can't send input as another. The kernel filters the address, and the keys prove it.

An attacker could replay the first message of a handshake. Two rules stop that from doing harm:

- The answering computer keeps its old keys until a packet arrives under the new ones.
- The first message carries the time, which must be newer than the last one accepted.

## Packets

hyprvein drops a packet unless its counter is higher than any before it. Packets already repeat what may be lost, so a late one is never needed.

Session keys last until a restart or 1.5 seconds of silence. Someone who steals the key file later can't read recorded traffic from finished sessions.

## Known limits

- Packet sizes and timing are visible. They show when you type and roughly how much, but not what.
- A flood of forged packets can slow or block the connection. With several computers, a flood that forges one address disturbs only that computer's connection.
- Keys aren't wiped from memory.
- Every paired computer can inject input here while its crossing is on. hyprvein never passes it on to another computer.
- The computer that starts handshakes can be refused if its clock is set back and hyprvein restarts there. Restart hyprvein on the other computer too, or wait until that time passes.
