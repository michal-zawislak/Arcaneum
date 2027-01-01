# Test of the prototype with people

This is for the person who runs the test. You need two or three people who prepare and lead role-playing games, and approximately 20 minutes for each one. Each person gets one task. The task shows where the design is not clear. It does not show how clever the person is.

## Before each person

1. Use a computer with a mouse and a keyboard, and Chrome or Edge. Make the window as large as possible.
2. Open the address of the task (see below). It starts the same way for each person. Reload the page before the next one.
3. Have a watch and one copy of the table at the end.
4. Do not show the app, and do not explain its words.

To open an address, open `ui-prototype.html` in the browser, and type the part from the question mark on at the end of the address.

## Say this first

> This is a sketch of an app for game masters. I test the sketch, and not you. If something is not clear, the sketch is wrong. Please say aloud what you look for and what you think. I cannot help you during the task, but I write down where you stop. You can stop at any time.
>
> The world is a harbour town. Edmund Harrow, a rich man, was killed. Look at the screen for one minute, but do not click. What do you think that you see?

Write down the answer. It is interesting if the person sees that a star in a gem means "the players know it", that the gems have four forms, and that the orange ring means "something is missing".

## The tasks

Read the task aloud, and also give it on paper. You can translate it. Do not use the words of the buttons.

### Person 1: prepare

Address: `ui-prototype.html?test`

> Next week, your players must find out that the family landed goods at the docks. You want three hints for this, so that they cannot miss it. One hint is still missing. Invent it, and put it into the app. Write one sentence about it. Then show me that nothing is missing any more.

| | |
|---|---|
| Good ways | Click "Docks needs 1 more clue", then "Add clue". Or the orange ring at "Docks". Or a right-click on "Docks", "Add clue". Or a new shard, and then "Connect". |
| Finished when | The orange text at the top right is gone, and the new shard has a sentence. |
| Look especially at | Does the person see the orange text? Do they find out how to write the sentence? |
| Good time | 2 minutes |

### Person 2: at the table

Address: `ui-prototype.html?test`

> The game is running, and the players sit in the inn. One of them says: "I ask the old sailor about that song." Read the song to them, as quickly as you can. Now the players know it: record this in the app. Then go back to the place where you started.

| | |
|---|---|
| Good ways | "Search", type "song", Enter. Or into "The Anchor" and "Taproom". Then "Found", or the key F. Back: the arrow or the path at the top left, or scroll out. |
| Finished when | "The sailor's song" is found, and "Harbour" is on the screen again. |
| Look especially at | Search, or the way through the places? Does the person know at each moment where they are? |
| Good time | 10 seconds until they read the song aloud |

### Person 3: the story goes on

Address: `ui-prototype.html?test=2`

> Before the game, you prepared how the story goes on in the next days. The players waited too long, and now the next part of your plan happens: it is Sunday, and the cook is killed. Bring the app to this point, and tell me what is different now. After that, look how the harbour will be after the storm, which comes much later. But it has not happened yet.

Wait until the person has looked at the storm. Then ask, and point at nothing:

> Where are the players in the story at this moment?

Then say:

> A player wants to continue. Show me the harbour as it is for the players.

| | |
|---|---|
| Good ways | "Next stage" at the bottom right. Then "Timeline", and a click on "Monday night: the storm". Back: "Back to now", or Escape, or close the timeline. |
| Finished when | The grey sky and the golden frame are gone, and "Stage 4" with "Now" is below "Harbour". |
| Look especially at | The answer to the question must be "on Sunday, after the death of the cook", and not "at the storm". This is the most important result of the full test (risk R-14). |
| Good time | 5 seconds until the story is on Sunday, 1 minute for the rest |

Then the second part:

> The players do something that nobody expected: they kill the butler. Record this too.

Wait until the butler is dead in the app. Then say:

> It is Sunday night now, and the next part of your plan happens. Bring the app to this point.

The app now asks a question. Wait for the answer of the person. Then ask:

> What did the app want to know, and what did you answer? And what is with the butler when the storm comes?

| | |
|---|---|
| Good ways | "Search", type "butler", or go into "Docks". Then a right-click on "Butler" or "More", "Condition…", type "killed", Enter. Then "Next stage", and in the box "Go to stage 5", or Enter. |
| Finished when | "Butler" is broken, and "Stage 5" with "Now" is below the name of the place. |
| Look especially at | Does the person find "Condition…"? Do they read the question before they press the button? The answer must be "he is dead at the storm too". |
| Good time | 1 minute until the butler is dead, 20 seconds for the question |

- If a person moves the story on until the storm to look at it, let them continue. Write it down: they did not find a way to look ahead.
- If a person closes the question without an answer, let them continue. Write down what they expected.
- If a person deletes the butler, let them continue. Write down which words they looked for.

## During the task

- Do not help, and do not nod. If the person asks, say: "What would you try?"
- If the person does not continue for one minute, ask: "What do you look for?" After one more minute, end the task. This is a result too.
- Write down each stop, also a short one.

| Time | Where did the person stop? | What did they look for, or say? | How did it continue? |
|---|---|---|---|
| | | | |
| | | | |
| | | | |
| | | | |
| | | | |

## After the task

Ask these four questions. Do not ask "Do you like it?"

1. What was the most difficult moment?
2. Did something happen that you did not expect?
3. Some gems have a star in the middle, and others do not. What does this mean?
4. The gems have different forms. Which forms did you see, and what do they mean?

## What the results mean

- One stop at one place: remember it.
- Two people stop at the same place: the design is wrong there, and must change before the app is made.
- Nobody can say what two or more of the four forms mean: the app needs a short explanation. It is no problem if a person knows only the block and the star.
- Person 3 does not know where the players are in the story: the design must change, also if it was only one person.
- Person 3 cannot say what the app wanted to know about the later stages: the texts of this box must change, also if it was only one person.

Some windows are only simulated, for example the one that selects a file. The app then says so. This is not an error.
