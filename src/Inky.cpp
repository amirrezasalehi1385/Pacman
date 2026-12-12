#include "Inky.h"

Inky::Inky() : Ghost(12, 14, 28, 28) { scatterCorner = {27, 33}; }

void Inky::update(int level, const Pacman &pacman, const Ghost &blinky,
                  const Map &map) {
  if (state == CHASE) {
    const SDL_Rect pac = pacman.getHitbox();

    int centerX = (pac.x + pac.w / 2) / 16;
    int centerY = (pac.y + pac.h / 2 - 3 * 16) / 16;

    switch (pacman.getDirection()) {
    case UP:
      centerX -= 2;
      centerY -= 2;
      break;
    case DOWN:
      centerY += 2;
      break;
    case LEFT:
      centerX -= 2;
      break;
    case RIGHT:
      centerX += 2;
      break;
    default:
      break;
    }

    const SDL_FPoint blinkyTile = blinky.getCurrentTile();
    const int blinkyX = static_cast<int>(blinkyTile.x);
    const int blinkyY = static_cast<int>(blinkyTile.y);

    setTargetTile(2 * centerX - blinkyX, 2 * centerY - blinkyY);
  } else if (state == SCATTER) {
    setTargetTile(scatterCorner.x, scatterCorner.y);
  }

  Ghost::update(level, map);
}