#pragma once
#include <SDL2/SDL.h>
#include <array>

namespace GameRules {

// ------------------- Speeds -------------------
  constexpr int PACMAN_SPEED = 2;
constexpr float GHOST_SPEED_NORMAL = PACMAN_SPEED / 0.8f;    // 100%
constexpr float GHOST_SPEED_EATEN = 2.0f * PACMAN_SPEED;
constexpr float GHOST_SPEED_CRUISE_ELROY_1 = 1.2 * GHOST_SPEED_NORMAL;
constexpr float GHOST_SPEED_CRUISE_ELROY_2 = 1.3 * GHOST_SPEED_NORMAL;

// ------------------- Scoring -------------------
constexpr int SMALL_DOTS_SCORE = 10;
constexpr int BIG_DOTS_SCORE = 50;

// ------------------- Ghost AI cycles -------------------
constexpr std::array<Uint32, 7> GHOST_CYCLES = {7000, 20000, 7000, 20000,
                                                5000, 20000, 5000};

// ------------------- Debug -------------------
static bool SHOW_DEBUG = false; // Show hitboxes/targets when true
static bool PLAY_SOUND = true;  // Show hitboxes/targets when true
// ------------------- Map info -------------------
constexpr int TILE_SIZE = 16;
constexpr int MAP_WIDTH_TILES = 28;
constexpr int MAP_HEIGHT_TILES = 31;
constexpr int TUNNEL_ROW = 14;

// ------------------- Speed functions -------------------
inline float getGhostSpeed(int level) {
  const float c = level <= 1 ? 0.75f : (level <= 4 ? 0.85f : 0.95f);
  return GHOST_SPEED_NORMAL * c;
}

inline float getFrightenedSpeed(int level) {
  const float c = level <= 1 ? 0.5f : (level <= 4 ? 0.55f : 0.6f);
  return GHOST_SPEED_NORMAL * c;
}

inline Uint32 getFrightenedTime(int level) {
  static const Uint32 sec[] = {6,5,4,3,2,5,2,2,1,5,2,1,1,3,1,1,0,1};
  if (level < 1) level = 1;
  return level <= 18 ? sec[level - 1] * 1000 : 0;
}
  inline float getTunnelSpeed(int level) {
  const float c = level <= 1 ? 0.40f : (level <= 4 ? 0.45f : 0.50f);
  return GHOST_SPEED_NORMAL * c;
}

  inline bool isSlowTunnel(int x, int y) {
  return y == TUNNEL_ROW && (x <= 5 || x >= 22);
}


}
