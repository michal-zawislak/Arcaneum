# ADR 0003: An arcanum is a folder with JSON files

- Status: Accepted by the client on 2027-01-02
- Requirements: FR-15, FR-23, FR-26, FR-33, QR-02, QR-03. Later: FR-25, FR-38, FR-75

## Context

An arcanum is one folder that operates on a different computer after a copy. If one sigil is damaged, all others must open. An app that is too old must not change the data. Each later version must open each older file. The largest sigil of release 2 has 300 shards and 100 stages.

## Options

| Option | For | Against |
|---|---|---|
| **A. One JSON file for the arcanum, and one for each sigil** | A damaged file concerns only one sigil. The user can copy and read the files. Grimoire does the same. | Each change writes the full file of one sigil. |
| B. One SQLite database | Writes only what changed. Safe against a sudden stop. | One damaged file concerns the full arcanum. A copy during the work can be incomplete, because SQLite uses more than one file. SQLite does not recommend shared folders, and WSL uses one for the disks of Windows. |
| C. One JSON file for the full arcanum | The simplest | Contradicts FR-33. Each change writes all sigils. |

## Decision

Option A.

```text
Drowned Coast/
  arcanum.json                name, seeds, and for each sigil: ID, name, place in the arcanum view
  sigils/<id>.json            all shards and threads of one sigil
  images/<name>               the images of the shards
  .arcaneum-lock.json         only while the arcanum is open
  versions/<id>/<day>.json    release 2: earlier versions (FR-25)
```

1. **Each JSON file has `schemaVersion`.** A higher number than the app knows gives "a later version saved this", and the app does not write this file.
2. **Each change of the format gets a new number,** also a new optional field. Without this rule, an older app would remove the new field without a word.
3. **The app converts old formats one step at a time,** from 1 to 2, from 2 to 3. The repository keeps example files of each released format, and the tests open all of them (QR-03).
4. **Each write is complete or did not occur:** the app writes a temporary file next to the old one, and then replaces the old one in one step. For now, it does this only with the C++ standard library and does not wait until the file is on the disk (client, 2027-01-01: simplicity is more important now).
5. **The name of a sigil is only in `arcanum.json`.** Thus a damaged sigil still has its name (FL-10 of the UI design).
6. **The sequence of a save** is: sigils, then `arcanum.json`, then the deletion of files that nothing needs. After a stop between two steps, `arcanum.json` never names a file that was not written.
7. The app never deletes an image, because undo, an unreadable sigil or an earlier version can still need it.
8. Settings of one computer (last arcana, last place, panel) are not in the arcanum. They are in the user folder.

Format 2 comes with the stages. It has a table of different shards, and each stage has only the numbers of its shards. An equal shard is thus in the file one time.

## Consequences

- One write for 300 shards is about 300 KB. It occurs on a different thread (ADR 0005).
- `arcanum.json` has all seeds. If it is damaged, the arcanum does not open. The atomic write makes this improbable.
- **Bad, and possibly changed later:** the standard library cannot wait for the disk. If only the app stops, each file is complete. If the computer stops suddenly, for example without power, the last written file can be empty or damaged, and the old one is already replaced. QR-02 is thus not fully met. It also does not say why a file cannot be written. The app does not guess, thus a full disk gives `WriteFailed` and not `DiskFull`, and the message does not name the reason. The correction of both is to write with the functions of the operating system, with a flush before the replacement (`fsync` on Linux, `FlushFileBuffers` on Windows). Only `files.cpp` of the target `adapters_storage` changes for this.
- **Bad:** the folder `images/` grows, also with images that no shard uses any more.
- **Bad:** the files are not protected against changes by hand. The app checks each file when it opens it, and shows a wrong one as damaged.
