#include "Pinky.h"

Pinky::Pinky() : Ghost(14, 14, 28, 28) { scatterCorner = {0, 3}; }

void Pinky::update(int level, const Pacman &pacman, const Map &map) {
  if (state == CHASE) {
    SDL_Rect targetRect = pacman.getHitbox();
    const int offset = 4 * 16;

    switch (pacman.getDirection()) {
    case UP:
      targetRect.y -= offset;
      targetRect.x -= offset;
      break;
    case DOWN:
      targetRect.y += offset;
      break;
    case LEFT:
      targetRect.x -= offset;
      break;
    case RIGHT:
      targetRect.x += offset;
      break;
    default:
      break;
    }
    setTarget(targetRect);
  } else if (state == SCATTER) {
    setTargetTile(scatterCorner.x, scatterCorner.y);
  }

  Ghost::update(level, map);
}