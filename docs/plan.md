# Arcaneum: plan

- Status: Accepted by the client on 2027-01-02, together with [architecture.md](architecture.md)
- Date: 2026-12-28. Last change: 2027-01-02, for the four gems of ui-design.md (UD-99 to UD-108): S174 to S176 are new, S021 comes earlier, and the steps that are not done yet have the new forms, sizes and light.
- Scope: release 1, all requirements with priority 1. 175 steps.
- Based on: [requirements.md](requirements.md), [ui-design.md](ui-design.md), [architecture.md](architecture.md) and the [ADRs](adr/)

## How to use this plan

- One step at a time, in this sequence. A step that is added later gets the next free number, so that the other numbers stay: S171 comes after S003, S172 and S173 after S009, and S174 to S176 after S012. S021 is also there, because S174 needs it. S062 was removed, and its number is not used again. Each step is one element with its test, and after each step the project builds and all tests pass.
- Start a step with `/cpp-developer S001`, if possible in a new conversation.
- The developer ticks a test or a condition after seeing it pass. The developer ticks the step in the overview when the client accepts it.
- A step contains its full definition. If something is missing or does not work, the developer stops and asks. Changes of a definition are the work of `/software-architect`.
- The steps say what an element does, and not how it is written in C++. Names such as `ArcanumSession` are used without a change.
- "Bug of the caller" is a wrong use that the program prevents in a different place. It needs no error value.
- "Crystal" and "gem" are the same thing: the picture of a shard. Its kind (S174) decides its form.
- All positions and sizes in "units" are the units of `Position`. All sizes in "px" are pixels of a screen without scaling.
- Quoted texts such as "Undo" are texts of the window.

**A good place for a first look:** after S015 (the end of phase 1), the client can start a program with one real crystal, and the speed is known. After S123 (the end of phase 8), all rules, files and view models work, but the window still has the look of phase 1. From phase 9 on, each step is visible.

## Overview

**Phase 1: Walking skeleton**

- [x] S001 Targets and checks on Windows
- [x] S002 The same targets and checks on Ubuntu
- [x] S003 Value `Title`
- [x] S171 CI with GitHub Actions
- [x] S004 Value `FolderName`
- [x] S005 Aggregate `Arcanum`, first part
- [x] S006 Port `ArcanumStore`, first part
- [x] S007 Port `BackgroundRunner`
- [x] S008 Service `ArcanumSession`, first part
- [x] S009 Use case `CreateArcanum`
- [x] S172 Use case `GetArcanum`, first part
- [x] S173 Use case `OpenArcanum`, first part
- [x] S010 Adapter `JsonArcanumStore`, first part
- [x] S011 Adapter `WorkerRunner`
- [x] S012 Renderer: `SkyItem` draws one crystal
- [x] S021 Value `Marks`
- [x] S174 Value `ShardKind`
- [x] S175 Sky: `CrystalShape`
- [x] S176 Renderer: the glass of the four gems
- [x] S013 Measurement: 50 crystals
- [ ] S014 Window, first part: name and crystal
- [ ] S015 Executable `arcaneum`, first part

**Phase 2: Domain values**

- [ ] S016 Values `ShardId`, `SigilId`, `SeedId`
- [ ] S017 Value `ShardText`
- [ ] S018 Value `Colour`
- [ ] S019 Value `Position`
- [ ] S020 Value `ImageName`
- [ ] S022 Value `Thread`
- [ ] S023 Value `SeedOrigin`
- [ ] S024 Value `Shard`
- [ ] S025 Value `Footprint`
- [ ] S026 Values `Owner` and `Place`
- [ ] S027 Value `UnreadableReason`

**Phase 3: Domain rules**

- [ ] S028 `Snapshot`: create and read
- [ ] S029 `Snapshot`: add and change a shard
- [ ] S030 `Snapshot`: put shards in a container
- [ ] S031 `Snapshot`: delete shards
- [ ] S032 `Snapshot`: connect and disconnect
- [ ] S033 Rule `checkClues`
- [ ] S034 Rule `threadsAt`
- [ ] S035 Rule `copyOut`
- [ ] S036 Rule `insertPart`
- [ ] S037 Aggregate `Seed`
- [ ] S038 Rule `growSeed`
- [ ] S039 Aggregate `Sigil`
- [ ] S040 `Arcanum`: sigils and seeds
- [ ] S041 Rule `footprintOf`
- [ ] S042 Rule `findFreePlace`
- [ ] S043 Rule `countCrossings`
- [ ] S044 Rule `layoutTree`
- [ ] S045 Rule `layoutConnected`
- [ ] S046 Rule `arrange`

**Phase 4: Ports**

- [ ] S047 Port `IdSource`
- [ ] S048 Port `Clock`
- [ ] S049 Port `ArcanumStore`: sigils and seeds
- [ ] S050 Port `ImageStore`
- [ ] S051 Port `TextMatcher`
- [ ] S052 Port `UserSettings`
- [ ] S053 Port `ArcanumLock`
- [ ] S054 Value `StepInfo`
- [ ] S055 Value `SaveState`

**Phase 5: Use cases**

- [ ] S056 Service `EventBus`
- [ ] S057 Service `History`
- [ ] S058 `ArcanumSession`: changes and clipboard
- [ ] S059 Service `AutoSave`
- [ ] S060 Rule for views `MissingClues`
- [ ] S061 Use case `OpenArcanum`: lock, images and last place
- [ ] S063 Use case `ListRecentArcana`
- [ ] S064 Use case `SaveInAnotherFolder`
- [ ] S065 Use case `CloseArcanum`
- [ ] S066 Use case `CreateSigil`
- [ ] S067 Use case `RenameSigil`
- [ ] S068 Use case `DeleteSigil`
- [ ] S069 Use case `CopySigil`
- [ ] S070 Use case `MoveSigils`
- [ ] S071 Use case `ArrangeSigils`
- [ ] S072 Use case `AddShard`
- [ ] S073 Use case `UseSeed`
- [ ] S074 Use case `RenameShard`
- [ ] S075 Use case `WriteShardText`
- [ ] S076 Use case `ColourShards`
- [ ] S077 Use case `MarkShards`
- [ ] S078 Use case `SetShardImage`
- [ ] S079 Use case `MoveShards`
- [ ] S080 Use case `PutShards`
- [ ] S081 Use case `DeleteShards`
- [ ] S082 Use case `ConnectShards`
- [ ] S083 Use case `DisconnectShards`
- [ ] S084 Use case `ArrangeShards`
- [ ] S085 Use case `TakeShards`
- [ ] S086 Use case `PasteShards`
- [ ] S087 Use case `SaveAsSeed`
- [ ] S088 Use case `AddSeed`
- [ ] S089 Use case `RenameSeed`
- [ ] S090 Use case `DeleteSeed`
- [ ] S091 Use case `UndoRedo`
- [ ] S092 Use case `GetArcanum`: sigils, seeds and clipboard
- [ ] S093 Use case `GetPlace`
- [ ] S094 Use case `GetShard`
- [ ] S095 Use case `SearchShards`
- [ ] S096 Use case `SearchSigils`
- [ ] S097 Use case `RememberView`

**Phase 6: Adapters**

- [ ] S098 Adapter `UuidV7Source`
- [ ] S099 Adapter `SystemClock`
- [ ] S100 Adapter `JsonArcanumStore`: sigils and seeds
- [ ] S101 Adapter `FileImageStore`
- [ ] S102 Adapter `QtTextMatcher`
- [ ] S103 Adapter `JsonUserSettings`
- [ ] S104 Adapter `FileArcanumLock`
- [ ] S105 Adapter `FileLog`

**Phase 7: Entry points**

- [ ] S106 Texts `Sentences`
- [ ] S107 View model `StatusModel`
- [ ] S108 View model `Navigation`
- [ ] S109 View model `PlaceModel`
- [ ] S110 View model `AddModel`
- [ ] S111 View model `EditModel`
- [ ] S112 View model `ConnectModel`
- [ ] S113 View model `ClipboardModel`
- [ ] S114 View model `ShardModel`
- [ ] S115 View model `ColourModel`
- [ ] S116 View model `SearchModel`
- [ ] S117 View model `ArcanumModel`
- [ ] S118 View model `StartModel`, all operations
- [ ] S119 View model `SeedsModel`
- [ ] S120 Entry point `Timers`
- [ ] S121 Entry point `SingleStart`

**Phase 8: Executable**

- [ ] S122 Executable `arcaneum`: everything connected
- [ ] S123 Check of a sudden stop

**Phase 9: User interface**

- [ ] S124 Sky: `Camera`
- [ ] S125 Sky: `fitView`
- [ ] S126 Sky: `Flight`
- [ ] S127 Sky: `readingLayout`
- [ ] S128 Sky: `CrystalShape`, variation and broken pieces
- [ ] S129 Sky: `ShardLight`
- [ ] S130 Sky: `orbitPlaces`
- [ ] S131 Sky: `gatePlaces`
- [ ] S132 Sky: `routeThread`
- [ ] S133 Sky: `RouteWorker`
- [ ] S134 Sky: `SkyScene`
- [ ] S135 Sky: `QualityLadder`
- [ ] S136 Renderer: sky and near stars
- [ ] S137 Renderer: all crystals
- [ ] S138 Renderer: containers and the flight
- [ ] S139 Renderer: threads
- [ ] S140 Renderer: orbits
- [ ] S141 Renderer: glow and final picture
- [ ] S142 Renderer: shattered sigil
- [ ] S143 Renderer: the simple picture
- [ ] S144 Window: colours, letters and controls
- [ ] S145 Window: names above the sky, and the selection
- [ ] S146 Window: move, zoom, enter and leave
- [ ] S147 Window: the panel on the left
- [ ] S148 Window: menu "Add" and the pale crystal
- [ ] S149 Window: actions at a shard and the shard menu
- [ ] S150 Window: drag shards
- [ ] S151 Window: select and delete some shards
- [ ] S152 Window: connect two shards
- [ ] S153 Window: arrange
- [ ] S154 Window: missing clues
- [ ] S155 Window: open shard, for reading
- [ ] S156 Window: write names and texts
- [ ] S157 Window: images
- [ ] S158 Window: colour
- [ ] S159 Window: search
- [ ] S160 Window: arcanum
- [ ] S161 Window: start, new arcanum, last arcana
- [ ] S162 Window: settings with the seeds
- [ ] S163 Window: the two questions
- [ ] S164 Window: the last line and "Not saved"
- [ ] S165 Window: motion
- [ ] S166 Check of the full window

**Phase 10: Release**

- [ ] S167 Rights for pictures, letters and libraries
- [ ] S168 Package for Windows
- [ ] S169 Package for Ubuntu
- [ ] S170 Check of the quality requirements


## Phase 1: Walking skeleton

The thinnest path: the game master types the name of an arcanum, the app writes the folder and opens it, and the window shows the name above one real crystal. It proves the three connections with the most risk: core and Qt in one program, own GPU passes on Windows and in WSL, and files on a different thread.

### S001 Targets and checks on Windows
- Requirements: CON-01, CON-04
- Depends on: nothing
- Definition:
  - one build target for each row of the table "Build targets" in architecture.md, section 6, with only the permitted dependencies of this table. A target without files yet gets its first file in the step that needs it.
  - one test program for each target, which links only this target and what it depends on
  - checks: warnings as errors, format, static analysis, memory errors (AddressSanitizer)
  - the sample files `AboutWindow.qml` and `Main.qml` are removed. `EnergyLink.qml` and its two shaders stay until S139 replaces them.
- Tests:
  - [ ] one test in each test program passes
  - [x] a file in `domain` that includes a Qt header does not build
  - [x] a file in `application` that uses a type of `adapters` does not build
- Done when:
  - [ ] a file of the target `window` uses a type of the target `domain`, and both build with the module system that the developer selected (architecture.md, section 6)
  - [x] the project is in a git repository, because the steps after this one are reviewed as commits

### S002 The same targets and checks on Ubuntu
- Requirements: CON-01
- Depends on: S001 (Targets and checks on Windows)
- Definition:
  - all targets and all tests of S001 build and pass on Ubuntu 24.04 in WSL, also Qt
  - one more check: data races (ThreadSanitizer), for the test programs without Qt
- Tests:
  - [ ] all test programs pass on Ubuntu 24.04
- Done when:
  - [x] the README says which packages Ubuntu needs, and how to start the checks on both systems

### S003 Value `Title`
- Requirements: FR-20, FR-31
- Depends on: S001 (Targets and checks on Windows)
- Definition:
  - the name of a shard, a sigil, a seed or an arcanum: one line of UTF-8 text
  - from(text): each group of white space, also line ends and tabs, becomes one space. White space at the start and the end is removed.
  - limits: 1 to 200 characters (Unicode code points) after this
  - operations: text; equal if all bytes are equal
  - errors: `TitleEmpty`, `TitleTooLong`, `NotUtf8`
- Tests:
  - [x] `"  Bloody \n letter "` gives `"Bloody letter"`
  - [x] only white space gives `TitleEmpty`
  - [x] 200 characters `ł` are accepted, 201 give `TitleTooLong`
  - [x] a byte sequence that is not UTF-8 gives `NotUtf8`

### S171 CI with GitHub Actions
- Requirements: CON-01
- Depends on: S002 (The same targets and checks on Ubuntu), S003 (`Title`, the first tests)
- Definition:
  - GitHub runs all checks for each push to `main` and for each pull request: the tests in Debug and Release on both systems, format, static analysis with both compilers, memory errors, undefined behaviour and data races
  - the checks use the same presets as the developer. A new preset measures the coverage on Ubuntu.
  - Qt is compiled one time for each system and kept for all checks and for later runs
  - the README shows if the checks pass, the number of tests and the coverage in percent. The full coverage report is a page on GitHub.
- Tests:
  - [x] all checks pass on GitHub
  - [x] a later run does not compile Qt again
- Done when:
  - [x] each badge in the README on GitHub shows a value, and the coverage badge opens the report

### S004 Value `FolderName`
- Requirements: FR-26, FR-31
- Depends on: S003 (`Title`)
- Definition:
  - the name of the folder of an arcanum, permitted on Windows and on Linux
  - for(title): each of `< > : " / \ | ? *` and each control character becomes a space. Each group of spaces becomes one space. Spaces at the start, and points and spaces at the end, are removed. If nothing stays, the result is `Arcanum`. The names that Windows reserves (CON, PRN, AUX, NUL, COM1 to COM9, LPT1 to LPT9, in any letter case, also before a point) get `-` directly after them, thus `nul.txt` becomes `nul-.txt`. The result is cut to 80 characters and to 255 bytes, the limit of Linux, without a part of a character. The cut name also has no points and spaces at the end.
  - errors: none, each title has a result
- Tests:
  - [x] "Curse: The Mill?" gives "Curse The Mill"
  - [x] "Nul" gives "Nul-"
  - [x] "..." gives "Arcanum"
  - [x] Polish letters stay as they are
  - [x] 80 characters `💎` give 63, which are 252 bytes

### S005 Aggregate `Arcanum`, first part
- Requirements: FR-31
- Depends on: S003 (`Title`)
- Definition:
  - immutable value with one field: name, a `Title`
  - operations: name; equal if the names are equal
  - S040 adds sigils and seeds
- Tests:
  - [x] an arcanum has the name that it was made with

### S006 Port `ArcanumStore`, first part
- Requirements: FR-26, FR-31, FR-33, QR-02
- Depends on: S005 (`Arcanum`)
- Definition:
  - keeps arcana in folders. A folder is an absolute path.
  - create(folder, arcanum): makes the folder and all missing folders above it, and stores the arcanum in it. Errors: `AlreadyAnArcanum` if the folder has an arcanum, `NotWritable`, `DiskFull`, `WriteFailed`
  - load(folder): gives the `Arcanum`. Errors: `FolderMissing`, `NoArcanum` if the folder has no arcanum file, `ArcanumDamaged`, `ArcanumNewer` if a later version saved it, `NotReadable`
  - guarantee: after an error of create, the folder has no arcanum file
  - guarantee: load never changes a file
  - used by one thread at a time
  - fake `MemoryArcanumStore`: keeps arcana by folder. A test can set the next error of each operation.
- Tests (contract tests, for the fake and for the real adapter):
  - [x] load after create gives an equal arcanum
  - [x] create in a folder with an arcanum gives `AlreadyAnArcanum` and does not change it
  - [x] load of a folder that is not there gives `FolderMissing`
  - [x] load of an empty folder gives `NoArcanum`

### S007 Port `BackgroundRunner`
- Requirements: FR-23, QR-07
- Depends on: S001 (Targets and checks on Windows)
- Definition:
  - run(work, done): does `work` later on a different thread, then calls `done` with the result on the application thread
  - guarantees: works run one at a time, in the sequence of the calls. `done` is never called inside run. Each `done` is called exactly one time.
  - finish(): waits until all works are ready and calls their `done` before it returns. After that, run is a bug of the caller.
  - fake `ManualRunner`: runNext() and runAll() do the waiting works on the thread of the test
- Tests (contract tests):
  - [x] two works run in the sequence of the calls
  - [x] `done` gets the result of its work and is not called inside run
  - [x] a work that is added in a `done` also runs
  - [x] finish() returns only after the last `done`

### S008 Service `ArcanumSession`, first part
- Requirements: FR-31
- Depends on: S005 (`Arcanum`)
- Definition:
  - the only object of the application that changes. It knows which arcanum is open.
  - fields: folder, current `Arcanum`; both are empty while no arcanum is open
  - operations: open(folder, arcanum), close(), isOpen, folder, arcanum
  - to read folder or arcanum while nothing is open is a bug of the caller
  - to open while an arcanum is open, also the same one, is a bug of the caller
  - used only on the application thread
  - S058 adds changes, the history and the save state
- Tests:
  - [x] a new session is not open
  - [x] after open, it gives the folder and the arcanum; after close, it is not open
  - [x] to open a second arcanum without close ends the program

### S009 Use case `CreateArcanum`
- Requirements: FR-31
- Screens: UI-08
- Depends on: S006 (`ArcanumStore`), S007 (`BackgroundRunner`), S004 (`FolderName`)
- Definition:
  - input: name (text), folder (absolute path), `done`
  - result, given to `done`: nothing. The arcanum is in the folder, and it has no sigils. It is not open: `OpenArcanum` opens it with the same folder.
  - errors, given to `done`: `TitleEmpty`, `TitleTooLong`, `NotUtf8`, `AlreadyAnArcanum`, `NotWritable`, `DiskFull`, `WriteFailed`
  - guarantee: `done` is never called inside the call
  - second operation proposeFolder(base folder, name): base folder and the `FolderName` of the name. For a name that is not a correct title, the base folder and `Arcanum`.
  - uses: `ArcanumStore` create, in a work of `BackgroundRunner`
- Tests:
  - [x] "Drowned Coast" is created and stored
  - [x] an empty name gives `TitleEmpty`, and the store is not used
  - [x] `AlreadyAnArcanum` from the store is given to `done`, and the arcanum that was there stays as it is
  - [x] the folder for "a:b" in `D:\Games` ends with `a b`

### S172 Use case `GetArcanum`, first part
- Requirements: FR-31
- Depends on: S008 (`ArcanumSession`)
- Definition:
  - what the window shows of the open arcanum. It changes nothing.
  - input: none
  - result: name (`Title`) and folder (absolute path) of the open arcanum. It is given back at once, without `done`, because nothing is read from the disk.
  - errors: none. To read while no arcanum is open is a bug of the caller.
  - guarantee: the result is a copy. It stays the same when the arcanum changes or another one is opened.
  - used only on the application thread
  - S092 adds the sigils, the seeds, the colours and the clipboard
- Tests:
  - [x] "Drowned Coast" is open in `D:\Games\Drowned Coast`: the result has this name and this folder
  - [x] "North Coast" is opened after that: a new result has its name and its folder, and the first result is as before

### S173 Use case `OpenArcanum`, first part
- Requirements: FR-26, FR-31, FR-33
- Depends on: S006 (`ArcanumStore`), S007 (`BackgroundRunner`), S008 (`ArcanumSession`)
- Definition:
  - input: folder (absolute path), `done`
  - result, given to `done`: nothing. The arcanum of this folder is open in the session.
  - errors, given to `done`: `FolderMissing`, `NoArcanum`, `ArcanumDamaged`, `ArcanumNewer`, `NotReadable`
  - guarantees: after an error, the session is as before. `done` is never called inside the call.
  - if a different arcanum is open, the caller closes it first
  - uses: `ArcanumStore` load, in a work of `BackgroundRunner`
  - S061 adds the lock, the images, the last place and the list of last arcana
- Tests:
  - [x] "Drowned Coast" is in `D:\Games\Drowned Coast`: after the call, this folder and this arcanum are open in the session
  - [x] each error of the store is given to `done`, and the session stays closed
  - [x] when `done` is called, the arcanum is already open

### S010 Adapter `JsonArcanumStore`, first part
- Requirements: FR-26, FR-31, FR-33, QR-02, QR-03
- Depends on: S006 (`ArcanumStore`)
- Definition:
  - file `arcanum.json` in the folder: `{ "schemaVersion": 1, "name": "Drowned Coast", "sigils": [], "seeds": [] }`, UTF-8 without a byte order mark, with line ends LF and an indent of 2 spaces
  - write: to a temporary file in the same folder, then replace the old file in one step. On an error, the temporary file is removed. Only with the standard library for now, thus the app does not wait until the data is on the disk ([ADR 0003](adr/0003-arcanum-folder-of-json-files.md), decision 4).
  - read: `schemaVersion` first. Higher than 1 gives `ArcanumNewer`. No number, unknown fields, a wrong type or a wrong value gives `ArcanumDamaged`.
  - errors of the operating system: disk full gives `DiskFull`; no permission or a write-protected disk gives `NotWritable` or `NotReadable`; a missing folder gives `FolderMissing`; all others give `WriteFailed` or `NotReadable`. For now, a file that cannot be written always gives `WriteFailed`, also on a full disk, because the standard library does not say why ([ADR 0003](adr/0003-arcanum-folder-of-json-files.md), consequences).
  - no Qt in this adapter
- Tests:
  - [x] all contract tests of `ArcanumStore`
  - [x] the example file `arcanum-v1-name-only.json` in the repository opens
  - [x] `schemaVersion` 2 gives `ArcanumNewer`, and the file has the same bytes after that
  - [x] a file that is cut in the middle gives `ArcanumDamaged`
  - [x] a folder path with Polish letters and spaces works on both systems
  - [x] a failed write leaves the old file with the same bytes and no temporary file

### S011 Adapter `WorkerRunner`
- Requirements: FR-23, QR-07
- Depends on: S007 (`BackgroundRunner`)
- Definition:
  - one thread for all works, and a queue. It gets a function `post(call)`, which brings a call to the application thread. The adapter does not know Qt.
  - stop: finish(), and then the thread ends. The destructor does the same.
  - an exception in a work ends the program with a line in the log, because it is a bug
- Tests:
  - [x] all contract tests of `BackgroundRunner`
  - [x] the destructor waits for the running work and for the works in the queue
  - [x] no data race in ThreadSanitizer with 1,000 works

### S012 Renderer: `SkyItem` draws one crystal
- Requirements: CON-01, QR-07
- Depends on: S001 (Targets and checks on Windows), S002 (The same targets and checks on Ubuntu)
- Definition:
  - a Qt Quick item that fills its rectangle and draws with its own passes (ADR 0006)
  - this step: a dark sky in one colour, and one single crystal in the middle, 860 px high at a height of 1080 px, that turns slowly. The glass is traced for each pixel: light bends at the faces and is mirrored inside. The shader is the crystal shader of `docs/ui-prototype.html`, with its values.
  - input of this step: the colour of the crystal, and the time
  - the item asks for a new picture only while it is visible and the motion is on
- Tests:
  - [x] the item draws in a test window: the middle pixel is not the colour of the sky, and a corner pixel is
  - [x] another colour gives another colour in the middle
  - [x] with the motion off, two pictures are equal
- Done when:
  - [x] the crystal is visible on Windows (Direct3D 11) and in WSL (OpenGL with the graphics card), and the log has the name of the graphics device
  - [x] the client compared it with the prototype side by side and accepts it

### S021 Value `Marks`
- Requirements: FR-07, FR-11, FR-16, AS-08, AS-09
- Depends on: S001 (Targets and checks on Windows)
- Definition:
  - fields: clue, revelation, found; each is on or off, and off at first. Each combination is permitted.
  - value `Mark`: one of `clue`, `revelation`, `found`
  - operations: with(mark, on) gives new marks; has(mark)
- Tests:
  - [x] new marks are all off
  - [x] clue and revelation can be on at the same time

### S174 Value `ShardKind`
- Requirements: FR-02, FR-07, FR-16, UD-99, UD-101
- Depends on: S021 (`Marks`)
- Definition:
  - one of `shard`, `clue`, `revelation`, `container`. It decides which gem the shard has (S175) and how much space it needs in the sky (S041).
  - kindOf(marks, isContainer): the first one that is true: `container` if isContainer is on, `revelation` if the shard has this mark, `clue` if it has this mark, and else `shard`
  - the mark found does not change the kind
  - this is the only place with this sequence. All other elements get the kind and do not calculate it.
  - to know if a shard is a clue or a revelation, ask its marks and not its kind. The kind shows only the first one.
- Tests:
  - [x] the eight combinations of clue, revelation and isContainer: four give `container`, two `revelation`, one `clue` and one `shard`
  - [x] the mark found changes none of them

### S175 Sky: `CrystalShape`
- Requirements: FR-07, FR-16, FR-56, UD-99
- Depends on: S174 (`ShardKind`)
- Definition:
  - the first element of the target `sky`, without Qt
  - a crystal is the space between flat faces. It has the height 1, and its middle is the point (0, 0, 0). Each face has a direction to the outside with the length 1, and a distance from the middle. x goes to the right, y up, and z to the viewer. A crystal has a maximum of 48 faces.
  - shape(kind, variation): the faces. `variation` is a number from 0 up to 1, without 1. It makes the small differences between two crystals of one kind. The same input gives the same faces on each computer, except for rounding.
  - the faces come from `GEMS` in `docs/ui-prototype.html`, with its values: the function `cut` for `shard`, `clue` and `revelation`, and the function `block` for `container`

    | Kind | Form | Faces | Half width, as a part of the height | Movement |
    |---|---|---|---|---|
    | `shard` | slender blade | 28 | 0.14 to 0.19, at each angle | turns |
    | `clue` | wide kite | 27 | 0.36 to 0.43, from the front | sways by 0.50 radians |
    | `revelation` | drop | 45 | 0.22 to 0.27, at each angle | turns |
    | `container` | broad block | 24 | 0.33 to 0.37, from the front | sways by 0.38 radians |

  - poseAt(kind, variation, time in seconds): the angle around the vertical axis, the lean to the side, and the lift
    - turns: starts at 6 × variation radians and goes on with 0.05 to 0.10 radians per second, to the left or to the right, both from the variation
    - sways: the value of the table × sin(0.30 × time + 30 × variation), thus the front always stays visible
    - lean: between −0.03 and 0.03 radians, from the variation. It does not change with the time.
    - lift: 0.01 of the height × sin(0.55 × time + 40 × variation)
  - turned(shape, pose): the faces after the turn, a nod of 0.08 radians to the viewer, and the lean (function `turn` of the prototype)
- Tests:
  - [x] each kind has the number of faces of the table
  - [x] each shape is closed: for each kind and 40 variations, a ray from the middle in 1,000 directions meets a face at a distance below 0.53
  - [x] for each kind and 40 variations: the highest and the lowest point are 0.48 to 0.53 from the middle, and the half width is in the range of the table
  - [x] the same input gives the same faces, and another variation gives other faces
  - [x] a `clue` and a `container` never turn more than the value of the table. A `shard` and a `revelation` make a full turn in 62 to 126 seconds.

### S176 Renderer: the glass of the four gems
- Requirements: FR-11, FR-20, CON-01, QR-07, UD-99, UD-100
- Depends on: S012 (`SkyItem`), S175 (`CrystalShape`)
- Definition:
  - replaces the crystal shader and the faces of S012, because the client accepted another glass after it. The new shader is the crystal shader of `docs/ui-prototype.html` (function `mystic` and the functions that it uses), with its values, and for each kind the values of `GEMS`: `glass`, `deep`, `long`, `lamps` and `way`.
  - `shard` and `container` have the soft, flowing light. `clue` and `revelation` have the fine fibres.
  - one light, in the exact middle of the crystal at each angle. The faces at the back catch it, and each face has its own share. Only the star is white.
  - light 1 (found): the star, and the full light in the glass. Light 0 (not found): the same glass with 42 % of the light (`container`: 26 %) and without the star. Between them, both change softly.
  - input of `SkyItem` in this step, in place of the one colour of S012:
    - a list of crystals. Each has the position of its middle and its height in px, kind, variation, colour, and light from 0 to 1. A later one is in front of an earlier one.
    - the time, and the motion as in S012
    - the resolution: the number of calculated pixels for each pixel of the window, in each direction: 2, 1 or 0.6 (ADR 0006), at first 2. The picture is then made smaller or larger to the size of the item.
  - at first, the list has one found `shard` in `#2c62c8` in the middle, 860 px high at a height of 1080 px
  - one look for each calculated pixel. The smooth edges come from the resolution 2, and not any more from the eight looks of S012.
  - not in this step: the sky in a `container` (S138), and the glow behind a crystal (S137). The sky is still one dark colour.
  - `renderer` is the first target with Qt that imports a module of the core. If one of the compilers refuses this, stop and ask the architect (architecture.md, section 6).
- Tests:
  - [x] the tests of S012 pass with the new input. The colour of a crystal is measured beside its star.
  - [x] each kind with the light 1, at eight different times: the brightest place is not more than 3 % of the height away from the middle of the crystal
  - [x] each kind with the light 0: its middle is not white, and the crystal is darker than with the light 1 and lighter than the sky
  - [x] two crystals in the list are at their places and have their colours
  - [x] the three resolutions give pictures of the same size, with the same colours beside the star and a difference of at most 10 %
- Done when:
  - [x] the four gems are visible on Windows and in WSL
  - [x] the client compared them, found and not found, side by side with the case "The four gems" of the prototype (tab "Prototype", "The gems"), and accepts them. The `container` has no sky in it yet, and there is no glow behind the crystals.

### S013 Measurement: 50 crystals
- Requirements: QR-07, R-27
- Depends on: S176 (Renderer: the glass of the four gems)
- Definition:
  - a small program for measurements, not for the package. It shows a picture for 30 seconds in a window of 1920 × 1080, and prints the average number of pictures per second, the longest time of one picture and the name of the graphics device.
  - it does not wait for the screen. Otherwise, a screen with 60 pictures per second hides how much time is left.
  - picture 1: 50 crystals in 10 columns and 5 rows. The kinds follow each other, first the four kinds not found, then the four kinds found, and so on.
  - picture 2: one found `container` whose glass is as wide as the window, as in the flight into a shard (S126). This crystal has the most pixels.
  - both pictures at the resolutions 2, 1 and 0.6 of S176, which are the full, the normal and the reduced level of ADR 0006
- Tests:
  - [x] the program ends by itself and prints the values
- Done when:
  - [x] the values for the computer of the client on Windows and in WSL are in architecture.md, section 11. For comparison: the prototype needs 4.4 ms for picture 1 at the resolution 2, with the RTX 5070.
  - [x] if the resolution 1 gives less than 60 pictures per second for one of the pictures on the computer of the client, stop and ask the architect
  - [x] if the resolution 2 gives less than 120 for one of them, the threads, the glow and the sky possibly have not enough time: ask the architect which level S135 starts with

### S014 Window, first part: name and crystal
- Requirements: CON-02, FR-31
- Screens: UI-08
- Depends on: S009 (`CreateArcanum`), S172 (`GetArcanum`), S173 (`OpenArcanum`), S176 (`SkyItem`)
- Definition:
  - view model `StartModel`, first part: createArcanum(name, folder); properties: arcanum name, message of the last error, busy
  - a window of 1280 × 800 with `SkyItem`, one field for the name and the button "Create arcanum". The folder is the proposal of `CreateArcanum` in `Documents/Arcaneum`.
  - createArcanum calls `CreateArcanum`, and then `OpenArcanum` with the same folder. After that, the name is below the crystal. It comes from `GetArcanum`, because the app cleans the typed text.
  - the final screens replace this window
- Tests:
  - [ ] with a fake use case: Enter in the field calls it one time with the name and the folder
  - [ ] "  Drowned   Coast " is typed: the name below the crystal is "Drowned Coast", as `GetArcanum` gives it
  - [ ] after the creation, `OpenArcanum` gets the same folder. After an error of `CreateArcanum`, it is not called.
  - [ ] an error is shown as text, and the name stays in the field

### S015 Executable `arcaneum`, first part
- Requirements: CON-01, CON-02, CON-04
- Depends on: S014 (Window, first part: name and crystal), S010 (`JsonArcanumStore`), S011 (`WorkerRunner`)
- Definition:
  - creates the adapters, the session, the use cases, the view model and the window, and connects them. No rules.
  - WSL: if the file `/dev/dxg` is there and `GALLIUM_DRIVER` is not set, it sets this variable to `d3d12` before Qt starts
  - the end: closes the window, calls finish() of the runner, and then ends all objects in the opposite sequence of their creation
- Tests:
  - [ ] one test with the real adapters and a window without a screen: type a name, press Enter, and the folder has a correct `arcanum.json`
- Done when:
  - [ ] the program starts, creates an arcanum and ends without a message, on Windows and in WSL

## Phase 2: Domain values

All values are immutable. If a step does not say something different, two values are equal when all their fields are equal.

### S016 Values `ShardId`, `SigilId`, `SeedId`
- Requirements: FR-01, FR-13, FR-15
- Depends on: S001 (Targets and checks on Windows)
- Definition:
  - three different types with the same form: 128 bits. A value of one type cannot be used as one of the others.
  - operations: from(text), text (36 small letters and digits, such as `0193a1b2-8d11-7f02-8c3a-1b2c3d4e5f60`), equal, a fixed sequence for sorting
  - errors: `NotAnId` for each other text. Capital letters are accepted and become small.
- Tests:
  - [ ] text and back gives an equal ID
  - [ ] a text with 35 characters gives `NotAnId`
  - [ ] a `ShardId` where a `SeedId` is necessary does not build

### S017 Value `ShardText`
- Requirements: FR-20, FR-21
- Depends on: S001 (Targets and checks on Windows)
- Definition:
  - text of a shard: UTF-8, 0 to 100,000 characters
  - from(text): the line ends CR LF and CR become LF. Control characters are removed, except LF and tab. All other white space stays.
  - operations: text, isEmpty
  - errors: `TextTooLong`, `NotUtf8`
- Tests:
  - [ ] "a\r\nb" becomes "a\nb"
  - [ ] the empty text is permitted
  - [ ] 100,001 characters give `TextTooLong`

### S018 Value `Colour`
- Requirements: FR-20, UD-69, UD-77
- Screens: UI-16
- Depends on: S001 (Targets and checks on Windows)
- Definition:
  - fields: red, green, blue, each 0 to 255
  - invariant: the largest of the three is at least 90. This is a brightness of 35 %, the darkest that is visible in the sky.
  - from(red, green, blue): gives the colour, and if it was too dark. A colour that is too dark is multiplied by 90 / largest, with rounding to the nearest number. Black becomes (90, 90, 90).
  - fromHex(text): with or without `#`, then six hexadecimal digits in any letter case. The same treatment of dark colours. Error: `NotAColour`
  - hex: `#` and six small digits
  - constant `clearGlass`: `#7f90b8`, the colour of a new shard
- Tests:
  - [ ] (45, 30, 0) becomes (90, 60, 0) and was too dark
  - [ ] (0, 0, 0) becomes (90, 90, 90) and was too dark
  - [ ] (90, 0, 0) stays and was not too dark
  - [ ] "3FA96B" gives `#3fa96b`; "#3fa96" gives `NotAColour`

### S019 Value `Position`
- Requirements: FR-10, FR-34
- Depends on: S001 (Targets and checks on Windows)
- Definition:
  - the middle of the glass of a shard in the space of its container. x goes to the right, y goes down. One unit is one pixel at zoom 1 in a window without scaling.
  - fields: x and y, whole numbers from −1,000,000 to 1,000,000
  - from(x, y) of decimal numbers: rounds to the nearest whole number. A value outside the limits becomes the limit. A value that is not a number is a bug of the caller.
  - operations: movedBy(dx, dy), distanceTo(other) as a decimal number
- Tests:
  - [ ] (1.5, −0.4) gives (2, 0)
  - [ ] 2,000,000 becomes 1,000,000
  - [ ] the distance from (0, 0) to (3, 4) is 5

### S020 Value `ImageName`
- Requirements: FR-20, FR-26
- Depends on: S001 (Targets and checks on Windows)
- Definition:
  - the name of a file in the folder `images` of the arcanum, without a path
  - limits: 1 to 255 bytes UTF-8, not one of `/ \ < > : " | ? *` and no control character, no point at the start, and the end `.png`, `.jpg`, `.jpeg` or `.webp` in any letter case
  - errors: `NotAnImageName`
- Tests:
  - [ ] `chart-1a2b3c4d.jpg` is correct
  - [ ] `../secret.png`, `a/b.png`, `.png` and `notes.pdf` give `NotAnImageName`

### S022 Value `Thread`
- Requirements: FR-03
- Depends on: S016 (`ShardId`)
- Definition:
  - fields: source and target, both `ShardId`
  - invariant: source and target are different
  - equal if both ends are equal. A thread from A to B is not equal to one from B to A.
  - errors: `SameShard`
- Tests:
  - [ ] source equal to target gives `SameShard`
  - [ ] A to B and B to A are different

### S023 Value `SeedOrigin`
- Requirements: FR-14, FR-17 acceptance 2, AS-54
- Depends on: S016 (`ShardId`), S003 (`Title`), S017 (`ShardText`), S018 (`Colour`), S020 (`ImageName`)
- Definition:
  - what a shard grew from (ADR 0004). Release 1 stores it and does not show it.
  - fields: seed (`SeedId`), shard in the seed (`ShardId`), and the values that the shard got: title, text, colour, image (can be empty), clue (on or off), revelation (on or off)
- Tests:
  - [ ] two origins with a different start text are not equal

### S024 Value `Shard`
- Requirements: FR-01, FR-02, FR-20, FR-34
- Depends on: S016 (`ShardId`), S003 (`Title`), S017 (`ShardText`), S018 (`Colour`), S020 (`ImageName`), S021 (`Marks`), S019 (`Position`), S023 (`SeedOrigin`)
- Definition:
  - fields: id (`ShardId`), title (`Title`), text (`ShardText`, empty at first), colour (`Colour`, `clearGlass` at first), image (`ImageName`, can be empty), marks (`Marks`), container (`ShardId`, can be empty: then the shard is outside of all containers), position (`Position`), origin (`SeedOrigin`, can be empty)
  - invariant: the container is not the shard itself
  - errors: `ContainsItself`
- Tests:
  - [ ] a shard with only an ID and a title has the values "at first" of this step
  - [ ] a shard with itself as the container gives `ContainsItself`

### S025 Value `Footprint`
- Requirements: FR-08, FR-28
- Depends on: S019 (`Position`)
- Definition:
  - the space that a crystal with its orbit and its name takes in the sky, in units, relative to its position
  - fields: halfWidth, above, below; whole numbers larger than 0. The rectangle goes from x − halfWidth to x + halfWidth and from y − above to y + below.
  - operations: overlaps(position, other footprint, other position, gap): true if the distance between the two rectangles is smaller than gap in both directions. With gap 0, rectangles that only touch do not overlap.
  - containsPoint(position, point); crossedBy(position, start point, end point): true if the straight line has a point inside the rectangle
- Tests:
  - [ ] two footprints of 50 at a distance of 100 do not overlap with gap 0, and overlap with gap 1
  - [ ] a line through a corner region crosses, and a line that passes 1 unit beside it does not

### S026 Values `Owner` and `Place`
- Requirements: FR-24, FR-32, FR-56
- Depends on: S016 (`ShardId`)
- Definition:
  - `Owner`: what shards belong to: a sigil (`SigilId`) or a seed (`SeedId`)
  - `Place`: what the game master sees at one time: the arcanum, or an owner with a container (`ShardId`, can be empty: then the space outside of all containers)
- Tests:
  - [ ] a sigil and a seed with the same 128 bits are different owners
  - [ ] the arcanum is not equal to any other place

### S027 Value `UnreadableReason`
- Requirements: FR-33
- Depends on: S001 (Targets and checks on Windows)
- Definition:
  - why a sigil cannot be opened: `NewerVersion`, `Damaged`, `FileMissing`, `NoPermission`
- Tests:
  - [ ] none: it has no behaviour. Tick this after the build.

## Phase 3: Domain rules

### S028 `Snapshot`: create and read
- Requirements: FR-02, FR-03, FR-56, AS-11
- Depends on: S024 (`Shard`), S022 (`Thread`)
- Definition:
  - all shards and threads of one sigil or one seed, as one immutable value (ADR 0002)
  - fields: shards in the sequence of their creation, threads in the sequence of their creation
  - invariants, with the error of from(shards, threads) and the ID that caused it:
    - each ID is there one time: `DuplicateShard`
    - each container is a shard of this snapshot: `ContainerMissing`
    - no shard is in itself, also not through other containers: `ContainsItself`
    - both ends of each thread are shards of this snapshot: `ThreadEndMissing`
    - no two equal threads: `DuplicateThread`
  - an empty snapshot is correct
  - operations:
    - shards, threads, shard(id): the shard or nothing
    - shardsIn(container or nothing): the shards directly in it, in sequence
    - allInside(id): all shards in it at each depth, without itself
    - isContainer(id): true if a shard is directly in it
    - pathTo(id): its containers, the outermost first, without itself
    - threadsFrom(id), threadsTo(id)
  - guarantee: a copy shares all shards with the original. Two snapshots with the same content that came from the same operation can be compared by identity in constant time.
  - limits: 300 shards and 400 threads: from takes less than 5 ms
- Tests:
  - [ ] each of the five errors, with the correct ID
  - [ ] A in B in C: allInside(C) is B and A; pathTo(A) is C, B
  - [ ] a loop of three containers gives `ContainsItself`
  - [ ] a thread from a shard to its own container is permitted

### S029 `Snapshot`: add and change a shard
- Requirements: FR-01, FR-07, FR-11, FR-16, FR-20, FR-34
- Depends on: S028 (`Snapshot`)
- Definition:
  - withShard(shard): adds it at the end. Errors: `DuplicateShard`, `ContainerMissing`
  - withChanged(id, change): `change` has only the new values: title, text, colour, image (a name, or "no image"), marks, position. All other values stay. Error: `ShardUnknown`
  - guarantees: all other shards are the same objects as before. If the change gives an equal shard, the result is the same snapshot by identity.
  - the container, the ID and the origin cannot be changed here
- Tests:
  - [ ] a new title changes only this shard; all others are identical objects
  - [ ] a change to the same colour gives the identical snapshot
  - [ ] "no image" removes the image
  - [ ] an unknown ID gives `ShardUnknown`

### S030 `Snapshot`: put shards in a container
- Requirements: FR-02, FR-34, AS-33
- Depends on: S028 (`Snapshot`)
- Definition:
  - withContainer(moves, container or nothing): `moves` is a list of shard ID and new position
  - a shard whose container is also in the list, directly or not, stays in its container and is not moved
  - threads do not change. The contents of a moved shard stay in it with their positions.
  - errors: `ShardUnknown`, `ContainerMissing`, and `WouldContainItself` with the shard and the container, if the container is one of the moved shards or is in one of them
- Tests:
  - [ ] "Butler" goes from "Manor" to "Docks" and is not in "Manor" any more
  - [ ] "Manor" into "Bloody letter", which is in "Manor", gives `WouldContainItself`
  - [ ] "Manor" and "Butler" in it, both in the list: "Butler" stays in "Manor"
  - [ ] a shard goes outside of all containers, and its thread to "Docks" is still there

### S031 `Snapshot`: delete shards
- Requirements: FR-01, FR-24 acceptance 1, AS-14
- Depends on: S028 (`Snapshot`)
- Definition:
  - without(ids): removes these shards, everything in them at each depth, and each thread with an end in a removed shard
  - result: the new snapshot, the removed shards and the number of removed threads
  - errors: `ShardUnknown`
- Tests:
  - [ ] "Manor" with "Butler" and "Bloody letter": three shards and all their threads are gone
  - [ ] a thread between two other shards stays
  - [ ] a container and a shard in it, both in the list: no error, and each one is counted one time

### S032 `Snapshot`: connect and disconnect
- Requirements: FR-03, FR-35
- Depends on: S028 (`Snapshot`)
- Definition:
  - withThread(thread): adds it at the end. Errors: `ThreadEndMissing`, `ThreadExists`
  - withoutThread(thread): removes it. Error: `ThreadUnknown`
- Tests:
  - [ ] "Butler" has threads to "Manor" and to "Docks" at the same time
  - [ ] the same thread again gives `ThreadExists`; the opposite direction is accepted
  - [ ] to remove a thread that is not there gives `ThreadUnknown`

### S033 Rule `checkClues`
- Requirements: FR-04, FR-05, FR-07, FR-12, FR-16, AS-03, AS-05, AS-06, AS-13
- Depends on: S028 (`Snapshot`)
- Definition:
  - constant: a revelation needs 3 clues
  - checkClues(snapshot): one `ClueCheck` for each shard with the mark revelation, in the sequence of the shards
  - `ClueCheck`: revelation (ID); clues: the IDs of all shards with the mark clue that have a thread to the revelation, each one time, in the sequence of the threads; found: how many of them have the mark found; missing: 3 − number of clues, and never less than 0
  - there is a warning if missing is larger than 0
  - only direct threads to the revelation count, not threads to a shard in it. Threads from the revelation to other shards do not count.
  - clueFor(snapshot, id): the revelations for which this shard is a clue. Empty if it does not have the mark clue.
- Tests:
  - [ ] "Docks" with two clues: 2 clues, 1 missing (FR-04, acceptance 1)
  - [ ] a thread from an ordinary shard does not count (acceptance 2)
  - [ ] a clue with threads to "Docks" and to "Warehouse" in it counts one time for each (acceptance 4)
  - [ ] four clues: 0 missing
  - [ ] an ordinary shard without clues has no `ClueCheck` (FR-05, acceptance 3)
  - [ ] one of three clues is found: found is 1

### S034 Rule `threadsAt`
- Requirements: FR-56, FR-57
- Depends on: S028 (`Snapshot`), S033 (`checkClues`)
- Definition:
  - threadsAt(snapshot, container or nothing): the threads that are visible while the game master sees this space
  - each end is one of two: `Here` with the shard in this space that is the end or that contains the end; or `Gate` with the far shard itself
  - not in the result: threads with no end in this space; threads with both ends in the same shard of this space; threads with the container itself as an end, because they are in its panel
  - a clue thread (source has the mark clue, target has the mark revelation) is an entry of its own
  - all other threads with the same two ends in the same direction are one entry
  - fields of an entry: from, to, isClue, foundClue (the source has the mark found), threads (the list of the real threads), sequence of the first one
- Tests:
  - [ ] "Butler" in "Manor" has a thread to "Docks": outside, it goes from `Here(Manor)` to `Here(Docks)`; in "Manor", from `Here(Butler)` to `Gate(Docks)`
  - [ ] two ordinary threads from two shards in "Manor" to "Docks" are one entry outside
  - [ ] two clues in "Manor" for "Docks" are two entries outside
  - [ ] a thread from "Butler" to "Manor" is not visible in "Manor" and not outside
  - [ ] in "Kitchen", which is in "Manor", a thread to "Manor" has a `Gate(Manor)`

### S035 Rule `copyOut`
- Requirements: FR-13, FR-80
- Depends on: S028 (`Snapshot`)
- Definition:
  - copyOut(snapshot, ids): a new snapshot with these shards, everything in them at each depth, and the threads that have both ends in this set
  - the shards of the list are outside of all containers in the result, except a shard whose container is also in the set
  - IDs, positions, marks and origins stay
  - errors: `ShardUnknown`, `NothingSelected` for an empty list
- Tests:
  - [ ] "Manor" with "Butler" and "Bloody letter": the thread between the two is in the result, the thread to "Docks" is not (FR-80, acceptance 1)
  - [ ] a shard from inside "Manor" is outside of all containers in the result

### S036 Rule `insertPart`
- Requirements: FR-14, FR-80, FR-81, AS-54
- Depends on: S035 (`copyOut`), S029 (`Snapshot`)
- Definition:
  - insertPart(snapshot, part, container or nothing, offset dx and dy, new IDs, keepFound): adds all shards and threads of `part`, which is a snapshot
  - `new IDs` has exactly one ID for each shard of the part, in sequence. A wrong number is a bug of the caller.
  - the outermost shards of the part go into the container, and their positions move by the offset. All others stay in their container with their positions.
  - if keepFound is off, no new shard has the mark found. The marks clue and revelation, and the origins, stay.
  - result: the new snapshot, and which old ID became which new ID
  - errors: `ContainerMissing`, `DuplicateShard`
- Tests:
  - [ ] a part with a container and a thread inside it gets new IDs at all places, also in the thread
  - [ ] keepFound off removes the mark, keepFound on keeps it
  - [ ] the offset moves only the outermost shards
  - [ ] the part itself does not change

### S037 Aggregate `Seed`
- Requirements: FR-13, FR-21, FR-32, AS-08, AS-36
- Depends on: S035 (`copyOut`), S003 (`Title`)
- Definition:
  - fields: id (`SeedId`), name (`Title`), contents (`Snapshot`)
  - invariants: contents has at least one shard: `SeedEmpty`. No shard in it has the mark found or an origin.
  - isSet: contents has more than one shard
  - if it is not a set, the title of its only shard is equal to the name of the seed
  - seedFrom(snapshot, ids, seed ID, name): copyOut, then without found and without origins, and moved so that the middle of the outermost shards is (0, 0)
  - withName(name): also changes the title of the only shard, if it is not a set
  - withContents(snapshot): removes found and origins. Error: `SeedEmpty`
  - replacedBy(new contents): keeps ID and name. If the old and the new contents have one shard each, the new shard gets the ID of the old one, so that release 2 can find the shards that grew from it.
- Tests:
  - [ ] a found shard becomes a seed without the mark found
  - [ ] two shards at (100, 0) and (300, 0) are at (−100, 0) and (100, 0) in the seed
  - [ ] a new name of a seed with one shard also changes the title of this shard; a set keeps the titles
  - [ ] contents without a shard give `SeedEmpty`
  - [ ] replacedBy with one shard on both sides keeps the shard ID

### S038 Rule `growSeed`
- Requirements: FR-14, FR-21, FR-17 acceptance 2, AS-08
- Depends on: S037 (`Seed`), S036 (`insertPart`), S023 (`SeedOrigin`)
- Definition:
  - growSeed(seed, name or nothing): a part (`Snapshot`) for insertPart. Each shard has the title, text, colour, image, clue and revelation of the seed, and a `SeedOrigin` with these values.
  - if the seed is not a set and there is a name, the shard gets this name. The origin keeps the title of the seed.
  - the seed does not change
- Tests:
  - [ ] the seed "Place" gives an orange shard with the start text, and the origin has the same values (FR-14, FR-21)
  - [ ] the name "Docks" is the title of the shard, and "Place" is the title in its origin
  - [ ] a set gives all its shards and threads with their own titles

### S039 Aggregate `Sigil`
- Requirements: FR-31, FR-33
- Depends on: S028 (`Snapshot`), S003 (`Title`), S019 (`Position`), S027 (`UnreadableReason`)
- Definition:
  - fields: id (`SigilId`), name (`Title`), position (`Position`, its place in the arcanum view), contents: a `Snapshot` or an `UnreadableReason`
  - operations: isReadable; withName(name); withPosition(position); withContents(snapshot)
  - error of withName and withContents: `SigilUnreadable`. The position of an unreadable sigil can change, because it is not in its file.
- Tests:
  - [ ] a new name keeps the identical contents
  - [ ] an unreadable sigil refuses a new name and new contents, and accepts a new position

### S040 `Arcanum`: sigils and seeds
- Requirements: FR-15, FR-31, FR-32, FR-33, FR-80
- Depends on: S005 (`Arcanum`), S039 (`Sigil`), S037 (`Seed`), S026 (`Owner`)
- Definition:
  - new fields: sigils and seeds, both in the sequence of their creation, both empty at first
  - invariants: each ID is there one time. No two seeds have the same name. Two sigils can have the same name.
  - operations; each gives a new arcanum that shares all other parts:
    - withSigil(sigil): adds or replaces the one with the same ID
    - withoutSigil(id). Error: `OwnerUnknown`
    - withSeed(seed): adds or replaces the one with the same ID. Error: `SeedNameTaken` with the ID of the other seed
    - withoutSeed(id). Error: `OwnerUnknown`
    - contentsOf(owner): the `Snapshot`. Errors: `OwnerUnknown`, `SigilUnreadable` with the reason
    - withContents(owner, snapshot). Errors: the same, and `SeedEmpty`
  - usedColours: all colours of the shards of all sigils, the most frequent first; for equal numbers, the one that occurs first
  - there is no limit for the number of sigils
- Tests:
  - [ ] 101 sigils are possible, and each one can be read (FR-15)
  - [ ] a second seed "Place" gives `SeedNameTaken`
  - [ ] withContents of one sigil keeps all others identical
  - [ ] contentsOf an unreadable sigil gives its reason

### S041 Rule `footprintOf`
- Requirements: FR-08, FR-28, UD-99, UD-103
- Depends on: S025 (`Footprint`), S003 (`Title`), S174 (`ShardKind`)
- Definition:
  - sizes of the crystals in units, which `sky` and the window also use. This is the only place with these numbers.

    | Kind | Height | Half width of the glass | Half width of the orbit | Half height of the orbit | Middle of the orbit below the middle of the glass |
    |---|---|---|---|---|---|
    | `shard` | 235 | 42 | – | – | – |
    | `clue` | 190 | 82 | – | – | – |
    | `revelation` | 262 | 68 | 89 | 18 | 43 |
    | `container` | 272 | 99 | 117 | 23 | 61 |

  - glassOf(kind): height and half width of the glass
  - orbitOf(kind): the three numbers of the orbit. Only for `revelation` and `container`; for the others, it is a bug of the caller.
  - footprintOf(marks, isContainer, title): the kind comes from kindOf. halfWidth is the largest of the glass, the orbit (only with the mark revelation) and half of the name, plus 34. The name is 9.5 units for each character, with a maximum of 180. above is half of the height plus 36. below is half of the height plus 60. All values are rounded up.
  - a sigil in the arcanum is a container without marks
- Tests:
  - [ ] a shard "Bob": halfWidth 76, above 154, below 178
  - [ ] a clue "Wet boots": halfWidth 116, above 131, below 155
  - [ ] a revelation with 40 characters: halfWidth 124, above 167, below 191
  - [ ] a container "Docks": halfWidth 133; with the mark revelation, 151
  - [ ] a clue that is also a revelation has the values of a revelation

### S042 Rule `findFreePlace`
- Requirements: FR-01, FR-02, FR-14, FR-80
- Depends on: S041 (`footprintOf`)
- Definition:
  - findFreePlace(near, footprint, occupied): `occupied` is a list of positions with footprints. The result is the first place without an overlap (gap 12), in this sequence: near itself, then rings 1, 2, 3 and so on. Ring r has 6 + 4r places with the same angle between them, starting at the angle r (in radians), 46r units away in x and 40r units away in y.
  - if no place is free in 200 rings, the result is to the right of all occupied footprints, at the height of near
  - the same input always gives the same result
- Tests:
  - [ ] without occupied footprints, the result is near
  - [ ] with one shard at near, the result does not overlap it and is less than 500 units away
  - [ ] with 300 shards in a grid without space between them, the result overlaps none

### S043 Rule `countCrossings`
- Requirements: FR-28
- Depends on: S041 (`footprintOf`)
- Definition:
  - input: items (position, footprint) and links (pairs of items). Each link is a straight line between two positions.
  - result: the number of pairs of links that cross and have no item in common, plus the number of pairs of a link and an item that is not its end, where the line crosses the footprint
  - two links on the same line that share more than one point count as a crossing
- Tests:
  - [ ] the two diagonals of a square: 1
  - [ ] two links with one item in common: 0
  - [ ] a link that goes through a third item: 1

### S044 Rule `layoutTree`
- Requirements: FR-28
- Depends on: S043 (`countCrossings`)
- Definition:
  - input: the footprints of 1 to 300 items, and links that connect all of them without a loop. The direction of the links has no meaning.
  - result: a position for each item. countCrossings is 0, and no two footprints overlap with a gap of 24.
  - the way: the item with the smallest largest distance to all others is the middle. All others are around it on rings, each branch in a sector of its own that is not wider than 180°. The size of a sector follows the footprints in it. Then the rule checks the result. If it is not correct, all distances become 1.25 times larger, and it checks again. This always ends, because the footprints become small compared to the distances.
  - the same input always gives the same result
  - limits: less than 20 ms for 50 items, less than 200 ms for 300 items
- Tests:
  - [ ] one item is at (0, 0)
  - [ ] a star with 19 ends, a chain of 20, and a tree with 3 branches at each item: 0 crossings, no overlap
  - [ ] 200 random trees with 2 to 50 items and random footprints: 0 crossings, no overlap
  - [ ] the limits for the time

### S045 Rule `layoutConnected`
- Requirements: FR-28
- Depends on: S044 (`layoutTree`)
- Definition:
  - input: the footprints of 1 to 300 items, and links that connect all of them, also with loops
  - without a loop, the result is the one of layoutTree
  - with a loop: layoutTree for a tree that uses the links of a breadth-first search from the middle. Then the sequence of the branches at each item changes, and the change stays only if countCrossings becomes smaller. It ends when no change helps, or after 2,000 tries.
  - guarantees: no two footprints overlap with a gap of 24. The result is not worse than the start. The same input gives the same result.
  - limits: less than 50 ms for 50 items and 60 links, less than 300 ms for 300 items and 400 links
- Tests:
  - [ ] a square with four items and four links: 0 crossings
  - [ ] 100 random graphs: no overlap, and not more crossings than at the start
  - [ ] the limits for the time

### S046 Rule `arrange`
- Requirements: FR-08, FR-28. Later: FR-09, FR-74, which only add more fixed items
- Depends on: S045 (`layoutConnected`), S042 (`findFreePlace`)
- Definition:
  - input: moving items (key, position, footprint), fixed items (position, footprint), links between moving items
  - result: a new position for each moving item
  - the way: each connected group gets its layout from layoutConnected. The groups become blocks. The blocks go into rows, the largest first, so that the total is approximately 16 wide for 9 high, with 60 units between two blocks. Items without a link are one block, a grid in the sequence of their old positions from top left to bottom right. The middle of the total goes to the middle of the old positions.
  - with fixed items: if the total overlaps a fixed footprint, it goes to the nearest place without an overlap, in the sequence of the rings of findFreePlace
  - guarantees: no footprint overlaps another one with a gap of 12. If the links have no loop and there are no fixed items, countCrossings is 0. Nothing is random.
  - limits: less than 100 ms for 50 items, less than 500 ms for 300 items
- Tests:
  - [ ] ten shards at the same position: no overlap (FR-08, acceptance 1)
  - [ ] 20 shards with threads without a loop: 0 crossings (FR-28)
  - [ ] three moving items among 20 fixed ones: no overlap, and the fixed ones are not in the result
  - [ ] two times the same input gives the same result
  - [ ] the limits for the time

## Phase 4: Ports

Each port has a fake that works in memory. The contract tests run for the fake here, and for the real adapter in phase 6.

### S047 Port `IdSource`
- Requirements: FR-01, FR-13, FR-31
- Depends on: S016 (`ShardId`)
- Definition:
  - operations: newShardId, newSigilId, newSeedId, and newShardIds(number)
  - guarantee: no ID occurs two times, also not after a restart of the app
  - fake: counts up from 1, thus tests know each ID before
- Tests (contract tests):
  - [ ] 10,000 IDs are all different

### S048 Port `Clock`
- Requirements: FR-23, QR-02
- Depends on: S001 (Targets and checks on Windows)
- Definition:
  - steadyNow(): a time that only goes forward, in milliseconds, for differences
  - wallNow(): date and time in UTC, in seconds, for messages and files
  - fake: stands still until the test moves it
- Tests (contract tests):
  - [ ] a second call of steadyNow is never smaller than the first

### S049 Port `ArcanumStore`: sigils and seeds
- Requirements: FR-23, FR-26, FR-31, FR-33, QR-02
- Depends on: S006 (`ArcanumStore`), S040 (`Arcanum`)
- Definition:
  - load(folder) now also gives all sigils and seeds. A sigil that cannot be read is in the arcanum with its name, its position and its `UnreadableReason`. It is not an error of load.
  - load also gives lastWrite: the time (UTC) of the newest file of the arcanum
  - saveIndex(folder, arcanum): name, seeds, and the ID, name and position of each sigil, also of the unreadable ones
  - saveSigil(folder, id, snapshot)
  - deleteSigil(folder, id): no error if it is not there
  - errors of these three: `FolderMissing`, `DiskFull`, `NotWritable`, `WriteFailed`
  - guarantee: after a sudden stop during a save, load gives the old or the new state of this part, and never a mixture
  - guarantee: nothing except saveSigil with its ID writes the data of a sigil, thus the data of an unreadable one stays the same
- Tests (contract tests):
  - [ ] an arcanum with two sigils, a seed, threads, all marks, an image name and an origin is equal after save and load
  - [ ] a sigil in the index without data is `FileMissing`, and the others are readable
  - [ ] saveIndex with an unreadable sigil keeps it, with its reason after load
  - [ ] after deleteSigil and saveIndex, it is not there

### S050 Port `ImageStore`
- Requirements: FR-20, FR-26, FR-59
- Depends on: S020 (`ImageName`)
- Definition:
  - add(folder, source): `source` is the path of a file, or the bytes of an image from the clipboard. Copies it into the arcanum and gives the `ImageName`.
  - the name: the name of the source without its end, with the replacements of `FolderName`, cut to 60 characters, then `-`, the first 8 hexadecimal digits of the SHA-256 of the bytes, and the end that agrees with the real format. Bytes without a name get `image`.
  - the same bytes with the same name are stored one time
  - permitted: PNG, JPEG and WebP, a maximum of 100 MB, and a maximum of 16,384 pixels for each side
  - errors: `NotAnImage`, `ImageTooLarge`, `SourceNotReadable`, `FolderMissing`, `DiskFull`, `NotWritable`, `WriteFailed`
  - names(folder): all images that are there
  - copyAll(from folder, to folder): errors as for add
  - pathOf(folder, name): where the window reads it
  - guarantee: after an error, there is no new file. The store never deletes an image.
- Tests (contract tests):
  - [ ] a PNG file is there after add, with the same bytes
  - [ ] the same file two times gives the same name, and one entry in names
  - [ ] a text file with the name `x.png` gives `NotAnImage`
  - [ ] a JPEG with the name `x.png` gets the end `.jpg`

### S051 Port `TextMatcher`
- Requirements: FR-27
- Depends on: S001 (Targets and checks on Windows)
- Definition:
  - find(text, searched): the first place in `text` that agrees with `searched`, as the start and the length in bytes of `text`, or nothing. Capital and small letters are equal for all letters of Unicode. Letters with and without an accent are different.
  - the empty search text agrees with nothing
  - fake: the same for ASCII letters only
- Tests (contract tests):
  - [ ] "WET boots" is in "Two wet boots." at 4, length 9
  - [ ] "xyz" is not in "wet boots"
- Tests (only for the real adapter):
  - [ ] "ŁÓDŹ" is in "stara łódź"

### S052 Port `UserSettings`
- Requirements: UI-01, UI-05, UI-07, UD-43, UD-45
- Depends on: S026 (`Place`)
- Definition:
  - settings of this user on this computer. They are not a part of an arcanum.
  - fields:
    - recentArcana: a maximum of 10, the last used first; each has the folder, the name and the last `Place`
    - panelVisible: on at first
    - motionPaused: off at first
    - window: position, size and "fills the screen"; can be empty
  - load(): the settings. If they are missing or damaged, the values at first.
  - save(settings): an error has no effect on the app and goes to the log
- Tests (contract tests):
  - [ ] load after save gives equal settings
  - [ ] load without a save gives the values at first

### S053 Port `ArcanumLock`
- Requirements: R-10, "Rules for these messages" in section 5 of ui-design.md
- Depends on: S048 (`Clock`)
- Definition:
  - prevents two open apps from writing to the same arcanum
  - take(folder): `Taken`, or `HeldBy` with the name of the computer and the system (Windows or Linux)
  - `Taken` has the field leftBehind: on if it replaced a lock of the same computer, system and folder. The app that made this lock did not end normally.
  - a lock of the same computer and the same system holds if it names the same folder and its program still runs. Each other lock holds if it was renewed in the last 30 seconds.
  - a lock that does not hold is replaced
  - if the folder cannot be written, the result is `Taken`, because the app then cannot write there at all
  - renew(): the app calls it every 10 seconds. release(): removes the lock.
  - the fake lets a test say which other app holds a lock
- Tests (contract tests):
  - [ ] the first take gives `Taken`, a second app gets `HeldBy`
  - [ ] after release, the second app gets `Taken`, and leftBehind is off
  - [ ] a lock of a different system that was not renewed for 31 seconds is replaced

### S054 Value `StepInfo`
- Requirements: FR-24, FR-58
- Depends on: S026 (`Place`), S003 (`Title`)
- Definition:
  - what a change was, as data. The window makes the sentence from it (S106).
  - fields:
    - kind: one of `ShardsAdded`, `ShardsDeleted`, `ShardRenamed`, `TextChanged`, `ColourChanged`, `MarkSet`, `MarkRemoved`, `ImageSet`, `ImageRemoved`, `ShardsMoved`, `ShardsPutIn`, `ThreadAdded`, `ThreadDeleted`, `ShardsArranged`, `ShardsPasted`, `SigilAdded`, `SigilRenamed`, `SigilCopied`, `SigilsMoved`, `SigilsArranged`, `SeedAdded`, `SeedReplaced`, `SeedRenamed`, `SeedDeleted`
    - place: the `Place` where the change is visible
    - names: the titles of a maximum of 3 changed things; count: how many there are
    - inside: how many shards in them are concerned too
    - otherName: the container, the target of the thread, or the old name; can be empty
    - mark: only for `MarkSet` and `MarkRemoved`
- Tests:
  - [ ] five names give the first 3 and the count 5

### S055 Value `SaveState`
- Requirements: FR-23, "Something went wrong" in section 5 of ui-design.md
- Depends on: S001 (Targets and checks on Windows)
- Definition:
  - one of three cases:
    - `Saved`: everything is on the disk
    - `Waiting`: there are changes, and the app writes them soon or is writing them now
    - `NotSaved`: the last write failed. Fields: since (UTC, the time of the oldest change that is not on the disk), problem (`DiskFull`, `FolderMissing`, `NotWritable` or `WriteFailed`), folder
- Tests:
  - [ ] two `NotSaved` with a different problem are not equal

## Phase 5: Use cases

The first five steps are the services that the use cases share. Then each step is the interface of a use case and its interactor, tested with the fakes of its ports.

### S056 Service `EventBus`
- Requirements: FR-05, FR-23, FR-24, FR-58. Later: FR-65
- Depends on: S054 (`StepInfo`), S055 (`SaveState`), S026 (`Owner`)
- Definition:
  - brings each event from its sender to all its receivers (ADR 0009). The sender does not know the receivers.
  - the events, a fixed list:
    - `ArcanumOpened`: no fields
    - `ArcanumClosed`: no fields
    - `ArcanumChanged`: owners whose contents changed; listChanged: true if names, positions, seeds or the number of sigils changed; info (`StepInfo`; empty if the change is not in the history); cause: `Edit`, `Undo` or `Redo`
    - `SaveStateChanged`: the new `SaveState`
  - subscribe(kind of event, receiver): gives a `Subscription`. One event can have any number of receivers, and one object can subscribe to any number of kinds.
  - `Subscription`: can be moved, but not copied. When it is destroyed, its receiver gets no more events.
  - publish(event): calls all receivers of this kind, in the sequence of their subscriptions, and returns after the last one. Without a receiver, nothing occurs.
  - guarantees: each receiver gets each event exactly one time. The bus keeps no event: who subscribes later does not get the earlier ones.
  - used only on the application thread. The sender has its new state before it publishes.
  - bugs of the caller that the bus finds, and that end the program: to publish, to subscribe or to end a subscription while an event is on its way to the receivers
  - a receiver does not change the arcanum. A change would publish, thus the bus finds this too.
  - not a port, and no fake: all tests use the real bus. Helper for tests `RecordingReceiver`: subscribes to all events and keeps them in sequence.
- Tests:
  - [ ] one event with three receivers: each one gets it one time, in the sequence of the subscriptions
  - [ ] a receiver of `SaveStateChanged` does not get `ArcanumChanged`
  - [ ] after the end of one of two subscriptions, only the other receiver gets the next event
  - [ ] an event without a receiver does nothing, and a later receiver does not get it
  - [ ] to publish in a receiver ends the program with a message

### S057 Service `History`
- Requirements: FR-10, FR-24, FR-58
- Depends on: S040 (`Arcanum`), S054 (`StepInfo`)
- Definition:
  - the steps since the arcanum was opened. One step: before (`Arcanum`), after (`Arcanum`), info (`StepInfo`), group (a number, can be empty)
  - add(step): puts it at the end and removes all steps that were undone. If the step has the same group as the last step, and nothing was undone after that one, both become one step: before of the first, after and info of the second. If before and after are then equal, the step disappears, also if they are not the same object. Parts that are the same object are not compared, thus only what changed costs time.
  - undo(): the last step that is not undone, or nothing. redo(): the last undone step, or nothing.
  - forget(sigil ID): removes this sigil from before and after of all steps. A step that then changes nothing disappears.
  - canUndo, canRedo
  - there is no limit for the number of steps
- Tests:
  - [ ] 200 steps, 200 times undo: the arcanum is identical to the first one (FR-24, acceptance 3)
  - [ ] undo, then a new step: redo gives nothing
  - [ ] ten steps with the same group are one step; a step without a group between them ends the group
  - [ ] two steps with the same group, and the second one brings the old text back as a new object: both are gone, and undo gives the step before them
  - [ ] a cut from "Harbour" and a paste in "Shipwreck" is one step. After forget("Shipwreck"), undo still brings the shard back in "Harbour".
  - [ ] a step that concerned only the forgotten sigil is gone

### S058 `ArcanumSession`: changes and clipboard
- Requirements: FR-23, FR-24, FR-58, FR-80
- Depends on: S008 (`ArcanumSession`), S057 (`History`), S056 (`EventBus`)
- Definition:
  - new fields: history, clipboard, images (the names of all images in the folder), changeCount (how many times the current arcanum changed since opening)
  - open(folder, arcanum, images): starts with an empty history and an empty clipboard, and publishes `ArcanumOpened`
  - change(info, group or nothing, new arcanum): makes it the current one, adds a step to the history, counts, and publishes `ArcanumChanged` with the cause `Edit`. If the new arcanum is identical to the current one, nothing occurs and the result is "unchanged".
  - undo(), redo(): makes before or after of the step the current arcanum, counts, and publishes `ArcanumChanged` with the info of the step and the cause `Undo` or `Redo`. Result: the info, or nothing if there is no step.
  - replaceWithoutHistory(new arcanum, forgotten sigil): for the deletion of a sigil. Calls forget of the history, counts, and publishes `ArcanumChanged` with the cause `Edit` and without info.
  - clipboard: empty, or `Copied` (a part as `Snapshot`), or `Cut` (owner and shard IDs), or `CopiedSigil` (ID)
  - the owners in `ArcanumChanged` are those whose contents are not identical before and after
  - close(): empties all fields and publishes `ArcanumClosed`
- Tests:
  - [ ] a change is current, is in the history, and is published one time with the correct owner
  - [ ] an unchanged arcanum gives no step and no event
  - [ ] undo and redo publish the cause and the place of the step
  - [ ] a receiver that reads the session gets the new arcanum
  - [ ] after open, undo gives nothing (FR-24, acceptance 4)

### S059 Service `AutoSave`
- Requirements: FR-23, QR-02, "Something went wrong" in section 5 of ui-design.md
- Depends on: S058 (`ArcanumSession`), S049 (`ArcanumStore`), S007 (`BackgroundRunner`), S048 (`Clock`), S055 (`SaveState`), S056 (`EventBus`)
- Definition:
  - writes the current arcanum without a command. It knows the arcanum that is on the disk: after ArcanumSession open, this is the opened one, and after each complete write, the written one.
  - tick(): the entry point calls it every 500 ms. If the current arcanum is not identical to the one on the disk, no write is running, and the oldest unsaved change is 1.5 seconds old, it starts a write.
  - one write is one work of `BackgroundRunner`, with immutable values: saveSigil for each sigil whose contents are not identical to the ones on the disk, then saveIndex if anything else is different, then deleteSigil for each one that is not there any more
  - after a failure: the state is `NotSaved`, and what was not written stays unsaved. The next try is 5 seconds later, or at once with tryNow().
  - unsavedChanges: the number of changes since the last complete write
  - saveAll(done): writes at once what is missing, and gives `Saved` or the problem
  - receives `ArcanumOpened` (the opened arcanum is the one on the disk, and the state is `Saved`), `ArcanumChanged` (notes the time, if everything was on the disk before) and `ArcanumClosed` (forgets everything)
  - state: `SaveState`; each new state is published as `SaveStateChanged`. A receiver does not publish, thus a state that is new because of an event is published by the next tick.
  - guarantee: a change is on the disk at most 5 seconds after it occurred, if one write takes less than 2 seconds
- Tests:
  - [ ] a change is written at the first tick after 1.5 seconds, and only its sigil is written
  - [ ] ten changes in 1 second make one write
  - [ ] the first tick after a change publishes `Waiting`, one time
  - [ ] a change during a write is written by the next one
  - [ ] `DiskFull`: the state has the time of the oldest change, and a new try occurs after 5 seconds. After a success, the state is `Saved`.
  - [ ] undo after a write is also written
  - [ ] a deleted sigil: saveIndex comes before deleteSigil

### S060 Rule for views `MissingClues`
- Requirements: FR-05
- Depends on: S033 (`checkClues`), S040 (`Arcanum`)
- Definition:
  - missingClues(snapshot): for each revelation with a warning: ID, title, number of clues, missing, and the place where it is (its container, or nothing). The one that needs the most clues comes first; for equal numbers, the sequence of the shards.
- Tests:
  - [ ] "Bob is the killer" in "Manor" with two clues: missing 1, container "Manor" (FR-05, acceptance 4)

### S061 Use case `OpenArcanum`: lock, images and last place
- Requirements: FR-26, FR-31, FR-33, QR-01, QR-03, UD-45, R-10
- Screens: UI-07, UI-05
- Depends on: S173 (`OpenArcanum`), S058 (`ArcanumSession`), S049 (`ArcanumStore`), S053 (`ArcanumLock`), S050 (`ImageStore`), S052 (`UserSettings`), S007 (`BackgroundRunner`), S059 (`AutoSave`)
- Definition:
  - input stays
  - new result: last `Place` in this arcanum, or the arcanum itself as the place if the last one is not there any more, and suddenStop: the time of the last write if the lock was left behind, else empty. The name and the sigils come from `GetArcanum`.
  - new error: `HeldBy` with the computer and the system. The errors of S173 stay.
  - the sequence: take the lock, load, read the names of the images, open the session. All work with files is one work of `BackgroundRunner`.
  - the arcanum becomes the first one in recentArcana. A new entry has the arcanum itself as the last place.
  - guarantees: after an error, the session is as before, the lock is released, and recentArcana has no new entry. A file in an older format is not written before the first change.
  - if a different arcanum is open, the caller closes it first
- Tests:
  - [ ] an arcanum with a damaged sigil opens: in the session, this sigil has its name and its reason, and the other one is complete (FR-33, acceptance 2)
  - [ ] the last place is a shard that is not there any more: the place is its sigil, if this one is there
  - [ ] `HeldBy` leaves the session closed
  - [ ] a lock that was left behind: suddenStop has the time of the last write
  - [ ] the folder is the first one in recentArcana, and only one time in the list
  - [ ] after a success, a second app gets `HeldBy` for this folder
  - [ ] after an error, there is no lock and no new entry in recentArcana

### S063 Use case `ListRecentArcana`
- Requirements: FR-31, UI-05, UI-07
- Depends on: S052 (`UserSettings`)
- Definition:
  - result: for each entry the folder and the name, the last used first, and which one is open now
  - errors: none
- Tests:
  - [ ] two arcana with the same name and different folders are two entries
  - [ ] without settings, the list is empty

### S064 Use case `SaveInAnotherFolder`
- Requirements: FR-23, "Something went wrong" in section 5 of ui-design.md
- Depends on: S059 (`AutoSave`), S050 (`ImageStore`), S053 (`ArcanumLock`), S061 (`OpenArcanum`)
- Definition:
  - input: a new folder, `done`. For the case that the old folder cannot be written.
  - the sequence: create in the new folder, save all readable sigils and the index, copy all images that can be read, take the lock there, release the old one. The session then uses the new folder. The history stays.
  - unreadable sigils: their files are copied without a change if they can be read
  - result: the number of images and sigils that could not be copied
  - errors: `AlreadyAnArcanum`, `NotWritable`, `DiskFull`, `WriteFailed`. After an error, the session keeps the old folder.
- Tests:
  - [ ] after a success, the next change is written only in the new folder
  - [ ] after `DiskFull`, the session keeps the old folder and the state stays `NotSaved`

### S065 Use case `CloseArcanum`
- Requirements: FR-23, QR-02
- Screens: UI-10
- Depends on: S059 (`AutoSave`), S053 (`ArcanumLock`)
- Definition:
  - input: loseUnsaved (on or off), `done`
  - calls saveAll. Then it releases the lock and closes the session.
  - error: `WouldLoseChanges` with their number and the problem, if saveAll fails and loseUnsaved is off. The arcanum stays open.
- Tests:
  - [ ] a change just before the end is on the disk after it
  - [ ] with `DiskFull` and three changes: `WouldLoseChanges` with 3, and the arcanum is open
  - [ ] with loseUnsaved on, the arcanum closes

### S066 Use case `CreateSigil`
- Requirements: FR-15, FR-31
- Screens: UI-04, UI-05
- Depends on: S058 (`ArcanumSession`), S047 (`IdSource`), S042 (`findFreePlace`)
- Definition:
  - input: name (text), position (can be empty)
  - without a position: a free place near the middle of all sigils
  - result: the new ID. The sigil has no shards.
  - errors: `TitleEmpty`, `TitleTooLong`, `NotUtf8`
  - history: `SigilAdded`. Undo removes the empty sigil.
- Tests:
  - [ ] "Harbour" is there and empty (FR-31, acceptance 1)
  - [ ] with 100 sigils, one more is created (FR-15)
  - [ ] without a position, it does not overlap another one

### S067 Use case `RenameSigil`
- Requirements: FR-31
- Screens: UI-05
- Depends on: S058 (`ArcanumSession`)
- Definition:
  - input: ID, name (text)
  - errors: `OwnerUnknown`, `SigilUnreadable`, `TitleEmpty`, `TitleTooLong`, `NotUtf8`
  - history: `SigilRenamed` with the old name. An equal name changes nothing.
- Tests:
  - [ ] the new name is there, and undo gives the old one

### S068 Use case `DeleteSigil`
- Requirements: FR-24 acceptance 2, FR-31, AS-56
- Screens: UI-10
- Depends on: S058 (`ArcanumSession`)
- Definition:
  - input: ID. The question before it is the work of the window.
  - errors: `OwnerUnknown`, `SigilUnreadable`
  - uses replaceWithoutHistory: undo does not bring it back. If the clipboard is a cut from it, the clipboard is empty after that.
  - `ArcanumChanged`: listChanged is on, and info is empty
- Tests:
  - [ ] after the deletion and undo, the sigil is not there (FR-24, acceptance 2)
  - [ ] undo cancels the last change of a different sigil

### S069 Use case `CopySigil`
- Requirements: FR-81 acceptance 1
- Screens: UI-04, UI-05
- Depends on: S058 (`ArcanumSession`), S047 (`IdSource`), S042 (`findFreePlace`)
- Definition:
  - input: ID, position (can be empty: then a free place next to the original)
  - result: the ID of the copy. It has the same name, shards and threads, and no shard has the mark found.
  - the shards keep their IDs, because an ID is unique only in one sigil
  - errors: `OwnerUnknown`, `SigilUnreadable`
  - history: `SigilCopied`
- Tests:
  - [ ] 34 shards, three found: the copy has 34 shards and none is found; the original is identical to before
  - [ ] a change in the copy does not change the original

### S070 Use case `MoveSigils`
- Requirements: FR-34, UI-05
- Depends on: S058 (`ArcanumSession`)
- Definition:
  - input: list of ID and new position, group (can be empty)
  - permitted for unreadable sigils too
  - errors: `OwnerUnknown`. Then nothing moves.
  - history: `SigilsMoved`
- Tests:
  - [ ] a shattered sigil moves, and its data is not written (FR-33)

### S071 Use case `ArrangeSigils`
- Requirements: FR-08, UI-04
- Depends on: S058 (`ArcanumSession`), S046 (`arrange`), S041 (`footprintOf`)
- Definition:
  - input: IDs; an empty list means all
  - the others are fixed. There are no links.
  - result: how many moved
  - errors: `OwnerUnknown`, `NothingToArrange` if there is no sigil
  - history: `SigilsArranged`
- Tests:
  - [ ] five sigils at one place do not overlap after it, and undo gives the old positions

### S072 Use case `AddShard`
- Requirements: FR-01, FR-02, FR-03, FR-16, AS-08
- Screens: UI-01, UI-04, UI-09
- Depends on: S058 (`ArcanumSession`), S047 (`IdSource`), S042 (`findFreePlace`), S041 (`footprintOf`), S029 (`Snapshot`), S032 (`Snapshot`)
- Definition:
  - input: owner, container (can be empty), name (text), position (can be empty), near (a position, for the case without a position; at first (0, 0)), clue (on or off), connect: nothing, `From` a shard, or `To` a shard
  - the shard has the colour `clearGlass`, no text and no other marks. For a clue, the colour is `#cf7c2a`.
  - `From` A makes a thread from A to the new shard. `To` A makes one from the new shard to A.
  - with a position, the shard goes exactly there. Without one, it goes to a free place near `near`.
  - result: the new ID
  - errors: `OwnerUnknown`, `SigilUnreadable`, `ContainerMissing`, `ShardUnknown` for connect, `TitleEmpty`, `TitleTooLong`, `NotUtf8`
  - history: one step `ShardsAdded`, also with the thread
- Tests:
  - [ ] "Docks" is in the sigil (FR-01)
  - [ ] a clue `To` "Docks" with two clues: "Docks" has 3 of 3 (FR-05, acceptance 2), and one undo removes the shard and the thread
  - [ ] without a position, it does not overlap the shard at `near`
  - [ ] an empty name gives `TitleEmpty`, and there is no step

### S073 Use case `UseSeed`
- Requirements: FR-14, FR-21
- Screens: UI-04
- Depends on: S058 (`ArcanumSession`), S047 (`IdSource`), S038 (`growSeed`), S036 (`insertPart`), S042 (`findFreePlace`)
- Definition:
  - input: owner, container (can be empty), seed ID, name (text; empty for a set), position (can be empty), near
  - a set keeps the distances between its shards. Without a position, the first free place for the rectangle around the full set.
  - result: the IDs of the new outermost shards
  - errors: `OwnerUnknown`, `SigilUnreadable`, `ContainerMissing`, `SeedUnknown`, `TitleEmpty` (not for a set), `TitleTooLong`, `NotUtf8`
  - history: `ShardsAdded`
- Tests:
  - [ ] the seed "Place" gives an orange shard, and the seed is identical to before (FR-14)
  - [ ] the start text is in the new shard (FR-21)
  - [ ] a set of three shards and two threads gives three shards and two threads with new IDs

### S074 Use case `RenameShard`
- Requirements: FR-01, FR-20
- Screens: UI-01, UI-02
- Depends on: S058 (`ArcanumSession`), S029 (`Snapshot`)
- Definition:
  - input: owner, shard ID, name (text), group (can be empty)
  - in a seed that is not a set, it also changes the name of the seed
  - errors: `OwnerUnknown`, `SigilUnreadable`, `ShardUnknown`, `TitleEmpty`, `TitleTooLong`, `NotUtf8`, `SeedNameTaken`
  - history: `ShardRenamed` with the old name
- Tests:
  - [ ] the new name is there; undo gives the old one
  - [ ] the same name makes no step

### S075 Use case `WriteShardText`
- Requirements: FR-20, FR-23, FR-24, QR-02
- Screens: UI-01, UI-02
- Depends on: S058 (`ArcanumSession`), S029 (`Snapshot`)
- Definition:
  - input: owner, shard ID, text, group
  - the window calls it while the person writes, thus the text is saved in time. All calls with the same group are one step for undo.
  - errors: `OwnerUnknown`, `SigilUnreadable`, `ShardUnknown`, `TextTooLong`, `NotUtf8`
  - history: `TextChanged`
- Tests:
  - [ ] 50 calls with one group: one undo gives the text from before
  - [ ] a second group is a second step

### S076 Use case `ColourShards`
- Requirements: FR-20
- Screens: UI-09, UI-16
- Depends on: S058 (`ArcanumSession`), S029 (`Snapshot`), S018 (`Colour`)
- Definition:
  - input: owner, shard IDs, colour, group (can be empty)
  - errors: `OwnerUnknown`, `SigilUnreadable`, `ShardUnknown`, `NothingSelected`. Then nothing changes.
  - history: `ColourChanged`
- Tests:
  - [ ] three shards have the colour after one step
  - [ ] 30 calls with one group, as from the colour wheel, are one step

### S077 Use case `MarkShards`
- Requirements: FR-07, FR-11, FR-12, FR-16
- Screens: UI-01, UI-02, UI-09
- Depends on: S058 (`ArcanumSession`), S029 (`Snapshot`), S033 (`checkClues`)
- Definition:
  - input: owner, shard IDs, mark, on or off
  - result: for each revelation whose clue count or number of found clues changed: title, number of clues, found, missing
  - errors: `OwnerUnknown`, `SigilUnreadable`, `ShardUnknown`, `NothingSelected`, and `NoFoundInSeed` for the mark found in a seed
  - only the marks change. The kind of the shard can change with them (S174), and thus the size of its crystal. No position changes, also if two crystals touch then (UD-106).
  - history: `MarkSet` or `MarkRemoved`. Shards that already have the value do not count; if none is left, there is no step.
- Tests:
  - [ ] "Bloody letter" as a clue: "Docks" goes from 1 to 2 clues (FR-16)
  - [ ] found: the result says that "Docks" has 3 clues and 1 found (FR-12)
  - [ ] without the mark revelation, "Manor" has no clue count (FR-07)
  - [ ] "Bloody letter" as a revelation: all positions in the sigil are the same as before

### S078 Use case `SetShardImage`
- Requirements: FR-20, FR-26
- Screens: UI-02, UI-09
- Depends on: S058 (`ArcanumSession`), S029 (`Snapshot`), S050 (`ImageStore`), S007 (`BackgroundRunner`)
- Definition:
  - input: owner, shard ID, source (a path, the bytes from the clipboard, or "no image"), `done`
  - `ImageStore` add runs in a work of `BackgroundRunner`. After that, the shard gets the name. If the shard is not there any more, the result is `ShardUnknown`.
  - errors: `OwnerUnknown`, `SigilUnreadable`, `ShardUnknown`, `NotAnImage`, `ImageTooLarge`, `SourceNotReadable`, `FolderMissing`, `DiskFull`, `NotWritable`, `WriteFailed`
  - history: `ImageSet` or `ImageRemoved`. The file stays in the folder.
- Tests:
  - [ ] the shard has the image, and the session knows the new name
  - [ ] `NotAnImage`: the shard is identical to before
  - [ ] changes of the game master during the copy stay

### S079 Use case `MoveShards`
- Requirements: FR-10, FR-34
- Screens: UI-01
- Depends on: S058 (`ArcanumSession`), S029 (`Snapshot`)
- Definition:
  - input: owner, list of shard ID and new position, group (can be empty)
  - shards can overlap after it, because the game master decides
  - errors: `OwnerUnknown`, `SigilUnreadable`, `ShardUnknown`. Then nothing moves.
  - history: `ShardsMoved`
- Tests:
  - [ ] "Manor" moves; "Butler" in it has the same position in "Manor" as before, and all threads are there (FR-34)

### S080 Use case `PutShards`
- Requirements: FR-02
- Screens: UI-01
- Depends on: S058 (`ArcanumSession`), S030 (`Snapshot`), S042 (`findFreePlace`), S041 (`footprintOf`)
- Definition:
  - input: owner, shard IDs, container (empty: outside of all containers), position (can be empty)
  - with a position, the first shard goes there, and the others keep their distance to it. Without one, each shard gets a free place near the middle of the shards that are there.
  - errors: `OwnerUnknown`, `SigilUnreadable`, `ShardUnknown`, `NothingSelected`, `WouldContainItself` with the titles of the shard and the container
  - with its first shard, a shard becomes a `container`, and with its last one it stops being one (S174, UD-23). Its crystal changes its size, but it keeps its position, and no other shard moves (UD-106).
  - history: `ShardsPutIn` with the name of the container or the sigil, and the place where the shards are now
- Tests:
  - [ ] the three acceptance examples of FR-02
  - [ ] two shards without a position do not overlap in the container
  - [ ] the first shard in "Manor": the position of "Manor" and of all shards near it is the same as before

### S081 Use case `DeleteShards`
- Requirements: FR-01, FR-24 acceptance 1, AS-14
- Screens: UI-01, UI-09
- Depends on: S058 (`ArcanumSession`), S031 (`Snapshot`)
- Definition:
  - input: owner, shard IDs
  - result: names, how many of the selected shards, and how many shards in them
  - errors: `OwnerUnknown`, `SigilUnreadable`, `ShardUnknown`, `NothingSelected`, `SeedEmpty` if it is the last shard of a seed
  - history: `ShardsDeleted` with `inside`
- Tests:
  - [ ] "Manor" with 9 shards in it: the result has 1 and 9; undo brings back all shards and threads (FR-24, acceptance 1)

### S082 Use case `ConnectShards`
- Requirements: FR-03, FR-04, FR-05
- Screens: UI-01
- Depends on: S058 (`ArcanumSession`), S032 (`Snapshot`), S033 (`checkClues`)
- Definition:
  - input: owner, source IDs (one or more), target ID
  - result: the number of new threads, the revelation with its new clue count (if the target is one), and the sources without the mark clue if the target is a revelation
  - a thread that is already there does not count. If all are there, the error is `ThreadExists`.
  - errors: `OwnerUnknown`, `SigilUnreadable`, `ShardUnknown`, `NothingSelected`, `SameShard`, `ThreadExists`
  - history: `ThreadAdded`
- Tests:
  - [ ] FR-03, both acceptance examples
  - [ ] "Butler", an ordinary shard, to "Docks": the thread is there, 2 of 3 clues, and the result names "Butler" (FR-04, acceptance 2)
  - [ ] the same thread again gives `ThreadExists` and no step (FR-04, acceptance 3)

### S083 Use case `DisconnectShards`
- Requirements: FR-35
- Screens: UI-01, UI-09
- Depends on: S058 (`ArcanumSession`), S032 (`Snapshot`), S033 (`checkClues`)
- Definition:
  - input: owner, threads (one or more, because one line in the sky can stand for more)
  - result: the revelations whose clue count changed
  - errors: `OwnerUnknown`, `SigilUnreadable`, `ThreadUnknown`. Then nothing changes.
  - history: `ThreadDeleted`
- Tests:
  - [ ] "Docks" goes from 3 to 2 clues and has a warning (FR-35)

### S084 Use case `ArrangeShards`
- Requirements: FR-08, FR-10, FR-28, UD-49
- Screens: UI-01
- Depends on: S058 (`ArcanumSession`), S046 (`arrange`), S041 (`footprintOf`), S034 (`threadsAt`)
- Definition:
  - input: owner, container (can be empty), shard IDs; an empty list means all shards directly in this space
  - moving: these shards. Fixed: all other shards directly in this space. Links: the entries of threadsAt with both ends `Here` and both ends moving.
  - shards in other shards do not move
  - result: how many moved
  - errors: `OwnerUnknown`, `SigilUnreadable`, `ShardUnknown`, `NothingToArrange`
  - history: `ShardsArranged`
- Tests:
  - [ ] FR-08, acceptance 1 and 3
  - [ ] undo gives each shard its old position (FR-10)
  - [ ] 20 shards with threads without a loop: 0 crossings (FR-28)

### S085 Use case `TakeShards`
- Requirements: FR-80
- Screens: UI-01, UI-09
- Depends on: S058 (`ArcanumSession`), S035 (`copyOut`)
- Definition:
  - input: owner, shard IDs, how: `Copy` or `Cut`
  - copy: the clipboard gets the shards as they are now. Later changes have no effect on it.
  - cut: the clipboard gets only the IDs. The shards stay where they are until they are pasted, thus nothing can be lost.
  - second operation: forgetCut(), for Escape
  - a third form for the arcanum: `CopiedSigil` with an ID
  - no step in the history, and no change of the arcanum
  - errors: `OwnerUnknown`, `SigilUnreadable`, `ShardUnknown`, `NothingSelected`
- Tests:
  - [ ] copy, change the original, paste: the pasted shard is as at the time of the copy
  - [ ] after a cut, the arcanum is identical to before

### S086 Use case `PasteShards`
- Requirements: FR-02, FR-80, AS-11, AS-54
- Screens: UI-01, UI-04
- Depends on: S085 (`TakeShards`), S036 (`insertPart`), S030 (`Snapshot`), S031 (`Snapshot`), S047 (`IdSource`), S042 (`findFreePlace`)
- Definition:
  - input: owner, container (can be empty), position (can be empty: then a free place near the middle)
  - the first outermost shard goes to the position, and the others keep their distance to it
  - after `Copy`: insertPart with new IDs and without the mark found. The clipboard stays.
  - after `Cut`, the same owner: like PutShards; IDs, marks and threads stay
  - after `Cut`, a different owner: insertPart with new IDs. The marks stay, also found, except in a seed. The shards and their threads to other shards are removed from the old owner. All is one step.
  - after a paste of a cut, the clipboard is empty. Cut shards that are not there any more are left out.
  - result: the new outermost shards, the number of lost threads, and the name of the old sigil
  - errors: `OwnerUnknown`, `SigilUnreadable`, `ContainerMissing`, `NothingToPaste`, `WouldContainItself`, `SeedEmpty` if a seed would lose its last shard
  - history: `ShardsPasted`, or `ShardsPutIn` for a cut
- Tests:
  - [ ] the three acceptance examples of FR-80
  - [ ] two pastes of one copy give two copies with different IDs
  - [ ] one undo after a cut to a different sigil brings the shard and its thread back
  - [ ] a copy of a shard from the seed "Place" has the same origin (AS-54)

### S087 Use case `SaveAsSeed`
- Requirements: FR-13
- Screens: UI-04, UI-09
- Depends on: S058 (`ArcanumSession`), S037 (`Seed`), S047 (`IdSource`)
- Definition:
  - input: owner, shard IDs, name (text), ifTaken: `Refuse` or `Replace`
  - result: the ID of the seed
  - errors: `OwnerUnknown`, `SigilUnreadable`, `ShardUnknown`, `NothingSelected`, `TitleEmpty`, `TitleTooLong`, `NotUtf8`, `SeedNameTaken` with ifTaken `Refuse`
  - the shards in the sigil do not change
  - history: `SeedAdded` or `SeedReplaced`, with the place of the shards
- Tests:
  - [ ] the orange shard is the seed "Place" in the list (FR-13)
  - [ ] a taken name gives `SeedNameTaken`; with `Replace`, the seed keeps its ID

### S088 Use case `AddSeed`
- Requirements: FR-13, FR-32
- Screens: UI-06
- Depends on: S058 (`ArcanumSession`), S037 (`Seed`), S047 (`IdSource`)
- Definition:
  - input: name (text)
  - the seed has one shard with this name, the colour `clearGlass`, no text and no marks
  - result: the ID of the seed and of its shard
  - errors: `TitleEmpty`, `TitleTooLong`, `NotUtf8`, `SeedNameTaken`
  - history: `SeedAdded`
- Tests:
  - [ ] "Person" is in the list and is not a set

### S089 Use case `RenameSeed`
- Requirements: FR-32
- Screens: UI-06
- Depends on: S058 (`ArcanumSession`), S037 (`Seed`)
- Definition:
  - input: seed ID, name (text), group (can be empty)
  - errors: `SeedUnknown`, `TitleEmpty`, `TitleTooLong`, `NotUtf8`, `SeedNameTaken`
  - history: `SeedRenamed` with the old name
- Tests:
  - [ ] the name of another seed gives `SeedNameTaken`, and nothing changes

### S090 Use case `DeleteSeed`
- Requirements: FR-32
- Screens: UI-06
- Depends on: S058 (`ArcanumSession`)
- Definition:
  - input: seed ID
  - errors: `SeedUnknown`
  - shards that grew from it do not change
  - history: `SeedDeleted`
- Tests:
  - [ ] the list does not have "Place", the shard is identical to before, and undo brings the seed back (FR-32)

### S091 Use case `UndoRedo`
- Requirements: FR-10, FR-24, FR-58
- Depends on: S058 (`ArcanumSession`)
- Definition:
  - operations: undo(), redo(), canUndo, canRedo
  - result: `StepInfo` with the place where the change is visible. If this place is not there any more after the operation, the place is its container, or else the sigil, or else the arcanum.
  - errors: `NothingToUndo`, `NothingToRedo`
- Tests:
  - [ ] add "Butler", undo, redo: "Butler" is there (FR-58)
  - [ ] undo of a shard in a new container that the undo removes: the place is outside this container

### S092 Use case `GetArcanum`: sigils, seeds and clipboard
- Requirements: FR-05, FR-31, FR-33
- Screens: UI-04, UI-05, UI-06, UI-09, UI-16
- Depends on: S172 (`GetArcanum`), S058 (`ArcanumSession`), S060 (`MissingClues`), S174 (`ShardKind`)
- Definition:
  - new in the result: sigils with ID, name, position, number of shards, missing clues or `UnreadableReason`; seeds with ID, name, colour, clue, revelation, isSet, kind (kindOf for the shard of the seed; a set is a `container`), the numbers of shards and threads and the titles of the shards; usedColours (a maximum of 12); clipboard (empty, shards, or a sigil)
  - name, folder, errors and guarantee stay
- Tests:
  - [ ] "Harbour" needs one more clue for "Docks"
  - [ ] a damaged sigil has its name and its reason, and no numbers

### S093 Use case `GetPlace`
- Requirements: FR-04, FR-05, FR-07, FR-11, FR-12, FR-29, FR-56, FR-57
- Screens: UI-01
- Depends on: S058 (`ArcanumSession`), S034 (`threadsAt`), S033 (`checkClues`), S060 (`MissingClues`), S174 (`ShardKind`)
- Definition:
  - input: a `Place` that is not the arcanum
  - result:
    - path: from the arcanum to this place, with ID and name
    - shards directly in it, in sequence: ID, title, colour, marks, kind (kindOf), position, isContainer, has an image, first line of the text, clue check (for a revelation, with the titles of the clues and if each one is found), clueFor (titles)
    - threads: the entries of threadsAt
    - gates: for each far shard: ID, title, colour, marks, kind, isContainer, and the name of the place where it is
    - missing clues of the full sigil; empty for a seed
  - errors: `OwnerUnknown`, `SigilUnreadable`, `ShardUnknown` if the container is not there
  - limits: less than 10 ms for 300 shards and 400 threads
- Tests:
  - [ ] "Bloody letter" in "Manor" with a thread to "Docks" outside: the gate has "Docks" and "Harbour" (FR-57)
  - [ ] "Docks" has 2 clues, 1 missing, and the titles of its clues
  - [ ] "Docks" is a revelation with a shard in it: its kind is `container`, and it also has its clue check
  - [ ] the limit for the time

### S094 Use case `GetShard`
- Requirements: FR-04, FR-12, FR-20
- Screens: UI-01 (panel), UI-02
- Depends on: S058 (`ArcanumSession`), S033 (`checkClues`), S174 (`ShardKind`)
- Definition:
  - input: owner, shard ID
  - result: all of the shard: title, text, colour, marks, kind (kindOf), image name and if the file is there, clue check with ID, title and found of each clue, clueFor with ID and title, linked: ID and title of all other shards with a thread from or to it (each one time), threads from and to it for "Delete a thread", isContainer, number of shards in it, the place where it is
  - errors: `OwnerUnknown`, `SigilUnreadable`, `ShardUnknown`
- Tests:
  - [ ] title, text, colour and image of "Butler" (FR-20)
  - [ ] an image that is not in the folder is marked as missing
  - [ ] a clue is not in `linked` a second time

### S095 Use case `SearchShards`
- Requirements: FR-27
- Screens: UI-03
- Depends on: S058 (`ArcanumSession`), S051 (`TextMatcher`), S174 (`ShardKind`)
- Definition:
  - input: sigil ID, search text
  - white space at the start and the end of the search text is removed. The empty text gives no search.
  - looks at the title and the text of all shards at each depth
  - result: shards with the text in the title first, then those with it only in the text; both in the sequence of the shards. For each: ID, title, kind (kindOf), colour, found, place, the names of its containers. If only the text agrees: the sentence with the first agreement, cut to 160 characters around it.
  - also: for each container, how many results are in it at each depth
  - errors: `OwnerUnknown`, `SigilUnreadable`
  - limits: less than 20 ms for 300 shards with 85 words each
- Tests:
  - [ ] the acceptance examples 1, 2 and 4 of FR-27
  - [ ] a shard with the word in the title comes before one with it in the text
  - [ ] the limit for the time

### S096 Use case `SearchSigils`
- Requirements: FR-15, UI-05
- Depends on: S058 (`ArcanumSession`), S051 (`TextMatcher`)
- Definition:
  - input: search text, treated as in SearchShards: without white space at the ends; the empty text gives no search
  - result: ID and name of each sigil whose name agrees, also of the unreadable ones
- Tests:
  - [ ] "mill" finds "The old mill" among 100 sigils

### S097 Use case `RememberView`
- Requirements: UD-43, UD-45
- Depends on: S052 (`UserSettings`), S058 (`ArcanumSession`)
- Definition:
  - operations: rememberPlace(place): in the entry of the open arcanum; rememberPanel(visible); rememberMotion(paused); rememberWindow(position, size, fills the screen); read(): all of them
  - each operation saves the settings, at most one time in 2 seconds, and at the end of the app
- Tests:
  - [ ] the place is there again after a new start of the services with the same settings
  - [ ] two arcana have two places

## Phase 6: Adapters

### S098 Adapter `UuidV7Source`
- Requirements: FR-01
- Depends on: S047 (`IdSource`)
- Definition:
  - UUID version 7 (RFC 9562): 48 bits of the time in milliseconds, then random bits from the operating system. The IDs of one run become larger in the sequence of their creation.
- Tests:
  - [ ] the contract tests of `IdSource`
  - [ ] version and variant bits are correct, and 1,000 IDs in one millisecond are in sequence

### S099 Adapter `SystemClock`
- Requirements: FR-23
- Depends on: S048 (`Clock`)
- Definition:
  - the clocks of the operating system for both operations
- Tests:
  - [ ] the contract tests of `Clock`

### S100 Adapter `JsonArcanumStore`: sigils and seeds
- Requirements: FR-26, FR-31, FR-33, QR-01, QR-02, QR-03
- Depends on: S010 (`JsonArcanumStore`), S049 (`ArcanumStore`)
- Definition:
  - `arcanum.json`, format 1:

    ```json
    {
      "schemaVersion": 1,
      "name": "Drowned Coast",
      "sigils": [ { "id": "…", "name": "Harbour", "x": -430, "y": -150 } ],
      "seeds": [ { "id": "…", "name": "Place", "shards": [ ], "threads": [ ] } ]
    }
    ```

  - `sigils/<id>.json`, format 1:

    ```json
    {
      "schemaVersion": 1,
      "id": "…",
      "shards": [
        {
          "id": "…", "title": "Bloody letter", "text": "…", "colour": "#cf7c2a",
          "x": 12, "y": -40,
          "in": "…", "image": "letter-1a2b3c4d.jpg",
          "clue": true, "revelation": true, "found": true,
          "seed": { "id": "…", "shard": "…", "title": "Clue", "text": "", "colour": "#cf7c2a",
                    "image": "…", "clue": true, "revelation": true }
        }
      ],
      "threads": [ { "from": "…", "to": "…" } ]
    }
    ```

  - these fields are left out when they are empty or off: `in`, `image`, `clue`, `revelation`, `found`, `seed`. All others are always there.
  - a sigil is `Damaged` if its JSON is not correct, if a value breaks a rule of the domain, or if the ID in the file is not the one in the name. A number above 1 is `NewerVersion`. The other reasons are `FileMissing` and `NoPermission`.
  - if a value in `arcanum.json` breaks a rule, the result is `ArcanumDamaged`
  - reading goes through a list of conversions, one for each old format. It is empty now.
  - each write as in S010: temporary file, replace
  - files in the folder that the app does not know are ignored and never changed
- Tests:
  - [ ] all contract tests of `ArcanumStore`
  - [ ] the example folder `arcanum-v1` in the repository opens with all shards, threads and marks. It stays in the repository for ever (QR-03).
  - [ ] a sigil with `schemaVersion` 2 is `NewerVersion`, and has the same bytes after a change of a different sigil (FR-33, acceptance 1)
  - [ ] one damaged file of two: the other one opens (FR-33, acceptance 2)
  - [ ] a thread to a missing shard is `Damaged`
  - [ ] a program that is stopped during 100 writes: after each stop, the file has the old or the new state
  - [ ] a folder that was written on Windows opens on Ubuntu, and the other way (FR-26)
  - [ ] 300 shards, 400 threads: read in less than 100 ms, write in less than 200 ms on the computer of the client

### S101 Adapter `FileImageStore`
- Requirements: FR-20, FR-26
- Depends on: S050 (`ImageStore`)
- Definition:
  - uses the image reader of Qt to find the real format and the size, and never the end of the name
  - reads only the head of the file for this check, thus a wrong file cannot fill the memory
  - writes with a temporary file and a replacement
- Tests:
  - [ ] all contract tests of `ImageStore`
  - [ ] a PNG with a side of 20,000 pixels gives `ImageTooLarge`
  - [ ] a PNG that is cut in the middle gives `NotAnImage`

### S102 Adapter `QtTextMatcher`
- Requirements: FR-27
- Depends on: S051 (`TextMatcher`)
- Definition:
  - uses the Unicode rules of Qt for large and small letters, and gives the place in the bytes of the original text
- Tests:
  - [ ] all tests of `TextMatcher`, also those only for the real adapter

### S103 Adapter `JsonUserSettings`
- Requirements: UI-01, UI-05, UD-45
- Depends on: S052 (`UserSettings`)
- Definition:
  - file `settings.json` in `%APPDATA%\Arcaneum` on Windows, and in `$XDG_CONFIG_HOME/arcaneum` or `~/.config/arcaneum` on Ubuntu, with `schemaVersion` 1
  - a damaged file is renamed to `settings.damaged.json`, and the app starts with the values at first
- Tests:
  - [ ] the contract tests of `UserSettings`
  - [ ] a damaged file gives the values at first

### S104 Adapter `FileArcanumLock`
- Requirements: R-10
- Depends on: S053 (`ArcanumLock`)
- Definition:
  - file `.arcaneum-lock.json` in the folder of the arcanum: ID of the running app, computer, system, process number, folder, time of the last renewal in UTC
  - take creates the file only if it is not there. To replace an old lock: write a temporary file, replace, wait 200 ms, and read it again. If a different app is in it, the result is `HeldBy`.
  - release removes the file only if it is the one of this app
- Tests:
  - [ ] the contract tests of `ArcanumLock`
  - [ ] a lock of a program that does not run any more, on the same computer and system, is replaced at once
  - [ ] a copy of the folder with a lock file in it opens on the same computer at once, because the folder in the lock is different (FR-26, acceptance 2)
- Done when:
  - [ ] an app in WSL gets `HeldBy` for a folder that is open on Windows, and the other way

### S105 Adapter `FileLog`
- Requirements: FR-33, architecture.md section 9
- Depends on: S001 (Targets and checks on Windows)
- Definition:
  - a log file `arcaneum.log` in `%LOCALAPPDATA%\Arcaneum` or `$XDG_STATE_HOME/arcaneum` (at first `~/.local/state/arcaneum`), a maximum of 2 MB, with two older files. The adapter does not know Qt.
  - levels: error, warning, info. The executable also sends the messages of Qt there.
  - never in the log: titles and texts of shards, and search texts. Permitted: IDs, paths, numbers, errors.
- Tests:
  - [ ] a line has the time in UTC, the level and the text
  - [ ] after 2 MB, a new file starts, and the third old file is removed

## Phase 7: Entry points

The entry point of release 1 is the window. Its view models translate between QML and the use cases. They contain no rules: what is permitted, counted or stored comes from a use case. Each test uses fakes of the use case interfaces and needs no screen. The first operation, `createArcanum`, is in S014.

### S106 Texts `Sentences`
- Requirements: FR-24, FR-33, FR-58, rule 4 of the flows and "Rules for these messages" in ui-design.md
- Depends on: S054 (`StepInfo`), S055 (`SaveState`), all use cases of phase 5
- Definition:
  - makes each sentence that the window shows about a change or an error. The only place with these sentences, all in English.
  - names: one is "Butler", two are "Butler and Cook", three are "Butler, Cook and Docks", more are "5 shards". With contents: "Manor and the 9 shards in it".
  - done(info) and undone(info); redone is the same as done, and if there is no sentence for done: "Done again."

    | Kind | done | undone, after "Undone: " |
    |---|---|---|
    | `ShardsAdded` | – | "Docks is not there any more." |
    | `ShardsDeleted` | "Manor and the 9 shards in it are deleted." | "Manor and the 9 shards in it are back." |
    | `ShardRenamed` | – | "the name is 'Butler' again." |
    | `TextChanged` | – | "the text of Butler is as before." |
    | `ColourChanged` | – | "Butler has its old colour." |
    | `MarkSet`, `MarkRemoved` | – | "Butler is not a clue any more.", "Butler is a clue again."; in the same way for revelation and found |
    | `ImageSet`, `ImageRemoved` | – | "Butler has its old image.", "Butler has no image again." |
    | `ShardsMoved` | – | "Butler is at the old place." |
    | `ShardsPutIn` | "Butler is now in Manor." | "Butler is at the old place." |
    | `ThreadAdded` | – | "the thread to Docks is gone." |
    | `ThreadDeleted` | "The thread to Docks is deleted." | "the thread to Docks is back." |
    | `ShardsArranged` | "12 shards are arranged." | "the shards are at the old places." |
    | `ShardsPasted` | "Manor is copied." | "the copy of Manor is gone." |
    | `SigilAdded` | – | "Harbour is not there any more." |
    | `SigilRenamed` | – | "the name is 'Harbour' again." |
    | `SigilCopied` | "Harbour is copied. No shard in the copy is found." | "the copy of Harbour is gone." |
    | `SigilsMoved` | – | "Harbour is at the old place." |
    | `SigilsArranged` | "5 sigils are arranged." | "the sigils are at the old places." |
    | `SeedAdded`, `SeedReplaced` | "The seed 'Place' is saved." | "the seed 'Place' is gone.", "the seed 'Place' is as before." |
    | `SeedRenamed` | – | "the name is 'Place' again." |
    | `SeedDeleted` | "The seed 'Place' is deleted. Shards that grew from it stay." | "the seed 'Place' is back." |

  - after `MarkShards` with found: "Docks: 2 of 3 clues found". After `ConnectShards` with a source that is not a clue: "Butler is not a clue, so it does not count for Docks." After a paste that loses threads: "Butler is now in Shipwreck. 1 thread to Harbour is gone."
  - errors: the sentences of the tables "Wrong turn" and "Something went wrong" in ui-design.md
  - ui-design.md has no text for these cases. The client accepted these texts on 2026-12-28 for now, thus they can change later:

    | Error | Text | Actions |
    |---|---|---|
    | `ArcanumDamaged` | "The file of this arcanum is damaged, so Arcaneum cannot open it. The file was not changed." | "Show folder", "Open another arcanum" |
    | `ArcanumNewer` | "A later version of Arcaneum saved this arcanum, so this version cannot open it. Install the later version. The file was not changed." | "Open another arcanum" |
    | `HeldBy` | "This arcanum is open in another Arcaneum: DESKTOP-1, Linux. Close it there first." | "Try again", "Open another arcanum" |
    | `NotReadable` | "Arcaneum cannot read in D:\Games\Drowned Coast." | "Try again", "Open another arcanum" |
    | sigil `FileMissing` | "The file of 'Shipwreck' is not in the folder of the arcanum. The other sigils work." | "Show folder" |
    | sigil `NoPermission` | "Arcaneum cannot read the file of 'Shipwreck'. The other sigils work." | "Show folder" |
    | `ImageTooLarge` | "'map.png' is too large. The limit is 100 MB, and 16,384 pixels for each side." | – |
    | `SourceNotReadable` | "Arcaneum cannot read 'map.png'." | – |
    | `TextTooLong` | "The text is too long. The limit is 100,000 letters." | – |
    | `NoFoundInSeed` | "A seed cannot be found. Only a shard can." | – |
    | `TitleTooLong` | "The name is too long. The limit is 200 letters." | – |
    | `SeedEmpty` | "A seed needs one shard, so this one stays." | – |
    | `WriteFailed` | "Not saved since 21:40. Arcaneum cannot write the file. It tries again by itself." | "Try now", "Save in another folder" |
    | `NothingToUndo`, `NothingToRedo` | "There is nothing to undo.", "There is nothing to redo." | – |
    | `NothingToPaste` | "There is nothing to paste." | – |
    | `NothingToArrange` | "There is nothing to arrange." | – |
    | `DiskFull`, `FolderMissing`, `NotWritable`, `WriteFailed` while an image is added | "'map.png' is not added. The disk D: is full. Free some space.", and in the same way "The folder of the arcanum is not there." and "Arcaneum cannot write in the folder of the arcanum." for the last two | – |
    | `DiskFull` while an arcanum is created | "The disk D: is full. Free some space, or select another folder.", at the field for the folder. `WriteFailed` has the same text as `NotWritable` there. | – |

  - `TitleEmpty`: "Type a name." at the field, as in UI-08. With a rename, the old name stays.
  - no message: `NothingSelected`, `SameShard` and `ThreadExists`. Nothing changes, and for `ThreadExists` the existing thread shines (`ConnectModel`).
  - errors that the window cannot cause, such as `ShardUnknown` or `NotUtf8`: "This was not possible. Nothing changed.", and a line in the log
- Tests:
  - [ ] one test for each row of the first table, with one name and with five names
  - [ ] each error of each use case has a sentence, except the three without a message

### S107 View model `StatusModel`
- Requirements: FR-23, FR-24, FR-58
- Screens: "Bottom middle" of all screens
- Depends on: S106 (`Sentences`), S091 (`UndoRedo`), S059 (`AutoSave`), S056 (`EventBus`)
- Definition:
  - receives `ArcanumChanged` (makes the line from the info and the cause, and reads canUndo and canRedo again; without info, there is no line), `SaveStateChanged` (notSaved), and `ArcanumOpened` and `ArcanumClosed` (line and notSaved are empty)
  - it does not pass events on. Each view model subscribes to what it needs.
  - properties: line (text), action (none, "Undo", "Redo", "Mark as clue", and others of ui-design.md), notSaved (text with the local time, or empty), canUndo, canRedo
  - commands: undo, redo, doAction, dismiss, tryNow, saveInAnotherFolder(folder)
  - beforeUndo(function): another view model gives a function that runs at each undo and redo, before `UndoRedo` is called. The function can change the arcanum. If it fails, nothing is undone or redone. There can be any number of functions.
  - after undo and redo, it gives the place of the change, so that the window goes there first
  - the line disappears with the next action of the person. notSaved stays until the state is `Saved`.
- Tests:
  - [ ] after a deletion, the line has the sentence and "Undo"; after undo, it has "Undone: …" and "Redo"
  - [ ] `NotSaved` stays when the line disappears, and goes away with `Saved`
  - [ ] undo and redo run the given functions first; if one fails, `UndoRedo` is not called

### S108 View model `Navigation`
- Requirements: FR-05, FR-56, UD-45
- Screens: UI-01, UI-05
- Depends on: S026 (`Place`), S093 (`GetPlace`), S097 (`RememberView`), S056 (`EventBus`)
- Definition:
  - properties: current place, path (ID and name for each step), selected shard after a step out
  - commands: enter(shard), goOut, goTo(place), goToShard(owner, shard): the space with this shard, and the shard is selected; back: the place before the last goTo or goToShard (Alt+Left)
  - after goOut, the shard or sigil that was left is selected
  - receives `ArcanumChanged`: if the current place is not there any more, it goes to the next one outside. Receives `ArcanumClosed`: there is no place and nothing to go back to.
  - each new place goes to RememberView. A place in a seed does not.
- Tests:
  - [ ] enter "Manor", goOut: the place is "Harbour", and "Manor" is selected (FR-56)
  - [ ] goToShard("Bob is the killer") goes to "Manor" and does not enter the shard (FR-05, acceptance 4)
  - [ ] back after a search goes to the place before it

### S109 View model `PlaceModel`
- Requirements: FR-04, FR-05, FR-11, FR-12, FR-29, FR-56, FR-57
- Screens: UI-01
- Depends on: S108 (`Navigation`), S107 (`StatusModel`), S093 (`GetPlace`), S056 (`EventBus`)
- Definition:
  - lists for QML: shards, threads, gates, missing clues of the current place, from GetPlace. After a change, only the entries that are different change, so that the focus and the running movements stay.
  - receives `ArcanumChanged` (reads the place again if its owner is in the event or listChanged is on) and `ArcanumClosed` (all lists and the selection are empty). It subscribes after `Navigation`, so that the place is already the new one.
  - texts below the names: "Clue for Docks", "2 of 3 clues, 1 more needed", "3 clues, 2 found", and "in Harbour" for gates
  - selection: a list of shard IDs, or one thread, or nothing. Commands: select, add to the selection, selectAll, selectNext(direction), clear. selectNext goes to the nearest shard in this direction.
  - one sentence for a screen reader for each shard, in this sequence: name, found, number of shards in it, clue, revelation. For example "Docks, found, holds 3 shards, clue, revelation". It needs both marks, because the form of the gem shows only one kind.
- Tests:
  - [ ] a new text of one shard changes one entry, and the selection stays
  - [ ] selectNext to the right from the left one of two shards selects the right one
  - [ ] the sentence for a found clue with one shard in it is "Kitchen, found, holds 1 shard, clue"
  - [ ] a deleted shard is not in the selection any more
  - [ ] undo removes the container that the person is in: the lists show the place outside

### S110 View model `AddModel`
- Requirements: FR-01, FR-03, FR-05, FR-14
- Screens: UI-01, UI-04
- Depends on: S109 (`PlaceModel`), S072 (`AddShard`), S073 (`UseSeed`), S066 (`CreateSigil`), S092 (`GetArcanum`)
- Definition:
  - state: nothing, or a pale crystal with: position, what it becomes (shard, clue, seed, sigil), its `ShardKind`, container, what it will be connected with, and the text for the empty field ("Name", "Name of person", "Name of the clue for Docks")
  - the pale crystal already has the kind that it will have: `clue` for a clue, the kind of the seed for a seed, `container` for a sigil, and else `shard`
  - commands: addAt(position), addInside(shard), addLinked(shard), addClue(revelation), addFromSeed(seed, position), addAtFreePlace; accept(name), cancel
  - accept with an empty name is cancel. Only accept calls a use case. A seed that is a set needs no name and is used at once.
  - addLinked: the thread goes from the shard to the new one. addClue: the new shard is a clue, and the thread goes to the revelation. The new crystal is 330 units to the side of the old one that is nearer to the middle, and 60 units lower, at a free place.
  - addClue for the shard whose space the person is in goes out first
- Tests:
  - [ ] addAt, accept("Docks") calls AddShard one time with the position
  - [ ] cancel calls no use case
  - [ ] addClue for "Docks" calls AddShard with clue and `To` "Docks"
  - [ ] the pale crystal of addClue has the kind `clue`

### S111 View model `EditModel`
- Requirements: FR-01, FR-02, FR-07, FR-08, FR-11, FR-16, FR-34
- Screens: UI-01, UI-02, UI-09
- Depends on: S109 (`PlaceModel`), S074 (`RenameShard`), S077 (`MarkShards`), S079 (`MoveShards`), S080 (`PutShards`), S081 (`DeleteShards`), S084 (`ArrangeShards`), S076 (`ColourShards`)
- Definition:
  - commands for the selection: rename, toggle(mark), moveBy(dx, dy), putInto(shard), putOutTo(step of the path), remove, arrange, colour(colour)
  - toggle sets the mark for all if one of them does not have it, and else removes it from all
  - after each command, the result or the error goes to `StatusModel`
- Tests:
  - [ ] each command calls its use case with the selection
  - [ ] toggle(found) with one of two found: both are found

### S112 View model `ConnectModel`
- Requirements: FR-03, FR-35
- Screens: UI-01, UI-09
- Depends on: S109 (`PlaceModel`), S082 (`ConnectShards`), S083 (`DisconnectShards`), S110 (`AddModel`)
- Definition:
  - state: nothing, or a thread on the pointer with its source shards. It stays while the person goes to a different place of the same sigil.
  - commands: start(shards), drop on a shard, drop on the sky (then `AddModel` with the connection), cancel, removeSelectedThread, removeThread(thread)
  - `ThreadExists`: the existing thread shines for 0.6 seconds, and no message
- Tests:
  - [ ] start, enter another shard, drop on a shard in it: ConnectShards is called with both
  - [ ] a drop on the sky starts a new shard that is connected

### S113 View model `ClipboardModel`
- Requirements: FR-80, FR-81
- Screens: UI-01, UI-04, UI-05, UI-09
- Depends on: S109 (`PlaceModel`), S085 (`TakeShards`), S086 (`PasteShards`), S069 (`CopySigil`)
- Definition:
  - commands: copy, cut, paste(position), forgetCut; property: canPaste
  - in the arcanum, copy and paste concern sigils. A shard cannot be pasted there: "A shard can only be in a sigil. Enter one first." In the other direction: "A sigil can only be in the arcanum."
  - after copy: "Butler is copied." After cut: "Butler is cut. Click the new place and press Ctrl+V."
- Tests:
  - [ ] cut and paste call their use cases with the current place
  - [ ] a sigil is copied with its ID and the position of the click

### S114 View model `ShardModel`
- Requirements: FR-04, FR-12, FR-20, FR-23, FR-24, FR-58, FR-59, QR-02
- Screens: UI-01 (panel), UI-02, UI-11
- Depends on: S107 (`StatusModel`), S094 (`GetShard`), S075 (`WriteShardText`), S074 (`RenameShard`), S078 (`SetShardImage`), S056 (`EventBus`)
- Definition:
  - one object for the open shard, and one for the shard of the panel. Properties: all of GetShard, the path of the image, image missing, "Write here" if the text is empty.
  - receives `ArcanumChanged` (reads the shard again if its owner is in the event; if the shard is not there any more, the object is empty) and `ArcanumClosed` (the object is empty)
  - writing: while the person writes, writeText is called at most every second and at the end, always with the same group. A new group starts when the cursor enters the text again.
  - the first letter calls dismiss of `StatusModel`. Thus the line does not offer "Undo" for an earlier change while the person writes.
  - before undo and redo (beforeUndo of `StatusModel`), it gives the letters that are not written yet to writeText, with the same group, and ends the group. Undo then cancels what was written since the cursor entered the text, and not an earlier change. If the text is again the same as before the writing, there is no step for it (S057), and undo cancels the change before it. If writeText gives an error, the function fails: the letters stay, and the error is shown.
  - a change from outside, such as undo, replaces the text. If the person writes at that time, their group ends, and the next letter starts a new one.
  - commands: rename, writeText, setImage(path or clipboard), removeImage, next and previous shard
- Tests:
  - [ ] ten letters in one second call WriteShardText at most two times, with one group
  - [ ] letters that were typed are given to the use case within 1 second without a further action (QR-02)
  - [ ] letters that are not written yet, then undo: they are written first, undo gives the text from before the writing, and an earlier change of a different shard stays
  - [ ] letters that were written and then taken back one by one, then undo: the change before the writing is cancelled
  - [ ] letters that are not written yet, then redo: they are written and stay, and the result is `NothingToRedo`
  - [ ] letters that are not written yet, `TextTooLong`, then undo: the letters stay, and nothing is undone

### S115 View model `ColourModel`
- Requirements: FR-20, UD-69, UD-77
- Screens: UI-09, UI-16
- Depends on: S111 (`EditModel`), S018 (`Colour`), S092 (`GetArcanum`)
- Definition:
  - hue (0 to 359), strength (0 to 100 %), brightness (35 to 100 %), and red, green, blue, hex; a change of one changes the others
  - the hue stays when the strength is 0
  - usedColours: a maximum of 12, and always clear glass; the first five for the menu
  - each change goes to the shards at once, all with one group until the box closes
  - wrong values: "Numbers from 0 to 255.", "Six signs, for example #3fa96b."; the shards do not change
  - name of a colour for a screen reader: "dark", "pale" or nothing, and one of red, orange, yellow, green, turquoise, blue, violet, pink; "white", "grey" or "clear"
- Tests:
  - [ ] #3fa96b gives hue 145, strength 63 %, brightness 66 % (rounded)
  - [ ] a brightness of 20 % becomes 35 % with "This is the darkest that is visible in the sky."
  - [ ] 30 changes and close: all have the same group

### S116 View model `SearchModel`
- Requirements: FR-27, UD-48
- Screens: UI-03
- Depends on: S108 (`Navigation`), S095 (`SearchShards`), S096 (`SearchSigils`)
- Definition:
  - each result also has its kind and its colour, for the small gem in the list (S144). A sigil is a `container` in `#2c62c8`.
  - properties: text, results, selected result, message, dim (the shards of the place that do not agree), inside (the number of results for each container)
  - before the first letter: the last five shards that were open since the start of the app
  - in the arcanum, it finds sigils
  - commands: open, setText, next, previous, accept: goes to the shard and opens its text; for a container, it enters it. close.
  - no result: "No shard has 'wet bots'.", and all shards are dim
- Tests:
  - [ ] accept goes to the place of the result, and back returns to the place before (FL-08)
  - [ ] close: no shard is dim (FR-27, acceptance 3)

### S117 View model `ArcanumModel`
- Requirements: FR-05, FR-31, FR-33
- Screens: UI-05, UI-10
- Depends on: S108 (`Navigation`), S107 (`StatusModel`), S092 (`GetArcanum`), S067 (`RenameSigil`), S068 (`DeleteSigil`), S070 (`MoveSigils`), S071 (`ArrangeSigils`), S056 (`EventBus`)
- Definition:
  - receives `ArcanumOpened` and `ArcanumChanged` (reads the arcanum again) and `ArcanumClosed` (the list is empty)
  - list of the sigils with name, position, the text for missing clues ("Docks needs 1 more clue", "2 revelations need clues"), and if it can be opened
  - commands: rename, askDelete (gives the question with the number of shards), deleteConfirmed, move, arrange, showReason, showFolder
  - deleteConfirmed without askDelete before it is a bug
- Tests:
  - [ ] askDelete gives "Delete the sigil 'The old mill' and its 34 shards?" and does not delete (FR-31, acceptance 2)
  - [ ] a shattered sigil has only showReason and showFolder

### S118 View model `StartModel`, all operations
- Requirements: FR-26, FR-31, UD-45
- Screens: UI-05, UI-07, UI-08, UI-10
- Depends on: S014 (Window, first part: name and crystal), S009 (`CreateArcanum`), S061 (`OpenArcanum`), S063 (`ListRecentArcana`), S065 (`CloseArcanum`), S064 (`SaveInAnotherFolder`), S106 (`Sentences`)
- Definition:
  - start: opens the first one of recentArcana at its last place. If there is none, or an error, the state is "start screen" with the message.
  - commands: open(folder), openRecent, create(name, folder), openExisting, showFolder, quit
  - quit: CloseArcanum. With `WouldLoseChanges`, it gives the question of UI-10, and "Close and lose them" calls it again with loseUnsaved.
  - open and create close the open arcanum first, with the same question
  - create calls `CreateArcanum`, and then `OpenArcanum` with the same folder. If only the opening fails, the new arcanum stays on the disk, and the message is the one of `OpenArcanum`.
  - with suddenStop: "Arcaneum stopped suddenly. Everything until 21:40 is here.", in local time
- Tests:
  - [ ] the last arcanum is not there: "The arcanum 'Drowned Coast' is not in D:\Games\Drowned Coast."
  - [ ] quit with a full disk asks, and "Keep it open" keeps the arcanum open

### S119 View model `SeedsModel`
- Requirements: FR-13, FR-21, FR-32
- Screens: UI-04, UI-06, UI-15
- Depends on: S107 (`StatusModel`), S092 (`GetArcanum`), S088 (`AddSeed`), S089 (`RenameSeed`), S090 (`DeleteSeed`), S087 (`SaveAsSeed`), S114 (`ShardModel`), S108 (`Navigation`), S056 (`EventBus`)
- Definition:
  - receives `ArcanumOpened`, `ArcanumChanged` (reads the seeds again if a seed is in the event or listChanged is on) and `ArcanumClosed` (the list is empty)
  - list of the seeds; each has its kind and its colour for the small gem (S144); the selected one with name, colour, clue, revelation, text and image. For a seed that is not a set, these are the values of its shard, and changes use the same use cases as for a shard.
  - for a set: "It adds 3 shards and 2 threads: The attack, Leader, Hiding place."
  - commands: select, add, rename, remove, changeInSky (goes to the space of the seed), saveSelection(name, ifTaken)
  - `SeedNameTaken`: "There is already a seed 'Place'."; for saveSelection also "Replace it" and "Use another name"
- Tests:
  - [ ] a new text of the seed "Person" calls WriteShardText with the seed as the owner
  - [ ] saveSelection with a taken name asks, and "Replace it" calls it again with `Replace`

### S120 Entry point `Timers`
- Requirements: FR-23, QR-02, R-10
- Depends on: S059 (`AutoSave`), S053 (`ArcanumLock`), S097 (`RememberView`), S056 (`EventBus`)
- Definition:
  - starts with `ArcanumOpened` and stops with `ArcanumClosed`
  - while an arcanum is open: AutoSave tick every 500 ms; renew of the lock every 10 seconds, as a work of `BackgroundRunner`; RememberView every 2 seconds
- Tests:
  - [ ] with a timer that the test controls: 10 seconds give 20 ticks and one renew

### S121 Entry point `SingleStart`
- Requirements: "Rules for these messages" in section 5 of ui-design.md
- Depends on: S001 (Targets and checks on Windows)
- Definition:
  - only one app runs for each user of the operating system. A second start sends "show yourself" to the first one through a local connection and ends. The first one brings its window to the front.
  - if the first one does not answer in 2 seconds, the second one starts normally. `ArcanumLock` then protects the arcanum.
- Tests:
  - [ ] a second start gives the signal in the first one and ends with success
  - [ ] a connection that remains from a stopped app does not prevent the start

## Phase 8: Executable

### S122 Executable `arcaneum`: everything connected
- Requirements: CON-01, CON-04, FR-23, FR-24
- Depends on: S015 (`arcaneum`), all steps of the phases 5 to 7
- Definition:
  - creates all adapters, services, use cases and view models, and connects them. No rules. The `EventBus` comes before everything that subscribes to it.
  - the sequence at the end: window closed, CloseArcanum, timers off, finish() of the runner, all objects in the opposite sequence of their creation
  - an argument with a folder opens this arcanum
  - `--version` prints the version and ends
- Tests:
  - [ ] one test with the real adapters, through the view models and without a screen: create an arcanum, a sigil, "Docks" as a revelation, three clues, a deletion and an undo; close; open again: "Docks" has 3 of 3 clues, and undo does nothing

### S123 Check of a sudden stop
- Requirements: QR-02
- Depends on: S122 (`arcaneum`)
- Definition:
  - a test program that starts the app without a screen, adds a shard every 200 ms and ends the process at a random time, 20 times. After each stop, it opens the arcanum.
- Tests:
  - [ ] each time the arcanum opens, all shards that are older than 5 seconds are there, and suddenStop has a time

## Phase 9: User interface

First the calculations of the sky without Qt (target `sky`), then the passes of the renderer (target `renderer`), then the screens (target `window`). Each screen follows its section in ui-design.md: content, sequence, texts, keys and states. `docs/ui-prototype.html` is the reference for the look. Its numbers are in the steps.

### S124 Sky: `Camera`
- Requirements: FR-56
- Depends on: S019 (`Position`)
- Definition:
  - fields: the position in the middle of the view, and zoom (pixels for each unit, from 0.12 to 12)
  - operations: toScreen(position), toSky(screen point), zoomedAt(screen point, factor): the sky under the pointer stays under the pointer; movedBy(pixels)
- Tests:
  - [ ] toSky(toScreen(p)) is p, at each zoom
  - [ ] zoomedAt keeps the position under the pointer

### S125 Sky: `fitView`
- Requirements: FR-56, UD-49
- Depends on: S124 (`Camera`), S041 (`glassOf`, `orbitOf`)
- Definition:
  - input: window size, width of the panel (0 if it is hidden), rectangles at the edge that must stay free (name and path, search and warning), items with kind, with an orbit or not, gate or not, position and title
  - result: the camera with the largest zoom that shows all items, with margins of 40 px on the left and the right, 26 px at the top and 74 px at the bottom, and with no item under a free rectangle. For equal zooms, the one nearest to the middle.
  - the largest zoom is 0.85 for 0 or 1 item, 1 for 2 or 3, and 1.25 for more. Without items: zoom 0.85 in the middle of the free part.
  - the rectangle of an item at zoom z, in pixels: half width is the largest of the orbit × 1.1 z (if the item has one), the glass × z, and the smaller one of 95 and 4.8 × characters + 6. The height is the glass × z, plus 36 below; 52 for a gate or a sigil; the glass of a gate is 0.72 of glassOf; 56 for a name of 20 characters or more.
- Tests:
  - [ ] 50 random items in windows of 1366 × 768 and 1920 × 1080: each one is in the free part, and none is under a free rectangle
  - [ ] with the panel, all items are to the right of it

### S126 Sky: `Flight`
- Requirements: FR-56, section "Travel" of ui-design.md
- Depends on: S124 (`Camera`)
- Definition:
  - a movement from one camera to another in a time: 1.5 s to enter or leave a shard, 0.85 s to open a text, 0.8 s to close it, 0.75 s to the full view
  - at(time): the zoom changes by the same factor in the same time, with a soft start and end (cubic). For a movement without much zoom, the camera goes back a little in the middle.
  - turnBack(): the same way backwards from the current point
  - with less motion: the end at once
  - for enter and leave, it also gives how far the view is through the glass, from 0 to 1
- Tests:
  - [ ] at(0) is the start and at(end) is the target
  - [ ] turnBack in the middle returns to the start without a jump
  - [ ] with less motion, at(0) is the target

### S127 Sky: `readingLayout`
- Requirements: FR-20, UD-107, section "Spaces" of ui-design.md
- Depends on: S124 (`Camera`), S041 (`glassOf`, `orbitOf`)
- Definition:
  - input: window size, kind of the shard, with an image or not
  - unit u: the smaller one of width / 1920 and height / 1080, between 0.78 and 1.4
  - crystal: 0.80 of the window height, on the left. A `clue` is wide, thus it has only 0.528, and the text and the image keep their size. Text: a column of 560u, 132u to the right of the crystal or its orbit. Image: 400u × 500u, 58u to the right of the text. The group is in the middle of the window.
  - if there is not enough space (margins of 42 px): the image becomes smaller first and disappears below 170 px, then the column becomes smaller
  - result: the camera, and the rectangles for the text and the image
- Tests:
  - [ ] 1920 × 1080: text 560 wide, image 400 × 500, crystal 864 high. With a `clue`, the crystal is 570 high, and the text and the image are the same.
  - [ ] 1100 × 700 with an image: nothing overlaps, and everything is in the window

### S128 Sky: `CrystalShape`, variation and broken pieces
- Requirements: FR-33, UD-42, UD-99. Later: FR-40, for the same pieces
- Depends on: S175 (`CrystalShape`), S016 (`ShardId`, `SigilId`)
- Definition:
  - variationOf(ID): the variation of S175 for a shard or a sigil, from all 16 bytes of the ID. Thus a shard always has the same crystal, also on another computer. Two IDs that follow each other give numbers that are not near each other, because the first half of an ID is only the time.
  - pieces(kind, variation): the same crystal in 11 pieces, from the function `shatter` of the prototype. For each piece: its faces around its own middle (a maximum of 48), the place of its middle in the crystal, its radius, how far it drifts, and two numbers from 0 to 1 for its own slow movement.
  - the points for the pieces come from the full width of the form, thus the wide forms have no straight cuts at their sides
  - limits: less than 3 ms for one crystal in the release build. In release 2, 50 crystals can break at the same time, and QR-05 permits 0.2 seconds for this.
- Tests:
  - [ ] 1,000 IDs that follow each other: each tenth of the range from 0 to 1 has 50 to 150 of them
  - [ ] the same ID gives the same variation and the same pieces
  - [ ] for each kind and 10 variations: there are 11 pieces, they do not overlap, and together they fill at least 99 % of the crystal
  - [ ] the limit for the time

### S129 Sky: `ShardLight`
- Requirements: FR-11, FR-20, FR-29, UD-69, UD-100, UD-102, UD-105, UD-108
- Depends on: S018 (`Colour`), S021 (`Marks`)
- Definition:
  - from the colour of a shard: the pale light (the colour with 74 % white), the deep colour (the colour itself), both also in linear light, and the brightness of its glass. The brightness is 0.52 if the largest of red, green and blue is at most 30 %, and 1 from 54 % on, with a soft change between them.
  - light: 1 with the mark found, and else 0. The rule is the same for each kind: a revelation does not light up by itself when all its clues are found. A sigil and a pale crystal always have 0. S176 says what the light does in the glass.
  - slight light, a sum: 0.35 under the pointer (0.80 for the target of a drag), and 0.55 for a selected shard. It has no star, thus it does not look like found.
  - dimness, a product that starts at 1: 0.22 if the search does not find the shard, 0.42 if other shards are selected and no thread connects it with them, 0.28 if another text is open, 0.50 for a gate that is not open
- Tests:
  - [ ] #2c62c8 gives the pale light #c8d6f1 and the brightness 1; #5a3a1e gives the brightness 0.58
  - [ ] for each corner and each middle of an edge of the colour cube with a brightness of at least 35 %, the pale light has a contrast of at least 7:1 to #05070f
  - [ ] a revelation with three found clues, which is not found itself, has the light 0
  - [ ] a selected shard under the pointer that is not found: light 0, slight light 0.90

### S130 Sky: `orbitPlaces`
- Requirements: FR-04, FR-05, FR-12, UD-103
- Depends on: S033 (`ClueCheck`), S041 (`orbitOf`)
- Definition:
  - input: a revelation with its kind, its clues with their positions in this space, and how many are missing
  - an ellipse with the sizes of orbitOf, leaned by −0.13 radians. Its middle is below the middle of the crystal, thus it never crosses the star.
  - one place for each clue, a maximum of 8, plus one for each missing clue, thus never fewer than 3; all with the same distance on the ellipse
  - of 24 turns of the ellipse, it takes the one with the shortest ways from the clues to their places, and avoids places behind the crystal
  - each place: position, and one of clue, found clue, missing
- Tests:
  - [ ] two clues: three places, one is missing
  - [ ] ten clues: eight places
  - [ ] each clue has a different place
  - [ ] for both kinds with an orbit, each point of the ellipse is at least 0.09 of the height away from the middle of the crystal

### S131 Sky: `gatePlaces`
- Requirements: FR-57
- Depends on: S041 (`glassOf`, `footprintOf`), S034 (`threadsAt`)
- Definition:
  - a gate is the crystal of the far shard in its own kind, with 0.72 of its height and width, and without an orbit. It is as near as possible to the shard that its thread comes from, outside of the rectangle around all shards if possible, and away from all shards and other gates: the middles are at least 210 units apart in x, or in y at least half of both heights plus 115 units.
  - the way: all points in steps of 30 units, up to 330 units outside of the rectangle, 400 at the bottom. A point inside the rectangle costs 260 more than its distance.
  - a gate keeps its place as long as it is free
- Tests:
  - [ ] ten gates and 30 shards of mixed kinds: nothing overlaps
  - [ ] a new shard far away does not move a gate

### S132 Sky: `routeThread`
- Requirements: FR-28, FR-29, section "Links and spaces" of ui-design.md
- Depends on: S130 (`orbitPlaces`), S131 (`gatePlaces`), S043 (`countCrossings`)
- Definition:
  - input: start, end, the footprints of all crystals and names, and the ways that are ready
  - result: a soft curve with 41 points. A clue thread ends at its place on the orbit.
  - simpleCurve(start, end): a light bend of 6 % of the length, without a search
  - route: tries 13 × 13 curves with two control points at one third and two thirds, moved to the side by up to 51 % of the length in steps of 8.5 %. The costs of a curve: 60 for each point in a foreign crystal, 45 for each point in a name, 7 for each point less than 15 units from another way, 1,000 for each real crossing with another way, the additional length, and the bend. The curve with the lowest costs wins.
  - guarantee: if the straight line crosses nothing, the result crosses nothing
  - limits: less than 10 ms for one thread among 50 shards
- Tests:
  - [ ] a crystal between start and end: the way goes around it
  - [ ] after `arrange` with 20 shards without a loop, no way crosses another way or a foreign crystal (FR-28)
  - [ ] the limit for the time

### S133 Sky: `RouteWorker`
- Requirements: QR-01, QR-07
- Depends on: S132 (`routeThread`)
- Definition:
  - one thread. Input: an immutable picture of a space. It gives back the way of each thread as soon as it is ready, the shortest first.
  - a new input stops the old work. Ways whose ends and neighbours did not change are used again.
  - until its way is ready, a thread is a simpleCurve. The change takes 0.3 seconds.
  - stop: the running search ends in less than 20 ms
- Tests:
  - [ ] a new input during the work: only results for the new one come after it
  - [ ] the destructor ends in less than 50 ms, and ThreadSanitizer finds nothing

### S134 Sky: `SkyScene`
- Requirements: FR-04, FR-05, FR-11, FR-29, FR-56, QR-07, UD-102, UD-106
- Depends on: S175 (`CrystalShape`), S128 (variation and pieces), S129 (`ShardLight`), S130 (`orbitPlaces`), S131 (`gatePlaces`), S133 (`RouteWorker`), S126 (`Flight`)
- Definition:
  - all that the renderer needs for one picture, as plain numbers: camera, sky (which photo, tint, brightness, place), crystals (rectangle, kind, variation, turned faces, colours and brightness, light, slight light, dimness, opacity, with the sky of its own space in it or not), orbits with their places, threads (points, kind, light, dim, direction), and a second space with the progress during a flight
  - input of the builder: a `SkyPlace`, the selection, the shard under the pointer, the target of a drag, the open shard, the shards that the search makes dim, the camera and the time. It leaves out what is outside of the window.
  - `SkyPlace`: one space as plain data: for each crystal the ID, kind, title, colour, marks, position, clue check, and if it is pale or cut; the gates; the entries of threadsAt. It does not use a type of the application, so that `sky` depends only on the domain.
  - opacity: 1, and 0.5 for a pale crystal, 0.4 for a cut shard. Only these two are transparent. A dim crystal is not.
  - when a shard gets or loses the mark found, its light changes in 0.5 seconds. The place on the orbit becomes "found clue" when the run of light arrives there.
  - when the kind of a shard changes, two crystals are at its place for 0.5 seconds: the new one, and in front of it the old one, which fades. No other crystal moves.
  - movements: a changed position glides in 0.6 seconds; a new crystal appears in 0.4 seconds; a run of light goes along the thread to the orbit when a clue is found (1.2 seconds), but the mark is there at once; the pose of each crystal (S175); the drift of the near stars
  - each space has one of ten skies, from its ID
  - with the motion off, the time stands still, and changes are there at once
  - limits: less than 1 ms for 50 shards and 60 threads
- Tests:
  - [ ] a found clue has the light 1 after 0.5 seconds, and its place on the orbit is "found clue" after its run of light
  - [ ] a clue gets its first inner shard: after 0.25 seconds there are two crystals at its place, a `container` and a `clue`, and after 0.5 seconds only the `container`
  - [ ] a sigil and a pale crystal have the light 0
  - [ ] a selected shard: its threads are bright, all others are dim (FR-29)
  - [ ] with the motion off, two scenes at different times are equal, and a change of the kind or of the mark found is complete at once
  - [ ] the limit for the time

### S135 Sky: `QualityLadder`
- Requirements: QR-07
- Depends on: S001 (Targets and checks on Windows)
- Definition:
  - the levels of ADR 0006: `Full`, `Normal`, `Reduced`, `Simple`
  - input: the time of each picture, and how many pictures per second the screen can show
  - one level down: the average of 1.5 seconds is below 50 pictures per second, or below 90 % of a screen with less than 60
  - one level up: not before 60 seconds, only when the person enters a new space, and only if one picture took less than 40 % of its time. A level that failed two times is not tried again until the next start.
  - the start: `Full`, or `Simple` if the graphics device is the processor. The client accepted the smooth edges of `Full`, thus the app starts with them and goes down only if the computer is too slow. The client confirmed this on 2027-01-02, after the measurement of S013.
  - pictures during the first second, during a change of the window size, or while the window is not visible do not count
- Tests:
  - [ ] 40 pictures per second for 1.5 seconds: one level down
  - [ ] 60 per second stays at its level
  - [ ] after two failures of `Full`, it stays at `Normal`

### S136 Renderer: sky and near stars
- Requirements: FR-56, section 6 of ui-design.md
- Depends on: S176 (`SkyItem`), S134 (`SkyScene`)
- Definition:
  - `SkyItem` now draws a `SkyScene`, in place of the list of S176. The program of S013 gives it a scene with the same crystals. This pass: a photo of a nebula, calm and dark, with the same average brightness for each photo; the faint chart with the script; near stars that shift when the view moves
  - the picture is mirrored at its edges, thus the sky has no end
  - the photos are resources of the app. They are loaded when they are necessary, in less than 100 ms, on a different thread.
- Tests:
  - [ ] ten skies: the average brightness of each picture is between 3 % and 9 %
  - [ ] with a moved camera, the picture is different
- Done when:
  - [ ] the client compared two skies with the prototype

### S137 Renderer: all crystals
- Requirements: FR-11, FR-20, FR-29, QR-07, UD-105, UD-108
- Depends on: S136 (Renderer: sky and near stars), S176 (Renderer: the glass of the four gems)
- Definition:
  - each crystal of the scene with its own faces, colours, brightness, light, slight light, dimness and opacity. The glass is the one of S176, and now it bends the real sky behind it.
  - slight light: the full crystal gets lighter by 0.10 × the slight light, in its pale light. No lines at its edges: the client rejected them.
  - dimness: the colour of the crystal is multiplied with it. The crystal does not become transparent, thus no thread behind it is visible in its glass.
  - a glow behind each crystal in its colour (the shader `F_HALO` of the prototype, with its values): weak without the mark found, and strong with it. Rays fall from a found `clue`. Gates and pale crystals have only a very weak glow.
  - all crystals of one picture in one pass, from the back to the front
- Tests:
  - [ ] a scene with two crystals has their colours beside their middles
  - [ ] a dim crystal is darker than the same one without dim, and a white thread behind it does not change the picture of its glass
  - [ ] a crystal with the slight light is lighter at each place, and its edges do not change more than its faces
  - [ ] the sky beside a found crystal is brighter than beside the same one that is not found
- Done when:
  - [ ] 50 crystals: the values of S013 are not more than 10 % worse

### S138 Renderer: containers and the flight
- Requirements: FR-56, UD-99
- Depends on: S137 (Renderer: all crystals), S126 (`Flight`)
- Definition:
  - a `container` shows the sky of its own space in the glass, in its colour (function `inner` of the prototype). This sky has its own light, thus it is also visible without the mark found. A found `container` has its star in front of it.
  - the flight: the crystal comes near, the light bends, and the sky in the crystal becomes the sky of the new space. Both spaces are drawn only during the flight.
- Tests:
  - [ ] two containers with the same colour and different skies have different pictures, and a `shard` shows no sky of its own
  - [ ] at the progress 0 the picture is the outer space, and at 1 the inner one, each without a difference to a picture without a flight
- Done when:
  - [ ] the client compared the flight, and the `container` with and without its star, with the prototype
  - [ ] picture 2 of S013 (one `container` as wide as the window) with its sky: at least 60 pictures per second at the resolution 1 on the computer of the client

### S139 Renderer: threads
- Requirements: FR-03, FR-29
- Depends on: S137 (Renderer: all crystals), S132 (`routeThread`)
- Definition:
  - clue thread: three fine golden lines that weave around each other, and light that runs to the target. Other thread: one silver line with beads and an arrow at the target.
  - threads are behind the crystals. Their width on the screen does not become smaller than 1.5 px.
  - all threads of one picture in one pass
  - removes `EnergyLink.qml` and its two shaders
- Tests:
  - [ ] a scene with one clue thread has golden pixels on its way, and one with an ordinary thread silver ones
  - [ ] with the motion off, two pictures are equal

### S140 Renderer: orbits
- Requirements: FR-04, FR-05, FR-12, UD-103
- Depends on: S139 (Renderer: threads), S130 (`orbitPlaces`)
- Definition:
  - a thin ellipse below the middle of the crystal, one half behind the glass and one half in front of it. A gate has no orbit.
  - one body for each clue: golden and bright for a found one, and dark glass for one that is not found. The star of a crystal stays the only white light, thus no body is white. A missing clue is an empty ring with a broken orange line.
  - the radius of a body is 0.034 of the height of the crystal, and 0.030 for a `container`, but never more than 24 px
- Tests:
  - [ ] a scene with one missing clue has orange pixels at its place, and without it none
  - [ ] the body of a found clue has more red than blue, and it is darker than the star of a found revelation
  - [ ] the star of a found revelation is the same with and without its orbit
- Done when:
  - [ ] found, not found and missing are easy to distinguish in a picture without colours

### S141 Renderer: glow and final picture
- Requirements: QR-07, section 6 of ui-design.md
- Depends on: S140 (Renderer: orbits), S135 (`QualityLadder`)
- Definition:
  - all passes before this one draw into a picture with a larger range of light. The bright parts become soft in six steps down and up, and go on top of it. Then the final picture gets the range of the screen, and a light noise against stripes.
  - the levels `Full`, `Normal` and `Reduced` change the resolution: 2, 1 and 0.6 for each direction. At 2, one pixel of the window is the mean of four calculated ones, each with the weight 1 / (1 + its brightest colour). Thus the star and the edges stay smooth.
  - the sky never becomes as bright as the text: behind a rectangle for text, a soft shade
- Tests:
  - [ ] each level gives a picture with the same colours at the middles of the crystals, with a difference of at most 10 %
- Done when:
  - [ ] the client compared the full picture of "Harbour", and the cases "The four gems", "All marks" and "Colours", with the prototype and accepts them
  - [ ] 60 pictures per second at the level that the ladder selects on the computer of the client (QR-07, acceptance 1)

### S142 Renderer: shattered sigil
- Requirements: FR-33, UD-42
- Depends on: S141 (Renderer: glow and final picture), S128 (`CrystalShape`)
- Definition:
  - a sigil that cannot be opened is a `container` in 11 pieces that drift slowly apart (function `pieces` of the prototype, for a sigil). They are grey, without light, without a star and without a sky in them.
- Tests:
  - [ ] the picture has no strong colour and no white place at the pieces

### S143 Renderer: the simple picture
- Requirements: QR-07
- Depends on: S141 (Renderer: glow and final picture)
- Definition:
  - level `Simple`: at its start, the renderer draws the four kinds and the shattered `container` one time in grey, without a star, and one star with its glow. Then each crystal is the picture of its kind with its colour, brightness, light, slight light and dimness. It levitates, but it does not turn, and all crystals of one kind are equal. A found crystal has the white star in its middle. A gate is the picture of its kind, smaller. The sky is a small copy of the photo. Threads are plain lines, golden or silver. Orbits stay.
  - the flight is a soft change between the two spaces
- Tests:
  - [ ] the test pictures of S137, S139 and S140 also pass at this level (QR-07, acceptance 3)
  - [ ] the four kinds have four different pictures, and a found crystal of each kind has its star
- Done when:
  - [ ] 50 shards and 60 threads: at least 30 pictures per second with the processor in WSL, or the real value is in architecture.md, section 11

### S144 Window: colours, letters and controls
- Requirements: CON-02, section 6 of ui-design.md
- Depends on: S122 (`arcaneum`)
- Definition:
  - the letters Junicode (names) and Alegreya (all other text) as resources, with their licence texts
  - one file with all colours, text sizes and distances, by their role in ui-design.md
  - own controls: text button, switch (dark while it is off, golden with a point while it is on), text field, list, menu, box, small gem, soft shade behind text at the edge
  - the small gem is for lists, menus and settings: a line drawing of one of the four kinds in the colour of the shard, with the paths `ICON` of the prototype. Its lines have the pale light, and it is filled with the colour at 33 %. It has no name for a screen reader, because it is always beside one.
  - each control has a name for a screen reader, a visible focus, and at least 24 × 24 px. The small gem is a picture and not a control to click.
- Tests:
  - [ ] each control works with the keyboard only
  - [ ] the contrast of each text colour to its ground is at least 4.5:1
- Done when:
  - [ ] Polish letters are correct in both fonts

### S145 Window: names above the sky, and the selection
- Requirements: FR-01, FR-05, FR-11, FR-12, FR-27, FR-29
- Screens: UI-01
- Depends on: S144 (Window: colours, letters and controls), S141 (Renderer: glow and final picture), S109 (`PlaceModel`)
- Definition:
  - `PlaceModel` also gives the `SkyPlace` of the current space, and during a flight the one of the next space
  - each shard and each gate is one item with its name, the golden star if it is found, and the line below it (clue count, "in Harbour", "2 inside"). It stays under its crystal while the view moves.
  - the width of a name: a maximum of 190 px, and less if another name is near; three lines and then "…". The full name comes with the pointer, the selection and the screen reader.
  - the name of a clue is golden, also if its gem has another form. The names of dim shards get only a little darker, and keep a contrast of 4.5:1.
  - the shard under the pointer gets the slight light (S129)
  - with more shards than can have a name, the names disappear and come back with the zoom
  - click selects, Shift and click adds, a click on the sky removes the selection. Arrow keys go to the next shard. All shards are one stop for Tab.
  - a thread can be selected with a click, up to 8 px beside it
- Tests:
  - [ ] a click on the name and a click on the crystal select the same shard
  - [ ] arrow keys and Tab as in the table "Keys"
  - [ ] the names of a clue and of a clue with contents are golden, and the name of a revelation is not
  - [ ] a moved camera moves the names by the same number of pixels as the crystals

### S146 Window: move, zoom, enter and leave
- Requirements: FR-56, QR-07
- Screens: UI-01, UI-05
- Depends on: S145 (Window: names above the sky, and the selection), S108 (`Navigation`), S138 (Renderer: containers and the flight), S125 (`fitView`)
- Definition:
  - drag the sky moves the view, the wheel zooms at the pointer, "minus" and "plus" at the bottom right do the same without a wheel
  - enter: double-click, Enter, or zoom until the glass is as wide as the window. Leave: Backspace, the arrow of the path, "minus" or the wheel at the full view, a click on a name in the path. One movement of the wheel passes only one border.
  - a second key or a wheel movement backwards during the flight turns back
  - the path at the top left: a long one becomes shorter in its middle
  - "Opening Harbour…" after half a second, if the space is not ready
- Tests:
  - [ ] enter "Manor" and leave it, in each of these ways (FR-56)
  - [ ] with less motion, there is no flight
  - [ ] a sigil with 300 shards is visible in less than 2 seconds (QR-01)

### S147 Window: the panel on the left
- Requirements: FR-04, FR-20, FR-57
- Screens: UI-01 (panel)
- Depends on: S146 (Window: move, zoom, enter and leave), S114 (`ShardModel`)
- Definition:
  - content, width, arrow, Ctrl+B and the behaviour in a small window as in ui-design.md, "The panel"
  - only for reading in this step. S156 makes the text writable, S149 adds the actions.
- Tests:
  - [ ] the state of the panel is the same in another shard and after a restart
  - [ ] the wheel above the panel scrolls and does not zoom
  - [ ] a sigil has no panel

### S148 Window: menu "Add" and the pale crystal
- Requirements: FR-01, FR-14
- Screens: UI-04
- Depends on: S146 (Window: move, zoom, enter and leave), S110 (`AddModel`), S119 (`SeedsModel`)
- Definition:
  - right-click on the sky, the menu key, or "Add" at the bottom left. Content and states as in UI-04. Near the edge of the window, the menu opens to the other side.
  - the pale crystal, half transparent and in the form of its kind, with the cursor in its name. Enter or a click beside it accepts, Escape removes it. Ctrl+N at a free place near the middle.
  - an empty place says "Nothing here yet. Right-click anywhere to add the first shard."
- Tests:
  - [ ] right-click, "Add shard", a name, Enter: the shard is where the right-click was
  - [ ] "Add clue" shows a pale kite, before a name is typed
  - [ ] Escape in the menu and in the name changes nothing
  - [ ] the same only with the keyboard

### S149 Window: actions at a shard and the shard menu
- Requirements: FR-07, FR-11, FR-16, FR-20, FR-35, FR-80
- Screens: UI-01, UI-09
- Depends on: S148 (Window: menu "Add" and the pale crystal), S147 (Window: the panel on the left), S111 (`EditModel`), S112 (`ConnectModel`), S113 (`ClipboardModel`), S115 (`ColourModel`)
- Definition:
  - the actions below the name of one shard and of some shards, as in UI-01; the menu with all actions, their keys and their sequence, as in UI-09; the same actions at the lower edge of the panel
  - F, F2, Delete, Ctrl+C, Ctrl+X, Ctrl+V
  - rename: the cursor in the name above the crystal
  - "Delete a thread" with its list, "Clue" and "Revelation" change the gem of the shard at once, at its place; "Colour" with five small gems in the form of the shard, "Save as seed" with the name in the field
- Tests:
  - [ ] each entry of the menu calls its command, with the pointer and with the keyboard
  - [ ] F marks "Bloody letter" as found, and F again removes the mark
  - [ ] "Clue" on: the gem is a kite after 0.5 seconds, and no shard has another position. Undo brings the blade back.
  - [ ] F in a text field writes the letter f

### S150 Window: drag shards
- Requirements: FR-02, FR-34
- Screens: UI-01
- Depends on: S149 (Window: actions at a shard and the shard menu)
- Definition:
  - a drag moves the selected shards with the pointer. Above another crystal: it opens a little, with "Put in Manor". Above a name of the path: "Put in Harbour".
  - a drag starts after 5 px. Escape puts the shards back.
  - at the edge of the window, the view moves slowly
- Tests:
  - [ ] the three acceptance examples of FR-02 with the pointer
  - [ ] Escape during the drag calls no use case

### S151 Window: select and delete some shards
- Requirements: FR-01, FR-08
- Screens: UI-01
- Depends on: S149 (Window: actions at a shard and the shard menu)
- Definition:
  - Shift and drag draws a frame; all shards whose glass touches it are selected. Ctrl+A selects all of this space.
  - "3 shards selected" with its actions
- Tests:
  - [ ] a frame around two of three shards selects two; Delete removes them, and Ctrl+Z brings them back

### S152 Window: connect two shards
- Requirements: FR-03, FR-35
- Screens: UI-01
- Depends on: S149 (Window: actions at a shard and the shard menu)
- Definition:
  - the spark at the side of a crystal under the pointer; a drag from it draws a thread. "Connect" hangs the thread on the pointer. The person can travel, or type a name of the target.
  - release on the sky: a new shard that is connected
  - a selected thread: Delete removes it
- Tests:
  - [ ] a drag from "Bloody letter" to "Docks" makes the thread
  - [ ] "Connect", enter "Manor", click "Cook" makes the thread
  - [ ] the same only with the keyboard

### S153 Window: arrange
- Requirements: FR-08, FR-10
- Screens: UI-01, UI-05
- Depends on: S151 (Window: select and delete some shards)
- Definition:
  - "Arrange" at the bottom left and in the menus. If only a part of the space is visible and no shard is selected, the view first goes to the full view. Then the crystals glide in 0.6 seconds, and the view follows to the new full view.
- Tests:
  - [ ] without the command, no shard moves (FR-08, acceptance 2)
  - [ ] undo lets them glide back

### S154 Window: missing clues
- Requirements: FR-05
- Screens: UI-01
- Depends on: S149 (Window: actions at a shard and the shard menu)
- Definition:
  - the text at the top right in each place, one name or the number with a list. A click goes to the revelation from outside and selects it.
  - "Add clue" at the shard, in the panel, and at the empty ring of the orbit ("Add the missing clue")
- Tests:
  - [ ] FR-05, acceptance 4: the way from "Harbour" to "Bob is the killer" in "Manor"
  - [ ] the third clue removes the text and the ring

### S155 Window: open shard, for reading
- Requirements: FR-04, FR-12, FR-20, FR-57
- Screens: UI-02
- Depends on: S149 (Window: actions at a shard and the shard menu), S127 (`readingLayout`), S114 (`ShardModel`)
- Definition:
  - open: double-click, Enter, or zoom until the crystal is 490 px high (a `clue`: 325 px); only the crystal under the pointer opens. Close: Escape, Backspace, a click on the sky, or zoom out. The arrow keys go to the next text.
  - the text in the sky next to the crystal, as in "Spaces" of ui-design.md: thread of light under the name, large first letter in line, links, image, actions always at the same height, a long text scrolls
  - to copy the text gives the full words
  - a gate with a single shard opens in the same way
- Tests:
  - [ ] title, text, colour and image of "Butler" are visible (FR-20)
  - [ ] a click on a linked name goes to this shard
  - [ ] after opening, F marks the shard as found, because the cursor is not in the text

### S156 Window: write names and texts
- Requirements: FR-20, FR-23, QR-02
- Screens: UI-01 (panel), UI-02
- Depends on: S155 (Window: open shard, for reading)
- Definition:
  - a click on the text, or Enter in the open shard, puts the cursor in it, at the same size and place as for reading. "Write here" for an empty text. Escape ends the writing, and the next Escape closes the shard.
  - paste takes only plain text. Ctrl+Z while the cursor is in a text goes back letter by letter; at the first letter, it is the undo of the app.
- Tests:
  - [ ] a text with three paragraphs is the same after close and open
  - [ ] a name can be changed in the open shard, in the panel and in the sky

### S157 Window: images
- Requirements: FR-20, FR-59
- Screens: UI-02, UI-09, UI-11
- Depends on: S156 (Window: write names and texts)
- Definition:
  - select a file, drop it on a shard, or paste it. The image next to the text, without an edge. The missing image with "Select" and "Remove".
  - the image in the full window with zoom and drag, as in UI-11
  - images are read on a different thread, at a size of at most the window
- Tests:
  - [ ] a floor plan of 3000 × 1000 fills the width of the window (FR-59)
  - [ ] a dropped `notes.pdf` gives the sentence, and the shard does not change

### S158 Window: colour
- Requirements: FR-20
- Screens: UI-16
- Depends on: S155 (Window: open shard, for reading), S115 (`ColourModel`)
- Definition:
  - the box next to the crystal: wheel, brightness, numbers, "In this arcanum", "Ready". The crystal changes at once. Keys as in "Keys".
- Tests:
  - [ ] a click on the wheel at the angle 0 and full strength gives red
  - [ ] Ctrl+Z after "Ready" gives the colour from before the box

### S159 Window: search
- Requirements: FR-27
- Screens: UI-03
- Depends on: S155 (Window: open shard, for reading), S116 (`SearchModel`)
- Definition:
  - Ctrl+F or the field at the top right; list, texts and keys as in UI-03, with the small gem at each result; all other shards become dim, and nothing moves
- Tests:
  - [ ] the four acceptance examples of FR-27
  - [ ] Ctrl+F, "wet", Enter, F: the shard is found, with seven keys (FL-08)

### S160 Window: arcanum
- Requirements: FR-05, FR-15, FR-31, FR-33, FR-81
- Screens: UI-05, UI-04
- Depends on: S159 (Window: search), S142 (Renderer: shattered sigil), S117 (`ArcanumModel`), S113 (`ClipboardModel`)
- Definition:
  - the sigils as crystals of the kind `container` in the blue `#2c62c8`, because a sigil has no colour of its own. They never have a star. They are in the same kind of sky and have the same movements as shards; the menu of a sigil; the reason for a shattered one; "Settings" at the top right; the empty state
- Tests:
  - [ ] create, enter, leave and copy a sigil
  - [ ] no sigil has a star, also if all its shards are found
  - [ ] a shattered sigil shows its reason and does not open
  - [ ] with 101 sigils, the last one opens (FR-15)

### S161 Window: start, new arcanum, last arcana
- Requirements: FR-26, FR-31
- Screens: UI-05 (menu of the arcanum), UI-07, UI-08
- Depends on: S160 (Window: arcanum), S118 (`StartModel`)
- Definition:
  - UI-07 and UI-08 with all their states; the menu at the name of the arcanum with the last arcana and their folders, "Open arcanum", "New arcanum", "Show folder"
  - after "Create arcanum": the arcanum with a pale crystal for the first sigil
  - replaces the window of S014
- Tests:
  - [ ] first start: "New arcanum" and "Open arcanum", without a list
  - [ ] each state of UI-07 and UI-08 in "Something went wrong"

### S162 Window: settings with the seeds
- Requirements: FR-13, FR-21, FR-32
- Screens: UI-06, UI-15
- Depends on: S161 (Window: start, new arcanum, last arcana), S158 (Window: colour), S119 (`SeedsModel`)
- Definition:
  - the page above the dimmed sky; list and form as in UI-06, with the small gem of each seed in the list. It changes at once with the switches "Clue" and "Revelation" and with the colour; "Change its shards in the sky" goes to the space of the seed, and one step out returns to the page
  - in the space of a seed, there is no "Found" and no warning for missing clues
- Tests:
  - [ ] "Clue" on for the seed "Person": its small gem is a kite
  - [ ] change the text of "Person" and use the seed: the new shard has the new text, the old one does not
  - [ ] a new shard in the set "Ambush" is there when the seed is used

### S163 Window: the two questions
- Requirements: FR-31 acceptance 2, QR-02
- Screens: UI-10
- Depends on: S160 (Window: arcanum), S161 (Window: start, new arcanum, last arcana)
- Definition:
  - both questions as in UI-10. Enter and Escape are the safe answer.
- Tests:
  - [ ] Enter in the question keeps the sigil

### S164 Window: the last line and "Not saved"
- Requirements: FR-23, FR-24, FR-58
- Screens: "Bottom middle" of all screens
- Depends on: S146 (Window: move, zoom, enter and leave), S107 (`StatusModel`)
- Definition:
  - the line with its action; "Not saved since 21:40 …" above it with "Try now" and "Save in another folder", on all screens
  - Ctrl+Z and Ctrl+Y in each place. If the change was in a different place, the view goes there first.
  - a screen reader reads a new line without a change of the focus
- Tests:
  - [ ] undo of a change in "Manor" while the person is in "Harbour": the view goes to "Manor"
  - [ ] with a write-protected folder, the message comes, and it disappears after the protection is gone

### S165 Window: motion
- Requirements: QR-07, section 6 of ui-design.md
- Depends on: S146 (Window: move, zoom, enter and leave)
- Definition:
  - "Pause motion" at the bottom right and Ctrl+M; remembered. If the operating system asks for less motion, it is off from the start, and there are no flights.
  - no drawing while the window is not visible, or while nothing moves
- Tests:
  - [ ] with the motion paused and no input, no new picture is drawn in 2 seconds

### S166 Check of the full window
- Requirements: FR-01 to FR-35, FR-56 to FR-59, FR-80, FR-81, QR-04
- Depends on: all steps before
- Definition:
  - all use cases UC-01 to UC-06, with the texts and the states of ui-design.md
- Tests:
  - [ ] each main path of UC-01 to UC-06 as one test through the window with the real adapters
- Done when:
  - [ ] all flows FL-01 to FL-10 work with the keyboard only
  - [ ] a screen reader (Narrator) reads the names, the marks, the menus and the last line
  - [ ] text at 200 % is complete and readable
  - [ ] the network is off, and all flows work (QR-04)
  - [ ] the client did the tasks of ui-test.md in the app

## Phase 10: Release

### S167 Rights for pictures, letters and libraries
- Requirements: UD-09
- Depends on: S166 (Check of the full window)
- Definition:
  - a list of all pictures, fonts and libraries in the package with source, author and licence, as a file in the package
  - the sketches use photos of the NASA library, a manuscript (public domain) and two fonts (SIL Open Font License). At least one photo possibly has a different owner ("CTIO Image of Carina Nebula") and must be checked or replaced.
  - the oil paintings are examples in the sketch. They are not in the package.
- Tests:
  - [ ] each file in the resources is in the list
- Done when:
  - [ ] each entry has a source that permits the use

### S168 Package for Windows
- Requirements: CON-01, QR-04
- Depends on: S167 (Rights for pictures, letters and libraries)
- Definition:
  - `Arcaneum-<version>-windows-x64.zip` with one folder: the program, Qt as separate DLLs, the runtime of Microsoft C++, the licences. No installer and no administrator rights.
- Tests:
  - [ ] the package has no test program and no file of a debug build
- Done when:
  - [ ] on a Windows 11 without development tools and without a network, it starts, creates an arcanum and opens it again

### S169 Package for Ubuntu
- Requirements: CON-01, FR-26
- Depends on: S167 (Rights for pictures, letters and libraries)
- Definition:
  - `Arcaneum-<version>-ubuntu-24.04-x64.tar.gz` with one folder, Qt as shared libraries, the licences, and a list of the packages of Ubuntu that are necessary
- Tests:
  - [ ] the program starts in a new Ubuntu 24.04 with only the packages of the list
- Done when:
  - [ ] an arcanum that was made on Windows opens on Ubuntu with its sigils, seeds and images, and the other way (FR-26)

### S170 Check of the quality requirements
- Requirements: QR-01, QR-02, QR-03, QR-04, QR-07
- Depends on: S168 (Package for Windows), S169 (Package for Ubuntu)
- Definition:
  - all measurements with the packages, not with a development build. The 50 shards of QR-07 have all four kinds, and half of them are found.
- Tests:
  - [ ] QR-01: 300 shards, 400 threads and 30 images are visible in 2 seconds on the computer of the client
  - [ ] QR-07, acceptance 1: 60 pictures per second for 30 seconds
- Done when:
  - [ ] QR-07, acceptance 2: 30 pictures per second in a window that fills the screen. The computer for the game table is the computer of the client.
  - [ ] the folder of this check is in the repository as an example of format 1 (QR-03)

## Coverage

Each requirement with priority 1, and the steps that name it:

| Requirement | Steps |
|---|---|
| FR-01 Create, change and delete a shard | S016, S024, S029, S031, S042, S047, S072, S074, S081, S098, S110, S111, S145, S148, S151 |
| FR-02 Put a shard in a shard | S024, S028, S030, S042, S072, S080, S086, S111, S150, S174 |
| FR-03 Connect two shards | S022, S028, S032, S072, S082, S110, S112, S139, S152 |
| FR-04 Show the clue count | S033, S082, S093, S094, S109, S114, S130, S134, S140, S147, S155 |
| FR-05 Show a warning for too few clues | S033, S056, S060, S082, S092, S093, S108, S109, S110, S117, S130, S134, S140, S145, S154, S160 |
| FR-07 Mark a shard as a revelation | S021, S029, S033, S077, S093, S111, S149, S174, S175 |
| FR-08 Arrange shards on request | S025, S041, S046, S071, S084, S111, S151, S153 |
| FR-10 Cancel an arrangement | S019, S057, S079, S084, S091, S153 |
| FR-11 Mark a shard as found | S021, S029, S077, S093, S109, S111, S129, S134, S137, S145, S149, S176 |
| FR-12 Show the found clues of a target | S033, S077, S093, S094, S109, S114, S130, S140, S145, S155 |
| FR-13 Save a seed | S016, S035, S037, S047, S087, S088, S119, S162 |
| FR-14 Use a seed | S023, S036, S038, S042, S073, S110, S148 |
| FR-15 Number of sigils | S016, S040, S066, S096, S160 |
| FR-16 Mark a shard as a clue | S021, S029, S033, S072, S077, S111, S149, S174, S175 |
| FR-20 Contents of a shard | S003, S017, S018, S020, S024, S029, S050, S074, S075, S076, S078, S094, S101, S114, S115, S127, S129, S137, S147, S149, S155, S156, S157, S158, S176 |
| FR-21 Start text in a seed | S017, S037, S038, S073, S119, S162 |
| FR-23 Automatic save | S007, S011, S048, S049, S055, S056, S058, S059, S064, S065, S075, S099, S107, S114, S120, S122, S156, S164 |
| FR-24 Undo | S026, S031, S054, S056, S057, S058, S068, S075, S081, S091, S106, S107, S114, S122, S164 |
| FR-26 Copy to a different computer | S004, S006, S010, S020, S049, S050, S061, S078, S100, S101, S118, S161, S169, S173 |
| FR-27 Search | S051, S095, S102, S116, S145, S159 |
| FR-28 Few thread crossings | S025, S041, S043, S044, S045, S046, S084, S132 |
| FR-29 Follow a thread | S093, S109, S129, S132, S134, S137, S139, S145 |
| FR-31 Create and delete arcana and sigils | S003, S004, S005, S006, S008, S009, S010, S014, S039, S040, S047, S049, S061, S063, S066, S067, S068, S092, S100, S117, S118, S160, S161, S163, S172, S173 |
| FR-32 Change and delete a seed | S026, S037, S040, S088, S089, S090, S119, S162 |
| FR-33 Data that the app cannot read | S006, S010, S027, S039, S040, S049, S061, S092, S100, S105, S106, S117, S128, S142, S160, S173 |
| FR-34 Move a shard | S019, S024, S029, S030, S070, S079, S111, S150 |
| FR-35 Remove a thread | S032, S083, S112, S149, S152 |
| FR-56 Move between shards with contents | S026, S028, S034, S093, S108, S109, S124, S125, S126, S134, S136, S138, S146, S175 |
| FR-57 Threads that leave an area | S034, S093, S109, S131, S147, S155 |
| FR-58 Redo | S054, S056, S057, S058, S091, S106, S107, S114, S164 |
| FR-59 See an image in the full window | S050, S114, S157 |
| FR-80 Cut, copy and paste shards | S035, S036, S040, S042, S058, S085, S086, S113, S149 |
| FR-81 Copy a sigil | S036, S069, S113, S160 |
| QR-01 Large sigils | S061, S100, S133, S170 |
| QR-02 No lost work | S006, S010, S048, S049, S059, S065, S075, S100, S114, S120, S123, S156, S163, S170 |
| QR-03 Old sigils | S010, S061, S100, S170 |
| QR-04 No network | S166, S168, S170 |
| QR-07 Smooth movement | S007, S011, S012, S013, S133, S134, S135, S137, S141, S143, S146, S165, S170, S176 |
| CON-01 | S001, S002, S012, S015, S122, S168, S169, S171, S176 |
| CON-02 | S014, S015, S144 |
| CON-04 | S001, S015, S122 |

CON-03 (a second entry point later) needs no step of its own. It follows from the rule that only entry points know the window, and the build checks this rule (S001).

Not in this plan, because they have priority 2 or 3: FR-09, FR-17 to FR-19, FR-22, FR-25, FR-36, FR-38 to FR-41, FR-43, FR-44, FR-47 to FR-55, FR-62 to FR-66, FR-72, FR-74 to FR-79, FR-82, QR-05, QR-06. Section 10 of architecture.md says which elements they add. The architect writes their steps when release 1 is accepted. FR-25 first needs a flow and a screen from `/ui-designer`.

## Ideas for later

These are wishes of the client without a requirement yet. They are not in release 1 and have no steps. Before one of them gets steps, `/requirements-analyst` writes its requirement.

- **A gem with more than one colour** (client, 2027-01-01). A shard can have two or more colours that run into each other in the glass.
  - It changes: `Colour` in `Shard` and in the seeds (S018, S023, S024), the file format, the colour wheel (UI-16), `ShardLight` (S129) and the crystal shader (S176).
  - Release 1 needs no preparation: a shard with one colour stays valid, and its file can be read as a gem with one colour.
  - To decide: how many colours, where they meet in the gem, and how the contrast rule of S129 works with more than one pale light.
