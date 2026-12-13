#include "Pacman.h"
#include "GameRules.h"
#include "SoundManager.h"
#include "TextureManager.h"

Pacman::Pacman(int x, int y, int w, int h)
    : frameIndex(0), frameDir(1), lastTime(SDL_GetTicks()), dotsEaten(0) {
  rect = {x, y, w, h};
  frames[0] = frames[1] = frames[2] = nullptr;
  updateHitbox();
}
bool Pacman::loadTextures(TextureManager *texManager,
                          const std::string &closePath,
                          const std::string &halfOpenPath,
                          const std::string &openPath) {
  frames[0] = texManager->loadTexture(closePath);
  frames[1] = texManager->loadTexture(halfOpenPath);
  frames[2] = texManager->loadTexture(openPath);
  return frames[0] && frames[1] && frames[2];
}

void Pacman::update() {
  if (isFrozenForGhostScore) {
    return;
  }

  Uint32 currentTime = SDL_GetTicks();
  if (currentTime - lastTime >= 30) {
    frameIndex += frameDir;
    if (frameIndex == 2)
      frameDir = -1;
    else if (frameIndex == 0)
      frameDir = 1;
    lastTime = currentTime;
  }
  if (!isAlive)
    return;
  updateHitbox();
}
void Pacman::updateHitbox() {
  int hbSize = 14;
  hitbox.w = hbSize;
  hitbox.h = hbSize;
  hitbox.x = rect.x + (rect.w - hbSize) / 2;
  hitbox.y = rect.y + (rect.h - hbSize) / 2;
}
//=======================Rendering========================================
void Pacman::render(SDL_Renderer *renderer) {
  if (!visible || isFrozenForGhostScore)
    return;
  SDL_Texture *tex = frames[frameIndex];
  double angle = getAngle();
  if (tex)
    SDL_RenderCopyEx(renderer, tex, nullptr, &rect, angle, nullptr,
                     SDL_FLIP_NONE);
}
void Pacman::renderHitbox(SDL_Renderer *renderer) {
  SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
  SDL_RenderDrawRect(renderer, &hitbox);
  SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
  SDL_RenderDrawRect(renderer, &rect);
  int centerX = rect.x + rect.w / 2;
  int centerY = rect.y + rect.h / 2;
  int radius = 8 * GameRules::TILE_SIZE;
  int thickness = 2;

  SDL_SetRenderDrawColor(renderer, 255, 165, 0, 255);

  for (int r = radius - thickness / 2; r <= radius + thickness / 2; r++) {
    int x = r;
    int y = 0;
    int err = 0;

    while (x >= y) {
      SDL_RenderDrawPoint(renderer, centerX + x, centerY + y);
      SDL_RenderDrawPoint(renderer, centerX + y, centerY + x);
      SDL_RenderDrawPoint(renderer, centerX - y, centerY + x);
      SDL_RenderDrawPoint(renderer, centerX - x, centerY + y);
      SDL_RenderDrawPoint(renderer, centerX - x, centerY - y);
      SDL_RenderDrawPoint(renderer, centerX - y, centerY - x);
      SDL_RenderDrawPoint(renderer, centerX + y, centerY - x);
      SDL_RenderDrawPoint(renderer, centerX + x, centerY - y);

      y += 1;
      if (err <= 0) {
        err += 2 * y + 1;
      }
      if (err > 0) {
        x -= 1;
        err -= 2 * x + 1;
      }
    }
  }
}

void Pacman::cleanup() {
  for (int i = 0; i < 3; i++)
    if (frames[i]) {
      SDL_DestroyTexture(frames[i]);
      frames[i] = nullptr;
    }
}

void Pacman::handleInput(const SDL_Event &event) {
  if (event.type == SDL_KEYDOWN) {
    switch (event.key.keysym.sym) {
    case SDLK_UP:
      nextDir = UP;
      break;
    case SDLK_DOWN:
      nextDir = DOWN;
      break;
    case SDLK_LEFT:
      nextDir = LEFT;
      break;
    case SDLK_RIGHT:
      nextDir = RIGHT;
      break;
    }
  }
}
//======================Movements and animations============================
void Pacman::move(Map* map, float) {
  const int cx = (rect.x + rect.w / 2 + 448) % 448;
  const int cy = rect.y + rect.h / 2 - 48;
  const int tx = cx / 16, ty = cy / 16;
  const bool midX = cx % 16 == 8, midY = cy % 16 == 8;

  auto canEnter = [&](int x, int y) {
    if (y == GameRules::TUNNEL_ROW) x = (x + 28) % 28;
    else if (x < 0 || x >= 28) return false;
    return map->isWalkable(x, y) && !Map::isInGhostHouse(x, y);
  };
  auto blocked = [&](Direction d) {
    switch (d) {
      case UP:    return midY && !canEnter(tx, ty - 1);
      case DOWN:  return midY && !canEnter(tx, ty + 1);
      case LEFT:  return midX && !canEnter(tx - 1, ty);
      case RIGHT: return midX && !canEnter(tx + 1, ty);
      default:    return true;
    }
  };

  const bool onLane = (nextDir == LEFT || nextDir == RIGHT) ? midY :
                      (nextDir == UP || nextDir == DOWN) ? midX : false;
  if (onLane && !blocked(nextDir)) currentDir = nextDir;

  if (currentDir != STOP && !blocked(currentDir)) {
    if (currentDir == UP) rect.y--;
    else if (currentDir == DOWN) rect.y++;
    else if (currentDir == LEFT) rect.x--;
    else rect.x++;
  }

  if (rect.x + rect.w / 2 < 0) rect.x += 448;
  else if (rect.x + rect.w / 2 >= 448) rect.x -= 448;
  updateHitbox();

    SDL_Point tile = getTile();
    if (tile.y >= 0 && tile.y < map->mapGrid.size() &&
        tile.x >= 0 && tile.x < map->mapGrid[0].size())
    {
      int &cell = map->tileGrid[tile.y][tile.x];
      if (cell == 21) {
        setDotsEaten(dotsEaten + 1);
        cell = 0;
        if (dotsEaten % 5 == 0) SoundManager::get().playOnce("chomp");
      } else if (cell == 22) {
        setBigDotsEaten(bigDotsEaten + 1);
        cell = 0;
        ateBigDot = true;
      }
    }
}
double Pacman::getAngle() const {
  switch (currentDir) {
  case UP:
    return 270;
  case DOWN:
    return 90;
  case LEFT:
    return 180;
  case RIGHT:
    return 0;
  default:
    return 0;
  }
}
void Pacman::resetAnimation() {
  frameIndex = 0;
  frameDir = 1;
  lastTime = SDL_GetTicks();
}

//=====================Getter & Setters=====================================
SDL_Point Pacman::getTile() const {
  SDL_Point tile;
  tile.x = (hitbox.x + hitbox.w / 2) / 16;
  tile.y = (hitbox.y + hitbox.h / 2 - 3 * 16) / 16;
  return tile;
}
int Pacman::getDotsEaten() const { return dotsEaten; }
void Pacman::setDotsEaten(int x) { dotsEaten = x; }
void Pacman::setBigDotsEaten(int x) { bigDotsEaten = x; }
int Pacman::getBigDotsEaten() const { return bigDotsEaten; };
void Pacman::setPosition(int x, int y) {
  rect.x = x;
  rect.y = y;
  updateHitbox();
}
SDL_Rect Pacman::getHitbox() const { return hitbox; }
