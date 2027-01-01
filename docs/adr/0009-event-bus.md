# ADR 0009: One event bus with direct calls

- Status: Accepted by the client on 2027-01-01
- Requirements: FR-05, FR-23, FR-24, FR-58. Later: FR-18, FR-65

## Context

After a change, many parts must know about it: the status line, the navigation, the lists of the window, the automatic save and the timers. Later, a change can also come from an AI agent (FR-65), and the same parts must show it.

The plan had the port `ArcanumObserver` for this, with one receiver. `StatusModel` implemented it and passed each call on to all other view models, which is not the work of a status line. Grimoire started in the same way. It now has two observer interfaces and a publisher of events, and its use case for the deletion of a scene tells four objects one by one.

## Options

| Option | For | Against |
|---|---|---|
| A. One observer interface with one receiver, as in the plan before | The smallest | The receiver must pass the calls on. Each new event changes the interface and everything that implements it. |
| B. Each sender has an observer interface and a list of receivers | One sender, many receivers | A new interface and a new list for each sender. This is what grew in Grimoire. |
| **C. An event bus that calls the receivers directly** | One mechanism for all senders and receivers. A new receiver changes no sender. | No single place shows who reacts to an event. |
| D. An event bus with a queue | The sender does not wait for the receivers. | An event comes late. If "changed" comes after the arcanum is closed, the receiver reads a closed session, and this bug ends the program. Nothing here needs the delay, because all receivers are on one thread (ADR 0005). |

The signals of Qt are not possible, because the application contains no Qt.

## Decision

Option C.

**The bus**

- `EventBus` is a class of the application, in `services/`. It is not a port: nothing outside implements it, and the tests use the real one.
- One event can have any number of receivers. Each one gets it, in the sequence of the subscriptions.
- `publish` calls the receivers directly and returns after the last one. The sender has its new state before it publishes.
- The list of events is fixed. The compiler thus refuses an unknown event.
- A subscription is an object. It ends when its owner is destroyed.
- A receiver does not publish and does not change the arcanum. Both are bugs, and the bus ends the program (ADR 0008). Thus events cannot cause each other in a circle.
- Entry points only receive. Services and use cases publish.
- Queues stay only where two threads meet, in `WorkerRunner`. Its results come back to the application thread before anyone publishes an event about them.

**Events from the domain**

- The domain can define events, but it does not know the bus.
- The domain operation returns its events together with the new value. The use case publishes them after the session has the new state.
- An aggregate does not collect events and has no operation such as `getEvents`. The arcanum is an immutable value, and the history keeps the old ones (ADR 0002). Their events would stay in them, and undo would bring them back.
- `ArcanumChanged` is an event of the application and not of the domain. Undo makes an earlier value the current one again. No domain operation runs, but the window must show the change.
- Release 1 has no domain event. `ArcanumChanged` already has the `StepInfo`, which says what happened, thus a domain event would have no receiver. A possible first one is a conflict with a seed (FR-18, release 2).

## Consequences

- A view model subscribes to what it needs. `StatusModel` does not know the other view models.
- `AutoSave` and the timers learn from the same events that an arcanum is open or changed. No use case must tell them.
- The entry point of the AI agent adds no mechanism: the window gets the same events for its changes.
- The sequence of the receivers is the sequence of their creation. `Navigation` must be created before the view models that show its place, and a test checks this.
- **Bad:** to find out who reacts to an event, the developer must search for its subscriptions.
- **Bad:** a slow receiver stops the sender and the window. Receivers thus only note or read, and slow work goes to `BackgroundRunner`.
