#pragma once

#include "game_context.h"
#include "util.h"

struct Obstacle {
  bool enabled() const;
  void update(GameContext &ctx);
  void draw(const GameContext &ctx) const;

  private:
  Timeout enable_timeout{3.0};
};
