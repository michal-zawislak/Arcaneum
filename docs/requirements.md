# Arcaneum: requirements

## 1. Status

- Status: Approved by the client on 2026-12-28
- Date: 2026-12-28

| Date | Change |
|---|---|
| 2026-12-27 | First draft: goal, first glossary, constraints and open questions. |
| 2026-12-27 | Answers to Q-02 and Q-03. Grimoire added as an external system. New: R-03, R-04, Q-09 to Q-12. |
| 2026-12-27 | Answers to Q-01, Q-04, Q-10 and Q-11. First use cases and functional requirements. New: AS-04 to AS-07, R-05, Q-13 to Q-16. |
| 2026-12-27 | Answers to Q-05, Q-06, Q-08 and Q-13. The mark "clue" is now on a node, not on a thread: FR-06 and AS-04 withdrawn. New: FR-16 to FR-19, AS-08 to AS-12, R-06, Q-17 to Q-20. |
| 2026-12-27 | Answers to Q-13, Q-18 and Q-19. The mark for an important node has the name "revelation". New: FR-20 to FR-30, QR-01 to QR-04, AS-13 to AS-17, R-07, Q-21, Q-22. |
| 2026-12-27 | Answers to Q-21 and Q-22. FR-17 to FR-19 have priority 2. FR-27 shows the results on the board. Final check: new UC-06, FR-31 to FR-35, R-08, Q-23, and acceptance examples for the quality requirements. |
| 2026-12-27 | Answer to Q-23. CON-01 has the versions of Windows and Linux. New: R-09, R-10. |
| 2026-12-28 | The client approved the document. |
| 2026-12-28 | Draft: the client requested a timeline and an access for an AI agent. New: R-11 to R-13, Q-24 to Q-28. No approved requirement changed. |
| 2026-12-28 | Draft: answers to Q-24 to Q-27. New: goals, scope, terms and use cases UC-07 to UC-09 for the two additions, AS-18 to AS-27, R-14 to R-16, Q-29 to Q-34. |
| 2026-12-28 | Draft: answers to Q-29 to Q-31 and Q-34. An event is now a numbered entry on the timeline of one board, and not a node. New: FR-36 to FR-57, AS-28 to AS-31, R-17, Q-35. Draft changes in FR-04, FR-05, FR-08, FR-20, FR-24, FR-27 and FR-30, also for UQ-02 to UQ-12 of ui-design.md. |
| 2026-12-28 | Answers to Q-28, Q-32, Q-33 and Q-35. The draft changes are now in the text of the requirements. "Node" is now "Shard" and "Board" is now "Constellation" (UQ-10 of ui-design.md). The rows above this row use the old words. Changed: FR-05, FR-08, FR-24, FR-27, FR-30, QR-04, CON-03. New: FR-58 to FR-66, QR-05, QR-06, AS-32 to AS-38, R-18, R-19. |
| 2026-12-28 | The client approved the document with the timeline and the access for an AI agent. |
| 2026-12-28 | The client selected the word "Seed" for "Template" (UD-39 of ui-design.md). Only the word changed. The rows above this row use the old word. |
| 2026-12-28 | Draft: after a story change, the app does not guess which events still occur (UD-71, UQ-16 and UQ-20 of ui-design.md). Changed: FR-41, FR-46, FR-47, FR-60, FR-61, FR-63, UC-08, AS-28, Q-32, and the terms "Timeline" and "Planned event". New: six terms, FR-67 to FR-71, AS-39 to AS-41, R-20, R-21, Q-36 to Q-39. |
| 2026-12-28 | Draft: answers to Q-37 to Q-39. A second group is now a separate campaign (AS-42). Withdrawn: FR-30, FR-46, FR-71, AS-28, AS-39, AS-41, R-20, and the terms "Group", "Plan" and "Group event". Changed: FR-26, FR-47, FR-67 to FR-69, UC-04, UC-06 to UC-08, AS-27, R-16, Q-16, Q-34, Q-36, section 3. New: FR-72, AS-42, R-22. |
| 2026-12-28 | Draft: answers to UQ-15 and UQ-21 to UQ-23 of ui-design.md. Changed: FR-60, FR-69, FR-70, UC-08, AS-21, AS-40, R-22. New: FR-73, AS-43, AS-44, Q-40 to Q-47. |
| 2026-12-28 | Draft: answers to Q-44 to Q-47 (UQ-17 to UQ-19 of ui-design.md). During the game, each move by hand into a different container applies from now on. Changed: FR-48, FR-73, UC-08, UC-09, AS-21, AS-44, R-19, R-22. Withdrawn: AS-43. New: FR-74, FR-75, AS-45, AS-46. The status of Q-07, Q-12, Q-14, Q-15, Q-17 and Q-20 now agrees with the approval. |
| 2026-12-28 | Draft: the client did not approve the rules for events, because they are too complex. There are no events any more. The timeline is a sequence of stages, and each stage is an exact snapshot of the constellation. "Moment" is now "Stage". The rows above this row use the old words. Changed: sections 2 to 4, UC-07 to UC-09, FR-36, FR-38 to FR-41, FR-43, FR-44, FR-47, FR-48, FR-52, FR-55, FR-62, FR-63, FR-72, FR-74, QR-05, AS-18, AS-23, AS-30, AS-33, AS-36, AS-38, R-11, R-14. Withdrawn: FR-37, FR-42, FR-45, FR-60, FR-61, FR-67 to FR-70, FR-73, AS-19 to AS-22, AS-27, AS-29, AS-32, AS-37, AS-40, AS-44, AS-45, R-21, R-22. New: FR-76 to FR-79, AS-47 to AS-52, R-23 to R-25, Q-48 to Q-55. |
| 2026-12-28 | The client approved the document with the stages of the timeline (FR-36 to FR-44, FR-76 to FR-79), the separate campaign for a second group (AS-42) and the switch for AI agents (FR-75). |
| 2026-12-28 | Draft: answers to Q-56 to Q-61 (also UQ-24 to UQ-26 of ui-design.md). Changed: FR-24, FR-25, FR-38, FR-43, FR-76, FR-77, UC-01, UC-06 to UC-08, AS-33, AS-43. New: FR-80 to FR-82, QR-07, AS-53 to AS-57, R-26, R-27, and the terms "Earlier version" and "One step out". |
| 2026-12-28 | The client approved the document with these changes. The client also decided that the earlier versions (FR-25) come in the same release as the timeline. Changed for this: the text about priorities in section 7, FR-25, R-26. |
| 2026-12-31 | The client selected the word "Arcanum" (plural "arcana") for "Campaign", and "Sigil" for "Constellation" (UD-98 of ui-design.md). Only the words changed. The rows above this row use the old words. |

## 2. Goal and success measures

The client is a game master. The client prepares role-playing game sessions as a board of connected notes, similar to a detective board.

Today the client uses Miro. Miro is a general mind map tool. It does not know the rules of scenario design, thus it does not fit the work of a game master.

The app must help the game master to prepare situations, not a fixed plot. It uses the methods of the blog The Alexandrian: scenarios made of nodes, and the Three Clue Rule.

Problems with Miro that the client named, and the related success measures:

| Problem today | Success measure |
|---|---|
| The client counts the clues by hand. | The app shows the number of clues for each revelation. The client does not count. |
| The client puts each note in its position by hand. | The app can arrange the shards automatically. |
| Miro limits the number of active boards. | The app has no limit for the number of sigils. |
| Miro does not look good to the client. | The client approves the look of the app. This occurred on 2026-12-28, see ui-design.md. |

Goals of the two additions:

| Addition | Success measure |
|---|---|
| Timeline | The game master selects a stage, and the sigil shows the situation at this stage. |
| Access for an AI agent | An AI agent puts a scenario with shards, threads and stages in a sigil. The game master does not copy it by hand. |

## 3. Scope

Included:

- Preparation of a scenario as a sigil of shards and threads.
- Shards that contain other shards.
- Seeds that the game master defines.
- A check of the Three Clue Rule.
- Automatic arrangement of shards on request.
- Use of the sigil during the game, with marks for found clues.
- Search in a sigil.
- Arcana that the game master can copy to a different computer.
- A timeline with stages. Each stage shows the sigil at one point of the story.
- An access through which an AI agent can read and change an arcanum.

Not included:

- A view for the players. Only the game master sees the sigil.
- Work by two or more persons in one sigil.
- Two or more groups of players in one arcanum. A second group is a separate arcanum (AS-42).
- Notes that the game master writes during the game. The client uses a paper notebook.
- Sound. Grimoire does this work.
- The merge with Grimoire. This is a possible later project.
- Automatic synchronization between computers. The app is an offline editor.
- Import from Miro and export to Miro.
- A chat with an AI agent in the app. The chat occurs in a different program.

## 4. Glossary

| Term | Meaning |
|---|---|
| Game master | The person who prepares and leads the game. |
| Arcanum (plural: arcana) | A folder with sigils, seeds and images that belong together. |
| Sigil | All shards and threads that belong together. The game master sees and arranges them in one area. |
| Shard | One element in the sigil, for example a person, a place, an item, an organization, an occasion or a conclusion. A shard can contain other shards. |
| Container | A shard that contains one or more other shards. |
| Thread | A connection with a direction, from a source shard to a target shard. |
| Clue | A shard with the mark "clue". It helps the players to reach the targets of its threads. |
| Revelation | A shard with the mark "revelation". The players must reach this place, person or conclusion, thus it needs a minimum of three clues. Examples: "Docks", "Bob is the killer". |
| Ordinary shard | A shard without the mark "clue" and without the mark "revelation". It is only information. |
| Clue count | The number of different clues that have a thread to a revelation. |
| Found | A mark on a shard. It shows that the players found the shard during the game. |
| Pinned | A mark on a shard. The automatic arrangement does not move a pinned shard. |
| Timeline | The numbered sequence of the stages of one sigil. |
| Stage | An exact snapshot of the sigil at one point of the story. It has a number, and it can have a name, for example "Monday evening". |
| Shown stage | The stage that the game master selects to look at. |
| Now | The mark on the stage that the players reached in the story. |
| Unavailable | The condition of a shard that is in the sigil, but that the players cannot use at this stage. Example: a killed person. |
| State | A short text for the condition of a shard, for example "killed". |
| One step out | The next larger area around a container. This is the shard that contains the container, or the sigil outside of all containers. |
| Earlier version | The last state of a sigil on one day, with all its stages. |
| AI agent | A program that prepares a scenario with the game master in a chat and uses the app for this. |
| Sound scene | A set of sounds that Grimoire plays. A sound scene is not a shard. |
| Seed | A shard, or a set of shards, that is prepared in advance for one purpose. |
| Conflict | A seed change that the app cannot apply to a shard, because the game master changed the same setting on this shard. |
| Three Clue Rule | For each conclusion that the players must make, the scenario includes a minimum of three clues. |
| Inverted Three Clue Rule | If the players have access to any three clues, they reach a minimum of one conclusion. |

Sources for the rules:

- <https://thealexandrian.net/wordpress/1118/roleplaying-games/three-clue-rule>
- <https://thealexandrian.net/wordpress/7985/roleplaying-games/node-based-scenario-design-part-3-inverting-the-three-clue-rule>
- <https://thealexandrian.net/wordpress/8049/roleplaying-games/node-based-scenario-design-part-9-types-of-nodes>
- <https://thealexandrian.net/wordpress/45263/roleplaying-games/the-secret-life-of-nodes>

## 5. People and external systems

| Person or system | Interest |
|---|---|
| Game master | Prepares the sigil before the game and reads it during the game. |
| Players | Do not use the app and do not see the sigil. |
| AI agent | Reads and changes an arcanum on request of the game master. The client wants to use any AI agent, not only one product. |
| Grimoire | A different project of the client. It plays sound scenes with 3D sound around the table. It is in development and has a REST interface. The client wants to merge the two projects later. |

## 6. Use cases

### UC-01 Prepare a scenario
- Start: The game master has an idea for a scenario.
- Main path:
  1. The game master creates a sigil.
  2. The game master adds shards, from a seed or without a seed.
  3. The game master puts shards in other shards.
  4. The game master connects shards with threads.
- Other paths:
  - A person belongs to two places. The game master connects the person to the two places with threads.
  - The game master needs a shard again, or in a different place. The game master copies or cuts it, and pastes it.
  - The game master deletes a container. The app deletes its contents also. Undo brings them back.
- Result: The sigil shows the situation, and the game master can use it in the game.

### UC-02 Check the clues
- Start: The game master wants to know if the players can reach each conclusion.
- Main path:
  1. The app shows the clue count of each revelation.
  2. The app shows a warning for each revelation with too few clues.
  3. The game master adds clues.
- Other paths:
  - A shard does not need three clues. The game master removes the mark "revelation".
  - A shard is only information. The game master removes the mark "clue", and the app does not count it.
- Result: No revelation has a warning, or the game master accepts the warning.

### UC-03 Arrange the sigil
- Start: The sigil is not tidy.
- Main path:
  1. The game master selects shards, or selects no shard for all shards in view.
  2. The game master starts the arrangement.
  3. The app moves the shards.
- Other paths:
  - A shard is pinned. The app does not move it.
  - The game master does not like the result. The game master cancels the arrangement with undo.
- Result: The sigil is easy to read.

### UC-04 Use the sigil during the game
- Start: The game starts, and the game master opens the sigil.
- Main path:
  1. The players find something.
  2. The game master marks the shard as found.
  3. The app shows how many clues the players found for each revelation.
- Other paths:
  - The game master marks the wrong shard. The game master removes the mark.
  - The game master must find a shard quickly. The game master searches, and the app shows the results in the sigil.
- Result: The game master knows what the players can conclude, and which clues they did not find.

### UC-05 Define a seed
- Start: The game master uses the same type of shard, or the same set of shards, again and again.
- Main path:
  1. The game master prepares a shard or a set of shards.
  2. The game master saves it as a seed with a name.
  3. The game master uses the seed in a sigil.
- Other paths:
  - The game master changes the seed. In the first release, the change applies only to new shards.
  - In a later release, the app changes all shards that come from the seed.
  - The app cannot apply a change to a shard. The app marks the conflict, and the game master makes the decision.
- Result: The game master does not build the same shards again.

### UC-06 Manage arcana
- Start: The game master starts a new arcanum, or continues an arcanum on a different computer.
- Main path:
  1. The game master creates or opens an arcanum.
  2. The game master creates or opens a sigil in the arcanum.
  3. The game master closes the app and copies the folder of the arcanum to a different computer.
  4. The game master opens the arcanum on the different computer.
- Other paths:
  - The app cannot read a sigil. The app shows the reason and does not change the data.
  - The game master wants a second sigil that is similar to an existing one. The game master copies the sigil.
  - A second group plays the same scenario. The game master copies the folder before the first game, and opens the copy as a separate arcanum.
- Result: The game master continues with the same sigils, seeds and images.

### UC-07 Prepare the stages of the story
- Start: The game master knows what occurred before the game, or what will occur if the players do nothing.
- Main path:
  1. The game master gives the first stage a name, for example "Monday evening".
  2. The game master adds a stage. It is an exact copy of the shown stage.
  3. The game master changes the sigil at the new stage, for example "Cook" becomes unavailable.
  4. The game master selects a different stage, and the sigil shows the situation at this stage.
- Other paths:
  - The game master changes a stage that has later stages. When the game master leaves the stage, the app asks what happens at the later stages.
  - A clue becomes unavailable at a stage, and a revelation then has too few clues. The app shows a warning.
  - A revelation is there only from a later stage, and it has too few clues. The app shows a warning on this stage.
  - The game master deletes a stage. All other stages stay as they are.
  - The game master deletes a container that contains a different shard at a later stage. The app keeps this shard.
- Result: The game master can see the situation at each stage of the scenario.

### UC-08 Use the stages during the game
- Start: The game starts.
- Main path:
  1. The game master sets the mark "Now" on a stage.
  2. The game master changes shards at this stage, because the players do something.
  3. The game master moves the mark "Now" to the next stage.
  4. If the stage has changes, the app asks what happens at the later stages.
  5. The sigil shows the next stage.
- Other paths:
  - The players change the story, and the later stages are not correct any more. The game master erases them.
  - The players find a shard before its planned stage. The game master adds this shard to the shown stage.
  - The game master looks at a different stage and wants to go back. One action shows the stage with the mark "Now" again.
  - The game master moved the mark "Now" by mistake. The game master moves it back.
  - The game master must correct an earlier stage. The game master unlocks the earlier stages.
- Result: The sigil agrees with the story at the table.

### UC-09 Prepare a scenario with an AI agent
- Start: The game master asks an AI agent in a chat for a scenario, or for a part of it.
- Main path:
  1. The AI agent reads the arcanum.
  2. The AI agent adds and changes shards, threads and stages.
  3. The AI agent asks the app for the clue counts and corrects the warnings.
  4. The app shows the game master what the AI agent changed.
- Other paths:
  - The game master does not like the result. One undo removes the full result.
  - The AI agent tries a change that the rules do not permit. The app refuses it and gives the reason to the AI agent.
  - The game master and the AI agent change the same shard at the same time. The app keeps the change of the game master.
  - The app is not open, or the access is off. The AI agent gets the reason and cannot change the arcanum.
  - The AI agent stops before the end. The app keeps the part result, and one undo removes it.
- Result: The sigil has a scenario that the game master can change and use.

## 7. Functional requirements

Priority 1 is the first release. Priority 2 is a later release. The timeline and the earlier versions (FR-25) are the first part of it, and they must come in the same release. Priority 3 is the access for an AI agent, after the timeline.

### FR-01 Create, change and delete a shard
- Requirement: The app must let the game master create, change and delete a shard.
- Priority: 1
- Source: UC-01
- Acceptance 1
  - Given: A sigil is open.
  - When: The game master creates a shard with the name "Docks".
  - Then: The sigil shows the shard "Docks".

### FR-02 Put a shard in a shard
- Requirement: The app must let the game master put a shard in a different shard.
- Priority: 1
- Source: UC-01
- Acceptance 1
  - Given: The sigil has the shards "Manor" and "Bloody letter".
  - When: The game master puts "Bloody letter" in "Manor".
  - Then: The sigil shows "Bloody letter" as a part of "Manor".
- Acceptance 2
  - Given: "Bloody letter" is in "Manor".
  - When: The game master tries to put "Manor" in "Bloody letter".
  - Then: The app refuses the change.
- Acceptance 3
  - Given: "Butler" is in "Manor".
  - When: The game master puts "Butler" in "Docks".
  - Then: "Butler" is in "Docks" and is not in "Manor".

### FR-03 Connect two shards
- Requirement: The app must let the game master connect two shards with a thread from a source shard to a target shard.
- Priority: 1
- Source: UC-01
- Acceptance 1
  - Given: The sigil has the shards "Bloody letter" and "Docks".
  - When: The game master draws a thread from "Bloody letter" to "Docks".
  - Then: The sigil shows a thread with the direction to "Docks".
- Acceptance 2
  - Given: "Butler" has a thread to "Manor".
  - When: The game master draws a thread from "Butler" to "Docks".
  - Then: The sigil shows the two threads.

### FR-04 Show the clue count
- Requirement: The app must show the clue count of each revelation.
- Priority: 1
- Source: UC-02
- Acceptance 1
  - Given: "Docks" is a revelation. The clues "Bloody letter" and "Wet boots" each have a thread to "Docks".
  - When: The game master looks at "Docks".
  - Then: The app shows 2 of 3 clues.
- Acceptance 2
  - Given: "Docks" shows 2 of 3 clues, and "Butler" is an ordinary shard.
  - When: The game master draws a thread from "Butler" to "Docks".
  - Then: The app shows 2 of 3 clues.
- Acceptance 3
  - Given: "Docks" shows 2 of 3 clues, and "Bloody letter" is one of them.
  - When: The game master draws a second thread from "Bloody letter" to "Docks".
  - Then: The app shows 2 of 3 clues.
- Acceptance 4
  - Given: "Docks" shows 2 of 3 clues and contains "Warehouse".
  - When: The game master draws a thread from a new clue to "Warehouse".
  - Then: The app shows 2 of 3 clues for "Docks".

### FR-05 Show a warning for too few clues
- Requirement: If a revelation has fewer than three clues, the app must show a warning on this shard and at each place in the sigil.
- Priority: 1
- Source: UC-02
- Acceptance 1
  - Given: The revelation "Docks" has two clues.
  - When: The game master looks at the sigil.
  - Then: The app shows a warning on "Docks".
- Acceptance 2
  - Given: The revelation "Docks" has two clues.
  - When: The game master adds a third clue.
  - Then: The app removes the warning.
- Acceptance 3
  - Given: The ordinary shard "Cook" has no clues.
  - When: The game master looks at the sigil.
  - Then: The app does not show a warning on "Cook".
- Acceptance 4
  - Given: The revelation "Bob is the killer" is in "Manor" and has two clues.
  - When: The game master looks at a part of the sigil where "Bob is the killer" is not visible.
  - Then: The app shows that "Bob is the killer" needs one more clue, and offers a way to this shard.

### FR-06 Exclude a thread from the clue count
Withdrawn on 2026-12-27. FR-16 replaces it.

### FR-07 Mark a shard as a revelation
- Requirement: The app must let the game master add the mark "revelation" to a shard, and remove it.
- Priority: 1
- Source: UC-02, R-02, R-05
- Acceptance 1
  - Given: "Manor" is the first shard of the scenario. It is a revelation with no clues and a warning.
  - When: The game master removes the mark "revelation" from "Manor".
  - Then: The app removes the clue count and the warning from "Manor".

### FR-08 Arrange shards on request
- Requirement: When the game master starts the arrangement, the app must arrange the selected shards. If no shard is selected, the app must arrange all shards in view, but not their contents.
- Priority: 1
- Source: UC-03
- Acceptance 1
  - Given: The sigil has ten shards that overlap, and no shard is pinned or selected.
  - When: The game master starts the arrangement.
  - Then: No shard overlaps a different shard, except a container and its contents.
- Acceptance 2
  - Given: The sigil has shards that overlap.
  - When: The game master does not start the arrangement.
  - Then: The app does not move a shard.
- Acceptance 3
  - Given: "Manor" contains five shards, and the game master looks at the sigil outside "Manor".
  - When: The game master starts the arrangement.
  - Then: The five shards in "Manor" have the same positions as before.

### FR-09 Pin a shard
- Requirement: While a shard is pinned, the arrangement must not move this shard.
- Priority: 2
- Source: UC-03
- Acceptance 1
  - Given: "Manor" is pinned.
  - When: The game master arranges the full sigil.
  - Then: "Manor" has the same position as before.

### FR-10 Cancel an arrangement
- Requirement: When the game master uses undo after an arrangement, the app must put each shard back in its earlier position.
- Priority: 1
- Source: UC-03
- Acceptance 1
  - Given: The app arranged a sigil.
  - When: The game master uses undo.
  - Then: Each shard has the same position as before the arrangement.

### FR-11 Mark a shard as found
- Requirement: The app must let the game master mark a shard as found, and remove this mark.
- Priority: 1
- Source: UC-04
- Acceptance 1
  - Given: "Bloody letter" is not marked as found.
  - When: The game master marks it as found.
  - Then: The sigil shows the difference between "Bloody letter" and the shards that are not found.

### FR-12 Show the found clues of a target
- Requirement: The app must show how many clues of a revelation are found.
- Priority: 1
- Source: UC-04
- Acceptance 1
  - Given: The revelation "Docks" has three clues, and none of them is found.
  - When: The game master marks "Bloody letter" as found, and it is a clue for "Docks".
  - Then: The app shows that one of the three clues for "Docks" is found.

### FR-13 Save a seed
- Requirement: The app must let the game master save a shard, or a set of shards, as a seed with a name.
- Priority: 1
- Source: UC-05
- Acceptance 1
  - Given: The sigil has an orange shard for a place.
  - When: The game master saves it as the seed "Place".
  - Then: The list of seeds shows "Place".

### FR-14 Use a seed
- Requirement: When the game master uses a seed, the app must add a copy of its shards and threads to the sigil.
- Priority: 1
- Source: UC-05
- Acceptance 1
  - Given: The seed "Place" is an orange shard.
  - When: The game master uses the seed "Place" in a sigil.
  - Then: The sigil shows a new orange shard, and the seed does not change.

### FR-15 Number of sigils
- Requirement: The app must not limit the number of sigils.
- Priority: 1
- Source: Section 2
- Acceptance 1
  - Given: The game master has 100 sigils.
  - When: The game master creates one more sigil.
  - Then: The app creates the sigil, and each of the 101 sigils opens.

### FR-16 Mark a shard as a clue
- Requirement: The app must let the game master add the mark "clue" to a shard, and remove it.
- Priority: 1
- Source: UC-02
- Acceptance 1
  - Given: "Bloody letter" is an ordinary shard with a thread to the revelation "Docks". "Docks" shows 1 of 3 clues.
  - When: The game master marks "Bloody letter" as a clue.
  - Then: The app shows 2 of 3 clues for "Docks".

### FR-17 Apply a seed change to all shards
- Requirement: When the game master changes a seed, the app must change all shards from this seed in all sigils of the arcanum.
- Priority: 2
- Source: UC-05
- Acceptance 1
  - Given: Two sigils of one arcanum have shards from the orange seed "Place". The game master did not change the colour of these shards.
  - When: The game master changes the colour of the seed to blue.
  - Then: These shards are blue in the two sigils.
- Acceptance 2
  - Given: The first release of the app saved a sigil with shards from the orange seed "Place".
  - When: The game master changes the colour of the seed to blue in a later release.
  - Then: These shards are blue.

### FR-18 Mark a conflict with a seed
- Requirement: If a seed change causes a conflict on a shard, the app must keep the setting of the shard and mark the conflict.
- Priority: 2
- Source: UC-05
- Acceptance 1
  - Given: "Docks" comes from the orange seed "Place". The game master changed the colour of "Docks" to red.
  - When: The game master changes the colour of the seed to blue.
  - Then: "Docks" stays red, and the app marks a conflict on "Docks".

### FR-19 Solve a conflict
- Requirement: When the game master solves a conflict, the app must use the setting that the game master selects, and remove the mark.
- Priority: 2
- Source: UC-05
- Acceptance 1
  - Given: "Docks" is red and has a conflict with the blue seed "Place".
  - When: The game master selects the setting of the seed.
  - Then: "Docks" is blue, and the mark is not there.
- Acceptance 2
  - Given: "Docks" is red and has a conflict with the blue seed "Place".
  - When: The game master selects the setting of the shard.
  - Then: "Docks" is red, and the mark is not there.

### FR-20 Contents of a shard
- Requirement: The app must let the game master give a shard a title, a text, a colour and an image.
- Priority: 1
- Source: UC-01
- Acceptance 1
  - Given: The shard "Butler" has only a title.
  - When: The game master adds a text, the colour green and an image.
  - Then: The app shows the title, the text, the colour and the image of "Butler".

### FR-21 Start text in a seed
- Requirement: When the game master uses a seed with a text, the app must copy this text to the new shard.
- Priority: 1
- Source: UC-05
- Acceptance 1
  - Given: The seed "Person" has the text "Motive: / Secret:".
  - When: The game master uses the seed "Person".
  - Then: The new shard has the text "Motive: / Secret:", and the game master can change it.

### FR-22 Custom fields
- Requirement: The app must let the game master add fields with a name to a seed, and a value to each field of a shard.
- Priority: 2
- Source: UC-05
- Acceptance 1
  - Given: Ten shards come from the seed "Person".
  - When: The game master adds the field "Motive" to the seed.
  - Then: The ten shards have an empty field "Motive", and their texts do not change.

### FR-23 Automatic save
- Requirement: When the game master changes a sigil, the app must save the change without a command from the game master.
- Priority: 1
- Source: UC-01
- Acceptance 1
  - Given: A sigil is open.
  - When: The game master adds a shard, waits five seconds and closes the app.
  - Then: The sigil shows the shard after the next start.

### FR-24 Undo
- Requirement: When the game master uses undo, the app must cancel the last change of a sigil or a seed. Each further undo must cancel the change before it.
- Undo must be possible for all changes since the start of the app. After a restart, undo must not cancel earlier changes.
- Priority: 1
- Source: UC-01, Q-57
- Acceptance 1
  - Given: "Manor" contains "Butler" and "Bloody letter".
  - When: The game master deletes "Manor" and then uses undo.
  - Then: The sigil shows "Manor", its contents and all their threads.
- Acceptance 2
  - Given: The game master deleted a sigil after a confirmation.
  - When: The game master uses undo.
  - Then: The app does not bring the sigil back.
- Acceptance 3
  - Given: The game master started the app and made 200 changes in a sigil.
  - When: The game master uses undo 200 times.
  - Then: The sigil is the same as at the start of the app.
- Acceptance 4
  - Given: The game master deleted "Manor" and then closed the app.
  - When: The game master starts the app and uses undo.
  - Then: The sigil does not change.

### FR-25 Earlier versions
- Requirement: The app must let the game master go back to an earlier version of a sigil.
- The app must keep one version for each day on which the sigil changed. It must keep the versions of the last 30 of these days.
- Priority: 2
- Source: UC-01, Q-61, R-26
- Acceptance 1
  - Given: The game master changed a sigil yesterday and today.
  - When: The game master selects the version of yesterday.
  - Then: The app shows the sigil as it was yesterday.
- Acceptance 2
  - Given: The game master made two changes yesterday, at 18:00 and at 21:00.
  - When: The game master selects the version of yesterday.
  - Then: The sigil has the two changes.
- Acceptance 3
  - Given: The app has versions of 30 days for a sigil.
  - When: The game master changes the sigil on a new day.
  - Then: The app has a version of the new day, and the oldest version is not there.
- Acceptance 4
  - Given: Yesterday, the sigil had four stages. Today, the game master erased the stages 3 and 4 and started the app again.
  - When: The game master selects the version of yesterday.
  - Then: The sigil has the four stages.

### FR-26 Copy to a different computer
- Requirement: The app must keep an arcanum in one folder that operates on a different computer after a copy.
- Priority: 1
- Source: UC-06, CON-01
- Acceptance 1
  - Given: An arcanum on Windows has two sigils, seeds and images.
  - When: The game master copies the folder to a Linux computer and opens it.
  - Then: The app shows the same sigils, seeds and images.
- Acceptance 2
  - Given: The game master copied the folder of an arcanum to a second folder on the same computer.
  - When: The game master opens the copy and marks "Bloody letter" as found.
  - Then: "Bloody letter" is not marked as found in the first arcanum.

### FR-27 Search
- Requirement: While a search text is active, the app must dim all shards that do not have this text in the title or the text.
- Priority: 1
- Source: UC-04
- Acceptance 1
  - Given: The sigil has the shards "Butler" and "Docks". Only "Butler" has the text "wet boots".
  - When: The game master searches for "WET boots".
  - Then: "Butler" stays bright, and "Docks" is dim.
- Acceptance 2
  - Given: "Butler" is in the container "Manor", and only "Butler" agrees with the search text.
  - When: The game master searches.
  - Then: "Manor" is not dim and shows one result in it. The list of results shows "Butler" with the place "Manor".
- Acceptance 3
  - Given: A search is active, and some shards are dim.
  - When: The game master removes the search text.
  - Then: No shard is dim.
- Acceptance 4
  - Given: No shard agrees with the search text.
  - When: The game master searches.
  - Then: The app shows that there are no results.

### FR-28 Few thread crossings
- Requirement: When the app arranges shards, it must prefer positions without thread crossings.
- Priority: 1
- Source: UC-03
- Acceptance 1
  - Given: A sigil has 20 shards, no containers and no pinned shards. Its threads do not make a loop.
  - When: The game master arranges the full sigil.
  - Then: No thread crosses a different thread or a shard.

### FR-29 Follow a thread
- Requirement: While a shard is selected, the app must show its threads differently from all other threads.
- Priority: 1
- Source: UC-03, UC-04
- Acceptance 1
  - Given: The threads of "Butler" cross other threads.
  - When: The game master selects "Butler".
  - Then: The game master can see each thread of "Butler" from its start to its end.

### FR-30 Remove all found marks
Withdrawn on 2026-12-28. A second group is a separate arcanum (AS-42).

### FR-31 Create and delete arcana and sigils
- Requirement: The app must let the game master create an arcanum, and create, name and delete a sigil in it.
- Priority: 1
- Source: UC-06
- Acceptance 1
  - Given: The game master has no arcanum.
  - When: The game master creates the arcanum "North Coast" and the sigil "Harbour".
  - Then: The app shows the empty sigil "Harbour" in the arcanum "North Coast".
- Acceptance 2
  - Given: The arcanum "North Coast" has the sigil "Harbour".
  - When: The game master deletes the sigil.
  - Then: The app asks for a confirmation before it deletes the sigil.

### FR-32 Change and delete a seed
- Requirement: The app must let the game master change and delete a seed.
- Priority: 1
- Source: UC-05
- Acceptance 1
  - Given: The sigil has a shard from the seed "Place".
  - When: The game master deletes the seed.
  - Then: The list of seeds does not show "Place", and the shard does not change.

### FR-33 Data that the app cannot read
- Requirement: If the app cannot read a sigil, the app must show the reason and must not change the data.
- Priority: 1
- Source: UC-06
- Acceptance 1
  - Given: A later version of the app saved the sigil.
  - When: The game master opens the sigil in an earlier version that cannot read it.
  - Then: The app shows that the sigil needs a later version, and the data stays the same.
- Acceptance 2
  - Given: One of two sigils in an arcanum is damaged.
  - When: The game master opens the arcanum.
  - Then: The app shows which sigil is damaged, and the other sigil opens.

### FR-34 Move a shard
- Requirement: The app must let the game master move a shard to a different position.
- Priority: 1
- Source: UC-01, UC-03
- Acceptance 1
  - Given: "Manor" contains "Butler".
  - When: The game master moves "Manor".
  - Then: "Butler" moves with "Manor", and all threads stay connected.

### FR-35 Remove a thread
- Requirement: The app must let the game master remove a thread.
- Priority: 1
- Source: UC-01
- Acceptance 1
  - Given: The revelation "Docks" has three clues.
  - When: The game master removes the thread of one clue.
  - Then: The app shows 2 of 3 clues and a warning.

### FR-36 Add, name and delete a stage
- Requirement: The app must let the game master add a stage before or after the shown stage, name it, and delete it. A new stage must be an exact copy of the shown stage.
- Priority: 2
- Source: UC-07
- Acceptance 1
  - Given: The timeline has the stages 1 "Monday" and 2 "Tuesday", and the shown stage is 1.
  - When: The game master adds a stage after it.
  - Then: The new stage has the number 2 and the same sigil as "Monday". "Tuesday" has the number 3.
- Acceptance 2
  - Given: The timeline is open.
  - When: The game master gives a stage the name "Day of the red moon".
  - Then: The app accepts it, because the app does not check dates.
- Acceptance 3
  - Given: "Cook" is unavailable at the stages 2 and 3 "Tuesday".
  - When: The game master deletes stage 2.
  - Then: "Tuesday" has the number 2, and "Cook" is unavailable at "Tuesday".
- Acceptance 4
  - Given: The timeline has only one stage.
  - When: The game master tries to delete it.
  - Then: The app refuses it.

### FR-37 Move an event
Withdrawn on 2026-12-28. The game master adds and deletes stages, but does not change their sequence. See Q-48 to Q-55.

### FR-38 Contents of a stage
- Requirement: Each stage must have its own version of the full sigil. This includes:
  - The shards that are there, with their title, text, custom fields (FR-22), colour, image and marks.
  - The condition of each shard (FR-79).
  - The container and the position of each shard.
  - The threads.
- Priority: 2
- Source: UC-07, Q-50
- Acceptance 1
  - Given: The stages 2 and 3 are the same. The game master changes the text of "Butler" at stage 3 and moves "Butler" from "Manor" to "Docks".
  - When: The game master selects stage 2.
  - Then: "Butler" has the earlier text and is in "Manor".

### FR-39 Show the sigil at a stage
- Requirement: When the game master selects a stage, the app must show the sigil of this stage.
- Priority: 2
- Source: UC-07
- Acceptance 1
  - Given: "Bloody knife" is there only from stage 3.
  - When: The game master selects stage 2.
  - Then: The sigil does not show "Bloody knife" or its threads.
- Acceptance 2
  - Given: The only difference between the stages 2 and 3 is "Bloody knife".
  - When: The game master selects stage 2 and then stage 3.
  - Then: "Bloody knife" is there, and all other shards have the same position as before.

### FR-40 Show an unavailable shard
- Requirement: While a shard is unavailable at the shown stage, the app must show it in its position as a shattered crystal. The game master must be able to open and read it.
- Priority: 2
- Source: UC-07, UC-08
- Acceptance 1
  - Given: "Cook" is unavailable at stage 3.
  - When: The game master selects stage 3 and opens "Cook".
  - Then: "Cook" is shattered in the sigil, and its text is readable.

### FR-41 Set and move the mark "Now"
- Requirement: The app must let the game master set the mark "Now" on a stage, and remove it. One action must move the mark to the next stage. The sigil must then show the stage with the mark.
- Priority: 2
- Source: UC-08, Q-51
- Acceptance 1
  - Given: The mark "Now" is on stage 2, and stage 2 has no changes.
  - When: The game master uses the action for the next stage.
  - Then: The mark is on stage 3, and the sigil shows stage 3.
- Acceptance 2
  - Given: The game master moved the mark to stage 3 by mistake and then closed the app.
  - When: The game master sets the mark on stage 2.
  - Then: The mark is on stage 2, and the sigil shows stage 2.
- Acceptance 3
  - Given: The game master creates a sigil.
  - When: The game master looks at the timeline.
  - Then: No stage has the mark "Now".

### FR-42 Set the start of the game
Withdrawn on 2026-12-28. The app has no events any more. See Q-48 to Q-55.

### FR-43 Lock the earlier stages
- Requirement: While a stage is before the stage with the mark "Now", the app must refuse to change or delete it. The app must also refuse a new stage before the mark. The game master must be able to unlock the earlier stages. When the mark moves, they must be locked again.
- The only exception is a seed change (FR-17). It must also apply at the locked stages (AS-50).
- Priority: 2
- Source: UC-08, Q-51
- Acceptance 1
  - Given: The mark "Now" is on stage 3.
  - When: The game master tries to move "Butler" at stage 1.
  - Then: The app refuses the change and offers to unlock the earlier stages.
- Acceptance 2
  - Given: No stage has the mark "Now".
  - When: The game master moves "Butler" at stage 1.
  - Then: The app accepts the change.
- Acceptance 3
  - Given: The mark is on stage 3. The game master unlocked the earlier stages and changed stage 1.
  - When: The game master moves the mark to stage 4.
  - Then: The stages 1 to 3 are locked.
- Acceptance 4
  - Given: The mark is on stage 3. "Docks" comes from the orange seed "Place" and is orange at all stages.
  - When: The game master changes the colour of the seed to blue.
  - Then: "Docks" is blue at all stages, and the stages 1 and 2 are still locked.

### FR-44 Show a difference from "Now"
- Requirement: While the shown stage is not the stage with the mark "Now", the app must show this clearly and offer one action to go back.
- Priority: 2
- Source: UC-08, R-14
- Acceptance 1
  - Given: The mark "Now" is on stage 2, and the shown stage is 5.
  - When: The game master uses the action to go back.
  - Then: The sigil shows stage 2, and the message is not there.
- Acceptance 2
  - Given: No stage has the mark "Now".
  - When: The game master selects a stage.
  - Then: The app does not show this message.

### FR-45 Show a warning for an event that cannot occur
Withdrawn on 2026-12-28. The app has no events any more. See Q-48 to Q-55.

### FR-46 Go back to the start of the game
Withdrawn on 2026-12-28. A second group is a separate arcanum (AS-42).

### FR-47 Count clues at a stage
- Requirement: Where the timeline is available, the app must count each clue that is found. The app must also count each clue that is available at the shown stage or a later stage. The app must show how many of these clues are only at a later stage. A revelation that is unavailable, or is not there at the shown stage, must have no warning in the sigil.
- For a clue that is not there at the shown stage, the thread of a different stage applies. This is the stage where the clue is found or available.
- Priority: 2
- Source: UC-02, UC-07
- Acceptance 1
  - Given: "Docks" has three clues at stage 2. One of them, "Cook", is not found and is unavailable at stage 3 and all later stages.
  - When: The game master selects stage 3.
  - Then: The app shows 2 of 3 clues and a warning.
- Acceptance 2
  - Given: The same sigil, and "Cook" is found.
  - When: The game master selects stage 3.
  - Then: The app shows 3 of 3 clues and no warning.
- Acceptance 3
  - Given: "Docks" has three clues, and one of them is there only from stage 5.
  - When: The game master selects stage 2.
  - Then: The app shows 3 of 3 clues, shows that one is there later, and shows no warning.
- Acceptance 4
  - Given: The situation after acceptance 3.
  - When: The game master changes "Butler" at stage 2 and then erases the later stages.
  - Then: The app shows 2 of 3 clues and a warning.
- Acceptance 5
  - Given: The revelation "Cook" has two clues and is unavailable at stage 3.
  - When: The game master selects stage 3.
  - Then: The app shows no warning for "Cook".

### FR-48 Access for an AI agent
- Requirement: While the app is open and the access is on, an AI agent on the same computer must be able to read the open arcanum. The agent must also be able to create sigils, and to create, change and delete shards, threads, marks, seeds and stages.
- For each change of a shard, the agent must be able to select if the change also applies at the later stages (FR-77).
- Priority: 3
- Source: UC-09
- Acceptance 1
  - Given: An arcanum has an empty sigil.
  - When: An AI agent creates "Docks", "Bloody letter" and a thread between them.
  - Then: The sigil shows the two shards and the thread.
- Acceptance 2
  - Given: The app is not open.
  - When: An AI agent tries to create a shard.
  - Then: The arcanum does not change, and the agent gets the reason.
- Acceptance 3
  - Given: The open arcanum has no sigil "Shipwreck".
  - When: An AI agent creates the sigil "Shipwreck" with three shards.
  - Then: The arcanum shows "Shipwreck" with the three shards.

### FR-49 Description for an AI agent
- Requirement: When an AI agent asks for help, the app must give a description of all functions of the access, with the terms of the app.
- Priority: 3
- Source: UC-09
- Acceptance 1
  - Given: Two AI agents from different companies have no earlier information about the app.
  - When: Each agent reads only this description and gets the task to create a revelation with three clues.
  - Then: The sigil shows the revelation with 3 of 3 clues for each agent.

### FR-50 The same rules for an AI agent
- Requirement: If an AI agent tries a change that the rules do not permit, the app must refuse it and give the reason to the agent.
- Priority: 3
- Source: UC-09
- Acceptance 1
  - Given: "Bloody letter" is in "Manor".
  - When: An AI agent tries to put "Manor" in "Bloody letter".
  - Then: The sigil does not change, and the agent gets the reason.

### FR-51 Clue check for an AI agent
- Requirement: When an AI agent asks for the clue check, the app must give the clue count and the warning of each revelation.
- Priority: 3
- Source: UC-09, UC-02
- Acceptance 1
  - Given: "Docks" has 2 of 3 clues.
  - When: An AI agent asks for the clue check.
  - Then: The answer contains "Docks", 2 of 3 clues and the warning.

### FR-52 Show the changes of an AI agent
- Requirement: When an AI agent completes a result, the app must show the game master which shards, threads and stages are new, changed or deleted.
- Priority: 3
- Source: UC-09, R-12
- Acceptance 1
  - Given: An AI agent added 12 shards, changed "Butler" and deleted "Cook".
  - When: The result is complete.
  - Then: The game master can see the 12 new shards, and the names "Butler" and "Cook" with their type of change.

### FR-53 Undo the result of an AI agent
- Requirement: While the app stays open, undo after a result of an AI agent must cancel the full result as one change.
- Priority: 3
- Source: UC-09, R-12
- Acceptance 1
  - Given: An AI agent added 12 shards and deleted "Cook" in one result.
  - When: The game master uses undo one time.
  - Then: The 12 shards are not there, and "Cook" is there with its text and threads.
- Acceptance 2
  - Given: The game master moved "Manor" while an AI agent added 12 shards.
  - When: The game master uses undo for the result of the agent.
  - Then: The 12 shards are not there, and "Manor" keeps its new position.
- Acceptance 3
  - Given: An AI agent added five shards, did not complete its result, and made no change for five minutes.
  - When: The game master uses undo for this part result.
  - Then: The five shards are not there.

### FR-54 Position of shards from an AI agent
- Requirement: When an AI agent adds shards, the app must put them in free positions and must not move existing shards.
- Priority: 3
- Source: UC-09, R-04
- Acceptance 1
  - Given: A sigil has 20 shards.
  - When: An AI agent adds 10 shards.
  - Then: No new shard overlaps a different shard, and the 20 shards have the same positions as before.

### FR-55 Limits for an AI agent
- Requirement: If an AI agent tries to delete a sigil or an arcanum, or to unlock the earlier stages, the app must refuse it.
- Priority: 3
- Source: UC-09, R-12
- Acceptance 1
  - Given: The arcanum has the sigil "Harbour".
  - When: An AI agent tries to delete "Harbour".
  - Then: The sigil is still there, and the agent gets the reason.
- Acceptance 2
  - Given: The mark "Now" is on stage 3.
  - When: An AI agent tries to unlock the earlier stages.
  - Then: The stages 1 and 2 stay locked, and the agent gets the reason.

### FR-56 Move between shards with contents
- Requirement: The app must show the contents of a shard as an area of its own, which the game master can enter and leave.
- Priority: 1
- Source: UC-01, UC-04, UQ-01 of ui-design.md
- Acceptance 1
  - Given: "Manor" contains "Butler", and the sigil shows only "Manor".
  - When: The game master enters "Manor" and then leaves it.
  - Then: The app shows "Butler", and then the sigil with "Manor" again.

### FR-57 Threads that leave an area
- Requirement: While the app shows the contents of a shard, it must show each thread to a shard outside. The thread must have the name and the place of the shard outside.
- Priority: 1
- Source: UC-01, UC-04, UQ-01 of ui-design.md
- Acceptance 1
  - Given: "Bloody letter" is in "Manor" and has a thread to "Docks", which is outside.
  - When: The game master enters "Manor".
  - Then: The app shows the thread, the name "Docks" and its place.

### FR-58 Redo
- Requirement: When the game master uses redo after undo, the app must apply the cancelled change again.
- Priority: 1
- Source: UC-01, UQ-08 of ui-design.md
- Acceptance 1
  - Given: The game master added "Butler" and then used undo.
  - When: The game master uses redo.
  - Then: The sigil shows "Butler".

### FR-59 See an image in the full window
- Requirement: The app must let the game master see the image of a shard in the full window.
- Priority: 1
- Source: UC-04, UQ-11 of ui-design.md
- Acceptance 1
  - Given: "Manor" has an image of a floor plan.
  - When: The game master opens the image.
  - Then: The full image fills the window as much as its shape permits.

### FR-60 Cancel an event
Withdrawn on 2026-12-28. The app has no events any more. See Q-48 to Q-55.

### FR-61 Set later events aside after a story change
Withdrawn on 2026-12-28. The app has no events any more. See Q-48 to Q-55.

### FR-62 Contents of an unavailable shard
- Requirement: When the game master makes a shard unavailable, the app must also make its contents at this stage unavailable. The game master must be able to exclude shards from this change.
- Priority: 2
- Source: UC-07, Q-35
- Acceptance 1
  - Given: "Cook" contains "Letter" and "Secret of the cook".
  - When: The game master makes "Cook" unavailable and excludes "Letter".
  - Then: "Cook" and "Secret of the cook" are unavailable, and "Letter" is available.
- Acceptance 2
  - Given: "Butler" is in "Manor" at stage 1 and in "Docks" at stage 2.
  - When: The game master makes "Manor" unavailable at stage 2.
  - Then: "Butler" is available.

### FR-63 Search in all stages
- Requirement: Where the timeline is available, the search must also find shards that agree with the search text only at a different stage. The result must show this stage.
- Priority: 2
- Source: UC-04, UC-07
- Acceptance 1
  - Given: "Bloody knife" is there only from stage 3, and the shown stage is 1.
  - When: The game master searches for "knife".
  - Then: The list of results shows "Bloody knife" and stage 3.
- Acceptance 2
  - Given: The text of "Butler" contains "poison" only at stage 4, and the shown stage is 1.
  - When: The game master searches for "poison".
  - Then: The list of results shows "Butler" and stage 4.

### FR-64 Protect the work of the game master
- Requirement: If the game master changed a shard after an AI agent read it, the app must refuse a change of this shard by the agent. The agent can change the shard after it reads it again.
- Priority: 3
- Source: UC-09, R-13
- Acceptance 1
  - Given: An AI agent read "Butler". Then the game master changed the text of "Butler".
  - When: The agent tries to change the text of "Butler".
  - Then: The text of the game master stays, and the agent gets the reason.

### FR-65 See the work of an AI agent
- Requirement: While an AI agent changes a sigil that is open, the app must show each change after a maximum of two seconds.
- Priority: 3
- Source: UC-09
- Acceptance 1
  - Given: The game master looks at the sigil "Harbour".
  - When: An AI agent adds "Docks" to "Harbour".
  - Then: "Docks" is visible after a maximum of two seconds, and the view of the game master does not move.

### FR-66 Images from an AI agent
- Requirement: The app must let an AI agent add an image to a shard from a file on the computer.
- Priority: 3
- Source: UC-09, FR-20
- Acceptance 1
  - Given: The computer has the image "butler.png".
  - When: An AI agent adds this image to "Butler".
  - Then: "Butler" shows the image, and the folder of the arcanum contains it.

### FR-67 Record an unplanned action
Withdrawn on 2026-12-28, before the approval. The app has no events any more. See Q-48 to Q-55.

### FR-68 Select the events that still occur
Withdrawn on 2026-12-28, before the approval. The app has no events any more. See Q-48 to Q-55.

### FR-69 Exclude a change of an event
Withdrawn on 2026-12-28, before the approval. The app has no events any more. See Q-48 to Q-55.

### FR-70 Show the events that are related to a story change
Withdrawn on 2026-12-28, before the approval. The app has no events any more. See Q-48 to Q-55.

### FR-71 Events only for this group
Withdrawn on 2026-12-28, before the approval. A second group is a separate arcanum (AS-42).

### FR-72 Show a warning for a later revelation
- Requirement: If a revelation is there only from a later stage and has too few clues, the app must show a warning on that stage.
- Priority: 2
- Source: UC-07, Q-39
- Acceptance 1
  - Given: The revelation "Secret cave" is there from stage 5 and has two clues. The shown stage is 2.
  - When: The game master looks at the timeline.
  - Then: Stage 5 has a warning that "Secret cave" has 2 of 3 clues.
- Acceptance 2
  - Given: The situation after acceptance 1.
  - When: The game master adds a third clue for "Secret cave" at stage 5.
  - Then: Stage 5 has no warning.

### FR-73 Move a shard by hand with the timeline
Withdrawn on 2026-12-28, before the approval. The app has no events any more. See Q-48 to Q-55.

### FR-74 Arrange with shards from later stages
- Requirement: Where the timeline is available, the arrangement must keep some positions free. These are the positions of shards that are in the same container only at a later stage.
- Priority: 2
- Source: UC-03, UC-07, FR-08, Q-45, UQ-17 of ui-design.md
- Acceptance 1
  - Given: "Secret cave" is there only from stage 6, and the shown stage is 2.
  - When: The game master arranges stage 2 and applies the changes at the later stages too.
  - Then: "Secret cave" has the same position as before at stage 6, and no shard overlaps it.

### FR-75 Switch the access for an AI agent on or off
- Requirement: The app must let the game master switch the access for AI agents on or off for each arcanum. The access must be off until the game master switches it on. While the access is off, the app must refuse each access of an AI agent and give the reason.
- The acceptance examples of all other requirements for an AI agent apply to an arcanum with the access on.
- Priority: 3
- Source: UC-09, R-19, Q-46, UQ-18 of ui-design.md
- Acceptance 1
  - Given: The game master created an arcanum and did not change the switch.
  - When: An AI agent tries to read the arcanum.
  - Then: The agent gets no data of the arcanum, and it gets the reason.
- Acceptance 2
  - Given: The access is on for "North Coast" and off for "Old Mill".
  - When: The game master opens "Old Mill", and an AI agent tries to read it.
  - Then: The agent gets no data of the arcanum, and it gets the reason.
- Acceptance 3
  - Given: An AI agent added five shards and did not complete its result.
  - When: The game master switches the access off, and the agent tries to add one more shard.
  - Then: The app refuses the new shard. The five shards stay, and undo can remove them.
- Acceptance 4
  - Given: An earlier release of the app, without the access for AI agents, saved an arcanum.
  - When: The game master opens this arcanum.
  - Then: The access is off.

### FR-76 Ask about the later stages
- Requirement: When the game master leaves a changed stage that has later stages, the app must ask one time what happens at the later stages.
- The question must show each changed shard with its changes. For each of these shards, the game master must be able to select one of these choices:
  - "Later stages too": see FR-77.
  - "Only this stage": the later stages stay as they are.
- One action must select the same choice for all changed shards.
- As a different answer, the game master must be able to select "Erase later stages" for the full timeline (FR-78).
- If a later stage has a different value for a changed part of a shard, the question must show this difference.
- The game master leaves a stage if the game master selects or adds a different stage. The game master also leaves it if the mark "Now" moves to a stage that is not the shown stage.
- While the game master works at a stage, the app must not ask. Before the answer, the changes apply only at this stage.
- If the game master closes the question without an answer, the shown stage must stay the same.
- If the game master closes the app or the sigil, the app must not ask. The app must ask when the game master leaves this stage the next time.
- Priority: 2
- Source: UC-07, UC-08, Q-48, Q-49, Q-52, Q-54, Q-60
- Acceptance 1
  - Given: The timeline has four stages. At stage 2, the game master makes "Butler" unavailable and moves "Cook" from "Manor" to "Inn".
  - When: The game master selects stage 3.
  - Then: The app asks one time and shows "Butler" and "Cook" with their changes.
- Acceptance 2
  - Given: The question of acceptance 1. "Butler" and "Cook" are in "Manor" at the stages 3 and 4.
  - When: The game master selects "Later stages too" for "Butler" and "Only this stage" for "Cook".
  - Then: "Butler" is unavailable at the stages 2 to 4. "Cook" is in "Inn" at stage 2 and in "Manor" at the stages 3 and 4.
- Acceptance 3
  - Given: The game master changed stage 4, and it is the last stage.
  - When: The game master selects stage 1.
  - Then: The app does not ask and shows stage 1.
- Acceptance 4
  - Given: "Butler" is in "Docks" at stage 4. At stage 2, the game master moves "Butler" from "Manor" to "Inn".
  - When: The game master selects stage 3.
  - Then: The question shows that "Butler" is in "Docks" at stage 4.
- Acceptance 5
  - Given: The question of acceptance 1.
  - When: The game master closes the question without an answer.
  - Then: The sigil shows stage 2, and the stages 3 and 4 do not change.
- Acceptance 6
  - Given: The game master changed "Butler" at stage 2 and closed the app.
  - When: The game master starts the app and selects stage 3.
  - Then: "Butler" kept the change at stage 2, and the app asks about "Butler".
- Acceptance 7
  - Given: The game master changed "Butler" at stage 2 and cancelled the change with undo.
  - When: The game master selects stage 3.
  - Then: The app does not ask.
- Acceptance 8
  - Given: The timeline has four stages, and the mark "Now" is on stage 2. The game master changed "Butler" at stage 3, and it is the shown stage.
  - When: The game master sets the mark "Now" on stage 3.
  - Then: The mark is on stage 3, and the app does not ask.
- Acceptance 9
  - Given: The situation after acceptance 8.
  - When: The game master selects stage 4.
  - Then: The app asks about "Butler".

### FR-77 Apply a change at the later stages
- Requirement: When the game master selects "Later stages too" for a shard, the app must make the same changes to this shard at each later stage. All other parts of the shard must stay as they are at these stages.
- If a change is not possible at a later stage, the app must not make it at this stage. The question must show this.
- If the app deletes a container at a later stage, all shards in it that are not also deleted must stay. The app must move them one step out, and the question must show this.
- Priority: 2
- Source: UC-07, UC-08, Q-55, Q-58
- Acceptance 1
  - Given: "Butler" is in "Manor" at stage 2 and in "Docks" at stage 4. At stage 2, the game master makes "Butler" unavailable.
  - When: The game master selects "Later stages too".
  - Then: At stage 4, "Butler" is unavailable and in "Docks".
- Acceptance 2
  - Given: The timeline has three stages, and the game master creates "Dog" at stage 2.
  - When: The game master selects "Later stages too".
  - Then: "Dog" is there at the stages 2 and 3, but not at stage 1.
- Acceptance 3
  - Given: The timeline has three stages, and the game master deletes "Cook" at stage 2.
  - When: The game master selects "Later stages too".
  - Then: "Cook" is there at stage 1, but not at the stages 2 and 3.
- Acceptance 4
  - Given: "Inn" is not there at stage 4. At stage 2, the game master moves "Cook" from "Manor" to "Inn".
  - When: The game master selects "Later stages too".
  - Then: "Cook" is in "Inn" at stage 3 and in "Manor" at stage 4. The question showed this before the answer.
- Acceptance 5
  - Given: "Lighthouse" is outside of all containers. "The storm" is there only at stage 7, in "Lighthouse". The game master deletes "Lighthouse" at stage 2.
  - When: The game master selects "Later stages too".
  - Then: At stage 7, "Lighthouse" is not there, and "The storm" is outside of all containers. The question showed this before the answer.

### FR-78 Erase the later stages
- Requirement: When the game master selects "Erase later stages", the app must delete all stages after the changed stage. The sigil must then show the changed stage. One undo must bring the stages back.
- Priority: 2
- Source: UC-08, Q-48, Q-53
- Acceptance 1
  - Given: The timeline has four stages, and the game master changed stage 2.
  - When: The game master selects stage 3 and then "Erase later stages".
  - Then: The timeline has the stages 1 and 2, and the sigil shows stage 2 with the changes.
- Acceptance 2
  - Given: The situation after acceptance 1.
  - When: The game master uses undo one time.
  - Then: The stages 3 and 4 are there as before, and stage 2 still has the changes.

### FR-79 Condition of a shard
- Requirement: The app must let the game master make a shard unavailable at a stage, make it available again, and give it a state.
- Priority: 2
- Source: UC-07, UC-08
- Acceptance 1
  - Given: "Cook" is available.
  - When: The game master makes "Cook" unavailable with the state "killed".
  - Then: "Cook" is unavailable, and the sigil shows the text "killed".
- Acceptance 2
  - Given: "Butler" is available.
  - When: The game master gives "Butler" the state "drunk".
  - Then: The sigil shows the text "drunk", and "Butler" is still available.

### FR-80 Cut, copy and paste shards
- Requirement: The app must let the game master copy shards and paste them in each sigil of the arcanum. The copy must include the contents of these shards and the threads between the copied shards.
- The app must let the game master cut shards and paste them in a different place of the arcanum. These shards must keep their contents and marks.
- A copy must not have the mark "found", a state or the condition "unavailable".
- Priority: 1
- Source: UC-01, UI-04 and UI-09 of ui-design.md
- Acceptance 1
  - Given: "Manor" contains "Butler" and "Bloody letter". "Bloody letter" is found. It has a thread to "Butler", and a thread to "Docks" outside "Manor".
  - When: The game master copies "Manor" and pastes it in the same sigil.
  - Then: The second "Manor" contains the two shards and the thread between them. The second "Bloody letter" is not found and has no thread to "Docks".
- Acceptance 2
  - Given: "Butler" is in "Manor" and has a thread to "Docks".
  - When: The game master cuts "Butler" and pastes it outside "Manor" in the same sigil.
  - Then: "Butler" is outside "Manor", and the thread to "Docks" is still there.
- Acceptance 3
  - Given: "Butler" is found, and has a thread to "Docks" in the sigil "Harbour".
  - When: The game master cuts "Butler" and pastes it in the sigil "Shipwreck".
  - Then: "Butler" is found and is only in "Shipwreck". The thread is not there (AS-11), and the app tells the game master about it.

### FR-81 Copy a sigil
- Requirement: The app must let the game master copy a sigil in the arcanum. The copy must have the same shards, threads and stages, but no mark "found" and no mark "Now".
- Priority: 1
- Source: UC-06, UI-05 of ui-design.md
- Acceptance 1
  - Given: "Harbour" has 34 shards, and three of them are found.
  - When: The game master copies "Harbour".
  - Then: The arcanum has a second sigil with the same 34 shards, and none of them is found. "Harbour" does not change.
- Acceptance 2
  - Given: The timeline is available. "Harbour" has four stages, and the mark "Now" is on stage 3.
  - When: The game master copies "Harbour".
  - Then: The copy has the same four stages, and none of them has the mark "Now".

### FR-82 Add a shard from a different stage
- Requirement: If a shard is there only at other stages, the app must let the game master add it to the shown stage. It must be the same shard and not a copy.
- The app must use the shard and its contents as they are at the next later stage with this shard. If there is no such stage, the app must use the last earlier stage with it.
- If the container of the shard is not there at the shown stage, the app must put the shard outside of all containers.
- Priority: 2
- Source: UC-08, Q-59
- Acceptance 1
  - Given: "Bloody knife" is there only from stage 4, with a thread to "Butler". "Butler" is there at all stages, and the shown stage is 3.
  - When: The game master adds "Bloody knife" to stage 3.
  - Then: "Bloody knife" is there at stage 3 with its text and its thread, and stage 4 does not change.
- Acceptance 2
  - Given: The situation after acceptance 1.
  - When: The game master searches for "knife".
  - Then: The list of results shows "Bloody knife" one time.
- Acceptance 3
  - Given: "Bloody knife" is in "Secret cave" at stage 4. "Secret cave" is not there at stage 3, and the shown stage is 3.
  - When: The game master adds "Bloody knife" to stage 3.
  - Then: "Bloody knife" is outside of all containers at stage 3, and in "Secret cave" at stage 4.

## 8. Quality requirements

The client confirmed these values on 2026-12-28.

### QR-01 Large sigils
- Requirement: The app must open a sigil with 300 shards in a maximum of 2 seconds on the computer of the client.
- Priority: 1
- Source: UC-06
- Acceptance 1
  - Given: A sigil has 300 shards, 400 threads and 30 images.
  - When: The game master opens the sigil.
  - Then: The full sigil is visible after a maximum of 2 seconds.

### QR-02 No lost work
- Requirement: If the app or the computer stops suddenly, the app must keep all changes that are older than five seconds.
- Priority: 1
- Source: UC-01
- Acceptance 1
  - Given: The game master added a shard ten seconds ago.
  - When: The operating system stops the app, and the game master starts it again.
  - Then: The sigil opens and shows the shard.

### QR-03 Old sigils
- Requirement: The app must open each sigil that an earlier version of the app saved.
- Priority: 1
- Source: UC-06, FR-22
- Acceptance 1
  - Given: The first release saved a sigil.
  - When: The game master opens the sigil in a later release.
  - Then: The app shows all its shards, threads and marks.

### QR-04 No network
- Requirement: The app must do all its functions without a network connection.
- Priority: 1
- Source: AS-02
- Acceptance 1
  - Given: The computer has no network connection.
  - When: The game master does the main path of UC-01 to UC-08.
  - Then: Each step gives the same result as with a network connection.

### QR-05 Speed of the timeline
- Requirement: When the game master selects a stage, the app must show the sigil of this stage in a maximum of 0.2 seconds.
- Priority: 2
- Source: UC-07
- Acceptance 1
  - Given: A sigil has 300 shards and 100 stages, and the shown stage has no changes.
  - When: The game master selects a different stage.
  - Then: The sigil shows this stage after a maximum of 0.2 seconds.

### QR-06 No access from a different computer
- Requirement: The app must refuse each access for an AI agent that comes from a different computer.
- Priority: 3
- Source: UC-09, QR-04
- Acceptance 1
  - Given: The app is open, and a second computer is in the same network.
  - When: A program on the second computer tries to read the arcanum.
  - Then: The program gets no data.

### QR-07 Smooth movement
- Requirement: While 50 shards are visible, the app must show a minimum of 60 pictures per second on the computer of the client. On the computer for the game table (AS-53), the minimum must be 30 pictures per second.
- If a computer is too slow for the full look, the app must show a simpler picture. It must show the same names, colours, marks, clue counts and warnings.
- Priority: 1
- Source: UC-04, Q-56
- Acceptance 1
  - Given: On the computer of the client, a window of 1920 x 1080 pixels shows 50 shards and 60 threads. The screen can show 60 pictures per second or more.
  - When: The game master moves the view, and enters and leaves a shard, for 30 seconds.
  - Then: The average is a minimum of 60 pictures per second.
- Acceptance 2
  - Given: The same sigil on the computer for the game table, in a window that fills the screen.
  - When: The game master does the same actions for 30 seconds.
  - Then: The average is a minimum of 30 pictures per second.
- Acceptance 3
  - Given: The app shows the simpler picture. The revelation "Docks" has 2 of 3 clues, and "Bloody letter" is found.
  - When: The game master looks at the sigil.
  - Then: The clue count and the warning of "Docks" are visible. The mark "found" of "Bloody letter" is also visible.

## 9. Constraints

### CON-01 Windows and Linux
The app must operate on Windows 11 and on Ubuntu 24.04. The client uses Ubuntu 24.04 in WSL, on a Windows computer.

### CON-02 Graphical user interface first
The first release must have a graphical user interface.

### CON-03 A second entry point later
It must be possible to add a REST entry point later, without a change to the rules of the app. The purpose is a future merge with Grimoire, for example music for a shard. The first release does not include the REST entry point. The access for an AI agent (FR-48) is also an entry point of this type, and it must use the same rules.

### CON-04 Architecture style
The client requires Clean Architecture (Hexagonal Architecture). This is a decision of the client. The software architect works out the details.

## 10. Assumptions, risks and open questions

### Assumptions

The client approved this document on 2026-12-28, with these assumptions.

- AS-01: The app works with any role-playing game system.
- AS-02: The app works without an internet connection.
- AS-03: If a conclusion has fewer than three clues, the app shows a warning. It does not block the game master.
- AS-04: Withdrawn on 2026-12-27. FR-16 replaces it.
- AS-05: One source shard is a maximum of one clue for the same target. If the butler knows two facts, the game master puts two clues in "Butler".
- AS-06: The mark "found" applies to the full shard, thus to all threads that start from it.
- AS-07: Arcaneum owns the notes and the characters of a scenario. Grimoire does not build this function a second time.
- AS-08: A new shard without a seed is an ordinary shard. A seed can set the marks "clue" and "revelation".
- AS-09: One shard can have the two marks at the same time, for example a clue that is itself difficult to find.
- AS-10: A seed change never deletes or replaces text that the game master wrote in a shard. The app marks a conflict.
- AS-11: A thread cannot go from one sigil to a different sigil.
- AS-12: The app does not import boards from Miro. Confirmed, see section 3.
- AS-13: A clue counts only for the direct target of its thread. It does not count for the container of the target.
- AS-14: If the game master deletes a container, the app deletes its contents also. Undo brings them back.
- AS-15: The first release does not check the Inverted Three Clue Rule.
- AS-16: If a seed with a set of shards gets a new shard, the app does not add it to existing sets. The app marks these sets.
- AS-17: An arcanum is one folder with sigils, seeds and images. A seed change applies to all sigils of the same arcanum.

Assumptions for the timeline and the access for an AI agent:

- AS-18: Each sigil has its own timeline and its own mark "Now". This agrees with AS-11, because no thread goes to a different sigil.
- AS-19: Withdrawn on 2026-12-28. There are no events.
- AS-20: Withdrawn on 2026-12-28. FR-41 and FR-43 replace it.
- AS-21: Withdrawn on 2026-12-28. FR-76 replaces it.
- AS-22: Withdrawn on 2026-12-28. FR-38 replaces it.
- AS-23: A change of the mark "found" always applies at the later stages too, and the app does not ask about it. What the players found stays found, also if the shard is not there later.
- AS-24: Withdrawn on 2026-12-28. FR-63 replaces it.
- AS-25: The AI agent runs on the computer of the game master and can start programs there. The app itself does not use a network.
- AS-26: Withdrawn on 2026-12-28. FR-55 replaces it.
- AS-27: Withdrawn on 2026-12-28. There are no events.
- AS-28: Withdrawn on 2026-12-28. AS-42 replaces it.
- AS-29: Withdrawn on 2026-12-28. FR-76 and FR-77 replace it.
- AS-30: A thread is there at a stage only if its two shards are there.
- AS-31: QR-01 stays at 300 shards for one sigil, with all contained shards (UQ-04 of ui-design.md).
- AS-32: Withdrawn on 2026-12-28. FR-77 replaces it.
- AS-33: If a shard is not there at a stage, its contents are not there. FR-77 moves shards out of a container before the app deletes the container at a later stage.
- AS-34: Undo goes back in sequence. If the game master made changes after the result of an AI agent, undo cancels these changes first.
- AS-35: The AI agent and the app operate in the same system, for example the two in Windows or the two in WSL.
- AS-36: A seed contains no stages.
- AS-37: Withdrawn on 2026-12-28. AS-47 replaces it.
- AS-38: If a container becomes available again, the contents that became unavailable with it also become available again.
- AS-39: Withdrawn on 2026-12-28, before the approval. AS-42 replaces it.
- AS-40: Withdrawn on 2026-12-28. There are no events.
- AS-41: Withdrawn on 2026-12-28, before the approval. AS-42 replaces it.
- AS-42: The app does not know groups of players. For a second group, the game master copies the folder of the arcanum before the first game. The copy is a separate arcanum.
- AS-43: Withdrawn on 2026-12-28, before the approval. FR-76 replaces it.
- AS-44: Withdrawn on 2026-12-28, before the approval. FR-76 replaces it.
- AS-45: Withdrawn on 2026-12-28, before the approval. AS-51 replaces it.
- AS-46: The switch of FR-75 is a part of the arcanum. A copy of the folder has the same setting.
- AS-47: A sigil always has a minimum of one stage. A sigil from the first release has one stage.
- AS-48: In the question of FR-76, a new, changed or removed thread belongs to its source shard.
- AS-49: If the app deletes the stage with the mark "Now", the nearest earlier stage gets the mark. If there is no earlier stage, the first stage gets it.
- AS-50: A seed change (FR-17) applies at all stages, also at locked stages. The app does not ask about it.
- AS-51: The app does not ask the game master about the changes of an AI agent. If the agent does not select the later stages, the change applies only at one stage.
- AS-52: To arrange shards is a change of their positions. The question of FR-76 includes it.
- AS-53: The computer for the game table is not known. Until the client names it, QR-07 uses a laptop without a separate graphics card. The computer of the client has Windows 11 and the graphics card RTX 5070.
- AS-54: A copy of a shard comes from the same seed as the original shard. A seed change (FR-17) also applies to the copy.
- AS-55: To go back to an earlier version (FR-25) is one change of the sigil, and undo cancels it.
- AS-56: If the game master deletes a sigil, the app also deletes its earlier versions.
- AS-57: The search (FR-27) also finds the text in custom fields (FR-22).

### Risks

- R-01: If a thread has no meaning, the app cannot count clues. The app is then only a second general mind map tool.
- R-02: Some shards do not need three clues, for example the first shard and a shard that comes to the players. Warnings for these shards are noise.
- R-03: The requirements of Grimoire include "campaign tools: notes, NPCs" as a later module. Without a clear boundary, the client builds the same function two times.
- R-04: If the app arranges the full sigil without a request, the game master loses the known position of each shard. This is a problem during the game.
- R-05: If each shard is a revelation, each item in a place shows a warning. The game master then ignores all warnings.
- R-06: A seed change also changes old sigils. The game master can change a finished scenario by accident. AS-17 decreases this risk.
- R-07: The first release has many functions. The client develops two projects, thus the first release can stay incomplete.
- R-08: The game master copies arcana by hand. An old copy can replace a new copy, and the new work is lost.
- R-09: The client uses Linux only in WSL. A fault that occurs only on a computer with a full Linux desktop can stay unknown.
- R-10: Windows and WSL can open the same folder at the same time. Two open apps can then replace the changes of each other.
- R-11: A timeline with fixed stages can become a fixed plot. This is against the goal in section 2, because the players can change the story.
- R-12: An AI agent can add many shards in a short time. A wrong result can hide or replace the work of the game master.
- R-13: The AI agent and the game master can change the same sigil at the same time. Section 3 excludes work by two persons in one sigil.
- R-14: The game master looks at a different stage during the game and believes that it is the stage of the players. The game master then gives wrong information to the players.
- R-15: A chat on a web page usually cannot start programs on the computer. The access does not operate from such a chat.
- R-16: The game master plays with a first group and has no copy from before the game. A second group then gets the results of the first group. FR-25 decreases this risk.
- R-17: The approved look shows a sigil that the app cannot open as a shattered crystal (UD-42). An unavailable shard has the same picture. The two meanings must stay clear.
- R-18: The client uses Windows and WSL. An AI agent in WSL possibly cannot reach the app in Windows. AS-35 excludes this case.
- R-19: An AI agent can send the contents of an arcanum to the company that supplies the agent. The app cannot prevent this while the access is on. FR-75 decreases this risk.
- R-20: Withdrawn on 2026-12-28 with FR-71.
- R-21: Withdrawn on 2026-12-28. The app does not look for related events.
- R-22: Withdrawn on 2026-12-28. The app asks only when the game master leaves a changed stage (FR-76).
- R-23: After the players change the story, some later stages are possibly not correct. The app does not show which ones. Example: the players save the cook, but the stage "Funeral" stays.
- R-24: "Later stages too" replaces the text, the place or a different part that the game master prepared at a later stage. FR-76 shows these differences before the answer.
- R-25: A correction never applies at an earlier stage. If the game master corrects a text at stage 4, stage 1 has the old text. The game master can then read the old text during the game.
- R-26: The game master erases later stages and then closes the app. Undo cannot bring the stages back after the restart. FR-25 decreases this risk, thus it comes in the same release as the timeline.
- R-27: All tests of the look were in a browser on Windows, on a fast computer. In WSL, or on a slow laptop, the app possibly cannot reach the values of QR-07.

### Open questions

The answers to Q-24 to Q-47 use the old terms "event" and "moment". If such an answer refers to a withdrawn requirement, Q-48 to Q-55 replace it.

| ID | Question | Blocks | Status |
|---|---|---|---|
| Q-01 | Is a clue a shard that points to a different shard or to a revelation? | FR-04 | Answered: a clue is a shard with the mark "clue" and a thread to a target. See FR-16. |
| Q-02 | Which work in Miro is slow, or causes errors? How does the client see that the app is better? | Success measures | Answered, see section 2. |
| Q-03 | Who sees the sigil during the game, and on which device? | UC-04 | Answered: only the game master. The device is open. |
| Q-04 | Does Arcaneum control Grimoire as a separate app, or does it become a module of Grimoire? | CON-03 | Answered: the client wants to merge the code later. |
| Q-05 | Can one shard be in two containers, for example a person who visits two places? | FR-02 | Answered: no. A shard is in a maximum of one container, but can have threads to many shards. |
| Q-06 | If the game master changes a seed, do the existing shards change? | FR-14 | Answered: yes, in all sigils. The app marks conflicts. See FR-17 to FR-19. |
| Q-07 | Does a clue for a contained shard count for the container also? | FR-04 | Closed: the client approved AS-13. |
| Q-08 | Does one sigil hold one scenario or a full arcanum? How many shards does a large sigil have? | Scope and volume | Answered: the game master makes the decision. For the number of shards, see Q-17. |
| Q-09 | What makes Miro ugly to the client, and which example looks good? | The user interface design | Answered: the client approved a look on 2026-12-28. See ui-design.md. |
| Q-10 | When does the app arrange shards, and which shards can it move? | FR-08 | Answered: only on request, with undo and pinned shards. |
| Q-11 | What does the game master do in the sigil when the players find a clue? | FR-11 | Answered: the game master marks the shard as found. |
| Q-12 | If one shard points to the same target two times, is that one clue or two clues? | FR-04 | Closed: the client approved AS-05. |
| Q-13 | Which shards need three clues when the game master creates them? | FR-04, FR-05, FR-07 | Answered: the game master marks a shard as a revelation. See FR-07 and AS-08. |
| Q-14 | Does the app check the Inverted Three Clue Rule also? | UC-02 | Closed: the client approved AS-15. |
| Q-15 | If the game master deletes a container, what happens to its contents? | FR-01 | Closed: the client approved AS-14. |
| Q-16 | Does the game master use one scenario with more than one group, and remove all found marks? | FR-11 | Answered on 2026-12-28: no. A second group is a separate arcanum. See AS-42. |
| Q-17 | How many shards does a large sigil have? | Quality requirements | Closed: the client confirmed QR-01 and approved AS-31. |
| Q-18 | What can a shard contain: text, pictures, files? | FR-01 | Answered: title, text, colour and image. Custom fields come later. See FR-20 to FR-22. |
| Q-19 | Does the client use the same sigils on more than one computer? How much work can the client lose? | Save and backup | Answered: yes, but the game master copies the data. No synchronization. See FR-26. |
| Q-20 | If a seed with a set of shards gets a new shard, what happens to the existing sets? | FR-17 | Closed: the client approved AS-16. |
| Q-21 | Is an arcanum one folder with its own seeds? | FR-17, FR-26 | Answered: yes. See AS-17. |
| Q-22 | Which functions can wait for the second release? | Priorities | Answered: FR-09, FR-17 to FR-19, FR-22, FR-25 and FR-30. |
| Q-23 | Which versions of Windows and Linux does the client use? | The tests for CON-01 | Answered: Windows 11, and Ubuntu 24.04 in WSL. See CON-01. |
| Q-24 | Which time does the timeline show: the past of the story, the planned future, or the events of the session? | The timeline | Answered: the past and the planned future. The past is locked. The future can change. |
| Q-25 | Does an event only show information, or does it also change the sigil and the clue count at its moment? | The timeline, FR-04, UI-01 | Answered: the sigil always shows the situation at the selected moment. |
| Q-26 | Where does the game master chat with the AI agent, and what did the client do with an AI agent until now? | The access for an AI agent, QR-04 | Answered: until now, the client used AI only for ideas. Any AI agent must be able to use the app. The client proposed a command line. The software architect selects the solution. |
| Q-27 | Which changes can the AI agent make without a confirmation from the game master? | The access for an AI agent | Answered: it can add and change all things. The game master sees the changes, and one undo removes the full result. |
| Q-28 | Do the timeline and the access for an AI agent belong to the first release? | Priorities, CON-03 | Answered: no. First the approved app, then the timeline, then the access for an AI agent. The design includes all three now. |
| Q-29 | Which changes can an event make to a shard: appear, disappear, get a state, move to a different place? | UC-07 | Answered: all four, and also "unavailable". An unavailable shard stays in the sigil as a shattered crystal. See FR-38 and FR-40. |
| Q-30 | How does the game master write a moment: a day and an hour, a part of the day, or an own calendar? | UC-07 | Answered: only a number for the sequence, with a free description. See FR-36. |
| Q-31 | Which clues count when clues appear and disappear? | FR-04, FR-05 | Answered: clues that are found, available, or that appear later. See FR-47. |
| Q-32 | If the game master cancels an event, what happens to later events that depend on it? | UC-08 | Answered again on 2026-12-28: the app sets the later events aside, and the game master selects the events that still occur. See FR-61 and FR-68. |
| Q-33 | What happens if the AI agent works while the app is open or closed, and how long can the game master undo the result? | UC-09 | Answered: only while the app is open. Undo is possible until the app closes. See FR-48 and FR-53. |
| Q-34 | If a second group plays the same preparation, does the app go back to the start, or does it keep the situation of each group? | UC-08, FR-30 | Answered again on 2026-12-28: no function for this is necessary. A second group is a separate arcanum. See AS-42. |
| Q-35 | If a shard becomes unavailable, what happens to the shards in it? | FR-38, FR-47 | Answered: they also become unavailable, except the shards that the game master excludes. See FR-62. |
| Q-36 | What happens if the players do something that no planned event includes? | UC-08 | Answered: the app adds an event for it and sets the later events aside. See FR-61 and FR-67. |
| Q-37 | Can an unplanned action also move a shard, or make a shard appear before its event? | FR-67 | Answered: yes. See FR-67. |
| Q-38 | Does the return to the start also remove events that the game master added for the next group (R-20)? | FR-46, FR-71 | Closed on 2026-12-28: there is no return to the start. See AS-42. |
| Q-39 | A revelation appears at a later planned event and has too few clues. Does the app show the warning before this event? | FR-47 | Answered: yes, on this event. See FR-72. |
| Q-40 | An event moved a shard, and then the game master moves it by hand. What changes (UQ-15)? | FR-73 | Answered: the target of the event. If the event is locked, the app records an unplanned action. See FR-73. |
| Q-41 | Does the action for events that are not related include an event that the game master rejected before (UQ-21)? | FR-70 | Answered: no. See FR-70. |
| Q-42 | The game master removes the mark "cancelled" after a second story change. Do the later events come back (UQ-22)? | FR-60 | Answered: no, the app asks again. See FR-60. |
| Q-43 | Can an event make a shard appear again after it disappeared (UQ-23)? | FR-69 | Answered: yes. See FR-69. |
| Q-44 | During the game, the game master moves a shard by hand that no event moved before. Does the move apply at all moments (AS-21), or from now on? | FR-73, AS-21 | Answered: from now on, with an offer to apply it at all moments. See FR-73. |
| Q-45 | Does the arrangement also include the shards that are not there at the shown moment (UQ-17)? | FR-08 with the timeline | Answered: yes. See FR-74. |
| Q-46 | Can the game master switch off the access for an AI agent, and is it on or off at first (UQ-18)? | FR-48 | Answered: yes, for each arcanum, and it is off at first. See FR-75. |
| Q-47 | Does the client use text at 200 % together with the timeline (UQ-19)? | The user interface design | Answered: no, nobody uses text at 200 %. The timeline needs no lower form. |
| Q-48 | The game master changes a shard at one stage. Does the change also apply at the later stages? | The timeline | Answered: the app asks the game master. The change also applies at the later stages, or the app removes all later stages. A change never applies at an earlier stage. |
| Q-49 | A shard is already different at a later stage, and the game master changes it at an earlier stage. Which one applies? | The timeline | Answered: the same question as in Q-48. |
| Q-50 | Which parts of a shard can be different at each stage? | The timeline | Answered: all parts, because a stage is an exact snapshot. |
| Q-51 | Does the timeline keep the current moment and the locked past? | The timeline | Answered: yes, as one mark "Now" on a stage. Earlier stages are read-only until the game master unlocks them. Before the game, there is no mark and no lock. |
| Q-52 | How frequently does the app ask the question of Q-48? | The timeline | Answered: one time, when the game master leaves the stage. The game master can answer separately for each changed shard. See FR-76. |
| Q-53 | If the app removes the later stages, does it keep the old timeline as a second timeline? | The timeline | Answered: no. The app erases the later stages, and there is only one timeline. Undo brings them back. See FR-78. |
| Q-54 | Can a change also apply at only one stage, while the later stages stay as they are? | The timeline | Answered: yes. See FR-76. |
| Q-55 | If a change also applies at the later stages, does the app copy only this change, or the full shard? | The timeline | Answered: only this change. See FR-77. |
| Q-56 | How smooth must the movement be, and which computer does the client use at the game table? | QR-07 | Answered: 60 pictures per second on the computer of the client, and 30 at the game table. The computer for the game table is not known, see AS-53. |
| Q-57 | How many changes can undo cancel, and does it operate after a restart? | FR-24 | Answered: all changes since the start of the app, but not after a restart. See FR-24. |
| Q-58 | The game master deletes a container also at the later stages. What happens to a different shard that is in it later (UQ-24)? | FR-77 | Answered: this shard stays and moves one step out. See FR-77. |
| Q-59 | The players find a shard before its planned stage. How does the game master add it (UQ-25)? | UC-08 | Answered: the game master adds the same shard to the shown stage. See FR-82. |
| Q-60 | The game master sets the mark "Now" on the changed stage that is shown. Does the app ask about the later stages (UQ-26)? | FR-76 | Answered: no. The app asks when the game master goes to a different stage. See FR-76. |
| Q-61 | How long does the app keep earlier versions of a sigil? | FR-25 | Answered: one version for each day with changes, for the last 30 of these days. See FR-25. |
