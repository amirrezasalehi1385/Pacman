#include "Ghost.h"
#include "GameRules.h"
#include <SDL2/SDL.h>
#include <algorithm>
#include <climits>
#include <cmath>
#include <vector>
#define TILE_SIZE GameRules::TILE_SIZE
#define MAP_WIDTH_TILE GameRules::MAP_WIDTH_TILES
#define MAP_HEIGHT_TILE GameRules::MAP_HEIGHT_TILES

// ==================== 1. CONSTRUCTOR ====================
Ghost::Ghost(float initX, float initY, int w, int h)
    : initialTileX(initX), initialTileY(initY), w(w), h(h), pixelsMoved(0.0f),
      posX(initX * 16 - w / 2), posY(initY * 16 + 3 * 16 + 8 - h / 2),
      speed(GameRules::GHOST_SPEED_NORMAL) {
  endOfFrightening = false;
  canGotoGhostHouse = true;
  readyToExit = false;
  ghostEaten = false;
  state = WAIT;
  rect = {static_cast<int>(posX), static_cast<int>(posY), w, h};
  updateHitbox();
  targetTexture = nullptr;
  currentTile = {initX, initY};
  targetTile = currentTile;
  currentDirection = STOP;
  scoreTexture200 = nullptr;
  scoreTexture400 = nullptr;
  scoreTexture800 = nullptr;
  scoreTexture1600 = nullptr;
  showingScore = false;
  scoreDisplayDuration = 1000;
  currentScoreValue = 0;
}

// ==================== 2. INITIALIZATION & TEXTURE LOADING ====================
bool Ghost::loadTextures(TextureManager *texManager,
                         const std::vector<std::string> &paths) {
  if (paths.size() < 10)
    return false;

  eyeUp = texManager->loadTexture(paths[0]);
  eyeDown = texManager->loadTexture(paths[1]);
  eyeLeft = texManager->loadTexture(paths[2]);
  eyeRight = texManager->loadTexture(paths[3]);
  bodyTex1 = texManager->loadTexture(paths[4]);
  bodyTex2 = texManager->loadTexture(paths[5]);
  frightenedTex = texManager->loadTexture(paths[6]);
  frightenedTex2 = texManager->loadTexture(paths[7]);
  endFrightened = texManager->loadTexture(paths[8]);
  endFrightened2 = texManager->loadTexture(paths[9]);
  applyStartPose();
  if (paths.size() >= 14) {
    scoreTexture200 = texManager->loadTexture(paths[10]);
    scoreTexture400 = texManager->loadTexture(paths[11]);
    scoreTexture800 = texManager->loadTexture(paths[12]);
    scoreTexture1600 = texManager->loadTexture(paths[13]);
  }

  bool mainLoaded = eyeUp && eyeDown && eyeLeft && eyeRight && bodyTex1 &&
                    bodyTex2 && frightenedTex && frightenedTex2 &&
                    endFrightened && endFrightened2;

  if (paths.size() >= 14) {
    return mainLoaded && scoreTexture200 && scoreTexture400 &&
           scoreTexture800 && scoreTexture1600;
  }
  return mainLoaded;
}
void Ghost::loadScoreTextures(TextureManager *textureManager,
                              const std::string &score200Path,
                              const std::string &score400Path,
                              const std::string &score800Path,
                              const std::string &score1600Path) {
  scoreTexture200 = textureManager->loadTexture(score200Path);
  scoreTexture400 = textureManager->loadTexture(score400Path);
  scoreTexture800 = textureManager->loadTexture(score800Path);
  scoreTexture1600 = textureManager->loadTexture(score1600Path);
}

bool Ghost::loadTargetTexture(SDL_Renderer *renderer, const std::string &path) {
  if (targetTexture) {
    SDL_DestroyTexture(targetTexture);
    targetTexture = nullptr;
  }

  SDL_Surface *surf = IMG_Load(path.c_str());
  if (!surf) {
    SDL_Log("Failed to load target image %s: %s", path.c_str(), IMG_GetError());
    return false;
  }

  targetTexture = SDL_CreateTextureFromSurface(renderer, surf);
  SDL_FreeSurface(surf);

  if (!targetTexture) {
    SDL_Log("Failed to create texture from %s: %s", path.c_str(),
            SDL_GetError());
    return false;
  }

  return true;
}
void Ghost::clearTargetTexture() {
  if (targetTexture) {
    SDL_DestroyTexture(targetTexture);
    targetTexture = nullptr;
  }
}

// ==================== 3. STATE MANAGEMENT ====================
void Ghost::setState(GhostState next) {
  if (state == EATEN)
    return;

  if (state == WAIT || state == EXIT) {
    if (next == FRIGHTENED)
      frightened = true;
    else if (next == CHASE || next == SCATTER)
      frightened = false;
    else if (next == EXIT && state == WAIT)
      startExit();
    return;
  }

  const bool roaming = (state == CHASE || state == SCATTER);
  if (roaming && !justExited && next != state && next != EATEN)
    reversePending = true;
  if (next == EATEN)
    reversePending = false;
  state = next;
  updateHitbox();
}

void Ghost::setMode(GhostState mode) { setState(mode); }
void Ghost::reset() {
  visible = true;
  endOfFrightening = false;
  canGotoGhostHouse = true;
  enteringHouse = false;
  readyToExit = false;
  ghostEaten = false;
  showingScore = false;
  scoreBeingDisplayed = false;
  isFrozenForScore = false;
  frightened = false;
  reversePending = false;
  state = WAIT;
  pixelsMoved = 0.0f;
  currentDirection = STOP;
  speed = normalSpeed;
  posX = initialTileX * 16 - w / 2;
  posY = initialTileY * 16 + 3 * 16 + 8 - h / 2;
  rect = {static_cast<int>(posX), static_cast<int>(posY), w, h};
  justExited = false;
  updateHitbox();
  currentTile = {initialTileX, initialTileY};
  targetTile = currentTile;
  if (initialTileY <= 11)
    currentEye = eyeLeft;
  else if (std::fabs(initialTileX - 14) < 0.5f)
    currentEye = eyeDown;
  else
    currentEye = eyeUp;

}

// ==================== 4. MAIN UPDATE ====================
void Ghost::update(int level, const Map &map) {
  if (frozen || isFrozenForScore || showingScore)
    return;

  switch (state) {
  case WAIT: {
    if (initialTileY <= 11) {
      state = SCATTER;
      currentDirection = LEFT;
      currentTile = {13, 11};
      pixelsMoved = TILE_SIZE / 2.0f;
      justExited = true;
      break;
    }
    wait();
    static Ghost *doorOwner = nullptr;
    const bool doorFree = (doorOwner == nullptr || doorOwner->state != EXIT);

    if (readyToExit && pixelsMoved == 0.0f && doorFree) {
      doorOwner = this;
      startExit();
    }
    break;
  }

  case EXIT:
    speed = GameRules::getGhostSpeed(level) * 0.5f;
    getOutOfHouse(map);
    canGotoGhostHouse = true;
    break;

    case CHASE:
    case SCATTER:
      speed = GameRules::isSlowTunnel(currentTile.x, currentTile.y)
                  ? GameRules::getTunnelSpeed(level)
                  : GameRules::getGhostSpeed(level) * elroyBoost;
      canGotoGhostHouse = false;
      updateChaseScatter(map);
      break;

    case FRIGHTENED:
      speed = GameRules::isSlowTunnel(currentTile.x, currentTile.y)
                  ? GameRules::getTunnelSpeed(level)
                  : GameRules::getFrightenedSpeed(level);
      canGotoGhostHouse = false;
      updateFrightened(map);
      break;

  case EATEN: {
    speed = GameRules::GHOST_SPEED_EATEN;
    canGotoGhostHouse = true;

    if (enteringHouse) {
      enterHouse();
      break;
    }

    targetTile = {13, 11};
    updateChaseScatter(map);

    const float doorX = 14 * TILE_SIZE - w / 2.0f;
    const float doorY = 11 * TILE_SIZE + 3 * TILE_SIZE + 8 - h / 2.0f;
    if (std::fabs(posY - doorY) < 1.0f &&
        std::fabs(posX - doorX) <= TILE_SIZE / 2.0f)
      enteringHouse = true;
    break;
  }
  }
  updateBodyAnimation();
}

void Ghost::enterHouse() {
  const bool isRed = initialTileY <= 11;
  const float doorX = 14 * TILE_SIZE - w / 2.0f;
  const float homeX = (isRed ? 14 : initialTileX) * TILE_SIZE - w / 2;
  const float homeRow = isRed ? 14 : initialTileY;
  const float homeY = homeRow * TILE_SIZE + 3 * TILE_SIZE + 8 - h / 2.0f;
  .0f;

  if (posY < homeY) {
    if (posX != doorX) {
      currentEye = posX < doorX ? eyeRight : eyeLeft;
      posX = posX < doorX ? std::min(posX + speed, doorX)
                          : std::max(posX - speed, doorX);
    } else {
      posY = std::min(posY + speed, homeY);
      currentEye = eyeDown;
    }
  } else if (posX != homeX) {
    currentEye = posX < homeX ? eyeRight : eyeLeft;
    posX = posX < homeX ? std::min(posX + speed, homeX)
                        : std::max(posX - speed, homeX);
  } else {
    enteringHouse = false;
    frightened = false;
    ghostEaten = false;
    endOfFrightening = false;
    startExit();
  }

  rect.x = static_cast<int>(posX);
  rect.y = static_cast<int>(posY);
  updateHitbox();
}

// ==================== 5. STATE-SPECIFIC UPDATES ====================
bool flag = true;
void Ghost::wait() {
  const int baseY =
      static_cast<int>(initialTileY) * TILE_SIZE + 3 * TILE_SIZE + 8 - h / 2;

  pixelsMoved += 0.5f;
  if (pixelsMoved >= 32.0f)
    pixelsMoved = 0.0f;
  float dy;
  if (pixelsMoved < 8.0f)
    dy = -pixelsMoved;
  else if (pixelsMoved < 24.0f)
    dy = pixelsMoved - 16.0f;
  else
    dy = 32.0f - pixelsMoved;

  rect.y = baseY + static_cast<int>(dy);
  currentEye = (pixelsMoved >= 8.0f && pixelsMoved < 24.0f) ? eyeDown : eyeUp;
  posY = rect.y; // posY همیشه با تصویر یکی باشه
  updateHitbox();
}
void Ghost::startExit() {
  state = EXIT;
  posX =
      rect.x;
  posY = rect.y;
  pixelsMoved = 0.0f;
  currentDirection = STOP;
}

void Ghost::getOutOfHouse(const Map &) {
  const float houseSpeed = 1.0f;
  const float doorX = 14 * TILE_SIZE - w / 2.0f;
  const float doorY = 11 * TILE_SIZE + 3 * TILE_SIZE + 8 - h / 2.0f;

  if (posX < doorX) {
    posX = std::min(posX + houseSpeed, doorX);
    currentEye = eyeRight;
  } else if (posX > doorX) {
    posX = std::max(posX - houseSpeed, doorX);
    currentEye = eyeLeft;
  } else if (posY > doorY) {
    posY = std::max(posY - houseSpeed, doorY);
    currentEye = eyeUp;
  } else {
    state = frightened ? FRIGHTENED : SCATTER;
    justExited = true;
    reversePending = false;
    frightened = false;
    currentTile = {13, 11};
    currentDirection = LEFT;
    currentEye = eyeLeft;
    pixelsMoved = TILE_SIZE / 2.0f;
  }

  rect.x = static_cast<int>(posX);
  rect.y = static_cast<int>(posY);
  updateHitbox();
}
void Ghost::applyStartPose() {
  const bool outside = initialTileY <= 11;
  const bool middle = std::fabs(initialTileX - 14) < 0.5f;

  pixelsMoved = (!outside && middle) ? 16.0f : 0.0f;
  currentEye = outside ? eyeLeft : (middle ? eyeDown : eyeUp);
  if (outside) {
    state = SCATTER;
    currentDirection = LEFT;
    currentTile = {13, 11};
    pixelsMoved = TILE_SIZE / 2.0f;
  }
}

void Ghost::updateChaseScatter(const Map &map) {
  if (pixelsMoved == 0.0f) {
    updateCurrentTile();
    currentDirection =
        reversePending ? getReverseDirection() : findBestDirection(map);
    reversePending = false;
  }
  if (currentDirection != STOP)
    moveInDirection(currentDirection);
  updatePositionAfterMove();
}
void Ghost::updateFrightened(const Map &map) {
  if (pixelsMoved == 0.0f) {
    justExited = false;
    updateCurrentTile();
    currentDirection =
        reversePending ? getReverseDirection() : getRandomValidDirection(map);
    reversePending = false;
  }
  if (currentDirection != STOP)
    moveInDirection(currentDirection);
  updatePositionAfterMove();
}
void Ghost::updateBodyAnimation() {
  frameCounter++;
  if (frameCounter >= frameSpeed) {
    frameCounter = 0;
    bodyFrame = (bodyFrame + 1) % 2;
  }
  bodyTex = (bodyFrame == 0) ? bodyTex1 : bodyTex2;
}

// ==================== 6. MOVEMENT HELPERS ====================
void Ghost::moveInDirection(Direction dir) {
  const float step = std::min(static_cast<float>(speed),
                              static_cast<float>(TILE_SIZE) - pixelsMoved);

  switch (dir) {
  case UP:
    posY -= step;
    currentEye = eyeUp;
    break;
  case DOWN:
    posY += step;
    currentEye = eyeDown;
    break;
  case LEFT:
    posX -= step;
    currentEye = eyeLeft;
    break;
  case RIGHT:
    posX += step;
    currentEye = eyeRight;
    break;
  default:
    break;
  }
  pixelsMoved += step;
}
void Ghost::updatePositionAfterMove() {
  if (pixelsMoved >= TILE_SIZE) {
    pixelsMoved = 0.0f;
    updateCurrentTile();
    posX = currentTile.x * TILE_SIZE + 8 - w / 2;
    posY = currentTile.y * TILE_SIZE + 3 * TILE_SIZE + 8 - h / 2;
  }

  // tunnel wrapping
  const int mapWidth = MAP_WIDTH_TILE * static_cast<int>(TILE_SIZE);
  if (posX + w / 2 < 0)
    posX = mapWidth - w / 2;
  else if (posX + w / 2 >= mapWidth)
    posX = -w / 2;

  rect.x = static_cast<int>(posX);
  rect.y = static_cast<int>(posY);
  updateHitbox();
}
void Ghost::updateCurrentTile() {
  currentTile.x = static_cast<int>((posX + w / 2) / TILE_SIZE);
  currentTile.y = static_cast<int>((posY + h / 2 - 3 * TILE_SIZE) / TILE_SIZE);
}

Direction Ghost::getReverseDirection() const {
  switch (currentDirection) {
  case UP:
    return DOWN;
  case DOWN:
    return UP;
  case LEFT:
    return RIGHT;
  case RIGHT:
    return LEFT;
  default:
    return STOP;
  }
}
bool Ghost::isValidMove(int nx, int ny, const Map &map) const {
  if (!canGotoGhostHouse && Map::isInGhostHouse(nx, ny))
    return false;

  int actualNx = nx;
  if (ny == GameRules::TUNNEL_ROW) {
    if (nx < 0)
      actualNx = MAP_WIDTH_TILE - 1;
    else if (nx >= MAP_WIDTH_TILE)
      actualNx = 0;
    return map.isWalkable(actualNx, ny);
  } else {
    if (nx >= 0 && nx < MAP_WIDTH_TILE && ny >= 0 && ny < MAP_HEIGHT_TILE) {
      return map.isWalkable(nx, ny);
    }
  }
  return false;
}
int Ghost::calculateDistance(int fromX, int fromY, int toX, int toY) const {
  int dx = fromX - toX;
  int dy = fromY - toY;

  if (fromY == GameRules::TUNNEL_ROW) {
    int normalDist = abs(dx);
    int wrapDist = MAP_WIDTH_TILE - normalDist;
    if (wrapDist < normalDist) {
      dx = (dx > 0) ? -wrapDist : wrapDist;
    }
  }

  return dx * dx + dy * dy;
}
static bool isNoUpTile(int x, int y) {
  return (y == 11 || y == 23) && (x == 12 || x == 15);
}
Direction Ghost::findBestDirection(const Map &map) {
  int adjustedTargetX = targetTile.x;
  int adjustedTargetY = targetTile.y;

  bool targetInTunnel =
      (targetTile.y == GameRules::TUNNEL_ROW) &&
      (targetTile.x == 0 || targetTile.x == MAP_WIDTH_TILE - 1);
  if (targetInTunnel) {
    adjustedTargetX = (targetTile.x == 0) ? MAP_WIDTH_TILE - 1 : 0;
  }

  Direction reverseDir = getReverseDirection();

  const SDL_Point dirs[4] = {{0, -1}, {-1, 0}, {0, 1}, {1, 0}};
  Direction dirMap[4] = {UP, LEFT, DOWN, RIGHT};
  Direction bestDir = STOP;
  int bestDist = INT_MAX;

  for (int i = 0; i < 4; i++) {
    Direction dir = dirMap[i];
    if (dir == reverseDir)
      continue;

    if (dir == UP && (state == CHASE || state == SCATTER) &&
        isNoUpTile(static_cast<int>(currentTile.x),
                   static_cast<int>(currentTile.y)))
      continue;
    int nx = currentTile.x + dirs[i].x;
    int ny = currentTile.y + dirs[i].y;

    if (!isValidMove(nx, ny, map))
      continue;

    int actualNx = (ny == GameRules::TUNNEL_ROW && nx < 0) ? MAP_WIDTH_TILE - 1
                   : (ny == GameRules::TUNNEL_ROW && nx >= MAP_WIDTH_TILE) ? 0
                                                                           : nx;

    int dist =
        calculateDistance(actualNx, ny, adjustedTargetX, adjustedTargetY);

    if (dist < bestDist) {
      bestDist = dist;
      bestDir = dir;
    }
  }

  return (bestDir == STOP && reverseDir != STOP) ? reverseDir : bestDir;
}
Direction Ghost::getRandomValidDirection(const Map &map) {
  Direction reverseDir = getReverseDirection();
  std::vector<Direction> possibleDirs;

  const SDL_Point dirs[4] = {{0, -1}, {-1, 0}, {0, 1}, {1, 0}};
  Direction dirMap[4] = {UP, LEFT, DOWN, RIGHT};

  for (int i = 0; i < 4; i++) {
    Direction dir = dirMap[i];
    if (dir == reverseDir)
      continue;

    int nx = currentTile.x + dirs[i].x;
    int ny = currentTile.y + dirs[i].y;

    if (isValidMove(nx, ny, map)) {
      possibleDirs.push_back(dir);
    }
  }

  if (!possibleDirs.empty()) {
    int idx = rand() % possibleDirs.size();
    return possibleDirs[idx];
  }

  return (reverseDir != STOP) ? reverseDir : STOP;
}

// ==================== 7. COLLISION & INTERACTION ====================
bool Ghost::ghostInGhostHouse() {
  const SDL_Rect ghostHouseTiles = {11, 16, 8, 5};
  SDL_Rect ghostHouse = {
      ghostHouseTiles.x * TILE_SIZE, ghostHouseTiles.y * TILE_SIZE,
      ghostHouseTiles.w * TILE_SIZE, ghostHouseTiles.h * TILE_SIZE};
  SDL_Rect ghostRect = rect;
  return (ghostRect.x + ghostRect.w > ghostHouse.x &&
          ghostRect.x < ghostHouse.x + ghostHouse.w &&
          ghostRect.y + ghostRect.h > ghostHouse.y &&
          ghostRect.y < ghostHouse.y + ghostHouse.h);
}
bool Ghost::checkCollisionWithPacman(Pacman *pacman) {
  if (showingScore)
    return false;

  if (state != CHASE && state != SCATTER && state != FRIGHTENED)
    return false;

  const SDL_Rect pac = pacman->getHitbox();

  auto tileX = [](const SDL_Rect &r) {
    return static_cast<int>((r.x + r.w / 2) / TILE_SIZE);
  };
  auto tileY = [](const SDL_Rect &r) {
    return static_cast<int>((r.y + r.h / 2 - 3 * TILE_SIZE) / TILE_SIZE);
  };

  if (tileX(hitbox) != tileX(pac) || tileY(hitbox) != tileY(pac))
    return false;

  if (state == FRIGHTENED)
    ghostEaten = true;
  else
    pacman->isAlive = false;

  return true;
}

// ==================== 8. SCORE SYSTEM ====================
void Ghost::startShowingScore(int score) {
  showingScore = true;
  scoreBeingDisplayed = true;
  scoreDisplayStartTime = SDL_GetTicks();
  currentScoreValue = score;
}
void Ghost::updateScoreDisplay() {
  if (showingScore) {
    Uint32 now = SDL_GetTicks();
    if (now - scoreDisplayStartTime >= scoreDisplayDuration) {
      showingScore = false;
      scoreBeingDisplayed = false;
      setState(EATEN);
    }
  }
}
void Ghost::renderScore(SDL_Renderer *renderer) {
  if (!showingScore)
    return;

  SDL_Texture *scoreTex = nullptr;
  switch (currentScoreValue) {
  case 200:
    scoreTex = scoreTexture200;
    break;
  case 400:
    scoreTex = scoreTexture400;
    break;
  case 800:
    scoreTex = scoreTexture800;
    break;
  case 1600:
    scoreTex = scoreTexture1600;
    break;
  }

  if (scoreTex) {
    SDL_Rect dstRect = rect;
    SDL_RenderCopy(renderer, scoreTex, nullptr, &dstRect);
  }
}

// ==================== 9. RENDERING ====================
void Ghost::render(SDL_Renderer *renderer) {
  if (!visible)
    return;

  if (showingScore) {
    if (!Map::isInGhostHouse(currentTile.x, currentTile.y)) {
      renderScore(renderer);
    }
    return;
  }

  SDL_Texture *texToRender = (bodyFrame == 0) ? bodyTex1 : bodyTex2;
  SDL_Texture *frightenedToRender =
      (bodyFrame == 0) ? frightenedTex : frightenedTex2;
  SDL_Texture *endFrightToRender =
      (bodyFrame == 0) ? frightenedTex : endFrightened2;

  const bool blue = (state == FRIGHTENED || frightened);

  if (blue) {
    SDL_Texture *tex =
        endOfFrightening ? endFrightToRender : frightenedToRender;
    if (tex)
      SDL_RenderCopy(renderer, tex, nullptr, &rect);
  } else {
    if (state != EATEN && texToRender)
      SDL_RenderCopy(renderer, texToRender, nullptr, &rect);
    if (currentEye)
      SDL_RenderCopy(renderer, currentEye, nullptr, &rect);
  }
}
void Ghost::renderTarget(SDL_Renderer *renderer) {
  if (!targetTexture)
    return;

  SDL_Rect targetRect;
  targetRect.x = static_cast<int>(targetTile.x * TILE_SIZE) + TILE_SIZE / 4;
  targetRect.y = static_cast<int>(targetTile.y * TILE_SIZE) + TILE_SIZE / 4;
  targetRect.w = TILE_SIZE / 2;
  targetRect.h = TILE_SIZE / 2;

  int ghostCenterX = rect.x + rect.w / 2;
  int ghostCenterY = rect.y + rect.h / 2;
  int targetCenterX = targetRect.x + targetRect.w / 2;
  int targetCenterY = targetRect.y + targetRect.h / 2;

  SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
  SDL_RenderDrawLine(renderer, ghostCenterX, ghostCenterY, targetCenterX,
                     targetCenterY);
  SDL_RenderDrawLine(renderer, ghostCenterX, ghostCenterY + 1, targetCenterX,
                     targetCenterY + 1);

  SDL_RenderCopy(renderer, targetTexture, nullptr, &targetRect);
}
void Ghost::renderHitbox(SDL_Renderer *renderer) {
  SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
  SDL_RenderDrawRect(renderer, &hitbox);
  SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
  SDL_RenderDrawRect(renderer, &rect);
}

// ==================== 10. SETTERS & GETTERS ====================
void Ghost::setPosition(int x, int y) {
  posX = static_cast<float>(x);
  posY = static_cast<float>(y);
  rect.x = x;
  rect.y = y;
  updateHitbox();
}
void Ghost::setTarget(const SDL_Rect &targetRect) {
  targetTile.x = targetRect.x / 16;
  targetTile.y = targetRect.y / 16;
}
void Ghost::setTargetTile(float tileX, float tileY) {
  targetTile.x = tileX;
  targetTile.y = tileY;
}
SDL_FPoint Ghost::getCurrentTile() const { return currentTile; }
SDL_Rect *Ghost::getHitBox() { return &hitbox; }
void Ghost::updateHitbox() { hitbox = rect; }