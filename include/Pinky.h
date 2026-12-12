#pragma once
#include "Direction.h"
#include "Ghost.h"
class Pinky : public Ghost {
public:
  Pinky();
  void update(int level, const Pacman &pacman, const Map &map);
};
