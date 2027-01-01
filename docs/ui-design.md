# Arcaneum: user interface design

## 1. Status

- Status: Approved by the client on 2027-01-01. The version before, without the new gems, was approved on 2026-12-28.
- What is new: each kind of shard has its own gem, and a found shard has a star in it (section 6, "The four gems"). The client accepted the forms, the glass and the light on 2027-01-01. Screens, actions, texts and flows stay the same.
- Also approved on 2027-01-01: the rules for what the study of the gems does not show (UD-101 to UD-108), for example a shard with more than one mark.
- Open questions: none
- Not done yet: the test with people. Its results can still change the design.
- Date: 2027-01-01
- Based on: [requirements.md](requirements.md), approved by the client on 2026-12-28
- Prototype: [ui-prototype.html](ui-prototype.html). Section 5 says how to open it and what it only simulates. It is a sketch for decisions and not production code.
- Test with people: [ui-test.md](ui-test.md)
- Study of the gems, accepted by the client on 2027-01-01: [ui-gem-study.html](ui-gem-study.html). The prototype has the same gems, and also the cases that the study does not show.
- Sketch of the look: [ui-look-study.html](ui-look-study.html). It has the old crystals, and its timeline still has events. For both, use the prototype.
- Screens and wireframes: [ui-wireframes.html](ui-wireframes.html)

| Date | Change |
|---|---|
| 2026-12-28 | First draft with three looks. The client rejected all three: they looked cheap. |
| 2026-12-28 | Second look: a detective board with wood, paper and red cord. The client: better, but a plain detective board, and not professional enough. |
| 2026-12-28 | Third look: a codex in the library of a wizard. A node is a full crystal. New: the zoom opens nested nodes one level at a time. The client: better, but it feels like a cheap mobile game. |
| 2026-12-28 | Fourth look: photorealistic cut crystals and geodes. The client stopped it during the work: "the same crystal shard, but in HD". The client gave a photo of a raw blue shard as the goal. |
| 2026-12-28 | Fifth look: raw, broken shards after that photo. The client: "too much mineral, not enough magical", and "make it more regular gem". The client gave a new picture: a regular gem that shines from inside, on a base of dark stone with golden edges. |
| 2026-12-28 | Sixth look: regular gems after that picture. The page is in the night, and the gems are the light. An open container is a well of stone with a pool of stars. The client: the feeling is better, but it still looks like a mobile game. No cobblestones, no base, nothing from a dungeon. A node must be a levitating crystal. The number of nodes in a node must not matter: to enter a node must be like a new map. This gives a cosmic theme. |
| 2026-12-28 | Seventh look: glass crystals levitate in the cosmos. Each node has its own space, and the user flies into it through the glass. The client: "Now this is something I like". Two changes: the user zooms in on the crystal to read, without a new scene, and nodes that contain other nodes must be easy to distinguish from single nodes. |
| 2026-12-28 | Eighth version, same look: the text of a single node is in its crystal. A node with contents has a different shape. The client: "I'd prefer to open some nice looking text here instead of inside gem", with a mark on the empty sky to the right of the crystal. |
| 2026-12-28 | Ninth version, same look: the text of a single node opens in the sky, to the right of its crystal. The client: "Nearby perfect". One change: the large first letter must be in line with the text, and not on the left of it. |
| 2026-12-28 | Tenth version: the large first letter stands on the first line of the text. The client: "I like that. Approved." |
| 2026-12-28 | First draft of the flows, after the answers of the client about the work at the table and in the preparation. The client: "Nothing is missing". |
| 2026-12-28 | First draft of the screen map and the wireframes. "Found" is now a switch like "Clue" and "Revelation", and not a button with two texts. |
| 2026-12-28 | Comments of the client on the wireframes: "Node" is now "Shard", and the other words follow gems and the arcane. "Map" is only an image of a place. The app does not know sessions. A new shard comes from a right-click and "Add", not from Enter. A constellation that cannot be opened is a shattered gem. A panel on the left, which the user can show and hide, has the text of the shard that the user is in. |
| 2026-12-28 | Eleventh version of the look: the panel and the shattered gem are in the sketch. The name of the sample is now "Harbour". The client: the handle of the panel, a small crystal, does not agree with the design. It is now a golden arrow. |
| 2026-12-28 | The client: "constellation is good", and a second group will play the same world. New: the flow for the next group (FL-11), and the states of all screens. |
| 2026-12-28 | The client: the two groups play one after the other, thus one set of found marks is sufficient. The prototype waits, because new requirements come first. |
| 2026-12-28 | Check against the new version of the requirements. UQ-01 to UQ-04 and UQ-07 to UQ-13 are closed. Changed for the first release: with no search result, all shards are dim (FR-27); an image fills the window (FR-59); after an undo, the line at the bottom offers "Redo" (FR-58); the arrangement shows the full place first (FR-08). |
| 2026-12-28 | New: the timeline (FL-12 to FL-15, UI-12, UI-13) and the work of the AI agent (FL-16, UI-14). FL-11 now also goes back to the start of the game. Two risks have a solution: another moment looks different from now (R-14), and the two shattered crystals are different (R-17). Both are in the sketch of the look. |
| 2026-12-28 | The client wants the timeline as a horizontal strip at the bottom, like the one of the [map of Roshar](https://roshar.17thshard.com/#/en-US), but in the style of Arcaneum. It replaces the list on the right side (UI-12, FL-12 to FL-15, UD-50, UD-62, UD-63). |
| 2026-12-28 | The client closes UQ-16: an event that the players caused disappears when the next group starts. New: "From now on" (FL-14, UI-09). The prototype is ready. To build it showed some errors of the design. They are corrected in FL-06, UI-01, UI-02, UI-09 and UI-12, and section 6 has the results of the check. |
| 2026-12-28 | Three comments of the client on the prototype. After the players change the story, all later events are set aside, and the app does not guess any more (FL-17, UI-17). Each colour is possible, with a colour wheel (UI-16). The seeds are in "Settings" and are not a crystal in the campaign any more (UI-15). |
| 2026-12-28 | The client approves the special cases, the timeline with "What still happens?" and the screens for the AI agent. The document is approved. |
| 2026-12-28 | The design follows the new requirements. A second group is a separate campaign (AS-42), thus FL-11, UD-46, UD-54, UD-73 and UD-75 are removed, and nothing in the app is for "the next group" any more (FL-10, FL-14, FL-17, UI-05, UI-12, UI-17). "From now on" can also move a shard and make it appear (FL-14, FR-67). New warning for a revelation that appears later (UI-12, FR-72). FL-15 and FL-17 are checked against FR-60, FR-61, FR-63 and FR-67 to FR-70: the differences are corrected (section 6), and three questions are new (UQ-21 to UQ-23). |
| 2026-12-28 | The client approves this change. The document is approved again. |
| 2026-12-28 | Draft: the design follows the approved requirements. There are no events any more. The timeline is a row of stages, and each stage is an exact picture of the full constellation (FR-36 to FR-44, FR-76 to FR-79). New: the stage is always below the name of the place, "Next stage", the box "Condition" (UI-13), and one question when the game master leaves a changed stage (UI-17). FL-15 is removed. FL-12 to FL-14, FL-17, UI-12, UI-13 and UI-17 are new. The access for an AI agent is off at first (FR-75). The rows above this row use the old words. |
| 2026-12-28 | The client approves this change. The document is approved again. |
| 2026-12-31 | The client selected the word "Arcanum" (plural "arcana") for "Campaign", and "Sigil" for "Constellation" (UD-98). Only the words changed, also in the prototype, the wireframes and the sketch of the look. The rows above this row use the old words. |
| 2027-01-01 | The client selected a space, and not "-", for a letter that the folder of an arcanum cannot have (section with the messages, UI-08). |
| 2027-01-01 | The client wants a different gem for a shard, a clue, a revelation and a shard with contents, and a dark and a lit version of each one. The eleventh study is accepted: dark glass with one star in its exact middle. |
| 2027-01-01 | Draft: the four gems are in the design and in the prototype (section 6, "The four gems"). New rules: more than one mark, sigils, broken gems, dim and selected gems, and the place of the orbit (UD-99 to UD-108). The check found eight errors, and all of them are corrected. |
| 2027-01-01 | The client compared the prototype with the study: white edges on a gem under the pointer or a selected gem are wrong. Both have the slight light of the study again. The glow behind the gems is also exactly as in the study. |
| 2027-01-01 | The client approves the design with the four gems, and the rules UD-101 to UD-108. |

### Words

What exists only in this app has a name from gems and the arcane. What game masters already have a word for keeps its word. There is one exception: they say "campaign", and the app says "Arcanum" (UD-98).

| Word in the app | Meaning | Release |
|---|---|---|
| Shard | One person, place, item, organization, occasion or conclusion. It can hold other shards. | 1 |
| Sigil | All shards and threads that belong together, seen from outside | 1 |
| Thread | A connection from one shard to another | 1 |
| Seed | A prepared shard, or a set of shards, from which new shards grow. A crystal also grows from a seed. | 1 |
| Arcanum (plural: arcana) | The folder with all sigils, seeds and images of one world | 1 |
| Clue, Revelation, Found | The words of the Three Clue Rule | 1 |
| Map | Only an image of a place. Never a view of the app. | 1 |
| Stage | One step of the story: the full sigil as it is then. It has a number and a name, for example "Stage 4, Sunday: the cook is killed". | 2 |
| Timeline | All stages of a sigil, in their sequence | 2 |
| Now | The mark on the stage where the players are. Before the game there is none. | 2 |
| Unavailable | The players cannot use this shard any more. | 2 |
| State | A short text below the name of a shard, for example "killed" or "drunk" | 2 |
| Condition | Available or unavailable, together with the state | 2 |

All words are the ones of the glossary in the requirements. The change history above uses the old words of its time.

In this document, "gem" and "crystal" are the same thing: the picture of a shard. A shard is "found" if it has the mark "Found". It is "dim" while a search, a selection or an open text puts other shards first.

## 2. People, main tasks and conditions of use

There is one user, the game master, in two different situations.

| | Preparing | At the table |
|---|---|---|
| Use cases | UC-01, UC-02, UC-03, UC-05, UC-06, later UC-07 and UC-09 | UC-04, later UC-08 |
| Main task | Add a shard and connect it. | Find a shard and mark it as found. |
| Attention | On the screen. | On the players. The screen gets a glance. |
| A mistake costs | Little. Undo brings the work back. | A pause at the table. |
| How the client works (2026-12-28) | Drops some names first and changes them later. "Fully flexible." There is no fixed order. | Finds a shard by its name and also by its place in the sky. |

- Volume: approximately 50 shards at the same time on one screen (client, 2026-12-28). More shards can be inside other shards, in any number (client, 2026-12-28).
- The players cannot see the screen (client, 2026-12-28). Thus no shard needs a way to hide its name.
- The client prepares a world with all its resources and situations, and plays as many sessions with it as necessary (client, 2026-12-28). Thus nothing in the app has the name or the number of a session, and the app never asks for one. A mark "Found" stays until the game master removes it.
- The time of the story goes on only sometimes during a game, but then it must cost one click, because the players wait.
- The game master talks with the AI agent in a different program. Arcaneum is then next to it or behind it, and the eyes of the game master are not on it.
- Assumption: a computer with mouse and keyboard.

The two tasks that shape the app: to drop names quickly in the preparation (FL-01), and to find and mark a shard in some seconds at the table (FL-08).

## 3. Flows

FL-01 to FL-10 are for the first release. FL-12 to FL-14 and FL-17 are for the timeline (release 2), and FL-16 is for the AI agent (release 3). FL-11 (the next group) and FL-15 (the players prevent an event) are removed, and their numbers are not used again. These requirements with priority 2 have no flow yet: pin (FR-09), earlier versions (FR-25), and changes to seeds that apply to old shards (FR-17 to FR-19, FR-22).

### Rules for all flows

These rules come from how the client works (section 2).

1. **There are no modes.** To prepare and to play, the game master uses the same view with the same actions. There is no edit mode, and no save button, because the app saves each change by itself (FR-23). With the timeline there is one exception, to look at another stage than now. FL-13 says how the app keeps it safe.
2. **A name is sufficient.** The app never asks for a text, a colour, a mark or a seed before it makes a shard. Everything can change at any time.
3. **Nothing moves by itself.** A shard stays where the game master put it until the game master moves it or starts the arrangement. Thus the memory for places stays correct.
4. **Each change in a sigil or a seed can be cancelled with Ctrl+Z, and applied again with Ctrl+Y** (FR-24, FR-58). If the change was in another place, the app goes there first, so that the game master sees what came back. After a large change (delete, arrange, move into another shard), a line at the bottom says what happened, with "Undo" next to it. After an undo, the same line says "Undone: Manor and the 9 shards in it are back." with "Redo". It stays until the next action.
5. **Escape goes one step back**: it ends the typing, then drops what the pointer carries, then closes the text, then removes the selection. With the timeline, the last step is back to now.
6. **A right-click shows what is possible:** on a shard all its actions, on the empty sky what can be added. Nobody must remember a key. Each of these actions also has a visible way, for a user who does not think of a right-click.
7. **Each action with a drag also has a way without a drag** (WCAG 2.2, criterion 2.5.7).
8. **A change belongs to the stage that you see** (release 2, FR-38). There are no special actions for the timeline: the game master moves, writes, adds and deletes as always. While the game master works, the app does not ask. It asks one time, when the game master leaves the stage (FL-17). The stage is always below the name of the place, and the line at the bottom names it too: "Butler is in Docks at stage 4."

| Use case | Flows |
|---|---|
| UC-01 Prepare a scenario | FL-01, FL-02, FL-03, FL-04, FL-05 |
| UC-02 Check the clues | FL-06 |
| UC-03 Arrange the sigil | FL-07 |
| UC-04 Use the sigil during the game | FL-08 |
| UC-05 Define a seed | FL-09 |
| UC-06 Manage arcana | FL-10 |
| UC-07 Prepare the stages of the story | FL-12, FL-13, FL-17 |
| UC-08 Use the stages during the game | FL-13, FL-14, FL-17 |
| UC-09 Prepare a scenario with an AI agent | FL-16 |

### FL-01 Add shards (UC-01; FR-01, FR-14)

This is the most frequent flow of the preparation.

1. Right-click the empty sky. A small menu opens, and "Add shard" is directly at the pointer.
2. Click "Add shard". A pale crystal appears where the right-click was, with the cursor in its name.
3. Type the name, and press Enter or click beside it. The shard is there. A crystal without a name disappears.

Two clicks and the name make a shard. The app does not start the next one by itself (client, 2026-12-28).

Other ways to the same result:

- **From a seed:** the menu also has the seeds, for example "Person". The new shard then has the colour, the start text and the marks of the seed. A seed with more than one shard appears as a set with its own names.
- **In or beside a shard:** a right-click on a shard has "Add shard inside" and "Add linked shard". For the first one, the app goes into the shard, and the pale crystal is there. On a revelation, the second one is "Add clue".
- **Without the right mouse button:** the button "Add" at the bottom left opens the same menu. Ctrl+N adds a shard at once. In both cases it comes to a free place near the middle of the window.

| Wrong turn | What happens |
|---|---|
| A mistake in a name | F2, or a click on the name of the selected shard, puts the cursor back in it. |
| The wrong place | Drag the crystal. Without a drag: Ctrl+X, click the new place, Ctrl+V. |
| No shard after all | Escape closes the menu, or removes the pale crystal. |
| The same name two times | Permitted. The search shows the place of each one. |

### FL-02 Fill in a shard (UC-01; FR-07, FR-16, FR-20)

1. Open the shard: double-click, scroll in, or Enter.
2. Click the name or the text and type. With the keyboard: Enter again puts the cursor in the text. A shard without a text shows "Write here" in this place.
3. Below the text are "Clue", "Revelation", "Colour" and "Image". The first two are switches, and the gem gets its new form at once. Thus the user learns what the forms mean. "Colour" opens the colour wheel (UI-16), and the crystal changes while the pointer moves on it. An image can also be dropped on the shard or pasted.
4. Go to the next shard with the arrow keys, or close the text. The app has already saved it.

**Colour without opening the shard:** a right-click on it shows the colours that the arcanum already uses. One click takes one of them, thus all places can be blue without a search for the same blue. The small wheel at the end opens UI-16.

**A shard with contents** does not open its text from outside, because a double-click enters it. Its text is inside, in the panel on the left. A click on the text there puts the cursor in it. An arrow at the edge of the panel, or Ctrl+B, hides and shows the panel. The app remembers this for all shards.

| Wrong turn | What happens |
|---|---|
| The file is not an image | "'notes.pdf' is not an image. Use a PNG, JPEG or WebP file." The shard does not change. |
| The wrong image or colour | Ctrl+Z, or select another one. All changes in the box for the colour are one step. |
| The colour is too dark to be visible in the sky | The app takes the darkest colour that is visible, and says so in the box. |

### FL-03 Connect two shards (UC-01; FR-03, FR-35)

1. Move the pointer to a crystal. A small spark appears at its side.
2. Drag the spark to another crystal and release it. The thread is there, with its direction.

Three variations:

- **To a new shard:** release the spark on the empty sky. A new pale crystal appears, already connected, with the cursor in its name.
- **Without a drag:** select a shard and press "Connect". The thread hangs on the pointer. Click the target.
- **To a shard in another place:** press "Connect". While the thread hangs on the pointer, the game master can enter and leave shards as usual, or type the name of the target. Click the target there.

| Wrong turn | What happens |
|---|---|
| The source has no mark "clue", and the target is a revelation | The thread is made. The line at the bottom says: "Butler is not a clue, so it does not count for Docks." with "Mark as clue" next to it. |
| The thread exists already | No second thread. The existing one shines for a moment. |
| The thread was a mistake | Click it and press Delete, or Ctrl+Z |
| No target after all | Escape |

### FL-04 Put a shard in a shard (UC-01; FR-02, FR-34, FR-56)

1. Drag a crystal over another crystal. The other one opens a little, and the words "Put in Manor" appear.
2. Release it. The crystal flies in. If "Manor" was a single shard, it now gets the gem of a shard with contents.

To take a shard out, enter "Manor" and drag the shard to a name in the path at the top left, for example "Harbour". Without a drag, in both directions: Ctrl+X, go to the other place, Ctrl+V. The threads stay connected.

| Wrong turn | What happens |
|---|---|
| Only passed over a crystal | Nothing. The words "Put in Manor" show before the release what will happen. |
| Released on the wrong crystal | "Butler is now in Manor." with "Undo" |
| A shard goes into its own contents | "Manor cannot go into Bloody letter, because Bloody letter is in Manor." Nothing changes. |

### FL-05 Delete (UC-01; FR-01, FR-24, FR-58)

1. Select one or more shards. More shards: Shift and click, or Shift and drag a frame on the sky.
2. Press Delete. There is no question, because undo brings everything back.
3. The line at the bottom says what is gone: "Manor and the 9 shards in it are deleted." with "Undo".

### FL-06 Give a revelation its missing clue (UC-02; FR-04, FR-05, FR-07, FR-16)

1. The text at the top right says "Docks needs 1 more clue", in each place. Click it. The app goes to the place where "Docks" is, and selects it. It does not enter "Docks", because the orbit is visible only from outside.
2. Click "Add clue" in the actions of "Docks", or the broken orange ring on the orbit. A new pale crystal appears beside "Docks". It is already a clue and already connected.
3. Type its name and press Enter. The ring closes, and the warning disappears.

An existing shard becomes the clue with FL-03.

Inside "Docks", the panel has "Add clue" too. The app then goes out first, because the new clue is beside "Docks" and not in it.

| Other path | What happens |
|---|---|
| "Manor" does not need clues | Remove the mark "Revelation". The orbit and the warning disappear. |
| A shard is only information | Remove the mark "Clue". The count goes down. |
| The game master accepts the warning | Do nothing. The warning never blocks an action. |
| More than one revelation needs clues | A click on "2 revelations need more clues" opens a list of their names. A click on a name does step 1. |
| The revelation is not there yet (release 2) | It has no warning at the top right, because nobody can see it in the sky. The warning is at the stage where it appears (FL-12). |

### FL-07 Arrange (UC-03; FR-08, FR-10, FR-28)

1. Select some shards, or none for all shards of this place. Shards inside other shards never move.
2. Press "Arrange". If the game master sees only a part of the place, the app first shows all of it, so that nothing moves unseen.
3. The crystals glide to their new places in less than one second, so that the eye can follow them.
4. The line at the bottom says "12 shards are arranged." with "Undo". Undo lets them glide back.

### FL-08 Find and mark at the table (UC-04; FR-11, FR-12, FR-27, FR-29)

This is the most important flow, because the players wait. There are two ways to the shard, and they end in the same place.

```mermaid
flowchart LR
  P[The players find something] --> A{What does the game<br>master remember?}
  A -->|the place| B[Click the crystal]
  A -->|the name| C[Ctrl+F, some letters, Enter]
  B --> F[Press F]
  C --> T[The app goes to the shard<br>and opens its text] --> F
  F --> R[Docks: 2 of 3 clues found]
```

1. **By place:** click the crystal. To read it also, double-click it.
2. **By name:** press Ctrl+F and type some letters, large or small. All other shards in view become dim, and nothing moves. Below the search text is a list with the results from the full sigil, at each depth, each with its place: "Wet boots, in Harbour". Enter goes to the first one and opens its text. The arrow keys select another one.
3. Press F, or the switch "Found". This is possible for each shard, not only for a clue. A star appears in the middle of its gem. If it is a clue, the light also runs to the revelation, and the line at the bottom says "Docks: 2 of 3 clues found".
4. Alt+Left goes back to the place where the game master was before the search.

By name, this costs approximately seven keys.

| Wrong turn | What happens |
|---|---|
| The wrong shard is marked | F again, or Ctrl+Z |
| No result | "No shard has 'wet bots'." All shards are dim, because none of them has the text (FR-27). |
| The result is inside a shard in view | This crystal stays bright and says "1 inside". |
| The search is not necessary now | Escape. All shards are bright again. |

### FL-09 Seeds (UC-05; FR-13, FR-14, FR-21, FR-32)

**Save:** select one or more shards, right-click, "Save as seed". The name of the shard is already in the field. Press Enter.

**Use:** right-click the sky and select one, for example "Person" (FL-01).

**Change:** "Change the seeds" in the same menu opens the settings of the arcanum at the seeds (UI-15). In the arcanum, "Settings" at the top right does the same.

1. Select the seed in the list on the left. Its name, colour, text, marks and image are on the right.
2. Change them. Each change applies at once, and "Undo" is in the last line. The top says "Changes here apply only to new shards."
3. Escape closes the settings. The game master is in the same place as before.

**A seed with shards in it,** for example "Ambush": "Change its shards in the sky" goes to them. There, everything operates as in a sigil. One step out comes back to the settings.

**A new seed from nothing:** "Add seed" below the list. Type the name and press Enter. The cursor is then in the text.

| Wrong turn | What happens |
|---|---|
| The name exists already | "There is already a seed 'Place'." With "Save as seed", there are also "Replace it" and "Use another name". |
| A seed is deleted | Shards that grew from it stay as they are. Undo brings the seed back. |

### FL-10 Sigils and arcana (UC-06; FR-15, FR-26, FR-31, FR-33)

**The arcanum is the outermost view, and each sigil is a crystal in it.** One step out of a sigil leads there. A new sigil is made like a new shard: right-click the sky, "Add sigil", type the name. There is no separate screen to learn. What a sigil is for, for example an adventure, a region or a time, is the decision of the game master.

- **Start:** the app opens the place where the game master stopped. At the table, this is the shortest path: no step.
- **First start:** an empty sky with two actions, "New arcanum" and "Open arcanum". A new arcanum needs a name and a folder.
- **Other arcanum:** a click on the name of the arcanum in the path shows the last arcana, "Open arcanum", "New arcanum" and "Show folder".
- **Other computer:** "Show folder" opens the folder of the arcanum. The game master copies it, and opens it on the other computer with "Open arcanum".
- **Second group of players:** copy the folder in the same way, before the first game, and open the copy. It is an arcanum of its own, with its own found marks and its own story (AS-42, FR-26). Both have the same name, so the list of the last arcana shows the folder below each name. The app does not remind the game master to make the copy (R-16).

| Wrong turn | What happens |
|---|---|
| Delete a sigil | The app asks, because undo does not bring a sigil back: "Delete the sigil 'The old mill' and its 34 shards? You cannot undo this." with "Delete sigil" and "Keep it" |
| A sigil from a later version | Its crystal is shattered, with "cannot be opened" below the name. A click says: "A later version of Arcaneum saved this sigil, so this version cannot open it. Install the later version. The file was not changed." |
| A damaged sigil | Its crystal is shattered. "The file of 'Shipwreck' is damaged, so Arcaneum cannot open it. The file was not changed. The other sigils work." with "Show folder" |
| The folder is not there | "The arcanum 'Drowned Coast' is not in D:\Games\Drowned Coast." with "Find it" and "Open another arcanum" |
| The folder has no arcanum | "There is no Arcaneum arcanum in this folder. Select the folder that has the name of the arcanum." |

### FL-12 Prepare the story in stages (UC-07; FR-36, FR-38, FR-47, FR-62, FR-72, FR-79)

1. Press "Timeline" at the bottom left, or Ctrl+T. A strip opens along the lower edge. A new sigil has one stage without a name.
2. Click "No name yet" above the strip, and type a name, for example "Saturday evening". The app does not check a date.
3. Press "Add stage". The new stage is an exact copy of the shown one and comes directly after it, with the cursor in its name.
4. Change what is different at this stage, as always: move a shard, write, add, delete, connect.
5. For a person who dies or a place that burns: right-click the shard, "Condition…", type "killed" and press Enter (UI-13).

The text above the strip then says what is different from the stage before. The game master does not write this list: the app compares the two stages.

- **A stage before the shown one, or to erase or delete stages:** "More" above the strip, or a right-click on the strip.
- **The sequence of the stages does not change** (FR-37 is withdrawn). Thus a drag on the strip only moves the view of it.
- **What is in a shard follows it.** If "Cook" becomes unavailable, the box lists the shards inside, all switched on. The game master switches off what stays available, for example "Letter" (FR-62).

| Wrong turn | What happens |
|---|---|
| The change was made at the wrong stage | Ctrl+Z. The name of the stage is at the top left and in the line at the bottom, so that this is visible at once. |
| A clue is gone from a stage on | A sign at the stage where this begins. The sentence is above the strip: "Bob is the killer then has 2 of 3 clues." It never blocks. |
| A revelation appears at a later stage with fewer than three clues | A sign at this stage, and the sentence "Secret cave appears with 2 of 3 clues." (FR-72). It is there at each shown stage, thus the game master sees it before the game. A third clue removes it. |
| A stage was deleted | Ctrl+Z. There is no question. The other stages stay as they are. |
| The last stage must be deleted | "A timeline needs one stage, so this one stays." (AS-47) |
| A stage has no name | It keeps its number. No message. |

### FL-13 Look at another stage (UC-07, UC-08; FR-39, FR-40, FR-44, FR-63)

1. In the open timeline, click a stage, or go to it with the arrow keys. It moves to the middle of the strip, its text stands above it, and the sky shows the sigil of this stage. All shards that are the same stay in their place.
2. Press "Back to now", or Escape. Or close the timeline.

If the stage that the game master leaves has changes, the app asks first (FL-17).

**The danger (R-14):** the game master looks ahead, somebody asks a question, and the answer comes from the wrong stage. Five things work against it, and the first three prevent it instead of only showing it:

1. **While there is a "Now", another stage exists only while the timeline is open.** Close it, and the sky shows now. Thus the state cannot stay behind unnoticed.
2. **To read ahead, nobody must leave now.** The names of all stages are in the strip. To drag it or to turn the wheel does not change the sky. Only a click on a stage does.
3. **A sigil always opens at now**, also after a restart. There is one exception: a stage with changes that wait for an answer (FL-17).
4. **The whole window looks different, not only one line of text.** The sky loses its colour, and a golden frame is around it. It is the only frame in the app. In the frame are the words "This is stage 4, not now. The players are at stage 3." and one button, "Back to now".
5. **This is so everywhere:** in the sigil, in each shard, in an open text, in the search and over an image.

Before the game there is no "Now". Then all stages are equal: no frame, no message and no lock (FR-43, FR-44).

| Other path | What happens |
|---|---|
| The different shard is inside another one | The outer one says "1 change inside", as in the search. A click on the name above the strip goes there. |
| The game master is inside a shard that is not there at this stage | The app does not throw them out: "Secret cave is not there at stage 3. It is there from stage 5 on." with "Go out" and "Show stage 5" |
| The search finds a shard that is not there at this stage | The result says "not here: from stage 4 on". Enter opens its text, and the sky stays at this stage. Its crystal is a pale outline as long as the text is open. |
| The search finds a text that is only at another stage | The result says "only at stage 4". Enter opens the shard as it is here, and the line at the bottom says: "'poison' is in the text of stage 4." with "Show stage 4" |

### FL-14 Let the story go on (UC-08; FR-41, FR-43)

Before the game: open the timeline, select the stage where the players begin, and press "Set as now". After that, the timeline can stay closed. While there is a later stage, its name is at the bottom right, for example "4 Sunday: the cook is killed", with the button "Next stage".

1. The players do something. Record it as always, for example with "Condition…" at "Butler".
2. The story comes to the next stage. Press "Next stage".
3. If the game master changed something at this stage, the app asks what happens at the later stages (FL-17). In the usual case, Enter is sufficient.
4. The crystals change. The line at the bottom names what is different: "Now is stage 4, 'Sunday: the cook is killed'. Cook: killed. Bloody knife is there. Butler is in Docks." with "Undo". Thus the game master can tell the players at once.

| Wrong turn | What happens |
|---|---|
| "Next stage" was a mistake, noticed at once | "Undo". It also takes back the answer of the question. |
| The same, noticed after a restart | Open the timeline, click the right stage, "Set as now" |
| The plan had no stage for this | "Add stage", and then "Next stage". The new stage is a copy, thus nothing is lost. |
| The story goes a different way, and the later stages are wrong | "Erase later stages", in the question or in "More" (FR-78). One undo brings them back. |
| A change at a stage before now | "Stage 1 is before now, so it is locked." with "Unlock the past". After that: "The past is open until 'Now' moves." |
| A new stage before now | "A new stage before now is not possible, because the past is locked." with "Unlock the past" |
| The last stage is now | The button "Next stage" is not there. |

The mark "Found" has no exception from the lock (FR-43). The players find things now, thus the game master marks the shard at the stage "Now", and the mark is the same at all later stages (AS-23).

**The players find something too early,** for example the bloody knife one stage before the plan. Search "knife" and press Enter. The text of the shard opens, with "Add it at stage 3". It is the same shard and not a copy, so its threads and its later stages stay (UQ-25).

### FL-17 Decide what happens at the later stages (UC-07, UC-08; FR-76, FR-77, FR-78)

The game master changed something at stage 3, for example killed the butler, and now goes to a different stage, adds one, or moves "Now". There are later stages, and the butler is alive there. **The app does not guess what is true there. It asks one time** (UI-17).

1. The box "What happens at the later stages?" opens. It has one row for each changed shard, with its changes. "Later stages too" is selected.
2. For a shard that is different only for a short time, select "Only this stage".
3. Press Enter for "Go to stage 4".

The sky stays at the changed stage until there is an answer. The answer and the step to the other stage are one step for undo.

**Why "Later stages too" is selected:** at the table, most changes stay true. A dead butler is also dead tomorrow. Thus the usual answer is one Enter.

**The exception:** if a later stage already has something else for the same part of the shard, nothing is selected, because this answer would replace the plan of the game master (R-24). The row says what is there: "Stages 5 to 7: in Docks. 'Later stages too' replaces this."

| Other path | What happens |
|---|---|
| The same answer for all | The first row, "All 4 shards" |
| A shard has no answer yet | "Select an answer for Butler first." The cursor goes to this row. |
| A change is not possible at a later stage | It is not made there, and the row says so before the answer: "Stage 4: Inn is not there, so Cook stays in Manor." |
| A shard becomes unavailable, but it is in a different place later | Only its condition changes there. The row says it: "All later stages: Butler is in Docks. This stays." Thus a dead butler does not walk to the docks without a word about it. |
| A container is deleted, but it holds another shard at a later stage | The other shard goes one step out, and the row says so (UQ-24). |
| A container and its contents changed in the same way | One row: "Lighthouse and the 6 shards in it". "Show the 6 shards in it" opens it, and then each shard can have its own answer. |
| Many shards only have a new position, for example after "Arrange" (AS-52) | One row: "29 shards, only a new position" |
| The later stages are all wrong now | "Erase stages 4 to 7", below the other buttons. The sky stays at the changed stage. |
| No time for this now, because the players wait | Escape, "Stay at stage 3", or a click beside the box. Nothing happens at the later stages, and the app asks again the next time. |
| The app or the sigil is closed with changes that wait | No question. The sigil opens at this stage the next time, and the app asks when the game master leaves it. |
| The change was cancelled with undo, or there is no later stage | No question |
| The wrong answer | Ctrl+Z. The changed stage is shown again, and the question is open again. |

The app never asks about two things: the mark "Found" (AS-23) and changes that come from a seed (AS-50).

**What stays weak (R-25):** a correction never goes back to an earlier stage. If the game master corrects a name at stage 4, the stages 1 to 3 keep the wrong one. The way is to go to the first stage, correct it there, and answer "Later stages too".

### FL-16 Work with an AI agent (UC-09; FR-48 to FR-55, FR-64 to FR-66)

The game master asks the agent in the chat of a different program. In Arcaneum:

1. New shards appear at free places, each with "new" below its name. The view does not move, and no existing shard moves. A line of its own at the bottom says "The AI agent works in Harbour: 5 new shards so far." with "Show". The game master can go on with their own work.
2. The line says "The AI agent is ready: 12 new, 1 changed, 1 deleted." with "Show". Nothing opens by itself.
3. "Show" opens the list on the right side (UI-14). A click on a name goes to the shard.
4. "Keep" closes the list and removes the words "new" and "changed". "Undo all 24 changes" removes the full result in one step.

The result is in the sigil before the game master looks at it. "Keep" is thus not a permission, and nothing waits for it.

| Other path | What happens |
|---|---|
| The game master changed something after the agent | Undo goes back in sequence (AS-34). The button says it before the click: "Undo all, and my 2 later changes". |
| The game master changed something while the agent worked | This stays when the result of the agent is undone (FR-53). |
| The agent stops before the end | After five minutes without a change: "The AI agent stopped before the end." with the same list and the same two buttons |
| The agent and the game master change the same shard | The change of the game master stays (FR-64): "The AI agent wanted to change Butler at the same time. Your text stays." |
| The agent makes a new sigil | In the arcanum, it has "new, by the AI agent" below its name. |
| The agent works more than once | The newest result is at the top of the list, and each one has its time. Undo starts with the newest. |
| The app was closed | The list stays until "Keep". It says "Arcaneum was closed after this, so Undo is not possible any more." |
| The agent tries something that it must not do | The agent gets the reason. The game master sees nothing, because nothing changed. |
| The first time | The access is off in each arcanum (FR-75). "Settings" in the arcanum, then "AI agent" (UI-15), and the switch. After that, there is a text for the agent with "Copy the text". |
| The access is off, and an agent asks | The agent gets no data, and it gets the reason. The game master sees nothing. |
| The game master switches the access off while the agent works | "The access is off, so the AI agent stopped. 5 new shards stay." with the same list and the same two buttons |
| The agent changes something, and there are later stages | The changes apply at the shown stage and at the later ones, as the agent selected. The app does not ask the game master (AS-51). |

### Keys

| Key | Action |
|---|---|
| Ctrl+N | Add a shard |
| Menu key, or Shift+F10 | The same menu as a right-click |
| Enter | Open or enter the selected shard. In an open text: write in it. |
| F2 | Change the name |
| F | Found, or not found. Only while a shard is selected. |
| Delete | Delete |
| Ctrl+F | Search |
| Ctrl+B | Show or hide the text of the shard that you are in |
| Ctrl+T | Open or close the timeline (release 2) |
| Ctrl+, | Settings |
| Left, Right in the timeline | The stage before, the stage after |
| Home, End in the timeline | The first stage, the last stage |
| Insert in the timeline | Add a stage after the shown one |
| F2, Delete in the timeline | Change the name of the stage, delete the stage |
| Left, Right on the colour wheel | Another hue. With Shift, larger steps. |
| Up, Down on the colour wheel | Stronger, paler |
| Ctrl+X, Ctrl+V | Take a shard to another place |
| Ctrl+Z, Ctrl+Y | Undo, redo |
| Arrow keys | Next shard |
| Tab | To the shards, then to the actions of the selected shard, then to the edge of the window. All shards together are one stop. |
| Backspace | One step out |
| Alt+Left | Back to the last place |
| Escape | One step back |

A single letter as a key for the full app is a problem for a person who uses speech input (WCAG 2.2, criterion 2.1.4). F is correct, because it works only on a selected shard. The M key of the sketch for "Pause motion" is not, thus the prototype uses Ctrl+M.

In the prototype, Alt+N and Alt+T replace Ctrl+N and Ctrl+T, because a browser keeps these two for itself.

## 4. Screen overview

All screens are drawn in [ui-wireframes.html](ui-wireframes.html), in grey, at the size of a small laptop (1366 × 768).

```mermaid
flowchart LR
  S["UI-07 Start"] --> N["UI-08 New arcanum"]
  S -->|open| C["UI-05 Arcanum"]
  N -->|create| C
  A(["App starts"]) --> M
  C <-->|enter, go out| M["UI-01 Sigil"]
  M <-->|enter a shard, go out| M
  M <-->|open, close| O["UI-02 Open shard"]
  M -->|Ctrl+F| F["UI-03 Search"]
  F -->|Enter| O
  M -->|right-click a shard| K["UI-09 Shard menu"]
  M <-->|right-click the sky| L["UI-04 Add menu"]
  C <-->|Settings| T["UI-15 Settings, with UI-06 Seeds"]
  L -->|change the seeds| T
  T <-->|shards of a seed, go out| M
  T -->|Colour| W["UI-16 Colour"]
  K -->|Colour| W
  O -->|Colour| W
  C -->|delete a sigil, close without a save| Q["UI-10 Question"]
  O <-->|click the image| I["UI-11 Image"]
  M <-->|Timeline, Ctrl+T| Z["UI-12 Timeline, release 2"]
  K -->|Condition| E["UI-13 Condition, release 2"]
  Z -->|leave a changed stage| X["UI-17 What happens at the later stages?, release 2"]
  M -->|Next stage| X
  M -->|Show| G["UI-14 Work of the AI agent, release 3"]
  C -->|Show| G
  T -->|Show it| G
  G -->|click a name| M
```

Two screens do almost all the work: UI-01 and UI-02. UI-01 and UI-05 are the same kind of screen (crystals in the sky) with different contents. UI-03, UI-04, UI-09, UI-13, UI-16 and UI-17 are small and on top of it, and it stays visible. UI-15 is the only page with an ordinary form. UI-12 is a strip at its lower edge, and UI-14 is on its right side. If the last arcanum is not there, the app starts with UI-07.

| ID | Screen | Use cases | Flows |
|---|---|---|---|
| UI-01 | Sigil, or the inside of a shard | UC-01 to UC-04 | FL-01 to FL-08 |
| UI-02 | Open shard | UC-01, UC-02, UC-04, UC-05 | FL-02, FL-06, FL-08 |
| UI-03 | Search | UC-04, later UC-07 and UC-08 | FL-08, FL-13, FL-14 |
| UI-04 | Add menu | UC-01, UC-05, UC-06 | FL-01, FL-09, FL-10 |
| UI-05 | Arcanum | UC-06 | FL-10 |
| UI-06 | Seeds, a part of UI-15 | UC-05 | FL-09 |
| UI-07 | Start | UC-06 | FL-10 |
| UI-08 | New arcanum | UC-06 | FL-10 |
| UI-09 | Shard menu | UC-01, UC-02, UC-04, UC-05, later UC-07 and UC-08 | FL-01 to FL-06, FL-08, FL-09, FL-12, FL-14 |
| UI-10 | Question | UC-01, UC-06 | FL-10 |
| UI-11 | Image | UC-04 | FL-08 |
| UI-12 | Timeline (release 2) | UC-07, UC-08 | FL-12 to FL-14, FL-17 |
| UI-13 | Condition (release 2) | UC-07, UC-08 | FL-12, FL-14 |
| UI-14 | Work of the AI agent (release 3) | UC-09 | FL-16 |
| UI-15 | Settings | UC-05, later UC-09 | FL-09, FL-16 |
| UI-16 | Colour | UC-01, UC-05 | FL-02, FL-09 |
| UI-17 | What happens at the later stages? (release 2) | UC-07, UC-08 | FL-17 |

## 5. Screens

The special cases of each screen are in "States", at the end of the screens. The sketch of the look has some controls in other places. For the place of a control, the wireframes and the prototype are correct. For the form and the light of a gem, the prototype is correct.

### The edge of the window

The same things are always in the same place, in each view and in an open shard:

| Place | Content |
|---|---|
| Top left | The way out: an arrow and the path, for example "← Drowned Coast / Harbour". Below it, the name of the place. |
| Left, only inside a shard | The panel with the text of this shard. The user can hide it. |
| Top right | Search. To the left of it, the warning for missing clues. In the arcanum, "Settings" has this place. |
| Bottom left | What you can do with the place: "Add", "Arrange". Not in an open shard. |
| Bottom middle | What happened last, with "Undo" |
| Bottom right | "Pause motion", minus, plus |

**Places for the later releases.** The first release leaves them empty, so that nothing has to move later:

| Place | Content | Release |
|---|---|---|
| Top left, below the name of the place | The shown stage: "Stage 3 Saturday evening", and "Now" if it has the mark. Not there while the sigil has only one stage and no mark. | 2 |
| Bottom left, after "Arrange" | "Timeline", and "Add stage" while the timeline is open | 2 |
| Lower edge, the full width, 116 px | The strip of the timeline (UI-12). All that is at the bottom moves up with it, and comes down when it closes. | 2 |
| Bottom middle, above the strip, 460 × 130 px | The text of the shown stage | 2 |
| Right side, 330 to 430 px | The work of the AI agent (UI-14). The search stays above it, and "Pause motion", minus and plus stay below it. | 3 |
| Above the bottom right | The name of the next stage with "Next stage", while the timeline is closed | 2 |
| Around the sky, and hanging from its top edge | The frame and the message of another stage than now | 2 |
| Above the bottom middle | The line of the AI agent, while it works and until its result is closed | 3 |

While the timeline is open, the line "What happened last" is at the left, above "Add", because the text of the stage has its place. The shards move up and become a little smaller, so that nothing covers them. The panel on the left can stay open.

The right side is a calm part of the sky with the same golden scale as the panel on the left, and the same arrow at its edge. The shards move aside for it. In a window of less than 1500 px, the panel on the left hides while the right side is open, and comes back after that. The game master can still open both.

**What you can do with a shard is at the shard:** below its name, and below its text when it is open. Thus the pointer has a short way, and the edge never changes when the selection changes.

### UI-01 Sigil

- Purpose: to build and to use one place. It is a sigil, or the inside of a shard.
- Content, in order of importance: the shards and threads; the panel, if the place is a shard; the actions of the selected shard; the warning; the search; the way out; "Add" and "Arrange"; what happened last.
- A sigil has only a name (FR-31), thus it has no panel.
- Actions of one selected shard: "Open" (a shard with contents: "Enter"), "Found", "Connect", "More". A revelation that needs clues also has "Add clue", in the orange of the warning.
- Actions of some selected shards: "Arrange", "Colour", "Connect", "More", and the text "3 shards selected".
- Moments: a new name, a thread on the pointer, "Put in Manor", the missing clue.
- Empty: "Nothing here yet. Right-click anywhere to add the first shard."

**The panel** shows the text of the shard that the user is in:

- Content, from top to bottom: the clue count with the names of the clues, if the shard is a revelation; the text; the image; "Linked with …"; "Found", "Connect", "More", and "Add clue" if clues are missing. The actions stay visible at the lower edge while the rest scrolls below them. The name is above it and stays at the same place when the panel is hidden.
- The user reads and writes in it as in an open shard. A long text scrolls. The wheel over the panel only scrolls: it never zooms and never leaves the shard.
- An arrow on its edge hides and shows it, also with Ctrl+B. The arrow is "<" while the panel is visible, and ">" at the left edge of the window while it is hidden. It has the gold and the light of the threads (client, 2026-12-28), and an area of 36 × 64 px for the pointer. Its names for a screen reader are "Hide the text of Manor" and "Show the text of Manor".
- There is one switch for all shards, and the app remembers it. At the first start, the panel is visible.
- The shards move aside, so that the panel does not cover them. If the window is so small that the names of the shards would touch, the panel lies on top of the shards instead. In the sketch this happens with 50 shards at 1100 × 700.
- The panel is 23.5 % of the window, with a minimum of 318 px and a maximum of 460 px. It is hidden while the text of another shard is open.

### UI-02 Open shard

- Purpose: to read a shard while playing, and to write in it while preparing. There is no difference between the two.
- Content, in order of importance: the name; "Clue for …" or the clue count; the text; the links; the image; the actions; the way out.
- Actions, always at the same height, so that they do not move from one shard to the next: "Found", "Clue", "Revelation", "Connect", "Colour", "Image", "More". They are below the text column and not in the middle of the window, because the lower point of the crystal is there. A revelation that needs clues also has "Add clue". The first three are switches, and a dark one is on.
- Empty text: "Write here". No image: the crystal and the text move to the middle. A click on the image opens UI-11.

### UI-03 Search

- Purpose: to find a shard in some seconds.
- Content: the search text with the number of results; the list; the sky with dim shards below it.
- Each result has a small gem in its form and colour, the name, a star if it is found, and its place, for example "Manor / Kitchen". If only the text agrees, one sentence of it is below the name. Results with the word in the name come first. The first result is selected.
- Nothing moves. A shard that holds a result stays bright and says "2 inside". The list can cover a part of the sky.
- Texts: "3 shards", "No shard has 'wet bots'.", "Enter: open", "Escape: stop"
- With the timeline, the search looks at all stages (FR-63). What is only at another stage comes last, and has this stage at the place of the path: "not here: from stage 4 on", "not here: until stage 2", "only at stage 4", "at stages 2 and 5".

### UI-04 Add menu

- Purpose: to add something. It opens with a right-click on the empty sky, or with "Add" at the bottom left.
- Content: "Add shard"; "From a seed" with the seeds, their colour, shape and name, and for a set the number of shards; "Change the seeds"; "Paste", "Arrange".
- In the arcanum (UI-05): "Add sigil", "Paste", "Arrange".
- "Add shard" is directly at the pointer. With more than ten seeds, the list of the seeds scrolls.
- After the selection, the pale crystal is at the place of the right-click: "Name of person".

### UI-05 Arcanum

- Purpose: to select, make and delete sigils. It is the outermost view.
- Content: the sigils as gems with contents, with their names, and "Docks needs 1 more clue" or "2 revelations need clues" if this is so; shattered crystals for sigils that the app cannot open; "Settings" at the top right, left of the search.
- Menu at the name of the arcanum: the last arcana, each with its folder below the name, "Open arcanum", "New arcanum", "Show folder". The folder is necessary, because the copy for a second group has the same name (FL-10).
- The search finds sigils by their names.
- A right-click on a sigil: "Enter", "Change name", "Copy", "Delete". On a shattered one: "Show the reason", "Show folder".
- Empty: "Nothing here yet. Right-click anywhere to add the first sigil."

### UI-06 Seeds

- Purpose: to change seeds. It is the first part of the settings (UI-15), and not a place in the sky: a place in the sky is something that the story can go to.
- At the top: "A seed is a shard that you prepare one time and use again and again. Changes here apply only to new shards."
- Left: the list. Each seed has a small crystal in its colour and form, its name, and below it "Clue", "Revelation" or "3 shards". Below the list is "+ Add seed", which stays visible when the list scrolls.
- Right, for the selected seed: "Name"; "Colour: green", which opens UI-16; the switches "Clue" and "Revelation"; "Text at the start"; "Add an image"; "Delete seed".
- A seed with contents says "It adds 3 shards and 2 threads: The attack, Leader, Hiding place." and has "Change its shards in the sky". The path there is "Drowned Coast / Settings".

### UI-07 Start

- Purpose: the first start, or a last arcanum that is not there.
- Content: "New arcanum", "Open arcanum", the last arcana.

### UI-08 New arcanum

- Content: the name; the folder, with a proposal; "Change"; "To use the arcanum on another computer, copy this folder."; "Create arcanum", "Cancel".
- After "Create arcanum", the arcanum is open and has one sigil, with the cursor in its name.

### UI-09 Shard menu

- Purpose: to show all actions of a shard with their keys. It opens with a right-click, or with "More".
- Order: "Open"; "Add shard inside", "Add linked shard" (on a revelation: "Add clue"), "Connect", "Delete a thread"; "Found", "Clue", "Revelation"; "Colour", "Image", "Change name"; "Cut", "Copy", "Save as seed", "Delete".
- With the timeline: "Condition…" after "Revelation", with "for example: killed" below it, or with the condition that the shard has. It opens UI-13.
- "Delete a thread" opens a list: "Butler → Manor". Without it, nobody could delete a thread with the keyboard only, because a thread can be selected only with the pointer.
- "Colour" is a row in the menu with the five colours that the arcanum uses most, as small crystals with their names for a screen reader. The small wheel at the end opens UI-16. A second menu would cost one more click.
- For a shard that is not there at this stage, its open text has only "Show stage 4" and "Add it at stage 3".

### UI-10 Question

- Purpose: to prevent a loss that undo cannot repair. There are only two cases.
- "Delete the sigil 'The old mill' and its 34 shards?" (with more than one stage: "…, at all 7 stages?"), "You cannot undo this.", "Delete sigil", "Keep it". Enter and Escape both keep the sigil.
- "Close, and lose the last 3 changes?", "They are not saved, because the disk D: is full.", "Close and lose them", "Keep it open". Enter and Escape both keep the app open.

### UI-11 Image

- Purpose: to see an image in the full window (FR-59). For a place, the image can be its map, and a map is too small in the panel.
- Content: the image; the name; the way out; minus and plus. The image fills the window as much as its shape permits, and nothing takes away a part of the window. The controls lie on top of it, with a soft shade behind them. Scroll to zoom, drag to move.
- It opens with a click on an image, in the panel or in an open shard. Escape, the way out, or a click beside the image closes it.

### UI-12 Timeline (release 2)

- Purpose: to prepare the story in stages, to see the sigil at each stage, and to let the story go on.
- Content, in order of importance: the next stage with "Next stage"; the mark "Now"; the shown stage with its text; the strip with all stages; "Add stage".
- **A strip along the lower edge.** The stages are small gems on a golden thread, from left to right. The distance between two stages is always 176 px, so that each one has space for its name. A window of 1366 px shows seven to eight stages, and one of 1920 px shows ten to eleven.
- **The shown stage is always in the middle**, and the sky shows it. The strip moves below it. A needle of light goes up from its gem to its text.
- Below each gem are the number and the name in a maximum of two lines. The shown stage has its full name above the strip.

| Stage | Gem | Thread |
|---|---|---|
| Until "Now" | Full, golden | Woven from three strands, with light that runs to "Now" |
| "Now" | Full, golden, with a strong light and the word "Now" next to it | The woven part ends here |
| After "Now", and all stages before the game | Empty, clear glass | One thin line |

- **The text above the strip** has these parts:
  - The name. A click puts the cursor in it. Without a name: "No name yet".
  - What is different from the stage before: "Since stage 3: Cook unavailable: killed, Bloody knife new, Butler now in Docks". The app compares the two stages. A click on a name goes to the shard. More than three: the first three and "2 more". Deleted shards, conditions and new shards come first. New positions are not in the list, and threads only if nothing else is different at this shard. Without a difference: "The same as stage 3". For the first one: "The first stage".
  - If this stage has changes and there are later stages: "You changed 2 shards here. When you go to another stage, the app asks about the later ones."
  - The warnings, and the actions
- While a shard is open for reading, or while a box is open, this text is hidden.
- **Actions of a stage:**

| Action | What it does |
|---|---|
| "Now" | A switch. It is on at the stage with the mark, and a click takes the mark away. |
| "Set as now" | At all other stages: it moves the mark here. Locked stages have it too, because a mistake must be easy to correct (FR-41). |
| "Next stage" | At the stage with the mark, if there is a later one |
| "Unlock the past" | At a locked stage |
| "More" | "Add stage after this one", "Add stage before this one", "Change name", "Erase later stages", "Delete stage" |

- **In a small window** (less than 1300 px), "Add" and "Arrange" are not at the edge while the timeline is open, because the actions of the stage need the space. They are in the right-click menu, and come back when the timeline closes. At another stage, the warning for missing clues is below the search in a window of less than 1240 px.
- **To look along the strip:** drag it, or turn the wheel over it. The sky does not change. The text of the shown stage is hidden while its gem is not in the middle, so that no text stands above the wrong gem. If "Now" is outside the window, a button "Now" with an arrow is at this end of the strip.
- With more stages than fit in two windows, a thin scale at the lower edge shows all of them, as a scroll bar. The part until now is golden.
- **Warnings** have a sign at the gem, at each shown stage. The sentence is above the strip when the stage is shown. It is also under the pointer, and a screen reader gets it with the stage. "Timeline" at the bottom left has the number: "Timeline, 2 warnings". A sign is only at the stage where the problem begins, and not at the stages before now. There are two warnings, and none of them blocks:

| Warning | When | Requirement |
|---|---|---|
| "Bob is the killer then has 2 of 3 clues." | The revelation has fewer clues than at the stage before, and too few. | FR-47 |
| "Secret cave appears with 2 of 3 clues." | A revelation is there from this stage on, with too few clues. | FR-72 |

- "Timeline" at the bottom left opens and closes the strip. Its small arrow shows the direction. To close it goes back to now, and asks first if the shown stage has changes (FL-17).
- The timeline belongs to the sigil. It stays open when the game master enters a shard, and closes when they go out to the arcanum. The seeds have no timeline (AS-36).
- When the stage changes, a shard with another position glides to it, and a shard that is not there any more fades. All others stay.

**Another stage than now:**

- The frame, the grey sky and the message: "This is stage 4, not now." / "The players are at stage 3." / "Back to now".
- A stage before now is locked. Each change there says why it is not possible, and offers "Unlock the past" (FR-43).

**While the timeline is open,** the name of a shard has below it what is different from the stage before: "new here", "moved here", or its state. An outer shard says "2 changes inside".

**Shards with time:**

| Case | What the user sees |
|---|---|
| Unavailable | A shattered crystal in its colour, and the state below the name: "killed". Without a state: "unavailable". It opens as always. In its text, the first line is "Unavailable since stage 4: killed". |
| A state, but available | The state below the name: "drunk" |
| A clue that is there only at a later stage | It counts. Its place on the orbit is a small clock. "3 clues, 1 appears later" |
| A clue that became unavailable and is not found | It does not count. Its thread is silver and not golden, and its place on the orbit is the broken orange ring. |
| A found clue that became unavailable | It counts. Its star stays in the middle, between the pieces. |

### UI-13 Condition (release 2)

- Purpose: to say that the players cannot use a shard any more, or to give it a state. It opens at the shard, also from an open text, and the text stays open.
- Content, from top to bottom: "Condition of Cook"; "at stage 4, 'Sunday: the cook is killed'"; "available", "unavailable: the players cannot use it any more"; for a shard with contents "Also unavailable, because inside:" with one switch for each; "State" with a field for a short text; "Set", "Cancel".
- For a shard that is available and has no state, "unavailable" is selected already, and the cursor is in "State". Thus "killed" and Enter are sufficient. For "drunk", the game master selects "available" first.
- If an unavailable container becomes available again, the contents that became unavailable with it follow: "What became unavailable with it is available again too." (AS-38)
- With more than four shards inside, the line says "because inside (10 shards):", and the list scrolls.
- Nothing applies before "Set". All of it is one step for undo.
- To move, delete or rename a shard at a stage, there is no box. This works as always (rule 8).

### UI-14 Work of the AI agent (release 3)

- Purpose: to see what the agent did, and to keep it or to take it back.
- Content, in order of importance: the sigil and the time; "New: 12 shards, 9 threads, 1 stage" with the names and their places; "Changed: 1 shard" with the names and what changed, for example "text"; "Deleted: 1 shard" with the names and "was in Kitchen"; "Keep", "Undo all 24 changes"; "Undo is possible until you close the app."
- A long part shows five names and then "7 more shards, 9 threads, 1 stage".
- A click on a stage opens the timeline at it. A click on a changed shard opens its text. Until "Keep", the old text is below the new one under "Before", so that the game master can copy from it.
- "Keep" is the selected button. Enter presses it, and Escape closes the list without a decision.
- Before the first result, there is nothing to show. The text for the agent is in the settings (UI-15).

### UI-15 Settings

- Purpose: what belongs to the full arcanum, and not to a place in it. It opens with "Settings" in the arcanum, with "Change the seeds" in the menu "Add", or with Ctrl+, from each place.
- A page over the dimmed sky, with an ordinary form. At the table nobody needs it, thus it can cover the shards. Escape, the cross, or a click beside it closes it.
- Parts: "Seeds" (UI-06). In release 3 also "AI agent": the switch "AI agents on this computer can read and change this arcanum while Arcaneum is open." It is off in each arcanum until the game master switches it on (FR-75). Below it: "This is off until you switch it on, for each arcanum. An agent can send what it reads to the company that supplies it." (R-19). While it is on, there is also a text to copy for the agent. At the end is its last work with "Show it" (UI-14). The architect decides how an agent reaches the app, thus this text can change. As long as there is only one part, there are no tabs.
- Each change applies at once. The last line says what happened, with "Undo", as in the rest of the app.

### UI-16 Colour

- Purpose: to give one or more shards a colour. It opens next to the crystal, which changes at once, so that the game master sees the real glass and not only a sample.
- **The wheel:** the angle is the hue, and the distance from the middle is the strength. The middle is white. Around it is the golden scale of the astrolabe.
- "Brightness" is a slider. "R", "G", "B" and "Hex" are fields, for an exact colour.
- "In this arcanum": the colours that shards already have, the most frequent first, and always clear glass.
- The brightness has a lower limit of 35 %. A darker colour would disappear in the sky: "This is the darkest that is visible in the sky."
- A dark colour makes the gem a little darker, with a minimum of 52 % of its light. Thus brown and orange are different, but a dark gem never looks like a dim one.
- The app calculates the pale light in the glass and the large first letter from the colour, and never uses the colour itself for letters. Thus each colour is permitted, and the text stays readable.
- "Ready", Escape, or a click beside it closes the box. All changes in it are one step for undo.
- Wrong values: "Numbers from 0 to 255.", "Six signs, for example #3fa96b." The crystal keeps its colour until the value is correct.
- For a screen reader, each colour has a name, for example "dark green", and the wheel says the hue and the strength.

### UI-17 What happens at the later stages? (release 2)

- Purpose: after the game master changed a stage, to say what is true at the later stages (FL-17).
- It opens when the game master leaves a changed stage that has later stages. At the table it is at the bottom right, and with the open timeline it is above the strip, so that the names of the later stages stay visible.
- Content, in order of importance: "What happens at the later stages?"; "You changed 4 shards at stage 3, 'Saturday evening'."; the table; "Go to stage 4", "Stay at stage 3"; "Does the story go a different way now?" with "Erase stages 4 to 7".
- The first button says what the game master wanted to do: "Go to stage 4", or "Add the stage".

**The table** has two columns to select: "Later stages too" and "Only this stage". The first row is for all shards together. Each other row has the name of a shard, and below it:

| Text | Example |
|---|---|
| What the game master changed | "unavailable: killed", "moved from Manor to The Anchor", "new", "deleted", "new text", "new name, before: 'Butler'", "thread to Docks" |
| With a sign: what a later stage has instead | "Stages 5 to 7: in Docks. 'Later stages too' replaces this." |
| What is not possible at a later stage, or stays different | "Stage 4: Inn is not there, so Cook stays in Manor." |

| The changes | What is selected | Enter does this |
|---|---|---|
| No later stage is different in the same part | "Later stages too" for all | Goes on |
| A later stage is different in the same part | Nothing for this shard, "Later stages too" for the others | Nothing. The cursor is on the first row without an answer. |

- The rows with deleted and unavailable shards come first, and new positions come last.
- A new or removed thread is in the row of the shard where it starts (AS-48).
- It does not block: the sky, the search and the open text stay available, and a click beside the box closes it without an answer.
- After the answer, the line at the bottom says "Butler changed at the later stages too, Cook only at stage 3." with "Undo".
- "Erase stages 4 to 7" is a line of its own below the buttons, because it is the largest step in the box. It has no second question, because one undo brings the stages back.

### States

The wireframes show these cases below "Special cases".

**Nothing there yet**

| Screen | State | What the user sees |
|---|---|---|
| UI-01 | New sigil, or a shard after its last inner shard is gone | "Nothing here yet. Right-click anywhere to add the first shard." The user stays there until they go out. |
| UI-02 | Only a name | "Write here" at the place of the text. The cursor is not there by itself: F must still mean "Found", and not write a letter. No empty frame for the image. |
| UI-03 | Before the first letter | "Last opened" with the last five shards |
| UI-04 | No seeds | "No seeds yet. Right-click a shard: 'Save as seed'." |
| UI-04 | Nothing was cut or copied | "Paste" is pale and does nothing. |
| UI-05 | No sigils | "Nothing here yet. Right-click anywhere to add the first sigil." |
| UI-06 | No seeds | "No seeds yet. Add one here, or right-click a shard in a sigil: 'Save as seed'." |
| UI-12 | Only one stage, in each new sigil | "There is only this stage. A new stage is a copy of it. Then change what is different there." with "Set as now", "More" and "Add stage" |
| UI-15 | No agent has worked yet | "No AI agent has worked in this arcanum yet." |
| UI-07 | First start | "New arcanum", "Open arcanum", without a list |

**Very much**

| Screen | State | What the user sees |
|---|---|---|
| UI-01 | 50 shards | All are in view, with smaller letters. More shards: the full view shows only colours and shapes, and the names come when the user comes nearer. |
| UI-01 | A very long name | Three lines, and then "…". The pointer, the selection and a screen reader give the full name. |
| UI-01, UI-02 | A very long text | It scrolls in its place. The actions stay visible. |
| UI-01 | More revelations need clues | "4 revelations need more clues". A click opens a list with the names and the numbers. |
| UI-01 | The sigil needs more than half a second to open | The sky and the name are there at once, with "Opening Harbour…". QR-01 permits 2 seconds. |
| UI-03 | Many results | The number, and a list that scrolls. Names with the word come first. |
| UI-03 | No result | "No shard has 'wet bots'." All shards are dim (FR-27). |
| UI-04, UI-09 | The pointer is near the edge of the window | The menu opens to the other side, so that all entries are visible. |
| UI-05 | 100 sigils (FR-15) | The same as many shards. The search finds them by name. |
| UI-12 | 100 stages (QR-05) | The strip opens at the shown stage. A long name has two lines and then "…". The scale at the lower edge goes to each part of the timeline with one drag. |
| UI-13 | A shard with 10 others inside becomes unavailable | "Also unavailable, because inside (10 shards):" The list scrolls, and its last visible line is cut, so that the user sees that there is more. |
| UI-17 | 40 changed shards | Containers and new positions are one row each. The list scrolls, its lower edge becomes dim while there is more, and the buttons stay visible. |
| UI-06 | 40 seeds | The list scrolls, and "+ Add seed" stays visible. |
| UI-16 | More than twelve colours in the arcanum | The twelve most frequent |
| UI-12 | A long path next to the message of another stage | The path becomes shorter in its middle: "Drowned Coast / … / Manor". The message never moves. |
| UI-14 | The agent added 100 shards | The numbers, five names for each part, and the rest after a click |

**Something went wrong**

| Screen | State | What the user sees |
|---|---|---|
| All | The disk is full | "Not saved since 21:40. The disk D: is full. Free some space. Arcaneum tries again by itself." with "Try now" and "Save in another folder" |
| All | The folder is gone, for example a removed drive | "Not saved since 21:40. The folder is not there: D:\Games\Drowned Coast. Connect the drive again." with the same two actions |
| All | No permission to write | "Not saved since 21:40. Arcaneum cannot write in D:\Games\Drowned Coast." with the same two actions |
| UI-10 | The user closes the app, and something is not saved | "Close, and lose the last 3 changes?" |
| UI-01 | After a sudden stop (QR-02) | The same place opens. "Arcaneum stopped suddenly. Everything until 21:40 is here." |
| UI-01, UI-02 | An image is missing | "The image is not in the folder of the arcanum: chart.jpg" with "Select" and "Remove". All other things work. |
| UI-01, UI-02 | A wrong file is dropped | "'notes.pdf' is not an image. Use a PNG, JPEG or WebP file." Nothing changes. |
| UI-05 | A sigil cannot be read (FR-33) | A shattered crystal. The reason and the next step are in FL-10. |
| UI-07 | The last arcanum is not there | "The arcanum 'Drowned Coast' is not in D:\Games\Drowned Coast." with "Find it" and "Open another arcanum" |
| UI-08 | No name | "Type a name." at the field |
| UI-08 | The folder has an arcanum already | "There is already an arcanum in this folder." with "Open it" |
| UI-08 | The folder cannot be used | "Arcaneum cannot write in this folder. Select another one." |
| UI-12 | A revelation has too few clues from a stage on (FR-47, FR-72) | A sign at its gem, and the sentence above the strip. The button "Timeline" says "Timeline, 1 warning". |
| UI-17 | A shard has no answer yet | "Select an answer for Butler first." The row has a mark at its side, and the cursor goes to it. |
| UI-17 | A change is not possible at a later stage (FR-77) | "Stage 4: Inn is not there, so Cook stays in Manor." It is visible before the answer. |
| UI-12 | A change at a stage before now (FR-43) | "Stage 1 is before now, so it is locked." with "Unlock the past". A shard that was dragged goes back to its place. |
| UI-12 | The last stage must be deleted | "A timeline needs one stage, so this one stays." |
| UI-01 | The shard that the user is in is not there at this stage | "Secret cave is not there at stage 3. It is there from stage 5 on." with "Go out" and "Show stage 5" |
| UI-14 | The agent stopped before the end | "The AI agent stopped before the end. It made no change for 5 minutes." with the list |
| UI-14 | The access was switched off while the agent worked (FR-75) | "The access is off, so the AI agent stopped. 5 new shards stay." with the list |
| UI-02 | The agent and the user change the same shard | "The AI agent wanted to change Butler at the same time. Your text stays." |
| UI-08 | The name has a letter that the folder cannot have, for example ":" | No message. The name stays as it is, and only the folder gets a space in its place: "Curse: The Mill?" has the folder "Curse The Mill". |

Rules for these messages:

- **A message about lost or unsaved work stays until the problem is gone.** The app has no save button, thus this message is the only warning. It is above the line at the bottom middle, on all screens. The user can continue to work.
- All other messages are in the line at the bottom middle, and go away with the next action.
- A message says what happened and what to do next. It has a sign, and not only a colour. A screen reader reads it without a change of the focus (WCAG 2.2, criterion 4.1.3).
- A message about a field is at this field. The button "Create arcanum" always works, and it shows what is missing. A pale button does not say why it is pale.
- A second start of the app with the same arcanum shows the window that is already open, so that two windows never write to the same folder.

Cases that cannot happen: a lost connection (QR-04, no network), a missing login or permission for a person (one user), and a change by another person at the same time (section 3 of the requirements). The AI agent can change something at the same time (release 3), see FL-16.

### Prototype

[ui-prototype.html](ui-prototype.html) is one file. It opens in a browser without a network. It starts in "Harbour", and all that you do in it stays in this browser.

| Address | What it shows |
|---|---|
| `ui-prototype.html` | All releases, with the tab "Prototype" on the right edge. In this tab, you can switch between the three releases and open each of the 48 special cases. "The example from the start" brings the first data back. |
| `ui-prototype.html?test` | The first release for a test with people. No tab, and the same start for each person. |
| `ui-prototype.html?test=2` | The same, with the timeline |
| `ui-prototype.html?test=3` | The same, with the AI agent |

The data is the example of the requirements: the arcanum "Drowned Coast" with "Harbour" (40 shards, 7 stages, "Now" at stage 3), "The old mill" and others, and a second arcanum, "Curse of the mill".

**Only simulated:** the windows that select a file or a folder, the errors of the disk, and the AI agent, which always does the same work. A message says so where it matters.

**A good first look at the gems:** in the tab "Prototype", the four cases under "The gems". Then open "Wet boots" in "Harbour", and switch "Clue", "Revelation" and "Found" on and off.

**A good first look at the new timeline:** in the tab "Prototype", select "The question about the later stages". Or start from the beginning: kill the butler with "Condition…", and press "Next stage".

### Spaces

There are two kinds of shards:

| | Single shard | Shard with contents |
|---|---|---|
| Shape | A blade, a kite or a drop (section 6, "The four gems") | A broad block |
| In the glass | Its colour, and a star if it is found | Another cosmos, and a star if it is found |
| When the user comes near | Its text opens next to it, in the same sky | The user flies into it, to a new sky |

**Each shard with contents is a space of its own.** The sigil is the outermost space. A space has its own places, its own zoom and its own sky. Thus the number of shards in a shard has no limit from the design, and a shard far inside has the same size on the screen as a shard outside.

**The text of a single shard opens in the sky, to the right of its crystal.** From left to right (values for a window of 1920 × 1080):

1. The crystal, 860 px high, on the left. It moves slowly, as always. A clue is wide, thus it is only 570 px high, and the text and the image keep their size.
2. The text, in a column of 560 px, which is approximately 55 letters in a line. From top to bottom: the name, "Clue for …" or the clue count, the text, the links.
3. The image, if there is one, 400 × 500 px. It has no edge and disappears into the sky.

Details:

- A thread of light goes from the crystal to the name and becomes the line below it. It shows which crystal the text belongs to. It has the colour of the shard, so that it is not a link.
- The first letter of the text is large and has the colour of the shard, as in a manuscript. It stands on the first line and starts at the left edge of the text, so that the first word stays one word. It is 2.6 times as large as the text. To copy the text or to hear it with a screen reader gives the full word.
- Behind the text, the sky is dark and calm. There is no panel and no frame.
- All other names disappear while a text is open. The crystals to the left become dim, and the crystals and links behind the text disappear.
- The group of crystal, text and image is always in the middle of the window. In a small window the image becomes smaller first, and then the column. A text that is too long becomes a little smaller, and after that it scrolls in its place. A text of 85 words does not need this.
- From far, a single shard shows only its name and its colour. When the user scrolls and the crystal gets a height of 490 px (a clue: 325 px), it goes to its place by itself, and the text opens. After a double-click, the text is there after approximately one second.

A shard with contents shows the start of its text below the crystal from a height of 470 px. In its space, the full text is in the panel on the left (UI-01).

### Travel

| To do this | Do this |
|---|---|
| Read a single shard | Scroll to it, or double-click it, or select it and press Enter |
| Go from one text to the next | Arrow keys |
| Close the text | Scroll out, or click the empty sky, or Backspace, or Escape, or the arrow at the top left |
| Enter a shard with contents | Double-click it, or scroll until the crystal fills the window, or select it and press Enter |
| Go out one level | Backspace, or scroll out past the full view, or the arrow at the top left, or the minus button at the widest view |
| Go out some levels | Click a name in the path |
| Show or hide the text of the shard that you are in | The arrow at the edge of the panel, or Ctrl+B |
| Follow a link | Click a name in the text, or double-click a gate |

- To enter a shard with contents is a flight of 1.5 seconds: the crystal comes near, the light bends in the glass, and the sky that was in the crystal becomes the sky of the new space. To go out is the same flight backwards. The user can turn back during the flight.
- One scroll movement enters one shard, not two. A scroll out stops at the full view, and a second one goes out of the space. Thus the user does not fall through some levels.
- If the operating system asks for less motion, there is no flight. The new space or the text appears at once.
- When the user goes out, the shard that was left is selected. Thus the user sees where the way went.

### Links and spaces

- If both ends are in the same space, the thread goes from crystal to crystal. If an end is deeper, the thread goes to the crystal that holds it.
- **If an end is outside the space, the thread goes to a gate** (FR-57). A gate is the gem of the far shard in its own form, with 72 % of its size and 50 % of its light, with its name and its place: "Bob is the killer, in Harbour". The user can read a single shard at its gate, without a change of space.
- Links of the shard whose space it is are in the panel, as text. Links of a single shard are in its text. A click goes to the other shard.
- A thread bends around crystals and names.

### Texts in the sketch

| Place | Text |
|---|---|
| Top right, one revelation | "Docks needs 1 more clue" |
| Top right, more than one | "2 revelations need more clues" |
| Revelation | "2 of 3 clues, 1 more needed", "3 clues, 2 found" |
| Clue | "Clue for Docks", "Found. Clue for Docks" |
| Panel | "Linked with Butler" |
| Shattered crystal | "cannot be opened" |
| Gate | "Docks", "in Harbour" |
| Actions | "Enter" or "Read", "Mark as found", "Not found yet", "Back to Manor". The wireframes replace them with "Open", "Found" and the arrow in the path. |
| Always | "Pause motion" or "Resume motion", minus and plus |

## 6. Rules for looks

Each sigil is a part of the cosmos. **A shard is a crystal that levitates in it, and in each crystal there is another cosmos.** Light is what the players know.

This rule decides between two possible forms: glass and light before stone, metal and wood; empty space before frames and panels; real light before a drawn effect.

| Element | Looks like | Reason |
|---|---|---|
| Sigil | A real photo of a nebula, dark and calm, with near stars that shift when the view moves | Each space has a different sky, so the user knows where they are. |
| Lines in the sky | A very faint chart of the heavens, with script from a manuscript of magic (*Clavicula Salomonis*, 18th century) | It makes the space arcane and not technical. |
| Shard | One gem of dark glass with large, uneven faces. Its form shows its kind: see "The four gems". It levitates, moves slowly, and bends the light of the sky behind it. It has no base. | The full shard is the crystal (client). |
| Colour of a shard | The colour of the glass and of the light in it | Colour is content (FR-20). |
| Name of a shard | Letters under the crystal. The name of a clue is golden. | The glass stays free, and the name is always readable. |
| Shard with contents | A broad block. The sky of its own space is visible in it, in the colour of the shard. | Easy to distinguish (client). The shape shows it also at a small size and without colour. |
| Sigil in the arcanum | The same block, without a star | A sigil has no mark "Found". |
| Sigil that cannot be opened | The block in pieces that drift slowly apart, without colour, without light and without a sky inside. "cannot be opened" is below the name. | Client. Something is broken, and it is not only dim. The pieces keep the form of the crystal, so that the user sees what it was. |
| Unavailable shard (release 2) | Its own gem in one of the four forms, broken but still together. It keeps its colour. If it is found, its star stays between the pieces. The state is below the name in slanted letters: "killed". | FR-40. Broken in the story, and not in the computer. |
| Another stage than now (release 2) | The sky loses its colour. A double golden line is around it, and the message hangs from this line like a sign. | FR-44. Now is alive and has colours. The crystals keep theirs, because colour is content. |
| Timeline (release 2) | A dark strip with the golden scale of an astrolabe at its upper edge. The stages are slender gems on a thread, the same two things that the sky is made of. The past is gold and has moving light, the future is clear glass on a thin line. | Client: like the timeline of the map of Roshar, but in our style. The story is a thread that is woven until now. |
| The shown stage (release 2) | One line below the name of the place: the number in gold, the name in white, and a small golden light with "Now" | It belongs to the title, because it answers "where am I?" in the story. |
| Colour wheel | The full circle of hues with the golden scale of the astrolabe around it | The sky has the same scale. |
| Settings | A calm, dark page with a thin golden edge, over the dimmed sky | It is not a place in the story, thus it has no crystals and no sky of its own. |
| Panel | A darker, calm part of the sky, with a fine golden scale at its edge like the one of an astrolabe. The arrow that hides it has the gold of the threads, and no form of its own. | Long text needs a calm ground. It is a part of the sky, and not a box on top of it. Only a shard has the form of a crystal, thus a control never has it (client, 2026-12-28). |
| Text of a single shard | Letters in the empty sky next to the crystal, with a thread of light below the name and a large first letter | The client wants the text there and not in the crystal. A page of a manuscript of magic, but without the page. |
| Image of a shard | A picture that appears in the sky next to the text, without an edge. Dark paintings get more light, and bright ones less. | In the glass it was too small to recognise a face. |
| Revelation | A drop, with a thin orbit around it. The orbit lies below the middle of the gem. | A revelation is visible from far. The orbit never covers the star. |
| Clue count | One small body on the orbit for each clue, and never fewer than three places | FR-04 |
| Missing clue | An empty ring with a broken orange line | FR-05 |
| Clue that appears later (release 2) | A full thin ring with the hands of a clock | FR-47. It counts, but it is not there yet. |
| Found shard of each kind | A white star in the exact middle of the gem, light on the faces around it, and a glow in its colour behind the gem. A small golden star is next to the name. | FR-11. The star answers one question: do the players know it? |
| Found clue, at its revelation | Its body on the orbit is golden and bright. The body of a clue that is not found is dark glass. | FR-12. Golden, so that the star of the gem stays the only white light. |
| Dim shard | The same gem with less light: 22 % in a search, 42 % while another shard is selected, 28 % behind an open text. The name keeps enough contrast. | It is darker and not transparent. Otherwise, the threads behind it are visible in the glass. |
| Thread from a clue to a revelation | Fine golden threads that weave around each other and run to the body on the orbit | FR-03, FR-04 |
| Other link | One silver thread of light beads, with an arrow | It does not count as a clue. |
| Shard under the pointer | Its full gem becomes slightly lighter, in its own pale light. There are no lines on its edges. | Client, 2027-01-01. It says "you can click this". |
| Selected shard | The same slight light, a little stronger, and an underlined name. Its links become bright, and all other shards and links become dim. | FR-29. The slight light has no star, thus it does not look like "found". |

Rules:

- **All links always move** (client, 2026-12-28). The movement goes to the target of the link.
- "Pause motion" and the M key stop all movement and start it again. WCAG 2.2, criterion 2.2.2, requires this for a movement of more than five seconds. If the operating system asks for less motion, everything stands still from the start.
- "Found" is a star and a glow, and not only more brightness: a white gem that is not found is brighter than a dark blue one that is found. The golden star next to the name repeats it.
- When the game master marks a shard as found, its star appears in approximately half a second. If it is a clue, one run of light goes along the thread to the orbit, and the body there becomes golden. The mark is set at once and does not wait for the light.
- The chart and the script in the sky are decoration. No function depends on them.
- No meaning depends on colour alone.
- **Each sign has one meaning.** The form says what it is: shard, clue, revelation, or a shard with contents. The star says if the players know it. Whole or broken says if they can use it. An underlined name, with bright links and dim neighbours, says that it is selected. The frame around the sky says when: now or another stage. The colour belongs to the game master. Thus a found clue that is destroyed is a broken kite with a star.
- Controls to select are dark while they are off, and golden with a point while they are on. A white one looks as if it is on.

### The four gems

The client wants to see the kind of a shard at once (2027-01-01). The forms, the glass and the light are accepted. Values are for a zoom of 100 %, in the units of the sky.

| Kind | Form | Glass | Movement | Height | Half width | Half width of the orbit |
|---|---|---|---|---|---|---|
| Shard | A slender blade with two points | Soft, flowing light | Turns | 235 | 42 | – |
| Clue | A small, wide kite. If it is found, rays fall from it. | Fine, crisp fibres | Sways | 190 | 82 | – |
| Revelation | A tall drop, widest below the middle | Fine, crisp fibres | Turns | 262 | 68 | 89 |
| Shard with contents | A broad block: a roof of large faces, a large window, straight sides, a blunt foot | Soft, flowing light, and its own sky in it | Sways, so that the window stays in front | 272 | 99 | 117 |

- **One light.** Its place is the exact middle of the gem at each angle. The faces at the back catch it, and each face gets its own share. Only the star is white. There are no clouds, lines or drawn stars in the glass.
- **Not found:** the same glass with 42 % of the light (a shard with contents: 26 %, because its sky has its own light), without the star and with only a weak glow.
- **No two gems are equal.** The small differences come from the ID of the shard, so a shard always has the same gem.

**A shard with more than one mark** has one form, and the other marks keep their own signs. What is in the shard comes first, then "revelation", then "clue":

| Marks | Form | What shows the rest |
|---|---|---|
| Clue and revelation | Drop | Golden name, and the golden thread that starts here |
| Clue with contents | Block | Golden name, and the golden thread that starts here |
| Revelation with contents | Block | The orbit |
| All three | Block | The orbit, the golden name and the golden thread |

This sequence follows from what the game master does with the shard: a double-click enters a block and reads all others, thus a wrong form would be a wrong promise. An orbit is visible on each form, but nothing else shows the contents. For a screen reader, the name says all of it: "Docks, found, holds 3 shards, clue, revelation".

**The orbit** lies below the middle, by 16.5 % of the height (block: 22.5 %). Its half height is 7 % (block: 8.5 %).

**When a mark changes,** the old gem fades and the new one appears at the same place, in half a second. With less motion, it is there at once. The size can change, but no other shard moves (rule 3 of the flows). Thus two gems that were very near can touch.

**Special gems:**

| Gem | Looks like |
|---|---|
| New shard without a name | Pale and half transparent, already in the form that it will have: "Add clue" gives a kite. |
| Sigil in the arcanum | A block without a star, because nothing in the arcanum can be found. The prototype gives the sigils different colours, but only as an example: a sigil has no colour of its own (FR-31). |
| Unavailable | Eleven pieces that stay close. The form stays readable. If it is found, the star stays between the pieces. |
| Sigil that cannot be opened | Eleven grey pieces that drift apart, without a star and without a sky |
| Gate | The form of the far shard, small and dim. An orbit is only at the shard itself. |
| Small gem in a list, a menu or the settings | A line drawing of the same four forms in the colour of the shard |
| Stage in the timeline | A slender gem, golden or empty. It is not a shard, and its form has no meaning. |

**The two shattered crystals (R-17)** cannot be confused, for three reasons. Each one alone would be sufficient:

| | Unavailable shard | Sigil that cannot be opened |
|---|---|---|
| Where | Only in a sigil | Only in the arcanum. The two are never in the same view. |
| Form | One of the four forms in its colour, with its star if it is found. The pieces stay together. | Always the block, grey and without a star. The pieces drift apart. |
| Words below the name | The state: "killed" | "cannot be opened" |
| A click or double-click | It opens like each other shard | The reason, and what to do |
| Threads | It keeps them | It has none |

The sketch shows them next to each other with `?two` at the end of its address. The timeline in the sketch is the old one with events. The prototype has the new one.

- There are no bars, and only one panel in the first release, for the text of the shard that the user is in. There is only one frame, and it always means: this is not now. The other controls are text at the edge of the window, with a soft shade behind them, because a bright thread can go there.
- The sky never becomes as bright as the text. The sketch limits it.

Letters: Junicode for names, Alegreya for all other text. Junicode follows printed books of the 17th century, but it is easy to read. Both have the SIL Open Font License and Polish letters.

Colours in the sketch: blue for places, green for persons, honey for clues, violet for conclusions, wine red for groups and dangers, clear grey for things. These six are only the start of the sample. The game master can use each colour (client, 2026-12-28), and the meaning of a colour is free. The letters never have the colour itself: the light of a shard is its colour with 74 % white in it.

Contrast, measured on the finished picture at a bright place behind each text, in all 10 spaces and in the text of all 30 single shards of the sketch, at 1920 × 1080:

| What | Worst value | Minimum |
|---|---|---|
| Names of shards and gates, also over the glow when all shards are found (2027-01-01) | 5.0:1 | 4.5:1 |
| Text of a single shard | 9.8:1 | 4.5:1 |
| Text in the panel, also with a bright crystal behind it | 11.0:1 | 4.5:1 |
| Buttons, names of places and path | 10.6:1 | 4.5:1 |
| Threads against the sky | 4.5:1 | 3:1 |
| Names and states of shards on the grey sky of another stage | 5.1:1 | 4.5:1 |
| Text in the strip of the timeline | 12.4:1 | 4.5:1 |
| Message of another stage, with its button | 11.1:1 | 4.5:1 |

The dark halo around the letters is not counted. The values are for the sketch, not for each possible sky.

The parts that only the prototype has, measured in the same way at 1600 × 900:

| What | Worst value | Minimum |
|---|---|---|
| Names of dim shards, in a search (2027-01-01) | 5.5:1 | 4.5:1 |
| Names of dim shards, while another shard is selected (2027-01-01) | 5.9:1 | 4.5:1 |
| Menus | 6.4:1 | 4.5:1 |
| Arcanum: names and warnings | 7.3:1 | 4.5:1 |
| Start, with its message | 7.5:1 | 4.5:1 |
| Search with its results | 7.7:1 | 4.5:1 |
| Boxes: condition, the question about the later stages, colour, new arcanum, questions | 10.1:1 | 4.5:1 |
| Settings | 11.3:1 | 4.5:1 |
| List of the AI agent | 11.3:1 | 4.5:1 |
| Text of the shown stage, above the strip | 9.6:1 | 4.5:1 |
| The next stage at the bottom right | 12.6:1 | 4.5:1 |
| Actions at a shard, line at the bottom, "Not saved" | 10.3:1 | 4.5:1 |

### Check of the prototype

Checked on 2026-12-28 in Chrome, with real mouse and keyboard input. After the change from events to stages, all checks ran again.

| Check | Result |
|---|---|
| Use cases, flows and screens | Each of the nine use cases has a flow, and each screen belongs to a use case. |
| Requirements for the stages | The acceptance examples of FR-36, FR-38 to FR-41, FR-43, FR-44, FR-47, FR-52, FR-53, FR-62, FR-63, FR-72, FR-74 to FR-79 are correct in the prototype. For FR-75, only the part that the game master sees was checked, because the prototype has no real agent. |
| Special cases | All 48 open without an error (2027-01-01). No button leaves the window, and each one is at least 24 × 24 px (2026-12-28, 44 cases; the four new ones have no new buttons). |
| Keyboard only | All main flows are possible: add, write, connect, delete a thread, find, mark, change the stage, answer the question, undo. The focus is always visible. |
| Undo or a question | Each change has undo. The two losses that undo cannot repair ask first (UI-10). |
| Largest data | 300 shards and 100 stages: the sigil opens in 0.5 s (QR-01 permits 2 s), and another stage in 0.1 s (QR-05 permits 0.2 s). The question after a change of all 300 shards opens in 0.05 s. |
| Text at 200 % | The first release is complete and readable. With the open timeline, nothing overlaps, but the shards become very small. The client does not need this case (Q-47). |

**Errors that this check found, and that are corrected:**

| Rule | Error | Now |
|---|---|---|
| The user is not lost (Nielsen 1 and 3) | The warning "Docks needs 1 more clue" led into "Docks", but the ring for the missing clue is outside. | The warning selects "Docks" from outside, and "Add clue" is in its actions. |
| The actions are visible (Nielsen 6) | In the panel, a large image pushed "Found", "Connect" and "More" out of the window. | They stay at the lower edge of the panel. |
| Keyboard (WCAG 2.1.1) | A thread could be deleted only with the mouse. | "Delete a thread" in the menu of a shard |
| Order of the focus (WCAG 2.4.3) | Tab went from shard to shard and selected each one, so it never came to the actions of the right shard. | All shards are one stop. The arrow keys go between them, and Tab goes to the actions. |
| Errors are prevented (Nielsen 5) | To scroll towards one crystal could open the text of its neighbour. | Only the crystal under the pointer opens. The sketch of the look still has this error. |
| Text at 200 % (WCAG 1.4.4) | With the open timeline, some buttons lay on top of others. | See UI-12, "In a small window" |
| Undo is always possible (Nielsen 3) | Ctrl+Z did nothing while a box was open. | It works in UI-16. |
| Errors are prevented (Nielsen 5) | "Also unavailable, because inside:" showed four shards of ten, and nothing said that the list scrolls. | The line has the number, and the list shows a half line at its end. |

**Errors that the check of the stages found.** All of them are corrected in the prototype and in this document:

| Rule | Error | Now |
|---|---|---|
| One word, one meaning (Nielsen 4) | At another stage, a button "Now" moved the mark, and a button "Back to now" went back. At the table, somebody could press the wrong one. | "Set as now" moves the mark. |
| The user sees the state (Nielsen 1) | Controls that were off were white, and looked as if they were on. | They are dark. |
| The user sees the state (Nielsen 1) | In a low window, the question ended with a full row, and nothing said that there is more. | The lower edge becomes dim while there is more. |
| Only what is necessary (Nielsen 8) | The list of differences had up to six lines, and covered the names of shards. | A maximum of three shards, and no threads if something else is different |
| Only what is necessary (Nielsen 8) | After "Arrange", the question had a note for each shard with another place. | One row without these notes |
| Speed (QR-05) | With many threads, another stage needed 0.8 s, because the app found a new way for each thread. | 0.1 s. The threads start as simple curves, and find their ways after that. |
| Speed (QR-01) | With 110 threads between random shards, the first opening needed more than 6 s, for the same reason. | 0.5 s, also with 300 threads |

**Check of the gems (2027-01-01).** In Chrome, in all four forms, found and not found, whole and broken, with each combination of marks, in eight colours, and with 50 shards of mixed kinds in a window of 1366 × 768. The forms stay different there. These errors are corrected in the prototype and in this document:

| Rule | Error | Now |
|---|---|---|
| One sign, one meaning (Nielsen 4) | The orbit crossed the star of a revelation. | It lies below the star. |
| One sign, one meaning (Nielsen 4) | A found clue on the orbit was whiter than the star of the gem. | It is golden. |
| The user sees the state (Nielsen 1) | Dim gems were transparent, and threads were visible in them. | They are darker, and not transparent. |
| The user sees the state (Nielsen 1) | The pieces of a broken gem lay so close to the light that it looked as if it was found. | Without the mark "Found", they get a third of the light. |
| The form stays readable | The pieces of a wide gem had straight cuts at its sides, because the old crystals were more slender. | The pieces fill the full form. |
| Contrast (WCAG 1.4.3) | In a search, the names of dim shards had only 3.4:1. The value of 5.8:1 in the earlier version of this document was wrong. | 5.5:1 |
| Name, role, value (WCAG 4.1.2) | A screen reader did not say "clue" and "revelation". The form now shows them, thus it must say them. | Both words are part of the name. |
| Less motion | After "Found" was removed, the light had no correct value. | It goes out at once. |

**What stays weak:** the app has no help (Nielsen 10). The first shard, the empty places and the menus explain themselves, but nothing explains the four forms, the orbit, the star, the lock and the crystals with "in Harbour" below their name. The form changes at the moment when the user switches a mark, and the seeds show it next to their name, thus the user can learn it. The test with people shows if this is sufficient.

With 50 shards and threads between random shards, some threads go through names. At the brightest point of such a thread, a name has only 1.8:1, as before the new gems. The dark halo of the letters is not counted. In the app, the threads go around the names (section 7).

**Not tested:** Firefox, a slower graphics card, touch, a screen reader, and real people.

## 7. Needs for the UI toolkit

- Custom shaders with several passes. The program calculates the glass for each picture: it follows the light through the faces of each crystal. There are no prepared pictures of crystals. A gem has up to 45 faces. The glass has two kinds of light in it (soft, or fine fibres), and one star at the exact middle of the gem, also for the pieces of a broken one. The new glass replaces the old one everywhere.
- A sky for each space. The sketch has 10 photos with approximately 0.9 MB. 
- A sky with continuous zoom and drag, and a flight between two of them, where both are drawn for a moment.
- Text over the picture that stays sharp, and that a screen reader can read.
- An algorithm that puts new shards in free places, and one that leads the threads around crystals and names. Both must know how much of the window the panel takes. The ones in the sketch are too simple for 400 links. In the prototype, one thread needed up to 60 ms to find its way. Thus a sigil must open with simple curves, and the threads find their ways after that (QR-01: 300 shards in 2 seconds).
- Continuous drawing, because the links always move. The app must stop drawing when its window is not visible, or when the movement is off.
- A simpler picture for a computer without a fast graphics card. The sketch lowers its resolution when it is slow. The simpler picture needs all four forms, whole and broken, and it must show the star of a found shard.
- A gem that changes into another form while it is visible: two gems at the same place for half a second
- A way to read the "less motion" setting of the operating system.
- Glass in each colour, calculated from one value, and a change of it in each picture while the pointer moves on the colour wheel.
- For the settings, ordinary controls that a screen reader knows: a list, text fields, switches, tabs, and a control for a colour. The wheel itself is a control of our own.

For the later releases:

- The picture of a full sigil at a different stage in 0.2 seconds, with 300 shards and 100 stages (QR-05). The threads must not find new ways in this time: a thread can start as a simple curve and find its way after that.
- 100 exact pictures of 300 shards, in the memory and in the file. Most shards are the same at most stages, thus the app must store an equal shard only one time. The prototype does this, and it also makes the comparison of two stages fast.
- The comparison of two stages, for each part of each shard: UI-12 and UI-17 are built on it.
- The changes of a stage that wait for an answer must still be there after a restart (FR-76, acceptance 6).
- A sky that can lose its colour, and crystals that break. Each shard can become unavailable, thus the pieces of each crystal must be ready or fast to calculate. In the prototype, the pieces of one gem need 11 ms, and another stage can break many gems at the same time (QR-05: 0.2 seconds).
- A horizontal strip with 100 stages that follows a drag and the wheel without a delay. A thread with moving light goes through it.
- A table with two columns to select, which works with the keyboard and with a screen reader: each control says the name of its row and of its column.
- Changes from outside, from the AI agent, that appear within two seconds without a move of the view or of the focus (FR-65).
- An undo that knows steps of the agent and steps of the user (FR-53, AS-34).

Speed of the sketch in Chrome on the computer of the client (RTX 5070), 1920 × 1080: 60 pictures per second in the sigil, with 50 crystals in one space, with an open text, and in the flight into a shard. One picture takes 2 to 4 ms. The value changes with the other programs that use the graphics card. Measured again on 2027-01-01, without the window around it: 50 mixed gems need 4.4 ms for one picture (calculated at 3840 × 2160 and then made smaller). The old prototype needed 3.6 ms with 50 single shards. At 60 pictures per second, one picture can take 16.7 ms. Not tested: a slower graphics card, WSL, Firefox, and 300 shards.

## 8. Decisions, assumptions and open questions

The status "Proposal" shows that the decision comes from the designer, and that the client did not comment on it separately. All proposals were approved together with this document on 2026-12-28, also the ones for the stages (UD-85 to UD-97, and the changed ones UD-51 to UD-53, UD-57, UD-61, UD-63 and UD-80). The proposals for the gems (UD-101 to UD-108) were approved on 2027-01-01.

These numbers are removed and not used again: UD-46, UD-54, UD-73 and UD-75 (a second group in the same arcanum, AS-42), and UD-56, UD-64, UD-71, UD-72, UD-74, UD-76, UD-78, UD-79 and UD-81 to UD-83 (events).

| ID | Item | Status |
|---|---|---|
| UD-01 | The three looks of the first draft | Rejected by the client on 2026-12-28 |
| UD-02 | The detective board with paper and cord | Replaced by UD-06 on 2026-12-28 |
| UD-03 | From far only the name and the colour, and only the outer shard, at each depth | Decided by the client on 2026-12-28. The seventh version does it with spaces (UD-17). |
| UD-04 | A fixed set of colours | Rejected by the client on 2026-12-28. UD-69 replaces it. |
| UD-05 | Images keep their colours, and their edges disappear in the sky. A wide picture is cut to a high one. | Approved by the client on 2026-12-28, with the look |
| UD-06 | The codex, the gems and the circles. It answers Q-09 of the requirements. | The idea stays. The third version felt like a cheap mobile game (client, 2026-12-28). UD-18 replaces it. |
| UD-07 | The orbit of a revelation stays visible from far. It is more than "name and colour", but without it the game master must open each shard to find a missing clue. | Approved by the client on 2026-12-28, with the look |
| UD-08 | A container has a fixed size, and the shards in it become smaller. The sketch has a maximum of five shards in one container. | Rejected by the client on 2026-12-28: the number must not matter. UD-17 replaces it. |
| UD-09 | Real photos of the sky, a real manuscript and real oil paintings in the sketch, not drawn imitations | Approved by the client on 2026-12-28, with the look |
| UD-10 | All links always move, not only the selected ones | Decided by the client on 2026-12-28. The button that stops them is my addition (WCAG). |
| UD-11 | The app has a small number of gem cuts for each colour, and shards share them. The sketch has two or three. | Not necessary now: each crystal is calculated. |
| UD-12 | A shard looks like a raw, broken stone | Rejected by the client on 2026-12-28: too much mineral, not enough magical. UD-14 replaces it. |
| UD-13 | The light sinks to the foot when the user comes near, so that the text has a dark ground | Not necessary now: the text is not on the crystal. |
| UD-14 | A shard is a regular gem that shines from inside, like the second picture of the client. The picture itself is not used in the sketch, because its licence is not known. | The regular gem stays. The base is rejected by the client on 2026-12-28. |
| UD-15 | The page is in the night, and the gems are the light | Replaced by UD-18 on 2026-12-28 |
| UD-16 | A container stands on stone and opens as a well with a pool of stars. The stone comes from the base in the picture of the client. | Rejected by the client on 2026-12-28 |
| UD-17 | Each shard is its own space, and to enter a shard is to travel to a new space | Decided by the client on 2026-12-28. Only for shards with contents (UD-21). |
| UD-18 | The cosmos with levitating glass crystals | Accepted by the client on 2026-12-28 |
| UD-19 | Gates show the links that leave a space. Without them, a link to another space is invisible. | Approved by the client on 2026-12-28, with the look |
| UD-20 | A shard without contents also opens as a space, and it is the place to read | Rejected by the client on 2026-12-28. UD-21 replaces it. |
| UD-21 | The user zooms in on the crystal of a single shard and reads the text in it, in the same space | The zoom in the same space stays. The client moved the text out of the crystal on 2026-12-28 (UD-24). |
| UD-22 | A single shard is slender, a shard with contents is wide | The difference is decided by the client on 2026-12-28. The shapes are approved with the look on 2026-12-28. UD-99 replaces the shapes. |
| UD-23 | A shard gets the gem of a shard with contents when it gets its first inner shard, and loses it with the last one | Proposal. UD-106 says how it looks. |
| UD-24 | The text of a single shard opens in the sky to the right of its crystal | Decided by the client on 2026-12-28 |
| UD-25 | The image is next to the text, and not in the glass | Approved by the client on 2026-12-28, with the look |
| UD-26 | The first letter is a normal book letter. A gothic letter was tested: H looked like "1A" and O like a zero, which is slow to read at the table. | Approved by the client on 2026-12-28, with the look |
| UD-27 | A click on the empty sky closes the text | Approved by the client on 2026-12-28, with the look |
| UD-28 | The large first letter is in line with the text | Decided by the client on 2026-12-28. A letter over two lines, with the text around it, was tested: it moves the second paragraph to the right when the first one has only one line. |
| UD-29 | There are no modes: to prepare and to play, the game master uses the same view with the same actions | Proposal, after "fully flexible" (client, 2026-12-28) |
| UD-30 | After a name and Enter, the next new shard is ready at once | Rejected by the client on 2026-12-28. UD-41 replaces it. |
| UD-31 | The app does not ask before it deletes shards. Undo brings them back. It asks before it deletes a sigil. | Proposal |
| UD-32 | A thread to an unmarked shard is made, and the app offers the mark "clue". It does not set the mark by itself, because of FR-04, acceptance 2. | Proposal |
| UD-33 | A click on the empty ring of an orbit makes the missing clue | Proposal |
| UD-34 | The arcanum is the outermost view, with the sigils as crystals. The seeds have a view next to them. | The seeds as a crystal are rejected by the client on 2026-12-28, and UD-70 replaces this part. The rest is a proposal. |
| UD-35 | The search goes through the full sigil, at each depth, and shows a list with the place of each result | Proposal, because the client uses the name and the place (2026-12-28) |
| UD-36 | The actions of a shard are at the shard, and the actions of the place are at the edge. In the sketch of the look, all of them are at the bottom left. | Proposal |
| UD-37 | "Found" is a switch with one text. A button that changes between "Mark as found" and "Not found yet" makes the user think if the text is the state or the action. | Proposal |
| UD-38 | A new arcanum starts with one sigil, and the cursor is in its name | Proposal |
| UD-39 | The words of the app come from gems and the arcane: "Shard", "Constellation", "Seed". Words that game masters already use stay. "Map" is only an image of a place. | Decided by the client on 2026-12-28. UD-98 replaces "Constellation", and makes one exception: game masters use the word "campaign". |
| UD-40 | The app does not know sessions. It holds a prepared world, and the game master plays it as often as necessary. | Decided by the client on 2026-12-28 |
| UD-41 | A new shard comes from a right-click and "Add". A visible button and a key do the same, because a right-click is invisible for a new user and not possible with the keyboard only. | The right-click is decided by the client on 2026-12-28. The button and the key are my addition (WCAG). |
| UD-42 | A sigil that the app cannot open is a shattered crystal | Decided by the client on 2026-12-28. The form in the sketch is a proposal. |
| UD-43 | The text of the shard that the user is in has a panel on the left, which can be hidden. The shards move aside for it. Before, only the start of the text was visible, and the full text covered the shards. | Decided by the client on 2026-12-28. The details (one switch for all shards, visible at the first start, Ctrl+B, the image in the panel) are proposals. |
| UD-44 | An image opens in the full window | In the requirements since 2026-12-28 (FR-59) |
| UD-45 | The app starts in the place where the game master stopped | Proposal |
| UD-47 | A message about unsaved work stays until the app has saved | Proposal |
| UD-48 | The search shows the last opened shards before the first letter | Proposal. The requirements do not name it (FR-27). |
| UD-49 | "All shards in view" (FR-08) means all shards of the place, also the ones that are outside the window at this zoom. If the app arranged only the visible ones, they could land on the others. The app shows the full place first. | My reading of the requirement |
| UD-50 | The timeline is a horizontal strip at the lower edge. The shown stage is always in the middle, and its text stands above it. | Decided by the client on 2026-12-28, with the map of Roshar as the example. The strip moves, so 100 stages keep their full size. The price: only seven to eleven stages are visible at the same time. |
| UD-51 | While there is a "Now", another stage exists only while the timeline is open. When it closes, the sky shows now. | Proposal, against R-14. The price: to work at another stage, about 250 px of the height belong to the timeline. |
| UD-52 | At another stage than now, the sky has no colour and a golden frame. The frame is the exception to "no frames". | Proposal, against R-14 |
| UD-53 | The next stage is always visible at the table, with "Next stage" | Proposal, so that the story goes on with one click |
| UD-55 | An unavailable shard keeps its colour, its light and its form. A sigil that cannot be opened loses its colour and its light. | Proposal, against R-17. That both are shattered is decided by the client. |
| UD-57 | A warning is at the stage where the problem begins, and not at all stages after it | Proposal, for UC-07. A sign at each later stage would repeat the same sentence many times. |
| UD-58 | The work of the AI agent is in the sigil at once. "Keep" only closes the list. | Follows from Q-27: the agent needs no permission |
| UD-59 | The button for undo says how many own changes go with it: "Undo all, and my 2 later changes" | Proposal, because of AS-34 |
| UD-60 | The list of the agent stays until "Keep", also after a restart, but then without undo. The old text of a changed shard stays visible as long. | Proposal. FR-52 does not say how long. |
| UD-61 | The mark is "Now", and the action to move it is "Set as now" | "Now" is in the requirements (FR-41). "Set as now" is a proposal. |
| UD-62 | The buttons at the lower edge move up when the timeline opens. The strip does not lie above them. | Proposal. The strip is at the edge as in the example, and nothing covers a shard. |
| UD-63 | To look along the strip does not change the stage. Only a click or an arrow key does. | Proposal, against R-14: to read ahead, nobody must leave now. |
| UD-65 | A click on the warning for missing clues selects the revelation from outside, and does not enter it | Proposal. The prototype showed that the other way is a dead end. |
| UD-66 | "Add clue" is a visible action while a clue is missing, and not only the ring on the orbit | Proposal. The ring is small, and nobody knows at first that it can be clicked. |
| UD-67 | "Delete a thread" is in the menu of a shard | Proposal, for the keyboard (WCAG) |
| UD-68 | A shard that moves to another sigil loses its threads to the old one, and the line at the bottom says so | Follows from AS-11 |
| UD-69 | Each colour is possible, with a wheel, a slider for the brightness, and numbers. The colours of the arcanum are next to it, because the same colour for all places is the usual wish. | Decided by the client on 2026-12-28. The form of the box is a proposal. |
| UD-70 | "Settings" has the seeds, and later the access of an AI agent. It is a page with a form, and not a place in the sky. | Decided by the client on 2026-12-28. The form is a proposal. |
| UD-77 | The darkest colour has a brightness of 35 % | Proposal, because a darker crystal is not visible in the sky |
| UD-80 | The warning for a later revelation is at the stage where it appears, and not at the top right | Follows from FR-72 and FR-47: the revelation is not in the sky yet, so the top right has nothing to go to. |
| UD-84 | For a second group, the app has no function and no reminder. The list of the last arcana shows the folder of each one. | Follows from AS-42. The risk is R-16. |
| UD-85 | There are no special actions for the timeline. Each ordinary change belongs to the shown stage. | Follows from the decision of the client that a stage is an exact snapshot (Q-50). It replaces "At an event" and "From now on". |
| UD-86 | The shown stage is always below the name of the place, at the top left | Proposal. Each change belongs to a stage now, thus the game master must always see which one it is. |
| UD-87 | The app says what is different from the stage before, above the strip and below the names. Nobody writes it. | Proposal. A stage has no list of changes any more, but at the table the game master needs one. |
| UD-88 | In the question, "Later stages too" is selected already | Proposal, because most changes at the table stay true. The price: a change that is true only for a short time needs one more click. |
| UD-89 | If a later stage is different in the same part, nothing is selected, and the game master must choose | Proposal, against R-24. A fast Enter must not replace a plan. |
| UD-90 | If a shard becomes unavailable and is in another place later, the question says that the place stays | Proposal. The client saw a dead butler who walked to the docks. FR-77 changes only the condition, thus the app must at least say it. |
| UD-91 | A container with its contents is one row in the question, and new positions are one row. Both can be opened. | Proposal. FR-76 needs each shard, but 40 rows for one deleted house are too many. |
| UD-92 | The question does not cover the timeline and does not block. To close it is not an answer. | Follows from FR-76, acceptance 5. The place of the box is a proposal. |
| UD-93 | "Erase later stages" has no second question | Proposal, because one undo brings the stages back (FR-78). It is apart from the usual buttons. |
| UD-94 | In the box "Condition", "unavailable" is selected already, and the cursor is in "State" | Proposal. "Killed" is the most frequent case at the table. |
| UD-95 | A shard that is only at other stages can be added at the shown stage. It is the same shard, and not a copy. | Proposal, for things that the players find too early. See UQ-25. |
| UD-96 | A sigil with changes that wait for an answer opens at this stage, and not at now | Follows from FR-76, acceptance 6. It is the only exception to UD-51. |
| UD-97 | A new stage can stay without a name | Proposal. The number is sufficient, and at the table there is no time for a name. |
| UD-98 | "Campaign" is now "Arcanum" (plural "arcana"), and "Constellation" is now "Sigil". "Arcanum" means a secret, and it is related to the name "Arcaneum". A sigil is a magic sign of points and lines, similar to shards with their threads. | Decided by the client on 2026-12-31 |
| UD-99 | Each kind has its own gem: a blade for a shard, a kite for a clue, a drop for a revelation, a block for a shard with contents. Dark glass, and one star in the exact middle. The small splinters around a shard with contents are gone. | Accepted by the client on 2027-01-01, with the eleventh study |
| UD-100 | Each kind lights up with the mark "Found", and only with it. A revelation does not light up by itself when all its clues are found. | Decided by the client on 2027-01-01 |
| UD-101 | A shard with more than one mark: contents come before "revelation", and "revelation" before "clue". The orbit, the golden name and the golden thread show the rest. | Approved by the client on 2027-01-01. The accepted study has this sequence in "Harbour". The price: a clue with contents is not a kite. |
| UD-102 | A sigil in the arcanum never has a star | Approved by the client on 2027-01-01, because it has no mark "Found" |
| UD-103 | The orbit lies below the star, and a found clue on it is golden | Approved by the client on 2027-01-01. In the accepted study, the orbit crossed the star. |
| UD-104 | The star of a found shard stays between its pieces when it becomes unavailable | Approved by the client on 2027-01-01. Found stays found (AS-23). |
| UD-105 | Dim is darker and not transparent. A gem under the pointer and a selected gem become slightly lighter. | The slight light is decided by the client on 2027-01-01. White edges on the faces were rejected. The dim gem is approved on the same day. |
| UD-106 | When the kind changes, the gem changes at its place in half a second. No other shard moves, also if two gems touch then. | Approved by the client on 2027-01-01. It follows rule 3 of the flows: nothing moves by itself. |
| UD-107 | The gem of an open clue is 570 px high, and not 860 px | Approved by the client on 2027-01-01. Otherwise, the image becomes smaller, because a clue is wide. |
| UD-108 | A dark colour makes a gem only a little darker | Approved by the client on 2027-01-01. The brightness of a gem must not look like a statement about "Found". |
| UQ-01 | The requirements do not include the zoom, the spaces and the travel. | Closed on 2026-12-28: FR-56 and FR-57. The design agrees. |
| UQ-02 | A shard that agrees with the search is in another space. | Closed on 2026-12-28: FR-27 has the proposal. |
| UQ-03 | A revelation in another space does not show its warning in the view. | Closed on 2026-12-28: FR-05 has the proposal. |
| UQ-04 | Is a total of 300 shards still correct? | Closed on 2026-12-28: yes, with all contained shards (AS-31, QR-01) |
| UQ-05 | How long is the text of a typical shard? | Answered on 2026-12-28: space for 85 words is sufficient. |
| UQ-06 | How many shards does the client put in one container? | Closed on 2026-12-28: the number must not matter (client). |
| UQ-07 | Does an arrangement include the contents of the shards? | Closed on 2026-12-28: no (FR-08). See UD-49. |
| UQ-08 | The requirements include undo, but not redo. | Closed on 2026-12-28: FR-58 |
| UQ-09 | Does undo work for seeds and for a deleted sigil? | Closed on 2026-12-28: for seeds yes, for a deleted sigil no (FR-24). |
| UQ-10 | The words of the requirements are different from the words of the app. | Closed on 2026-12-28: they are the same now, also "Seed". |
| UQ-11 | The requirements do not include a large view of an image. | Closed on 2026-12-28: FR-59 |
| UQ-12 | Must FR-30 be in the first release? | Closed on 2026-12-28: FR-30 is withdrawn, because a second group is a separate arcanum (AS-42). |
| UQ-13 | The timeline and the access for an AI agent have no flow and no screen. | Closed on 2026-12-28: approved in the requirements. FL-12 to FL-14, FL-16, FL-17, UI-12 to UI-14, UI-17. |
| UQ-14 | Do two groups play the same world in the same weeks? | Closed on 2026-12-28: it does not matter any more, because each group has its own arcanum (AS-42). |
| UQ-15 | A move by hand and an event change the same shard. | Closed on 2026-12-28: there are no events any more (Q-48 to Q-55). |
| UQ-16 | The players do something that nobody planned, for example they kill the butler. How is this recorded? | Closed on 2026-12-28: as an ordinary change of the shown stage (UC-08). |
| UQ-17 | FR-08 arranges the shards in view. A shard that is there only later has a place too, and an arranged shard can land on it. | Closed on 2026-12-28: FR-74 keeps these places free. |
| UQ-18 | Must the game master be able to switch off the access of AI agents? | Closed on 2026-12-28: yes, for each arcanum, and it is off at first (FR-75). |
| UQ-19 | With the open timeline and text at 200 %, the shards have only half of the window. | Closed on 2026-12-28: the client does not need this case (Q-47). |
| UQ-20 | Three requirements do not agree with the decision of the client in UD-71. | Closed on 2026-12-28: FR-47, FR-60, FR-61, FR-63 and FR-67 to FR-70 agree with it. |
| UQ-21 | Does one action for all unrelated events include the ones that were set aside before? | Closed on 2026-12-28: there are no events any more. |
| UQ-22 | The mark "cancelled" is removed after a second change of the story. | Closed on 2026-12-28: there are no events any more. |
| UQ-23 | An event makes a shard appear again. | Closed on 2026-12-28: there are no events any more. |
| UQ-24 | The game master deletes "Lighthouse" at stage 2 and selects "Later stages too". At stage 7, "The storm" is in "Lighthouse". By AS-33, "The storm" would disappear too, although nobody deleted it. Proposal: it goes one step out, and the question says so before the answer. The prototype does this. | Closed on 2026-12-28: FR-77 has the proposal. |
| UQ-25 | "Bloody knife" is there only from stage 4. The players find it at stage 3. The requirements do not say how the game master adds the same shard at an earlier stage. Proposal: its open text has "Add it at stage 3". It is the same shard, thus its threads stay, and the search finds it one time. The prototype does this. | Closed on 2026-12-28: FR-82 has the proposal. |
| UQ-26 | The game master changed the shown stage and then sets "Now" on this same stage. FR-76 says that to move the mark is to leave a stage. Proposal: here the app does not ask, because the shown stage stays the same. It asks when the game master goes to a different stage. The prototype does this. | Closed on 2026-12-28: FR-76 has the proposal. |
