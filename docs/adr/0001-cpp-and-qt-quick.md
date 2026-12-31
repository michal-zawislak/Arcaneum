# ADR 0001: C++23 with Qt Quick

- Status: Accepted by the client on 2026-12-28
- Requirements: CON-01, CON-02, CON-03, CON-04, QR-04, QR-07, section 7 of [ui-design.md](../ui-design.md)

## Context

The app draws a sky with glass crystals. The program calculates the glass of each crystal for each picture. On top of it there is ordinary text that must stay sharp and that a screen reader can read. The app operates on Windows 11 and on Ubuntu 24.04, without a network.

The client wants to merge Arcaneum with Grimoire later. Grimoire is a C++23 program without a window. The repository already has a small Qt Quick program (Qt 6.12, vcpkg, MSVC).

Checked on 2026-12-28:

- The prototype draws the approved look only with fragment shaders and some passes for the glow. There are no compute shaders. Thus each toolkit that permits own GPU passes can draw it.
- Qt 6.12 can read the "less motion" setting of the operating system ([QAccessibilityHints](https://doc.qt.io/qt-6.12/qaccessibilityhints.html)).
- Ubuntu 24.04 in WSL has Clang 23, GCC 16 and CMake 4.5.1, the same tools as Grimoire.
- In this WSL, OpenGL uses the processor (`llvmpipe`). With `GALLIUM_DRIVER=d3d12`, it uses the RTX 5070 (OpenGL 4.6, Mesa 25.2.8).

## Options

| Option | For | Against |
|---|---|---|
| **A. C++23 and Qt Quick** | One language and one process. The same language as Grimoire. Text, input, screen reader and "less motion" come with Qt. The repository starts from it. | The screens of the prototype are built again in QML. Own GPU passes need QRhi, an interface that can change in a minor version of Qt. |
| B. C++23 core, C# window with Avalonia | Grimoire plans a C# or Flutter client, thus code of the window could be shared. | Two languages with a C interface between them, and two builds. No documented way for a renderer with several passes was found. |
| C. C++23 core, web page as the window | The prototype is a web page already, thus the look has the least risk. | A browser engine to ship and to update on two systems, and a bridge between the page and the core. A second language. |

## Decision

Option A. The client selected it on 2026-12-28.

- Domain and application use only the standard library.
- Only the window, the adapter for images, the adapter for text comparison and the executable use Qt.
- Qt comes from vcpkg, as shared libraries, with a fixed version of the 6.12 series.
- Further libraries: glaze for JSON, spdlog for the log and GoogleTest for the tests, as in Grimoire. No other library without a new decision.

## Consequences

- A later merge with Grimoire moves folders and does not translate code.
- **Bad:** the look must be ported from WebGL to QRhi. The walking skeleton does the first part of it, because this is the largest technical risk.
- **Bad:** QRhi has only a limited promise of compatibility. Thus all code that uses it is in one build target, and a change of the Qt version is a task of its own.
- **Bad:** Qt from vcpkg must be compiled one time on each system (about 50 minutes on the computer of the client).
- Licences: Qt is used under the LGPL 3, thus it stays in shared libraries, and the package contains the licence texts. `qsb`, the tool that prepares the shaders, is under the GPL 3. It is only used during the build and is not in the package.
