
# Changelog

All notable changes to NAVAL ZERO will be documented
in this file.

The project follows Semantic Versioning.

---

## [0.3.0] - Artificial Intelligence Update

### Added

- Modular artificial intelligence engine.
- Player vs Player (PvP) game mode.
- Player vs Environment (PvE) game mode.
- Game mode selection menu.
- AI difficulty selection menu.
- Three artificial intelligence difficulty levels:
  - Easy.
  - Normal.
  - Hard.
- Random targeting strategy for Easy difficulty.
- Target pursuit strategy for Normal difficulty.
- Checkerboard search strategy for Hard difficulty.
- Ship orientation detection for Hard difficulty.
- Independent AI combat memory.
- Automatic AI fleet deployment.
- Automated computer turns.
- Sunk ship visualization using the H symbol.
- Complete ship destruction tracking.
- Victory and defeat screens for PvE matches.
- AI combat statistics.
- 25 artificial intelligence tests.
- 14 AI integration tests.
- 300 functional AI combat simulations.
- Dedicated AI performance benchmark.
- Comparative difficulty performance statistics.

### Changed

- Extended the combat module to provide sunk ship
  information.
- Extended the match management system to support
  human and computer players.
- Improved battlefield visualization.
- Improved game mode navigation.
- Improved end-game statistics.
- Updated the main menu presentation.
- Updated the automated build script.
- Updated the automated testing script.
- Increased automated test coverage from 52 to 100 tests.
- Increased the number of test suites from five to seven.
- Updated project documentation.
- Updated version identifier to 0.3.0.

### Testing and Validation

- 100/100 automated tests passed.
- 7/7 test suites passed.
- 300 functional AI combat simulations.
- Manual gameplay validation.
- AI targeting and memory validation.
- AI difficulty progression validation.
- AI integration and turn management validation.
- Sunk ship visualization validation.
- Victory and defeat condition validation.

### AI Performance Benchmark

The benchmark compares the three AI difficulty levels
using the same fleet configurations.

Benchmark configuration:

- 1,000 fleet configurations.
- 1,000 simulations per difficulty.
- 3,000 total scheduled simulations.
- Reproducible random seeds.
- Independent battlefield copies.

#### Average Shots

| Difficulty | Average Shots |
|---|---:|
| Easy | 136.17 |
| Normal | 92.77 |
| Hard | 73.69 |

#### Performance Improvements

| Comparison | Shot Reduction |
|---|---:|
| Normal vs Easy | 31.88% |
| Hard vs Normal | 20.57% |
| Hard vs Easy | 45.89% |

The benchmark confirms the expected progression
in offensive targeting efficiency across all three
difficulty levels.

---

## [0.2.0] - Combat Update

### Added

- Complete local two-player naval combat.
- Modular ship management system.
- Dynamic 12x12 battlefields.
- Manual fleet deployment.
- Random fleet deployment.
- Hidden enemy battlefield.
- Turn management system.
- Shot validation.
- Hit and miss detection.
- Ship sinking detection.
- Victory detection.
- Individual player statistics.
- Shooting accuracy calculation.
- Match cancellation.
- 52 automated tests across five test suites.
- Automated PowerShell build script.
- Automated PowerShell testing script.
- Magasa Interactive branding.

### Changed

- Redesigned the internal board representation.
- Improved the modular architecture.
- Separated game management from board management.
- Improved console presentation.
- Improved menu input validation.
- Updated project documentation.
- Updated version identifier to 0.2.0.

### Fixed

- Invalid coordinate handling.
- Ship placement outside battlefield boundaries.
- Overlapping ship placement.
- Repeated ship placement.
- Repeated shots.
- Invalid shots consuming player turns.
- Division by zero in accuracy calculations.
- Attacks after match completion.

---

## [0.1.0] - Initial Release

### Added

- Initial project structure.
- Main menu.
- Two 12x12 battlefields.
- Six predefined ships per player.
- Basic battlefield visualization.
- Menu input validation.
- Application exit functionality.

---

Developed by Magasa Interactive.

Copyright © 2026 Marcos Saenz Garcia & Magasa Interactive.

All rights reserved.
