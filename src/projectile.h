#pragma once

#include "game_context.h"
#include "util.h"

struct Projectile {
  Projectile(VectorInt2 coord, int dir) : coord(coord), dir(dir) {}

  void update(GameContext &ctx);
  void draw(const GameContext &ctx) const;

  private:
  VectorInt2 coord;
  int dir;
  Repeater move_repeater{0.2};
};
