# ADR 0004: A shard remembers what it grew from, from release 1 on

- Status: Accepted by the client on 2027-01-02
- Requirements: FR-14, FR-21, QR-03. Later: FR-17 to FR-19, FR-22, AS-10, AS-16, AS-54

## Context

In release 1, a change of a seed applies only to new shards. In release 2, it changes all shards from this seed, also the ones that release 1 saved (FR-17, acceptance 2). If the game master changed the same setting on a shard, the app marks a conflict instead (FR-18).

To distinguish the two cases, the app must know the value that the shard got from the seed. A file that does not have this value cannot get it later.

## Options

| Option | Problem |
|---|---|
| A. Save only the ID of the seed | The app compares the shard with the seed before the change. If the seed changed two times, for example orange, red and then blue, an orange shard looks as if the game master changed it. This gives false conflicts. |
| **B. Save the ID of the seed, the ID of the shard in the seed, and the values from the time of the growth** | About 100 bytes more for each shard, and the start text a second time |
| C. Save a copy of each old version of the seed | Correct, but a second system of versions only for this purpose |

## Decision

Option B. `SeedOrigin` has these parts: seed, shard in the seed, and title, text, colour, image, clue and revelation at the time of the growth.

- A copy of a shard keeps the origin (AS-54).
- If the seed is deleted, the shard keeps the origin. It has no effect.
- Release 1 writes the origin and never shows it.

## Consequences

- Release 2 decides for each setting: the shard still has the value of its growth, thus it follows the seed. Or it has a different one, thus there is a conflict.
- **Bad:** release 1 has a value that no function of release 1 uses. The reason is only FR-17, acceptance 2.
