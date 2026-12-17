
# ⚓ NAVAL ZERO

### Tactical Naval Combat

**Developed by Magasa Interactive**

![Version](https://img.shields.io/badge/version-0.4.0--dev-blue)
![Language](https://img.shields.io/badge/language-C17-00599C)
![Graphics](https://img.shields.io/badge/graphics-raylib-green)
![Platform](https://img.shields.io/badge/platform-Windows-lightgrey)
![AI](https://img.shields.io/badge/AI-3%20Difficulty%20Levels-orange)
![Simulations](https://img.shields.io/badge/PvE%20Simulations-3000%2F3000-brightgreen)
![Architecture](https://img.shields.io/badge/architecture-Modular-purple)
![Status](https://img.shields.io/badge/status-In%20Development-yellow)
![License](https://img.shields.io/badge/license-Proprietary-red)

---

## About

**NAVAL ZERO** is a tactical naval combat video game inspired by classic battleship strategy games.

Developed entirely in C, the project focuses on modular architecture, strategic gameplay, artificial intelligence, software quality and continuous improvement.

NAVAL ZERO is evolving from a console-based prototype into a complete 2D commercial video game developed by **Magasa Interactive**.

The project combines a reusable gameplay engine with a graphical interface powered by raylib.

---

## Current Development Version

### v0.4.0 — Graphics Update

**Status: In Development**

The Graphics Update introduces a dedicated 2D graphical interface while preserving the original gameplay engine and artificial intelligence system.

The graphical interface is designed around a tactical naval radar aesthetic.

### Implemented Features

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
- Combat statistics.
- Graphical main menu.
- Graphical game mode selection.
- Graphical difficulty selection.
- Interactive naval battlefields.
- Mouse-based ship placement.
- Mouse-based targeting.
- Local multiplayer privacy system.
- Graphical artificial intelligence integration.
- Non-blocking AI turn timing.
- Graphical combat result panels.
- Modular project architecture.
- Automated build system.
- Automated regression testing.
- AI performance benchmarking.
- Integrated VS Code development environment.

### Visual Effects Under Development

The following visual modules have been implemented independently and are awaiting full gameplay integration:

- Projectile animations.
- Water splash effects.
- Impact effects.
- Ship sinking effects.
- Particle system.
- Animated radar.
- Turn transitions.
- Central visual effects management.

The visual effects system is designed to remain independent from the core gameplay logic.

### Remaining Development Tasks

- Central animation controller.
- Full visual effects integration.
- Visual validation and testing.
- Dedicated victory and defeat screen.
- Improved statistics presentation.
- Performance optimization.
- Final documentation.
- Windows distribution package.
- v0.4.0 release.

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

The graphical implementation uses non-blocking turn timing, allowing the interface to remain responsive during computer-controlled turns.

---

## AI Performance Benchmark

The artificial intelligence engine was evaluated using 1,000 fleet configurations across all three difficulty levels.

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

The original console interface uses the following battlefield symbols.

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

The graphical interface represents battlefield information through dedicated visual components.

---

## Technologies

### Programming and Graphics

- C17
- raylib
- GCC
- GDB

### Development Environment

- Visual Studio Code
- MSYS2 UCRT64
- PowerShell
- GNU Make (optional)
- Git
- GitHub

### Planned Technologies and Features

- Audio management.
- Localization system.
- Persistent statistics.
- Cross-platform development.
- Android compatibility.

---

## Software Architecture

NAVAL ZERO follows a modular software architecture designed to improve maintainability, scalability, performance and testability.

The project separates gameplay logic, artificial intelligence, graphical rendering, user interfaces and visual effects.

### Architectural Layers

| Layer | Responsibility |
|---|---|
| Core | Ships, battlefields, deployment, combat and match management. |
| AI | Target selection, difficulty, combat memory and graphical AI timing. |
| Console | Original console interface and application entry point. |
| Graphics | Rendering, scenes, graphical context and gameplay interaction. |
| UI | Menus, buttons, selection screens and information panels. |
| Effects | Animations, particles, radar and visual transitions. |

The graphical interface reuses the original gameplay engine instead of duplicating its combat rules.

Visual effects are designed to represent gameplay events without modifying the underlying combat logic.

---

## Project Structure

The project uses a structured source and header directory architecture.

```text
Naval-Zero/
|
|-- .vscode/
|   |-- c_cpp_properties.json
|   |-- extensions.json
|   |-- launch.json
|   |-- settings.json
|   `-- tasks.json
|
|-- src/
|   |-- core/
|   |-- ai/
|   |-- console/
|   |-- graphics/
|   |-- ui/
|   `-- effects/
|
|-- include/
|   |-- core/
|   |-- ai/
|   |-- console/
|   |-- graphics/
|   |-- ui/
|   `-- effects/
|
|-- assets/
|   |-- audio/
|   |-- textures/
|   |-- fonts/
|   `-- icons/
|
|-- tests/
|-- benchmarks/
|-- docs/
|
|-- scripts/
|   |-- build.ps1
|   `-- test.ps1
|
|-- build/
|-- release/
|
|-- build.ps1
|-- test.ps1
|-- Makefile
|-- README.md
|-- CHANGELOG.md
`-- .gitignore
```

### Directory Responsibilities

| Directory | Description |
|---|---|
| `src/` | C source files organized by architectural layer. |
| `include/` | Public and internal module headers. |
| `assets/` | Current and future game resources. |
| `tests/` | Automated tests and functional simulations. |
| `benchmarks/` | Performance measurement tools. |
| `docs/` | Project documentation and diagrams. |
| `scripts/` | Build and testing automation. |
| `.vscode/` | Development environment configuration. |
| `build/` | Generated application binaries and build artifacts. |
| `release/` | Local distribution packages. |

The `build/` and `release/` directories are generated or created locally and are excluded from version control.

The root-level PowerShell scripts are compatibility launchers for the main scripts located in `scripts/`.

---

## Build and Run

### Requirements

- Windows.
- PowerShell.
- GCC compiler with C17 support.
- MSYS2 UCRT64 development environment.
- raylib installed in the UCRT64 environment.
- GDB for debugging.
- Git.

Visual Studio Code is recommended.

GNU Make is optional.

### Clone the Repository

```bash
git clone https://github.com/Marcosss003/Naval-Zero.git
cd Naval-Zero
git checkout develop/v0.4.0
```

### Configure the Compiler Environment

If GCC is not already available in PowerShell:

```powershell
$env:PATH = "C:\msys64\ucrt64\bin;$env:PATH"
```

Verify the compiler:

```powershell
gcc --version
```

Verify the debugger:

```powershell
gdb --version
```

### Build the Graphical Version

```powershell
.\scripts\build.ps1
```

### Run the Graphical Version

```powershell
.\build\NavalZero.exe
```

### Build the Console Version

```powershell
.\scripts\build.ps1 -Modo console
```

### Run the Console Version

```powershell
.\build\NavalZero-Console.exe
```

### Build the Debug Version

```powershell
.\scripts\build.ps1 -Modo debug
```

### Compatibility Commands

The original build and testing commands remain available.

```powershell
.\build.ps1
.\test.ps1
```

### Optional Make Commands

| Command | Description |
|---|---|
| `make` | Build the graphical version. |
| `make run` | Build and run the graphical version. |
| `make console` | Build the console version. |
| `make debug` | Build with debugging symbols. |
| `make test` | Execute automated tests. |
| `make clean` | Remove the local build directory. |

These commands require GNU Make to be installed.

---

## Visual Studio Code Integration

The repository includes a dedicated VS Code configuration for Windows development.

### Supported Features

- C17 IntelliSense.
- Automatic header resolution.
- GCC build tasks.
- GDB debugging configuration.
- Graphical application execution.
- Console application compilation.
- Automated test execution.
- Recommended development extensions.

### Keyboard Shortcuts

| Shortcut | Action |
|---|---|
| Ctrl + Shift + B | Build the graphical application. |
| F5 | Start the selected debugging configuration. |
| Ctrl + F5 | Run without debugging. |
| F9 | Toggle breakpoint. |
| F10 | Step over. |
| F11 | Step into. |
| Shift + F5 | Stop debugging. |

### Available Tasks

- NAVAL ZERO: Build Graphics
- NAVAL ZERO: Build Debug
- NAVAL ZERO: Build Console
- NAVAL ZERO: Run Tests
- NAVAL ZERO: Run Graphics

Open the project using:

```powershell
code .
```

---

## Automated Testing

Software quality is an essential part of NAVAL ZERO development.

The testing infrastructure includes unit tests, integration tests, functional simulations and performance benchmarks.

### Core Engine Testing — v0.3.0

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

### Historical Testing Results

- 100/100 automated core engine tests passed.
- 7/7 core engine test suites passed.
- 300 functional AI combat simulations.
- Manual gameplay validation.
- Comparative AI performance benchmark.

### Graphical PvE Integration Testing — v0.4.0

The graphical combat integration was evaluated through 3,000 automated Player vs Environment simulations.

| Metric | Result |
|---|---:|
| Completed matches | 3,000/3,000 |
| Human-side victories | 579 |
| AI victories | 2,421 |
| Verified shots | 597,975 |
| Simulated AI frames | 31,929,089 |
| Simulation test groups | 3/3 |
| Average shots per match | 199.33 |

The simulations evaluated:

- Graphical combat state transitions.
- AI turn management.
- Non-blocking turn timing.
- Shot validation.
- Battlefield consistency.
- Combat statistics.
- Victory and defeat detection.
- Match completion.
- Prevention of additional attacks after match completion.
- Behavior across simulated frame rates.

The human-side player was controlled by an automated testing strategy. Therefore, these results should not be interpreted as measured win rates against real human players.

### Architecture Regression Testing

Following the project restructuring, the graphical and console build processes and the existing automated test infrastructure were executed again.

Final visual effects integration tests will be added before the v0.4.0 release.

### Run Automated Tests

```powershell
.\scripts\test.ps1
```

### Run AI Benchmark

```powershell
New-Item -ItemType Directory -Force -Path build | Out-Null

gcc -Wall -Wextra -Wpedantic -std=c17 -O2 -Iinclude benchmarks/benchmark_ia.c src/ai/ia.c src/core/combate.c src/core/tablero.c src/core/barco.c -o build/benchmark_ia.exe -lm
```

Execute the benchmark:

```powershell
.\build\benchmark_ia.exe
```

---

## Development Principles

NAVAL ZERO development follows several engineering principles.

- Modular software architecture.
- Separation of gameplay logic and presentation.
- Reusable components.
- Independent artificial intelligence.
- Controlled dependencies.
- Automated regression testing.
- Performance measurement.
- Incremental development.
- Version-controlled milestones.
- Clear technical documentation.

The project prioritizes correctness and maintainability before introducing additional complexity.

---

## Development Roadmap

| Version | Milestone | Status |
|---|---|---|
| v0.1.0 | Initial Release | Completed |
| v0.2.0 | Combat Update | Completed |
| v0.3.0 | Artificial Intelligence Update | Completed |
| v0.4.0 | Graphics Update | In Development |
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
