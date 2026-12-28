#pragma once

#include "game_context.h"
#include "util.h"

struct Projectile : Removable {
  Projectile(int snake_id, VectorInt2 coord, int dir) : Removable(), snake_id(snake_id), coord(coord), dir(dir) {}

  void update(GameContext &ctx);
  void draw(const GameContext &ctx) const;

  private:
  int snake_id;
  VectorInt2 coord;
  int dir;
  Repeater move_repeater{0.02};
};
