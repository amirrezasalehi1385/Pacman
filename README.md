# Pac-Man Game

A simplified implementation of the classic Pac-Man game using C++ and SDL2.

Control Pac-Man through a maze, collect dots and fruits, and avoid four ghosts, each with its own targeting algorithm inspired by the original arcade game.

## Features

- Classic Pac-Man gameplay
- Four unique ghost AI behaviors
- Chase and Scatter modes
- Frightened mode and ghost-eating mechanics
- Level progression
- Fruit bonus system
- Sound effects and animations
- Score tracking

## Controls

| Key | Action |
|---|---|
| Arrow Keys | Move Pac-Man |
| ESC | Pause / Menu |

## How to Run

Pre-built releases are available for Windows and Linux. No compilation is required.

### Windows

1. Download the Windows ZIP from [Releases](../../releases).
2. Extract the archive.
3. Run `Pacman.exe`.

### Linux

1. Download the Linux ZIP archive from [Releases](../../releases).
2. Extract the downloaded archive.
3. Open a terminal inside the extracted directory.

4. Install the required SDL2 runtime libraries.

**Ubuntu / Debian:**

```bash
sudo apt update
sudo apt install libsdl2-2.0-0 libsdl2-image-2.0-0 \
libsdl2-mixer-2.0-0 libsdl2-ttf-2.0-0
```

**Fedora:**

```bash
sudo dnf install SDL2 SDL2_image SDL2_mixer SDL2_ttf
```

**Arch Linux:**

```bash
sudo pacman -S sdl2 sdl2_image sdl2_mixer sdl2_ttf
```

5. Make the executable file runnable:

```bash
chmod +x Pacman
```

6. Launch the game:

```bash
./Pacman
```

**Note:** No compiler, CMake, or source code is required. All necessary game assets should remain in their original locations relative to the executable.
## Requirements

For building from source:

- C++17 or newer
- SDL2
- CMake
- A compatible C++ compiler

**Supported Platforms:** Windows 10/11 and Linux.

## Ghost AI

Each ghost uses a different targeting strategy.

### Blinky (Red)

Directly targets Pac-Man's current position.

<img width="335" height="424" alt="Blinky targeting" src="https://github.com/user-attachments/assets/e68007ba-cbb2-48c2-bd4a-69763511093a" />

### Pinky (Pink)

Targets four tiles ahead of Pac-Man's current direction, attempting to intercept him.

<img width="336" height="408" alt="Pinky targeting" src="https://github.com/user-attachments/assets/f9554887-71a0-49b5-a77d-bb71a03b9cb4" />

### Inky (Blue)

Uses both Pac-Man's and Blinky's positions to calculate its target:

1. Finds a tile two steps ahead of Pac-Man.
2. Calculates the vector from Blinky's position to that tile.
3. Doubles the vector to determine its target.

<img width="334" height="416" alt="Inky targeting" src="https://github.com/user-attachments/assets/8fa235dc-e681-487c-921b-1a9fb0414465" />

### Clyde (Orange)

Changes behavior based on its distance from Pac-Man:

- At a distance of 8 tiles or more, chases Pac-Man.
- When closer, retreats to its Scatter corner.

<img width="335" height="423" alt="Clyde targeting" src="https://github.com/user-attachments/assets/6319da20-6ee9-4aec-92ac-b26ff0937376" />

## Ghost States

| State | Description |
|---|---|
| WAIT | Remains inside the ghost house. |
| EXIT | Leaves the ghost house. |
| CHASE | Pursues Pac-Man using its targeting algorithm. |
| SCATTER | Moves toward its assigned maze corner. |
| FRIGHTENED | Moves randomly and can be eaten by Pac-Man. |
| EATEN | Returns to the ghost house after being eaten. |

## Ghost Modes

Ghosts alternate between Chase and Scatter modes according to a predefined cycle.

### Scatter Mode

Each ghost targets a fixed corner:

| Ghost | Target |
|---|---|
| Blinky | Top-right |
| Pinky | Top-left |
| Inky | Bottom-right |
| Clyde | Bottom-left |

<img width="333" alt="Scatter mode" src="https://github.com/user-attachments/assets/27a22f78-11a8-4d38-8a74-509052cddcca" />

### Chase Mode

Each ghost uses its own targeting algorithm to pursue Pac-Man.

## Frightened Mode

Eating a Power Pellet activates Frightened mode for a limited time.

During this mode:

- Ghosts turn blue.
- Ghosts move randomly and slower than usual.
- Pac-Man can eat ghosts.
- Near the end of the mode, ghosts flash between blue and white.

<img src="screenshots/ghostFrightened.gif" alt="Frightened Ghost Animation" width="320">

### Ghost Scoring

Eating consecutive ghosts during the same Frightened period awards increasing points.

| Ghost | Score |
|---|---:|
| 1st | 200 |
| 2nd | 400 |
| 3rd | 800 |
| 4th | 1600 |

The scoring sequence resets when Frightened mode ends.

## Fruit System

Fruits appear twice per level and provide bonus points when collected.

### Fruit Types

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

### Fruit Icons

| Fruit | Image |
|---|---|
| Cherry | ![Cherry](screenshots/fruits/cherry.png) |
| Strawberry | ![Strawberry](screenshots/fruits/strawberry.png) |
| Orange | ![Orange](screenshots/fruits/orange.png) |
| Apple | ![Apple](screenshots/fruits/apple.png) |
| Melon | ![Melon](screenshots/fruits/melon.png) |
| Galaxian | ![Galaxian](screenshots/fruits/galaxian.png) |
| Bell | ![Bell](screenshots/fruits/bell.png) |
| Key | ![Key](screenshots/fruits/key.png) |

### Spawn Mechanics

- First fruit appears after collecting 70 dots.
- Second fruit appears after collecting 170 dots.
- Spawn location: Center of the maze.
- Each fruit remains visible for approximately 9–10 seconds.

Collected fruits are displayed in the HUD. The last seven collected fruits remain visible during the game session.

## Changelog

### v1.1.0

- Added Linux support.
- Improved ghost movement.
- Fixed collision detection issues.
- Updated gameplay mechanics.

---

This project was developed as a learning project using C++ and SDL2, with gameplay mechanics inspired by the original Pac-Man arcade game.
