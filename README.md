
# NAVAL ZERO

![Version](https://img.shields.io/badge/version-0.2.0-blue)
![Language](https://img.shields.io/badge/language-C17-blue)
![Platform](https://img.shields.io/badge/platform-Windows-lightgrey)
![Tests](https://img.shields.io/badge/tests-52-brightgreen)
![Status](https://img.shields.io/badge/status-In%20Development-orange)
![License](https://img.shields.io/badge/license-Proprietary-red)

**Tactical Naval Combat**

Developed by **Magasa Interactive**.

---

## About

NAVAL ZERO is a tactical naval strategy game inspired by
classic battleship games.

The project is developed entirely in C, with a modular
architecture designed for maintainability, performance
and future expansion.

The long-term goal is to deliver a complete 2D naval
combat experience for desktop and mobile platforms.

## Current Version

**v0.2.0 - Combat Update**

The current version provides a fully playable
local multiplayer experience through a console interface.

## Features

- Local two-player multiplayer.
- 12x12 naval battlefields.
- Six ships per player.
- Manual and random fleet deployment.
- Hidden enemy fleet.
- Turn-based combat.
- Hit and miss detection.
- Ship sinking detection.
- Repeated shot prevention.
- Victory detection.
- Individual player statistics.
- Shooting accuracy calculation.
- Match cancellation.
- Automated build and testing scripts.

## Fleet

| Ship | Quantity | Length |
|------|----------|--------|
| Aircraft Carrier | 1 | 4 |
| Cruiser | 2 | 3 |
| Patrol Boat | 3 | 2 |
| Total | 6 | 16 cells |

## Board Symbols

| Symbol | Meaning |
|--------|---------|
| ~ | Unknown cell or water |
| P | Aircraft Carrier |
| C | Cruiser |
| T | Patrol Boat |
| X | Hit |
| O | Miss |

## Technologies

- C17
- GCC
- PowerShell
- Git
- GitHub
- Visual Studio Code
- raylib (planned)

## Project Structure

```text
Naval-Zero/
|
|-- main.c
|-- menu.c
|-- menu.h
|-- barco.c
|-- barco.h
|-- tablero.c
|-- tablero.h
|-- colocacion.c
|-- colocacion.h
|-- combate.c
|-- combate.h
|-- partida.c
|-- partida.h
|
|-- tests/
|   |-- test_barco.c
|   |-- test_tablero.c
|   |-- test_colocacion.c
|   |-- test_combate.c
|   |-- test_partida.c
|
|-- build.ps1
|-- test.ps1
|-- README.md
|-- CHANGELOG.md
|-- .gitignore
```

## Architecture

| Module | Responsibility |
|--------|----------------|
| Main | Application entry point |
| Menu | Navigation and input validation |
| Ship | Ship properties and damage |
| Board | Battlefield and fleet management |
| Deployment | Manual and random placement |
| Combat | Shots, hits and sinking |
| Game | Turns, victory and statistics |

## Build

Requirements:

- Windows
- GCC with C17 support
- PowerShell

Compile the game:

```powershell
.\build.ps1
```

Run the game:

```powershell
.\NavalZero.exe
```

## Testing

NAVAL ZERO currently includes 52 automated tests.

| Module | Tests |
|--------|------:|
| Ship | 5 |
| Board | 9 |
| Deployment | 16 |
| Combat | 11 |
| Game | 11 |
| Total | 52 |

Run all automated tests:

```powershell
.\test.ps1
```

## Development Roadmap

| Version | Milestone | Status |
|---------|-----------|--------|
| v0.1.0 | Initial Release | Completed |
| v0.2.0 | Combat Update | Release Candidate |
| v0.3.0 | Artificial Intelligence | Planned |
| v0.4.0 | 2D Graphics | Planned |
| v0.5.0 | Audio and Sound Effects | Planned |
| v0.6.0 | Statistics and Difficulty Levels | Planned |
| v0.7.0 | Languages and Settings | Planned |
| v0.8.0 | Multiplatform Support | Planned |
| v0.9.0 | Beta Release | Planned |
| v1.0.0 | Commercial Release | Planned |

## Planned Platforms

- Windows
- Android
- Steam
- itch.io
- Google Play

Platform availability is subject to future development.

## Developer

**Marcos Saenz Garcia**

**Magasa Interactive**

## License

NAVAL ZERO is proprietary software.

Copyright © 2026 Marcos Saenz Garcia & Magasa Interactive.

All rights reserved.

Unauthorized reproduction, modification, redistribution
or commercial use is prohibited without prior permission.
