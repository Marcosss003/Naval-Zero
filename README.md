
# ⚓ NAVAL ZERO

### Tactical Naval Combat

**Developed by Magasa Interactive**

![Version](https://img.shields.io/badge/version-0.3.0-blue)
![Language](https://img.shields.io/badge/language-C17-00599C)
![Platform](https://img.shields.io/badge/platform-Windows-lightgrey)
![Tests](https://img.shields.io/badge/tests-100%2F100-brightgreen)
![AI](https://img.shields.io/badge/AI-3%20Difficulty%20Levels-orange)
![Status](https://img.shields.io/badge/status-In%20Development-yellow)
![License](https://img.shields.io/badge/license-Proprietary-red)

---

## About

**NAVAL ZERO** is a tactical naval combat video game inspired by classic battleship strategy games.

Developed entirely in C, the project focuses on modular architecture, strategic gameplay, artificial intelligence, software quality and continuous improvement.

NAVAL ZERO is currently evolving from a console-based prototype into a complete 2D commercial video game developed by **Magasa Interactive**.

---

## Current Version

### v0.3.0 — Artificial Intelligence Update

This version introduces a complete artificial intelligence system with three difficulty levels, allowing players to compete against the computer.

The AI engine uses different targeting strategies depending on the selected difficulty.

### Main Features

- Player vs Player (PvP).
- Player vs Environment (PvE).
- Three AI difficulty levels.
- 12x12 naval battlefields.
- Manual and random fleet deployment.
- Automatic enemy fleet deployment.
- Hidden enemy positions.
- Turn-based naval combat.
- Shot validation.
- Hit and miss detection.
- Ship destruction detection.
- Sunk ship visualization.
- Victory and defeat conditions.
- End-game combat statistics.
- Automated testing.
- AI performance benchmarking.

---

## Artificial Intelligence

NAVAL ZERO features three AI difficulty levels, each implementing a different targeting strategy.

| Difficulty | Strategy |
|---|---|
| Easy | Random targeting without repeated shots. |
| Normal | Random search and targeted pursuit of damaged ships. |
| Hard | Checkerboard search, targeted pursuit and ship orientation detection. |

The AI maintains an independent memory of previous shots, allowing it to distinguish between unknown positions, misses, hits and destroyed ships.

The AI does not access hidden enemy ship positions when selecting its targets.

---

## AI Performance Benchmark

The artificial intelligence engine has been evaluated using a benchmark designed to execute 1,000 fleet configurations across all three difficulty levels.

Each difficulty faces the same fleet configurations to ensure a consistent comparison.

### Benchmark Results

| Difficulty | Average Shots | Average Misses | Approximate Accuracy |
|---|---:|---:|---:|
| Easy | 136.17 | 120.17 | 11.75% |
| Normal | 92.77 | 76.77 | 17.25% |
| Hard | 73.69 | 57.69 | 21.71% |

### Performance Improvements

| Comparison | Shot Reduction |
|---|---:|
| Normal vs Easy | 31.88% |
| Hard vs Normal | 20.57% |
| Hard vs Easy | 45.89% |

The benchmark confirms the expected progression in targeting efficiency between difficulty levels.

Hard difficulty requires approximately **45.89% fewer shots** than Easy difficulty to destroy an enemy fleet.

These results measure offensive targeting efficiency rather than win rates against human players.

---

## Naval Fleet

Each player commands six naval vessels.

| Vessel | Quantity | Length |
|---|---:|---:|
| Aircraft Carrier | 1 | 4 cells |
| Cruiser | 2 | 3 cells |
| Patrol Boat | 3 | 2 cells |
| **Total** | **6** | **16 cells** |

Each battlefield contains 144 cells.

Players can deploy their fleets manually or generate random formations.

---

## Battlefield Symbols

| Symbol | Description |
|---|---|
| `~` | Water or unknown enemy position |
| `P` | Aircraft Carrier |
| `C` | Cruiser |
| `T` | Patrol Boat |
| `X` | Successful hit |
| `O` | Missed shot |
| `H` | Destroyed ship |

Enemy ships remain hidden until their positions are discovered through combat.

---

## Technologies

### Current Technologies

- C17
- GCC
- GDB
- Visual Studio Code
- PowerShell
- Git
- GitHub

### Planned Technologies

- raylib
- 2D graphics rendering
- Audio management
- Cross-platform development

---

## Software Architecture

NAVAL ZERO follows a modular software architecture designed to improve maintainability, scalability and testability.

| Module | Responsibility |
|---|---|
| Main | Application execution and control flow |
| Menu | Main menu and user interaction |
| Ship | Ship properties and damage management |
| Board | Battlefield and fleet management |
| Deployment | Manual and random ship placement |
| Combat | Shot processing and victory detection |
| Match | Game modes, turns and match management |
| AI | Target selection, difficulty and combat memory |

The separation between gameplay logic and user interaction provides a foundation for the future graphical version.

---

## Build and Run

### Requirements

- Windows
- GCC compiler with C17 support
- PowerShell

### Clone the Repository

```bash
git clone https://github.com/Marcosss003/Naval-Zero.git
cd Naval-Zero
git checkout develop/v0.3.0
```

### Build

```powershell
.\build.ps1
```

### Run

```powershell
.\NavalZero.exe
```

---

## Automated Testing

Software quality is an essential part of NAVAL ZERO development.

The project currently contains **100 automated tests** distributed across seven test suites.

| Test Suite | Tests |
|---|---:|
| Ship | 5 |
| Board | 9 |
| Deployment | 16 |
| Combat | 20 |
| Match | 11 |
| Artificial Intelligence | 25 |
| AI Integration | 14 |
| **Total** | **100** |

### Testing Results

- 100/100 automated tests passed.
- 7/7 test suites passed.
- 300 functional AI combat simulations.
- Manual gameplay validation.
- Comparative AI performance benchmark.

### Run Automated Tests

```powershell
.\test.ps1
```

### Run AI Benchmark

```powershell
gcc -Wall -Wextra -Wpedantic -std=c17 -O2 benchmarks/benchmark_ia.c ia.c combate.c tablero.c barco.c -o benchmark_ia.exe -lm
```

```powershell
.\benchmark_ia.exe
```

---

## Development Roadmap

| Version | Milestone | Status |
|---|---|---|
| v0.1.0 | Initial Release | Completed |
| v0.2.0 | Combat Update | Completed |
| v0.3.0 | Artificial Intelligence Update | Release Preparation |
| v0.4.0 | Graphics Update | Planned |
| v0.5.0 | Audio Update | Planned |
| v0.6.0 | Statistics and Progression Update | Planned |
| v0.7.0 | Localization and Settings Update | Planned |
| v0.8.0 | Cross-Platform Update | Planned |
| v0.9.0 | Beta Release | Planned |
| v1.0.0 | Official Commercial Release | Planned |

---

## Planned Platforms

### Desktop

- Windows

### Mobile

- Android

### Planned Distribution

- itch.io
- Google Play
- Steam (under consideration)

Platform availability is subject to development progress and technical requirements.

---

## Changelog

For detailed information about version history, new features and improvements, see:

[CHANGELOG.md](CHANGELOG.md)

---

## Developer

**Marcos Saenz Garcia**

Founder and Developer at **Magasa Interactive**.

NAVAL ZERO is an independent video game project focused on tactical gameplay, artificial intelligence and software engineering.

---

## License

Copyright © 2026 Marcos Saenz Garcia & Magasa Interactive.

All rights reserved.

NAVAL ZERO is proprietary software.

Unauthorized reproduction, modification, redistribution or commercial use is prohibited without prior written permission.

---

**NAVAL ZERO**

*Think strategically. Strike precisely. Dominate the seas.*

**Magasa Interactive © 2026**
