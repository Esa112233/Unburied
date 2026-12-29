# Unburied

A single-player action roguelike about someone who has already died. Morrow comes back from every death, and how they die changes the next climb.

This repository builds the prototype. It has to answer two questions:

1. Do scars change how people play?
2. Does the second fight with the Tenant feel different from the first?

## Where things are

- **Issues:** 40 tickets for the prototype. Start with issue #1.
- **[AGENTS.md](AGENTS.md):** rules for AI agents, and the order of work.
- **[docs/later-epics.md](docs/later-epics.md):** 25 epics for the phases after the prototype.

## Labels

- **P0** is needed for the prototype test. **P1** can be dropped if time is short.
- **AI** can be built and tested without a person. **AI + human check** needs someone to look or play. **Human** is work for people only.

All game numbers are starting points for testing.

## Setup

You need Windows and:

- **Unreal Engine 5.7.4**, from the Epic Games Launcher
- **Visual Studio 2022 or later** with the C++ game tools, including the MSVC 14.44 compiler
- **Git** and **Git LFS**. Run `git lfs install` once before you clone.

Then, from the project folder:

| Command | What it does |
| --- | --- |
| `Tools\Build.bat` | Compiles the project |
| `Tools\Test.bat` | Runs every test whose name starts with `Unburied`, without opening a window. Returns an error code if one fails. Build first. |
| `powershell -ExecutionPolicy Bypass -File Tools\CheckPackage.ps1` | Packages the game and checks that it reads the same numbers as the editor. Build first. |

After building, open `Unburied.uproject` to start the editor.

If Unreal Engine is not found, set `UE_ROOT` to its folder, such as `D:\Epic\UE_5.7`.

## Changing a number

Every game number is in `Content/Data`: `Player.json`, `Enemies.json`, `Rooms.json`, `Scars.json`, `Tenant.json` and `View.json` (the camera and colours). Distances are in metres, times in seconds, and damage in health points.

Save the file and press Play. No compiling is needed. If you are already playing, open the console and type `Unburied.ReloadData`.

If a field is missing, misspelled or has the wrong kind of value, the game does not start, and a message names the file and the field.
