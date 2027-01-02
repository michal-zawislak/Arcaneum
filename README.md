# Arcaneum

[![CI](https://img.shields.io/github/actions/workflow/status/michal-zawislak/Arcaneum/ci.yml?branch=main&label=CI&logo=githubactions&logoColor=white)](https://github.com/michal-zawislak/Arcaneum/actions/workflows/ci.yml)
[![Tests](https://img.shields.io/endpoint?url=https://michal-zawislak.github.io/Arcaneum/badges/tests.json)](https://github.com/michal-zawislak/Arcaneum/actions/workflows/ci.yml)
[![Coverage](https://img.shields.io/endpoint?url=https://michal-zawislak.github.io/Arcaneum/badges/coverage.json)](https://michal-zawislak.github.io/Arcaneum/coverage/)
[![Static analysis](https://img.shields.io/endpoint?url=https://michal-zawislak.github.io/Arcaneum/badges/static-analysis.json)](https://github.com/michal-zawislak/Arcaneum/actions/workflows/ci.yml)
[![Dynamic analysis](https://img.shields.io/endpoint?url=https://michal-zawislak.github.io/Arcaneum/badges/dynamic-analysis.json)](https://github.com/michal-zawislak/Arcaneum/actions/workflows/ci.yml)

![C++23](https://img.shields.io/badge/C%2B%2B-23-00599C?logo=cplusplus&logoColor=white)
![Qt Quick 6](https://img.shields.io/badge/Qt%20Quick-6-41CD52?logo=qt&logoColor=white)
![Windows 11 and Ubuntu 24.04](https://img.shields.io/badge/platforms-Windows%2011%20%7C%20Ubuntu%2024.04-4C566A)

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

## Build and check

Both systems need CMake 4.5.1 or newer, Ninja, Git and [vcpkg](https://github.com/microsoft/vcpkg). The environment variable `VCPKG_ROOT` must contain the path of the vcpkg folder.

The first configure compiles Qt, which can take an hour on each system. After that, Qt comes from the cache of vcpkg.

### Windows 11

Install Visual Studio 2026 with the workload "Desktop development with C++", and `clang-format` for the format check. Then start a check in the "x64 Native Tools Command Prompt":

```sh
cmake --workflow --preset msvc-debug
```

If Visual Studio contains its own vcpkg, this prompt changes `VCPKG_ROOT` to it. Set the variable back first, or Qt is compiled again.

### Ubuntu 24.04

Clang 23 comes from [apt.llvm.org](https://apt.llvm.org), and the standard library of GCC 16 from the package source `ppa:ubuntu-toolchain-r/test`. Add both sources, then install:

```sh
# Compiler, static analysis and sanitizers
sudo apt install clang-23 clang-tidy-23 libclang-rt-23-dev llvm-23 libstdc++-16-dev

# Tools that vcpkg needs
sudo apt install autoconf autoconf-archive automake curl git libtool make ninja-build pkg-config tar unzip zip

# Libraries for windows and OpenGL, which vcpkg leaves to the system
sudo apt install libgl-dev libx11-dev libx11-xcb-dev libxkbcommon-dev libxkbcommon-x11-dev \
    libxcb1-dev libxcb-cursor-dev libxcb-glx0-dev libxcb-icccm4-dev libxcb-image0-dev \
    libxcb-keysyms1-dev libxcb-randr0-dev libxcb-render0-dev libxcb-render-util0-dev \
    libxcb-shape0-dev libxcb-shm0-dev libxcb-sync-dev libxcb-util-dev libxcb-xfixes0-dev \
    libxcb-xinput-dev libxcb-xkb-dev
```

The CMake of Ubuntu 24.04 is too old, so install it from [cmake.org](https://cmake.org/download/). Set `VCPKG_ROOT` in `~/.profile`. Then start a check:

```sh
cmake --workflow --preset clang-debug
```

To start it in WSL from a Windows prompt in the project folder, use a login shell, because only a login shell reads `~/.profile`:

```sh
wsl -- bash -lc "cmake --workflow --preset clang-debug"
```

### All checks

`cmake --list-presets=workflow` shows the checks of the current system.

| Check | Windows 11 | Ubuntu 24.04 |
|---|---|---|
| Build and test, Debug | `msvc-debug` | `clang-debug` |
| Build and test, Release | `msvc-release` | `clang-release` |
| Memory errors | `msvc-asan` | `clang-asan` |
| Undefined behaviour | – | `clang-asan` |
| Data races, in the tests without Qt | – | `clang-tsan` |
| Static analysis | `msvc-analyze` | `clang-tidy` |
| Coverage of the tests | `msvc-coverage` | `clang-coverage` |
| Format | `format` | – |

ThreadSanitizer reports data races that do not exist when it runs with a Qt that was compiled without it. So each test program that uses Qt has the CTest label `qt`, and `clang-tsan` leaves it out.

The tests of the renderer draw real pictures, so they need a screen. On Ubuntu without one, install `xvfb` and put `xvfb-run` before the command.

GitHub Actions runs these checks for each push to `main` and for each pull request. The [coverage report](https://michal-zawislak.github.io/Arcaneum/coverage/) comes from the last run on `main`.

### Speed of the picture

The presets `msvc-measure` and `clang-measure` show the sky in a window of 1920 × 1080 for 3 minutes and print how many pictures per second the computer can draw. Do not use the computer meanwhile. In WSL, the graphics card needs a setting, or the processor draws the picture:

```sh
wsl -- bash -lc "GALLIUM_DRIVER=d3d12 cmake --workflow --preset clang-measure"
```
