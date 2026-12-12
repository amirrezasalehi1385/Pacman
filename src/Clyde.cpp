#include "Clyde.h"
Clyde::Clyde() : Ghost(16, 14, 28, 28) { scatterCorner = {0, 33}; }
void Clyde::update(int level, const Pacman &pacman, const Map &map) {
  if (state == CHASE) {
    SDL_Point pacTile = pacman.getTile();
    SDL_FPoint clydeTile = getCurrentTile();
    const int dx = pacTile.x - clydeTile.x;
    const int dy = pacTile.y - clydeTile.y;

    if (dx * dx + dy * dy >= 64)
      setTarget(pacman.getHitbox());
    else
      setTargetTile(scatterCorner.x, scatterCorner.y);
  } else if (state == SCATTER) {
    setTargetTile(scatterCorner.x, scatterCorner.y);
  }

  Ghost::update(level, map);
}