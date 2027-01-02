# Arcaneum: architecture

- Status: Accepted by the client on 2027-01-02, with the four gems of the UI design
- Date: 2026-12-28. Last change: 2027-01-02, for the four gems of the UI design.
- Based on: [requirements.md](requirements.md), approved on 2026-12-28, and [ui-design.md](ui-design.md), approved on 2027-01-01
- Decisions: [adr/](adr/). Steps with all definitions: [plan.md](plan.md). This document has only the names of the elements, and a link to the step that defines each one.
- Sections 2 to 9 are for release 1. Section 10 says what the releases 2 and 3 add.

## 1. The structure in short

1. **The rules do not know the window.** The domain and the use cases are C++ without Qt. The window, the files and later the AI agent are outside and use them.
2. **The arcanum is one immutable value.** Each change makes a new value that shares everything else with the old one. Undo, automatic save, and later the stages and the comparison of two stages all use this ([ADR 0002](adr/0002-immutable-arcanum.md)).
3. **One JSON file for each sigil,** thus one damaged file never closes the full arcanum ([ADR 0003](adr/0003-arcanum-folder-of-json-files.md)).
4. **The renderer of the sky knows only numbers.** It does not know what a shard is ([ADR 0006](adr/0006-sky-renderer.md)).
5. **One event bus tells everyone about a change.** The sender does not know its receivers, and one event can have many of them ([ADR 0009](adr/0009-event-bus.md)).

## 2. What shaped the structure

| Requirement | Effect on the structure |
|---|---|
| CON-04 Clean Architecture | Layers, with one build target for each |
| CON-03 A second entry point later, FR-48 to FR-50 the AI agent | Each action is a use case interface. The window contains no rule. |
| FR-24, FR-58 Undo without a limit. Later FR-25, FR-38, FR-53, FR-76, FR-77: stages, versions, differences | Immutable values that share what is equal (ADR 0002) |
| FR-23, QR-02 No lost work without a save button | A service saves by itself, on a different thread (ADR 0005), and each write is complete or did not occur |
| FR-33 One damaged sigil, QR-03 old files | One file for each sigil, a number for the format, conversions (ADR 0003) |
| FR-17, acceptance 2: release 2 changes shards that release 1 saved | Shards remember their seed from the start (ADR 0004) |
| UD-99, UD-101: the form of a gem shows what the shard is, and each form needs a different space | One rule in the domain decides the kind (`ShardKind`). The arrangement, the sky and the window all use it. |
| QR-07 60 and 30 pictures per second, CON-01 also in WSL | Own renderer with four quality levels (ADR 0006) |
| The merge with Grimoire (section 5 of the requirements) | C++23, the same libraries, and no Qt in the core and in the files (ADR 0001) |

What will change most frequently: the look, the texts, and the rules for stages. Thus each of them is in one place: `sky` and `renderer`, `Sentences`, and the domain rules on `Snapshot`.

## 3. Context

```mermaid
flowchart LR
  GM(["Game master"])
  subgraph pc["Computer of the game master"]
    APP["<b>Arcaneum</b><br>prepares scenarios and shows them during the game"]
    FOLDER[("Arcanum folder<br>JSON files and images")]
    SET[("User folder<br>settings, log")]
    CLI["arcaneum-agent<br>release 3"]
    AI["AI agent<br>release 3, any product"]
  end
  OTHER["A different computer"]
  GR["Grimoire<br>possible merge later"]
  GM -->|prepares, reads, marks| APP
  APP <-->|reads, saves| FOLDER
  APP <--> SET
  AI -->|starts| CLI
  CLI -->|local connection| APP
  FOLDER -.->|the game master copies it| OTHER
  GR -.->|later, over the same use cases| APP
```

Arcaneum does not use the network (QR-04).

## 4. Domain

**There is one bounded context: the preparation of scenarios.** All words of the glossary have the same meaning at each place, and the rules change for the same reasons. Thus the app uses the layout for a small app. Grimoire is a different context: a "scene" there is sound. After a merge, Arcaneum becomes one feature folder next to it, and the two use each other only through an `api/`.

| Aggregate | Contains | Invariants that it protects |
|---|---|---|
| `Arcanum` | Name, sigils, seeds | Each ID one time. No two seeds with the same name. |
| `Sigil` | ID, name, place in the arcanum view, and a `Snapshot` or the reason why it cannot be read | An unreadable sigil cannot be changed. |
| `Seed` | ID, name, `Snapshot` | At least one shard. No found marks. |

`Snapshot` is the value in the centre: all shards and threads of a sigil or a seed. It protects these rules:

- A shard is in a maximum of one container, and never in itself, also not through others (FR-02).
- Each container and each end of a thread is there (FR-34, AS-11).
- A thread has two different ends, and the same thread is there only one time (FR-04).

**Events:** release 1 has no domain events. After each change, the application publishes `ArcanumChanged` on the `EventBus`. It has the `StepInfo`, which says what happened, thus a domain event would have no receiver.

If a later release needs a domain event, the domain operation returns it together with the new value, and the use case publishes it on the same bus after the session has the new state. An aggregate does not collect events, because the history keeps the old arcanum values ([ADR 0009](adr/0009-event-bus.md)).

## 5. Components

```mermaid
flowchart TB
  subgraph apps["apps/arcaneum"]
    MAIN["main: creates and connects everything"]
  end
  subgraph entry["entrypoints/gui"]
    WIN["window<br>QML screens"]
    VM["view_models"]
    SKY["sky<br>camera, shapes, ways of the threads"]
    REN["renderer<br>SkyItem, shaders"]
  end
  subgraph app["application"]
    UC["use_cases<br>interfaces"]
    INT["interactors"]
    SES["services<br>ArcanumSession, History, AutoSave"]
    BUS["events<br>EventBus"]
    PORT["ports"]
  end
  DOM["domain<br>Arcanum, Snapshot, Shard, rules"]
  subgraph ad["adapters"]
    ST["storage"]
    IM["images, text"]
    SY["system<br>clock, IDs, worker, log"]
  end
  MAIN --> WIN & INT & ad
  WIN --> VM & REN
  VM --> UC
  VM --> SKY
  REN --> SKY
  INT -->|implement| UC
  INT --> SES --> PORT
  INT --> PORT
  UC --> PORT
  SES -->|publishes| BUS
  VM -->|subscribes| BUS
  INT --> DOM
  UC --> DOM
  SES --> DOM
  SKY --> DOM
  ST & IM & SY -->|implement| PORT
```

### Domain

| Element | Responsibility | Step |
|---|---|---|
| `Title`, `ShardText`, `Colour`, `Position`, `ImageName`, `Marks`, `FolderName` | Values of a shard and an arcanum, with their limits | [S003](plan.md#s003-value-title), [S017](plan.md#s017-value-shardtext), [S018](plan.md#s018-value-colour), [S019](plan.md#s019-value-position), [S020](plan.md#s020-value-imagename), [S021](plan.md#s021-value-marks), [S004](plan.md#s004-value-foldername) |
| `ShardId`, `SigilId`, `SeedId` | Identity | [S016](plan.md#s016-values-shardid-sigilid-seedid) |
| `ShardKind`, with the rule `kindOf` | What a shard is at first sight: shard, clue, revelation or container. It decides the gem and the space in the sky. | [S174](plan.md#s174-value-shardkind) |
| `Thread`, `Shard`, `SeedOrigin` | A connection; one element; what it grew from | [S022](plan.md#s022-value-thread), [S024](plan.md#s024-value-shard), [S023](plan.md#s023-value-seedorigin) |
| `Owner`, `Place`, `UnreadableReason` | What a shard belongs to; what the game master sees; why a file cannot be read | [S026](plan.md#s026-values-owner-and-place), [S027](plan.md#s027-value-unreadablereason) |
| `Snapshot` | All shards and threads, and each change of them | [S028](plan.md#s028-snapshot-create-and-read), [S029](plan.md#s029-snapshot-add-and-change-a-shard), [S030](plan.md#s030-snapshot-put-shards-in-a-container), [S031](plan.md#s031-snapshot-delete-shards), [S032](plan.md#s032-snapshot-connect-and-disconnect) |
| `Seed`, `Sigil`, `Arcanum` | The aggregates | [S037](plan.md#s037-aggregate-seed), [S039](plan.md#s039-aggregate-sigil), [S005](plan.md#s005-aggregate-arcanum-first-part), [S040](plan.md#s040-arcanum-sigils-and-seeds) |
| `checkClues` | The Three Clue Rule | [S033](plan.md#s033-rule-checkclues) |
| `threadsAt` | Which threads and gates a space shows | [S034](plan.md#s034-rule-threadsat) |
| `copyOut`, `insertPart`, `growSeed` | Copy, paste, seeds | [S035](plan.md#s035-rule-copyout), [S036](plan.md#s036-rule-insertpart), [S038](plan.md#s038-rule-growseed) |
| `Footprint`, `footprintOf`, `findFreePlace` | The sizes of the four gems, and the space of each one in the sky | [S025](plan.md#s025-value-footprint), [S041](plan.md#s041-rule-footprintof), [S042](plan.md#s042-rule-findfreeplace) |
| `countCrossings`, `layoutTree`, `layoutConnected`, `arrange` | Automatic arrangement | [S043](plan.md#s043-rule-countcrossings), [S044](plan.md#s044-rule-layouttree), [S045](plan.md#s045-rule-layoutconnected), [S046](plan.md#s046-rule-arrange) |

### Application

| Element | Responsibility | Step |
|---|---|---|
| `ArcanumSession` | The only object that changes: which arcanum value is the current one, the history, the clipboard | [S008](plan.md#s008-service-arcanumsession-first-part), [S058](plan.md#s058-arcanumsession-changes-and-clipboard) |
| `History`, `StepInfo` | Undo and redo; what a change was | [S057](plan.md#s057-service-history), [S054](plan.md#s054-value-stepinfo) |
| `AutoSave`, `SaveState` | Writes what is different from the disk, and tries again after a failure | [S059](plan.md#s059-service-autosave), [S055](plan.md#s055-value-savestate) |
| `EventBus`, `Subscription` | Brings each event to all its receivers: `ArcanumOpened`, `ArcanumClosed`, `ArcanumChanged`, `SaveStateChanged` | [S056](plan.md#s056-service-eventbus) |
| `MissingClues` | The warnings of a full sigil | [S060](plan.md#s060-rule-for-views-missingclues) |
| **Ports** | | |
| `ArcanumStore` | Reads and writes arcana | [S006](plan.md#s006-port-arcanumstore-first-part), [S049](plan.md#s049-port-arcanumstore-sigils-and-seeds) |
| `ImageStore` | Copies images into the arcanum | [S050](plan.md#s050-port-imagestore) |
| `ArcanumLock` | Only one app writes to a folder | [S053](plan.md#s053-port-arcanumlock) |
| `UserSettings` | Settings of this user | [S052](plan.md#s052-port-usersettings) |
| `BackgroundRunner` | Work on a different thread | [S007](plan.md#s007-port-backgroundrunner) |
| `Clock`, `IdSource`, `TextMatcher` | Time; new IDs; search without a difference between capital and small letters | [S048](plan.md#s048-port-clock), [S047](plan.md#s047-port-idsource), [S051](plan.md#s051-port-textmatcher) |
| **Use cases** | | |
| `CreateArcanum`, `OpenArcanum`, `CloseArcanum`, `ListRecentArcana`, `SaveInAnotherFolder` | Arcana (UC-06) | [S009](plan.md#s009-use-case-createarcanum), [S173](plan.md#s173-use-case-openarcanum-first-part), [S061](plan.md#s061-use-case-openarcanum-lock-images-and-last-place), [S065](plan.md#s065-use-case-closearcanum), [S063](plan.md#s063-use-case-listrecentarcana), [S064](plan.md#s064-use-case-saveinanotherfolder) |
| `CreateSigil`, `RenameSigil`, `DeleteSigil`, `CopySigil`, `MoveSigils`, `ArrangeSigils` | Sigils (UC-06) | [S066](plan.md#s066-use-case-createsigil), [S067](plan.md#s067-use-case-renamesigil), [S068](plan.md#s068-use-case-deletesigil), [S069](plan.md#s069-use-case-copysigil), [S070](plan.md#s070-use-case-movesigils), [S071](plan.md#s071-use-case-arrangesigils) |
| `AddShard`, `RenameShard`, `WriteShardText`, `ColourShards`, `MarkShards`, `SetShardImage`, `MoveShards`, `PutShards`, `DeleteShards` | Shards (UC-01, UC-02, UC-04) | [S072](plan.md#s072-use-case-addshard), [S074](plan.md#s074-use-case-renameshard), [S075](plan.md#s075-use-case-writeshardtext), [S076](plan.md#s076-use-case-colourshards), [S077](plan.md#s077-use-case-markshards), [S078](plan.md#s078-use-case-setshardimage), [S079](plan.md#s079-use-case-moveshards), [S080](plan.md#s080-use-case-putshards), [S081](plan.md#s081-use-case-deleteshards) |
| `ConnectShards`, `DisconnectShards`, `ArrangeShards`, `TakeShards`, `PasteShards` | Threads, arrangement, clipboard (UC-01, UC-03) | [S082](plan.md#s082-use-case-connectshards), [S083](plan.md#s083-use-case-disconnectshards), [S084](plan.md#s084-use-case-arrangeshards), [S085](plan.md#s085-use-case-takeshards), [S086](plan.md#s086-use-case-pasteshards) |
| `UseSeed`, `SaveAsSeed`, `AddSeed`, `RenameSeed`, `DeleteSeed` | Seeds (UC-05). The shards of a seed change with the same use cases as those of a sigil. | [S073](plan.md#s073-use-case-useseed), [S087](plan.md#s087-use-case-saveasseed), [S088](plan.md#s088-use-case-addseed), [S089](plan.md#s089-use-case-renameseed), [S090](plan.md#s090-use-case-deleteseed) |
| `UndoRedo`, `RememberView` | Undo and redo; last place, panel, motion, window | [S091](plan.md#s091-use-case-undoredo), [S097](plan.md#s097-use-case-rememberview) |
| `GetArcanum`, `GetPlace`, `GetShard`, `SearchShards`, `SearchSigils` | What the window shows. They change nothing. | [S172](plan.md#s172-use-case-getarcanum-first-part), [S092](plan.md#s092-use-case-getarcanum-sigils-seeds-and-clipboard), [S093](plan.md#s093-use-case-getplace), [S094](plan.md#s094-use-case-getshard), [S095](plan.md#s095-use-case-searchshards), [S096](plan.md#s096-use-case-searchsigils) |

### Adapters

| Element | Port | Step |
|---|---|---|
| `JsonArcanumStore` | `ArcanumStore` | [S010](plan.md#s010-adapter-jsonarcanumstore-first-part), [S100](plan.md#s100-adapter-jsonarcanumstore-sigils-and-seeds) |
| `FileArcanumLock`, `JsonUserSettings` | `ArcanumLock`, `UserSettings` | [S104](plan.md#s104-adapter-filearcanumlock), [S103](plan.md#s103-adapter-jsonusersettings) |
| `FileImageStore`, `QtTextMatcher` | `ImageStore`, `TextMatcher` | [S101](plan.md#s101-adapter-fileimagestore), [S102](plan.md#s102-adapter-qttextmatcher) |
| `WorkerRunner`, `SystemClock`, `UuidV7Source` | `BackgroundRunner`, `Clock`, `IdSource` | [S011](plan.md#s011-adapter-workerrunner), [S099](plan.md#s099-adapter-systemclock), [S098](plan.md#s098-adapter-uuidv7source) |
| `FileLog` | None. Only the adapters and the entry points write to the log. | [S105](plan.md#s105-adapter-filelog) |

### Entry points

| Element | Responsibility | Step |
|---|---|---|
| `Sentences` | Each sentence about a change or an error | [S106](plan.md#s106-texts-sentences) |
| `StatusModel`, `Navigation`, `PlaceModel`, `AddModel`, `EditModel`, `ConnectModel`, `ClipboardModel`, `ShardModel`, `ColourModel`, `SearchModel`, `ArcanumModel`, `StartModel`, `SeedsModel` | View models: translate between QML and the use cases | [S107](plan.md#s107-view-model-statusmodel), [S108](plan.md#s108-view-model-navigation), [S109](plan.md#s109-view-model-placemodel), [S110](plan.md#s110-view-model-addmodel), [S111](plan.md#s111-view-model-editmodel), [S112](plan.md#s112-view-model-connectmodel), [S113](plan.md#s113-view-model-clipboardmodel), [S114](plan.md#s114-view-model-shardmodel), [S115](plan.md#s115-view-model-colourmodel), [S116](plan.md#s116-view-model-searchmodel), [S117](plan.md#s117-view-model-arcanummodel), [S014](plan.md#s014-window-first-part-name-and-crystal), [S118](plan.md#s118-view-model-startmodel-all-operations), [S119](plan.md#s119-view-model-seedsmodel) |
| `Timers`, `SingleStart` | Regular work; only one app for each user | [S120](plan.md#s120-entry-point-timers), [S121](plan.md#s121-entry-point-singlestart) |
| `sky`: `Camera`, `fitView`, `Flight`, `readingLayout`, `CrystalShape`, `ShardLight`, `orbitPlaces`, `gatePlaces`, `routeThread`, `RouteWorker`, `SkyPlace`, `SkyScene`, `QualityLadder` | All calculations for the picture, without Qt | [S124](plan.md#s124-sky-camera), [S125](plan.md#s125-sky-fitview), [S126](plan.md#s126-sky-flight), [S127](plan.md#s127-sky-readinglayout), [S175](plan.md#s175-sky-crystalshape), [S128](plan.md#s128-sky-crystalshape-variation-and-broken-pieces), [S129](plan.md#s129-sky-shardlight), [S130](plan.md#s130-sky-orbitplaces), [S131](plan.md#s131-sky-gateplaces), [S132](plan.md#s132-sky-routethread), [S133](plan.md#s133-sky-routeworker), [S134](plan.md#s134-sky-skyscene), [S135](plan.md#s135-sky-qualityladder) |
| `renderer`: `SkyItem` | Draws a `SkyScene` | [S012](plan.md#s012-renderer-skyitem-draws-one-crystal), [S176](plan.md#s176-renderer-the-glass-of-the-four-gems), [S136](plan.md#s136-renderer-sky-and-near-stars), [S137](plan.md#s137-renderer-all-crystals), [S138](plan.md#s138-renderer-containers-and-the-flight), [S139](plan.md#s139-renderer-threads), [S140](plan.md#s140-renderer-orbits), [S141](plan.md#s141-renderer-glow-and-final-picture), [S142](plan.md#s142-renderer-shattered-sigil), [S143](plan.md#s143-renderer-the-simple-picture) |
| `window` | The screens in QML | [S144](plan.md#s144-window-colours-letters-and-controls) to [S165](plan.md#s165-window-motion) |
| `arcaneum`, the executable | Creates and connects everything, and ends it in the correct sequence. Contains no rule. | [S015](plan.md#s015-executable-arcaneum-first-part), [S122](plan.md#s122-executable-arcaneum-everything-connected) |

## 6. Layout and dependency rules

```text
src/
  domain/
  application/
    ports/         interfaces for what the application needs
    use_cases/     one interface for each use case
    events/        EventBus, its events, StepInfo, SaveState
    interactors/   the implementations of the use cases
    services/      ArcanumSession, History, AutoSave
  adapters/
    storage/     JSON files, lock, settings. No Qt.
    qt/          images, text comparison
    system/      clock, IDs, worker, log. No Qt.
  entrypoints/
    gui/
      sky/         no Qt
      renderer/    SkyItem and shaders
      view_models/
      window/      QML, fonts, photos
apps/arcaneum/   the executable
tests/           one test program for each target, and the example arcana of each format
```

### Build targets

| Target | Can use | Cannot use |
|---|---|---|
| `domain` | The standard library | Everything else |
| `application_ports` | `domain` | Qt, JSON, files, threads |
| `application_events` (`EventBus`, its events, and the values in them: `StepInfo`, `SaveState`), from [S054](plan.md#s054-value-stepinfo) | `domain` | Qt, JSON, files, threads |
| `application_use_cases` | `application_ports`, `application_events`, `domain` | `application`, Qt, JSON, files, threads |
| `application` (interactors and services) | `application_use_cases`, `application_ports`, `application_events`, `domain` | Qt, JSON, files, threads |
| `adapters_storage` | `application_ports`, glaze | `application`, `application_use_cases`, Qt |
| `adapters_system` | `application_ports`, spdlog | `application`, `application_use_cases`, Qt |
| `adapters_qt` | `application_ports`, Qt Core, Qt Gui | `application`, `application_use_cases`, Qt Quick |
| `sky` | `domain` | Qt, `application` |
| `renderer` | `sky`, Qt Quick, Qt Gui (QRhi) | `application`, adapters |
| `view_models` | `application_use_cases`, `application_events`, `sky`, Qt Core, Qt Gui | `application`, adapters, `renderer` |
| `window` | `view_models`, `renderer`, Qt Quick | Adapters |
| `arcaneum` (executable) | Everything | – |

**The build enforces this:** each row is a build target that links only what the row permits, with private dependencies. Each target has a test program that links only this target. `application_use_cases` has none, because it contains only interfaces. A forbidden dependency thus does not compile or does not link ([S001](plan.md#s001-targets-and-checks-on-windows)).

The application has more than one target for these reasons:

- `application_use_cases` is separate from `application`, so that an entry point cannot use an interactor or `ArcanumSession`. Only the executable knows the interactors.
- `application_ports` is separate from `application_use_cases`, so that an adapter cannot call a use case.
- `application_events` is separate from `application`, so that a view model can subscribe to events without seeing `ArcanumSession`.

Rules that the build cannot see, and that a review checks:

- An entry point does not use a port. It sees the ports only because the errors of some use cases come from them.
- An entry point receives events from the `EventBus`, but it never publishes one. A receiver does not change the arcanum.
- A view model contains no rule. What is permitted, counted or stored comes from a use case.
- Only `kindOf` decides which kind a shard is. `sky`, `view_models` and `window` get the kind and do not calculate it from the marks. To know if a shard is a clue or a revelation, ask its marks and not its kind. The kind shows only the first one.
- `sky` and `renderer` contain no texts. Names and sentences are the work of `view_models` and `window`.

**Names:** `AddShard` is the interface of a use case, in `use_cases/`, and `AddShardInteractor` is its implementation, in `interactors/`. Ports have the name of the need (`ArcanumStore`), and adapters the name of the technology (`JsonArcanumStore`).

**C++ modules:** the targets without Qt use named modules and `import std`, as in Grimoire. The targets with Qt use headers, because the code generator of Qt needs them, and import the modules of the core. [S001](plan.md#s001-targets-and-checks-on-windows) proves this on Windows and [S002](plan.md#s002-the-same-targets-and-checks-on-ubuntu) on Ubuntu. If one compiler refuses it, the developer proposes an ADR for the full project. The first target with Qt that imports a module of the core is `renderer`, in [S176](plan.md#s176-renderer-the-glass-of-the-four-gems).

**Existing code:** the build files and the triplet for Qt stay and are extended. `Main.qml` and `AboutWindow.qml` are samples and go away in [S001](plan.md#s001-targets-and-checks-on-windows). `EnergyLink.qml` and its shaders stay until [S139](plan.md#s139-renderer-threads).

## 7. Main flows

### The players find a clue (UC-04)

```mermaid
sequenceDiagram
  actor GM as Game master
  participant W as window
  participant E as EditModel
  participant U as MarkShards
  participant S as ArcanumSession
  participant B as EventBus
  participant P as PlaceModel
  GM->>W: F
  W->>E: toggle(found)
  E->>U: owner, "Bloody letter", found, on
  U->>S: change(StepInfo, new arcanum)
  S->>S: new step in the history
  S->>B: publish ArcanumChanged(owner, step)
  B->>P: ArcanumChanged(owner, step)
  P->>P: GetPlace, only different entries change
  Note over B: All other receivers get the same event,<br>for example AutoSave and StatusModel.
  U-->>E: Docks: 3 clues, 1 found
  E-->>W: "Docks: 1 of 3 clues found"
  Note over W: The golden star at the name is there at once.<br>The star in the gem appears in half a second,<br>and the light runs to the orbit.
```

### The disk is full (a flow that fails; FR-23, QR-02)

```mermaid
sequenceDiagram
  participant T as Timers
  participant A as AutoSave
  participant R as WorkerRunner
  participant J as JsonArcanumStore
  participant M as StatusModel
  T->>A: tick
  A->>A: the current arcanum is not the one on the disk
  A->>R: run(write "Harbour")
  R->>J: saveSigil, on the file thread
  J->>J: temporary file: no space left
  J-->>R: DiskFull. The old file is unchanged.
  R-->>A: done(DiskFull), on the application thread
  A-->>M: SaveStateChanged through the EventBus:<br>NotSaved since 21:40, DiskFull
  Note over M: The message stays. The game master can continue.
  loop every 5 seconds, or "Try now"
    A->>R: run(write "Harbour")
  end
  R-->>A: done(saved)
  A-->>M: SaveStateChanged through the EventBus: Saved
```

For now, `JsonArcanumStore` gives `WriteFailed` instead of `DiskFull` here ([S010](plan.md#s010-adapter-jsonarcanumstore-first-part)). The flow is the same, only the message does not name the reason.

If the game master closes the app before that, `CloseArcanum` gives `WouldLoseChanges`, and the window asks (UI-10).

### A damaged sigil (FR-33)

1. `OpenArcanum` takes the lock and starts one work on the file thread.
2. `JsonArcanumStore` reads `arcanum.json` and then each sigil. The file of "Shipwreck" is cut in the middle. It becomes a `Sigil` with its name and the reason `Damaged`.
3. The arcanum opens. "Shipwreck" is a shattered gem, and all others work.
4. No operation can change its contents, thus `AutoSave` never sees a difference and never writes this file.

### Delete and undo (FR-24)

1. `DeleteShards` makes a new `Snapshot` without "Manor", the nine shards in it and their threads. `ArcanumSession` keeps the arcanum from before and the new one as one step.
2. `UndoRedo` makes the arcanum from before the current one again. No code brings anything back one by one.
3. `Navigation` goes to the place of the step, and `Sentences` makes "Undone: Manor and the 9 shards in it are back."
4. `AutoSave` sees that the sigil is different from the one on the disk, and writes it.

## 8. Errors, threads, data and security

### Errors

| Kind | Example | Treatment |
|---|---|---|
| Expected failure | An empty name, `WouldContainItself`, `DiskFull` | A value in the result of the operation. The step of the operation lists all of them. The caller must handle each one. |
| Failure that nobody can handle | No memory | The app ends with a line in the log. At most 5 seconds of work are lost. |
| Bug | A use case without an open arcanum | A check that ends the program in tests and in the release, with a line in the log. An arcanum that continues after a bug could save wrong data. |

- Domain and application return errors as values, without text. Only `Sentences` makes text from them.
- Adapters translate the errors of the operating system, of JSON and of Qt into the errors of their port. No exception of a library crosses a port.
- After an error, nothing has changed: the operation did not make a new arcanum value.

The developer writes the C++ rule for this as an ADR before the first feature.

### Threads

See [ADR 0005](adr/0005-one-application-thread.md). One thread owns everything that changes. The file thread, the route thread and the render thread get immutable values or copies. The domain and the application contain no locks.

Events stay on the application thread. The `EventBus` calls the receivers directly and has no queue ([ADR 0009](adr/0009-event-bus.md)).

### Data

- Owner of all data of an arcanum: `ArcanumSession` in the memory, `ArcanumStore` on the disk. The format is in [S100](plan.md#s100-adapter-jsonarcanumstore-sigils-and-seeds).
- **Later formats:** the number `schemaVersion`, one conversion for each step, and example files of each release in the tests (ADR 0003). An old file gets the new format with its first change, not when it is opened.
- Settings of the user are in the user folder, never in the arcanum.
- Shard IDs are unique in one sigil or seed, not in the arcanum. A copy of a sigil keeps them.

### Security

There is one user, no login and no secret. The borders are:

| What comes from outside | Check |
|---|---|
| Files of an arcanum, possibly from another person | Each value goes through the domain types with their limits. Image names cannot have a path, thus a file cannot point outside of the folder. |
| Images | The real format and the size are checked before the full image is read ([S101](plan.md#s101-adapter-fileimagestore)). |
| Text from the clipboard | Only plain text, with the limits of `Title` and `ShardText`. QML shows it as plain text, never as rich text. |
| The AI agent (release 3) | ADR 0007: only the same user on the same computer, off at first for each arcanum (FR-75) |

The app never starts a program with data of an arcanum. "Show folder" opens only the folder itself.

## 9. Tests, operation and platforms

### Tests

| Level | What it proves | Without |
|---|---|---|
| Domain | Rules and limits, with the acceptance examples of the requirements | Doubles |
| Use cases | The result, the errors, the step in the history, and that nothing changes after an error | Files, Qt, threads |
| Contract tests | The fake and the real adapter of a port behave in the same way | – |
| `sky` | Positions, ways, movements, as numbers | GPU |
| `renderer` | A picture is there and has the expected colours at some points, at each quality level. The star is in the middle of each gem. | The exact picture |
| View models | Commands call the correct use case; texts | A screen |
| Window | Keys, clicks, focus, with a window without a screen | – |
| Full path | The real program with real files | – |
| By hand | The look against the prototype, a screen reader, the speed, a computer without development tools | – |

Ports with a fake: all of them. `ArcanumStore`, `UserSettings`, `ArcanumLock` and `ImageStore` keep a state in memory. `BackgroundRunner`, `Clock` and `IdSource` are controlled by the test.

### Operation

- **Configuration:** none for the user to edit. One argument opens an arcanum folder.
- **Log:** [S105](plan.md#s105-adapter-filelog), with paths, IDs and errors, never with titles or texts of the arcanum. The first line has the versions of the app, the operating system and Qt, and the name of the graphics device.
- **Release:** a ZIP for Windows and a `tar.gz` for Ubuntu, each with one folder that needs no installation ([S168](plan.md#s168-package-for-windows), [S169](plan.md#s169-package-for-ubuntu)). The app never looks for a new version (QR-04).
- **Version:** three numbers. The number of the file format is separate from it.

### Platforms and checks

| Platform | Compiler |
|---|---|
| Windows 11, x64 | MSVC. Static analysis with Clang. |
| Ubuntu 24.04, x64, also in WSL | Clang, or GCC if Clang does not build Qt with the modules of the project |

Necessary checks: build without warnings, all tests on both systems, format, static analysis, memory errors, undefined behaviour, and data races (the last one on Ubuntu, for the targets without Qt).

## 10. What the later releases add

The structure stays. The steps for these elements come when release 1 is accepted.

### Release 2: timeline, earlier versions, seeds that change shards

| Element | Names | Requirements |
|---|---|---|
| Values | `StageId`, `Condition` (available or not, state, and with which container it became unavailable), `FieldValue`, the mark pinned | FR-09, FR-22, FR-36, FR-79, AS-38 |
| Aggregate `Timeline` in `Sigil`: the stages in sequence, the mark "Now", the lock of the past, and the snapshot from before the changes that wait for an answer | `Timeline`, `Stage` | FR-36 to FR-44, FR-76, AS-47, AS-49 |
| **Rule `Difference`:** the changed parts of each shard between two snapshots; apply them to a third one, with a list of what is not possible; the opposite of a difference | `Difference` | FR-52, FR-53, FR-76, FR-77, UI-12 |
| Clues over all stages | `checkClues` for a timeline | FR-47, FR-72 |
| A shard from a different stage | `addFromStage` | FR-82 |
| Seed changes and conflicts, with the origin that release 1 already saves | `applySeedChange`, `Conflict` | FR-17 to FR-19 |
| Port for earlier versions: before the first write on a new day, the old file is copied to `versions/`. The last 30 stay. | `VersionStore` | FR-25 |
| Use cases for stages, the question, conditions, pins, fields, conflicts and versions | – | UC-05, UC-07, UC-08 |

What changes in the elements of release 1:

- `Sigil` has a `Timeline` instead of one `Snapshot`. A file of format 1 becomes a timeline with one stage. All rules on `Snapshot` stay as they are.
- An `Owner` of a sigil also has the stage. The window gives the shown one, thus no use case for shards changes its meaning.
- The file gets format 2 with a table of different shards. 100 stages with 300 shards need about 1 MB if most shards are equal.
- An unavailable shard is its own gem in the 11 pieces of [S128](plan.md#s128-sky-crystalshape-variation-and-broken-pieces), in all four kinds. The pieces keep the colour, and a `container` keeps its sky. If the shard is found, its star stays between the pieces. Otherwise, the pieces get only a third of the light, so that it does not look found (UD-104). The simple picture of [S143](plan.md#s143-renderer-the-simple-picture) gets three more broken pictures.
- Another stage is only another value in the memory, thus QR-05 depends only on the picture. Many gems can break at the same time, thus the limit of S128 for the time of one gem. The threads start as simple curves ([S132](plan.md#s132-sky-routethread)).

### Release 3: access for an AI agent

| Element | Names | Requirements |
|---|---|---|
| Entry point `agent`: accepts local connections, checks the switch of the arcanum, calls the same use cases as the window | `AgentAccess` | FR-48, FR-50, FR-55, FR-75, QR-06 |
| Program that the agent starts, with `help` | `arcaneum-agent` | FR-49, ADR 0007 |
| One result of the agent is one step for undo. Changes of the game master between its parts become steps of their own before it. `Difference` makes this possible: it separates the two. | `AgentResult` | FR-52, FR-53, AS-34 |
| Each answer has a check value for each shard. A change must send it back. If the shard is different now, the app refuses the change. | – | FR-64 |

## 11. How the quality requirements are met

| Requirement | How | Proof | Measured |
|---|---|---|---|
| QR-01 300 shards in 2 seconds | The arcanum is in the memory. Threads start as simple curves. Images are read when they are visible. | [S146](plan.md#s146-window-move-zoom-enter-and-leave), [S170](plan.md#s170-check-of-the-quality-requirements) | Prototype: 0.5 s |
| QR-02 At most 5 seconds of lost work | A write starts at most 2 seconds after a change. Typed text goes to the arcanum every second. Each write is complete or did not occur. Open: this is not certain yet if the computer itself stops ([ADR 0003](adr/0003-arcanum-folder-of-json-files.md), consequences). | [S059](plan.md#s059-service-autosave), [S123](plan.md#s123-check-of-a-sudden-stop) | – |
| QR-03 Old files | `schemaVersion`, conversions, example files | [S100](plan.md#s100-adapter-jsonarcanumstore-sigils-and-seeds) | – |
| QR-04 No network | No library for the network in the core. All resources are in the package. | [S166](plan.md#s166-check-of-the-full-window) | – |
| QR-07 60 pictures per second, 30 at the game table | Only visible crystals, all of them in one pass, all threads in one pass, four quality levels | [S013](plan.md#s013-measurement-50-crystals), [S141](plan.md#s141-renderer-glow-and-final-picture), [S143](plan.md#s143-renderer-the-simple-picture), [S170](plan.md#s170-check-of-the-quality-requirements) | Prototype with the four gems: 4.4 ms for 50 mixed gems at the double resolution, on the RTX 5070. App: the table below. |

**Speed of the app**, measured on 2027-01-02 with the program of [S013](plan.md#s013-measurement-50-crystals) on the computer of the client (RTX 5070). Each picture was shown for 30 seconds in a window of 1920 × 1080, without waiting for the screen. The values are the pictures per second, the average time of one picture, and the longest one.

| Picture | Resolution | Windows (Direct3D 11) | WSL (OpenGL, `GALLIUM_DRIVER=d3d12`) |
|---|---|---|---|
| 50 crystals, each 200 px high | 2 | 176 (5.7 ms, longest 8.7 ms) | 102 (9.8 ms, longest 14.4 ms) |
| | 1 | 526 (1.9 ms, longest 4.9 ms) | 175 (5.7 ms, longest 9.8 ms) |
| | 0.6 | 1,019 (1.0 ms, longest 4.0 ms) | 227 (4.4 ms, longest 9.7 ms) |
| One `container` as wide as the window | 2 | 159 (6.3 ms, longest 9.7 ms) | 96 (10.5 ms, longest 14.6 ms) |
| | 1 | 532 (1.9 ms, longest 4.7 ms) | 185 (5.4 ms, longest 9.6 ms) |
| | 0.6 | 1,118 (0.9 ms, longest 3.8 ms) | 238 (4.2 ms, longest 9.6 ms) |

## 12. Risks and open points

| Risk | What works against it |
|---|---|
| **The look or the speed is not reached in Qt.** The approved look exists only in a browser. | Phase 1 draws the four gems and measures 50 of them, before anything else depends on it. |
| **One very large gem can be too slow.** In the flight into a shard, one `container` fills the window. The prototype did not measure this with the new glass. | [S013](plan.md#s013-measurement-50-crystals) measures it, and [S138](plan.md#s138-renderer-containers-and-the-flight) again with the sky in the glass. If it is too slow, the flight can use a lower resolution, because it is short. |
| **The speed on a slow computer is not known** (R-27). The computer for the game table is the computer of the client, with an RTX 5070. A laptop without a separate graphics card is much slower, and there is none to test with. | The quality levels: a slow computer gets the simple picture without traced glass (QR-07). Measure again before the client uses a different computer at the table. |
| **WSL uses the processor for OpenGL without a special setting.** | The executable sets it (ADR 0006). [S015](plan.md#s015-executable-arcaneum-first-part) and [S013](plan.md#s013-measurement-50-crystals) check it. |
| **C++ modules and Qt in one program** can fail with one of the compilers. | [S001](plan.md#s001-targets-and-checks-on-windows) and [S002](plan.md#s002-the-same-targets-and-checks-on-ubuntu) check this first. The fallback is headers for the full project. |
| **Release 1 is large** (175 steps, R-07). | After phase 1 and phase 8 there is a program that runs. In phase 9, each step is a visible part. |
| An arrangement without crossings is possible only for threads without a loop in any direction. | FR-28 asks only for this case. For all others, the app makes few crossings, and not zero. |
| The folder `images/` only grows. | Accepted in ADR 0003. A function to clean up can come later. |

**Open points for the client:**

1. AS-53 in requirements.md still says that the computer for the game table is not known. `/requirements-analyst` must change it: it is the computer of the client.
2. ui-design.md has no text for 18 cases, for example a damaged `arcanum.json`. The texts are in [S106](plan.md#s106-texts-sentences). The client accepted them for now.
3. Not all photos of the sky in the sketch have a sure licence ([S167](plan.md#s167-rights-for-pictures-letters-and-libraries)).
4. Before release 2, `/ui-designer` must add a flow and a screen for the earlier versions (FR-25).

## 13. Assumptions

- Only one app runs for each user, and it has one window with one arcanum.
- A cut shard stays visible at its old place until it is pasted.
- The clipboard for shards belongs to the open arcanum. It is empty after the arcanum closes.
- An arcanum has a size that fits in the memory: up to 100 sigils with 300 shards.
- The window is in English, as in the UI design. The texts of the game master can have each language.
- The steps of the history are also counted for sigils and seeds, in one sequence for the full arcanum.
