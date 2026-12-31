# Arcaneum

Arcaneum is a desktop app for game masters who prepare tabletop role-playing games. It works like a detective board, but the people, places, items and secrets of your world are glass crystals that levitate in the cosmos, connected by glowing threads.

It helps you prepare situations, not a fixed plot. It builds on two ideas from [The Alexandrian](https://thealexandrian.net): scenarios made of connected nodes, and the [Three Clue Rule](https://thealexandrian.net/wordpress/1118/roleplaying-games/three-clue-rule), which says that each conclusion the players must reach needs at least three clues. Arcaneum counts the clues and warns you when some are missing.

> **Status:** early development. The requirements and the user interface are designed, but the app itself is not usable yet. To see where it is going, download the [clickable prototype](docs/ui-prototype.html) and open it in a browser.

## The words of Arcaneum

| Word | Meaning |
|---|---|
| **Shard** | One person, place, item, organization, occasion or conclusion. A shard can contain other shards, and you fly into it to see them. |
| **Thread** | A connection with a direction, from one shard to another. |
| **Sigil** | All shards and threads that belong together, for example one scenario. |
| **Arcanum** | A folder with all sigils, seeds and images of one world. |
| **Seed** | A prepared shard, or a set of shards, from which new ones grow. |
| **Clue** | A shard that helps the players reach a revelation. |
| **Revelation** | A place, person or conclusion that the players must reach. |

## What it will do

**The first release** covers the preparation and the game itself:

- Create shards with text, images and colours, put them inside each other, and connect them.
- See the number of clues for each revelation, and a warning when there are fewer than three.
- Arrange shards automatically.
- Search for a shard during the game, mark it as found, and see what the players can already conclude.
- Undo and redo, and automatic saving without a save button.
- Work without a network. An arcanum is an ordinary folder that you can copy to another computer.

**Later releases** add:

- A timeline, where each stage shows the sigil at one point of the story.
- Access for AI agents, so that an agent of your choice can help to prepare a scenario. It is off until you switch it on.

Arcaneum is for the game master only. It has no view for the players and no shared editing.

## Technology

Arcaneum is written in C++23 with Qt Quick, for Windows 11 and Ubuntu 24.04. The [docs](docs/) folder contains the requirements, the user interface design, the architecture and the plan.
