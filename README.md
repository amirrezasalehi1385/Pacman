# Pac-Man

A simplified implementation of the classic Pac-Man arcade game using **C++ and SDL2**.

Navigate through the maze, collect dots and fruits, and avoid four ghosts with distinct AI behaviors inspired by the original arcade game.

## Features

- Classic Pac-Man gameplay
- Four unique ghost AI behaviors
- Chase and Scatter modes
- Frightened mode and ghost-eating mechanics
- Fruit bonus system
- Level progression
- Sound effects and animations
- Score and high-score tracking
- Windows and Linux support

## Screenshots

<!-- Add gameplay screenshots here -->

## Controls

| Key | Action |
|---|---|
| Arrow Keys | Move Pac-Man |
| ESC | Pause / Menu |

## How to Run

Pre-built releases are available for Windows and Linux. No compilation is required.

### Windows
1. Download the Windows archive from [Releases](../../releases).
2. Extract the archive.
3. Run `Pacman.exe`.

### Linux
1. Download the Linux archive from [Releases](../../releases).
2. Extract the archive.
3. Install the required SDL2 runtime dependencies.
4. Run:

```bash
chmod +x Pacman
./Pacman
```

## Ghost AI

Each ghost uses a different targeting strategy:

| Ghost | Behavior |
|---|---|
| **Blinky (Red)** | Targets Pac-Man's current position. |
| **Pinky (Pink)** | Targets four tiles ahead of Pac-Man. |
| **Inky (Blue)** | Calculates its target using Pac-Man's and Blinky's positions. |
| **Clyde (Orange)** | Chases Pac-Man when far away and retreats when close. |

### Scatter Mode

During Scatter mode, each ghost targets a different corner of the maze:

| Ghost | Target |
|---|---|
| Blinky | Top-right |
| Pinky | Top-left |
| Inky | Bottom-right |
| Clyde | Bottom-left |

Ghosts alternate between Chase and Scatter modes according to a predefined cycle.

## Game Mechanics

### Ghost States

| State | Description |
|---|---|
| WAIT | Waits inside the ghost house. |
| EXIT | Leaves the ghost house. |
| CHASE | Pursues Pac-Man. |
| SCATTER | Moves toward its assigned corner. |
| FRIGHTENED | Moves randomly and can be eaten. |
| EATEN | Returns to the ghost house. |

### Frightened Mode

Eating a Power Pellet activates Frightened mode:

- Ghosts turn blue and move more slowly.
- Their movement becomes randomized.
- Pac-Man can eat them.
- Near the end of the mode, ghosts flash between blue and white.

### Ghost Scoring

Eating consecutive ghosts during the same Frightened period awards increasing points:

| Ghost | Score |
|---|---:|
| 1st | 200 |
| 2nd | 400 |
| 3rd | 800 |
| 4th | 1600 |

### Fruit System

Fruits appear twice per level, after collecting 70 and 170 dots. Each fruit remains visible for approximately 9–10 seconds.

| Level | Fruit | Score |
|---|---|---:|
| 1 | Cherry | 100 |
| 2 | Strawberry | 300 |
| 3–4 | Orange | 500 |
| 5–6 | Apple | 700 |
| 7–8 | Melon | 1000 |
| 9–10 | Galaxian | 2000 |
| 11–12 | Bell | 3000 |
| 13+ | Key | 5000 |

Collected fruits are displayed in the HUD.

## Build from Source

### Requirements

- C++17 or newer
- CMake
- SDL2
- A compatible C++ compiler

Build instructions and dependencies may vary by platform.

## Changelog

### v1.1.0
- Added Linux support.
- Improved ghost movement.
- Fixed collision detection issues.
- Updated gameplay mechanics.

---

Developed as a learning project using **C++ and SDL2**, inspired by the original Pac-Man arcade game.
