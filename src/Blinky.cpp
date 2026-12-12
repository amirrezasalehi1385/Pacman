#include "Blinky.h"

Blinky::Blinky() : Ghost(14, 11, 28, 28) {
  scatterCorner = {27, 3};
  reset();
}

void Blinky::update(int level, const Pacman &pacman, const Map &map) {
  if (state == CHASE) {
    setTarget(pacman.getHitbox());
  } else if (state == SCATTER) {
    setTargetTile(scatterCorner.x, scatterCorner.y);
  }

  Ghost::update(level, map);
}