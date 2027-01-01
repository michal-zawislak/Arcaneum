# ADR 0002: The arcanum is one immutable value

- Status: Accepted by the client on 2027-01-02
- Requirements: FR-10, FR-23, FR-24, FR-58, QR-01. Later: FR-25, FR-38, FR-52, FR-53, FR-76 to FR-78, QR-05

## Context

Many requirements compare or bring back a state of the sigil:

- Undo cancels all changes since the start of the app, also 200 of them (FR-24).
- A stage is an exact snapshot, and there can be 100 stages with 300 shards (FR-38, QR-05).
- The question about the later stages needs the exact difference between two snapshots (FR-76). "Later stages too" applies this difference to other snapshots (FR-77).
- Undo of the work of an AI agent must keep the changes that the game master made at the same time (FR-53).
- The app writes the file on a different thread while the game master continues to work.

## Options

| Option | For | Against |
|---|---|---|
| A. Objects that change, and one command object with "do" and "undo" for each change | Well known. Needs little memory. | Each new change needs a correct opposite. One error damages all steps before it. It does not help with stages, with the comparison or with the file on a different thread. |
| B. Objects that change, and a full copy before each change | Simple undo | A copy of 300 shards for each letter. To compare two copies, the app must compare all text. |
| **C. Immutable values that share what is equal** | Undo is the earlier value. A stage is a value. Two values are compared by identity, and only what is different is examined. Each thread can read a value without a lock. | Each change copies the list of references of one snapshot. The code must create a new value instead of changing the old one. |

## Decision

Option C.

- `Shard` is immutable. A changed shard is a new object with the same ID.
- `Snapshot` has all shards and threads of a sigil or a seed, and it is immutable. A new snapshot shares all shards that did not change with the old one.
- `Arcanum` has the names, the snapshots and the seeds, and it is immutable. `ArcanumSession` has the only variable: which arcanum value is the current one.
- One step of the history is a pair of arcanum values: before and after.
- Release 2: a sigil has a list of stages, and each one has a snapshot. A new domain rule, `Difference`, gives the changed parts between two snapshots, and applies them to a third one. The question, "Later stages too", the text above the timeline and the undo of an AI agent all use this one rule.

## Consequences

- Undo needs no code for each kind of change. The unit tests of an operation do not need to test its undo.
- The app knows what it must write: the parts of the current arcanum that are not the same objects as in the saved arcanum.
- Memory: one step costs about 5 KB for a sigil with 300 shards, plus the changed shard. 10,000 changes in one evening need about 50 MB. This is acceptable, thus the history has no limit.
- **Bad:** a deleted sigil is still in the earlier values, but undo must not bring it back (FR-24). Thus the history has one special operation that removes a sigil from all its values.
- **Bad:** the full arcanum is in the memory. With 100 sigils of 300 shards, this is about 60 MB without the images. The images are read only when they are visible.
