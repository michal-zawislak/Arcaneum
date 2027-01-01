# ADR 0006: One renderer for the sky, with names as ordinary text above it

- Status: Accepted by the client on 2027-01-02
- Requirements: FR-56, QR-01, QR-07, CON-01, sections 5 to 7 of [ui-design.md](../ui-design.md)
- Last change: 2027-01-02. The decision is the same. The quality levels now include the four gems of the UI design (UD-99).

## Context

The look is approved. It has traced glass in four forms with one star in the middle, a second sky in each container, a flight between two skies, moving threads, orbits and glow. The computer of the client has an RTX 5070. The client uses the same computer at the game table. A later computer can be a laptop without a separate graphics card, and QR-07 asks for a simpler picture there. In WSL, the picture can come from the processor.

## Options

| Option | For | Against |
|---|---|---|
| A. One Qt Quick item with a `ShaderEffect` for each crystal | Little own code | No exact control of the passes. 50 effects with their own layers are slow, and the glow needs the full picture. |
| **B. One item for the full sky (`QQuickRhiItem`) with own passes, and Qt Quick text above it** | The passes of the prototype can be ported one by one. One place for the quality levels. | Own code for buffers and pipelines. The interface QRhi can change with a new Qt version. |
| C. Qt Quick 3D | A ready scene with cameras | Its materials do not do the traced glass. Its free licence is only the GPL. |

## Decision

Option B, in three parts that know each other only in one direction:

1. **`sky`**: calculations without Qt and without a GPU. Camera, flight, shapes of the crystals, places on the orbit, gates, ways of the threads. The result is a `SkyScene`: plain numbers, ready to draw. Ordinary unit tests check it.
2. **`renderer`**: `SkyItem` draws a `SkyScene` and knows nothing about shards, arcana or use cases.
3. **`window`**: QML with names, menus, panels and texts. Each name is a Qt Quick item, thus it is sharp and a screen reader finds it.

**Quality levels.** The renderer measures the time between pictures. If it cannot hold the speed, it goes one level down:

| Level | Picture |
|---|---|
| 1 Full | Traced glass, drawn at the double resolution, glow. The app starts here, because only the double resolution gives smooth edges. |
| 2 Normal | The same at the resolution of the window |
| 3 Reduced | The same at 0.6 of the resolution |
| 4 Simple | Each crystal is the prepared picture of its form in its colour, with a white star if it is found. Threads are plain lines, no glow. |

Level 4 has the same four forms, marks, clue counts and warnings, because they come from the same `SkyScene` (QR-07, acceptance 3).

**WSL.** If the app runs in WSL, `/dev/dxg` is there and the user did not set `GALLIUM_DRIVER`, the executable sets it to `d3d12` before it starts Qt. If no picture is possible with it, the app starts again without it.

## Consequences

- The riskiest code has one target and one public interface. A new Qt version concerns only `renderer`.
- Pictures cannot be compared exactly between two graphics cards. Tests check that a picture is there and has the correct colours at some points. The look itself is a check by hand against the prototype.
- **Bad:** at level 4, all gems of one form look equal and do not turn. The small differences between two gems need the traced glass.
- **Bad:** the speed on a computer without a separate graphics card stays unknown, because there is none to test with.
