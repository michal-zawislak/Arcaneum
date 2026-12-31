# ADR 0007: AI agents use a command-line program that talks to the open app

- Status: Proposed. It concerns release 3. Check it again before the first step of release 3, because this field changes quickly.
- Requirements: FR-48 to FR-55, FR-64 to FR-66, FR-75, QR-04, QR-06, CON-03, AS-25, AS-35

## Context

Each AI agent must be able to use the app, not only one product. The agent runs on the same computer and can start programs (AS-25). It works only while the app is open, and a different computer must not get access. The client proposed a command line. A REST entry point for Grimoire can come later (CON-03).

## Options

| Option | For | Against |
|---|---|---|
| **A. A small command-line program that sends requests to the open app through a local connection** | Each agent that can start programs can use it. It explains itself with `help` (FR-49). No network. The user can try it by hand. | The agent starts the program for each request, or sends some requests at one time. |
| B. A server for the Model Context Protocol (MCP) | Many agents find the functions by themselves. | Not each agent has it, and each one needs a setup. The protocol had a large change on 2026-07-28, and no official C++ library was found. |
| C. REST on `127.0.0.1` | Grimoire uses the same | Each program and each web page on the computer can try to connect, thus it needs a secret key and more checks. |
| D. The agent changes the files | No code | Contradicts FR-50, FR-52, FR-53 and FR-64. |

## Decision

Option A.

- `arcaneum-agent` reads a request in JSON, sends it to the open app, and prints the answer in JSON. It contains no rules.
- The connection is a named pipe on Windows and a Unix domain socket on Linux. Only the same user of the operating system can open it, and the app refuses remote clients.
- In the app, the entry point `agent` calls the same use case interfaces as the window. The rules are thus the same (FR-50).
- MCP or REST can later be a second entry point over the same use cases.

## Consequences

- An agent in WSL cannot reach the app in Windows (AS-35, R-18).
- **Bad:** a chat on a web page that cannot start programs has no access (R-15).
- Release 1 must do nothing for this, except that no rule is in the window.
