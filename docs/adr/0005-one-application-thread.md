# ADR 0005: One thread for the application, and a second one for files

- Status: Accepted by the client on 2027-01-02
- Requirements: FR-23, QR-01, QR-02, QR-05, QR-07. Later: FR-48, FR-65

## Context

The view must move with 60 pictures per second while the app saves. A disk can be slow, full or removed. The search for the way of one thread around the crystals takes up to 60 ms in the prototype. In release 3, an AI agent changes the arcanum while the game master works.

## Options

| Option | For | Against |
|---|---|---|
| A. All on the thread of the window | The simplest | One slow write stops the picture. |
| **B. The thread of the window owns the state. Other threads get immutable values and give back results.** | No locks in the domain and the application. Use cases are ordinary functions. | Files need a function that is called later. |
| C. A command thread as in Grimoire | The window never waits for a use case. | Each click needs a message in both directions. No use case here takes more than some milliseconds, thus there is no gain. |

## Decision

Option B.

| Thread | What it does | What it owns |
|---|---|---|
| Application thread (the main thread of Qt) | Input, all use cases, view models, timers. Later the requests of the AI agent. | `ArcanumSession`, and all that can change |
| File thread | Read, write, check and copy files, one task after the other | Nothing. It gets immutable values. |
| Route thread | Finds the ways of the threads around the crystals | Nothing. A new task replaces an old one that is not ready. |
| Render thread of Qt | Draws the sky | The GPU resources. It gets a copy of the scene for each picture, while the application thread waits. |

- The domain and the application contain no thread, no lock and no atomic value. They know only the port `BackgroundRunner`: "do this work somewhere else, and call `done` on my thread".
- `ArcanumStore` and `ImageStore` are used only in tasks of `BackgroundRunner`. The tasks run one after the other, thus no adapter needs a lock.
- Stop: the app refuses new changes, waits for the running write, writes the rest, and then ends the two threads. If the write is not possible, the app asks (UI-10).

## Consequences

- Grimoire has one command thread. After a merge, this thread can own `ArcanumSession`, because the application does not know its thread.
- All tests of use cases run on one thread, without waiting.
- **Bad:** a use case that needs longer than one picture is visible as a stop. The plan has limits for the two that are close to it: arrange and search.
