#pragma once

#include "game_context.h"
#include "util.h"

struct Obstacle {
  Obstacle(VectorInt2 coord) : coord(coord) {}

  bool enabled() const;
  void update(GameContext &ctx);
  void draw(const GameContext &ctx) const;

  private:
  Timeout enable_timeout{3.0};
  VectorInt2 coord;
};
