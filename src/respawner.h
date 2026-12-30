#pragma once

#include "game_context.h"
#include "util.h"

struct Respawner : Removable {
  VectorInt2 coord;

  Respawner(VectorInt2 coord);

  void update(GameContext &ctx);
  void draw(const GameContext &ctx) const;

  private:
  Repeater move_repeater{0.16};
  int angle;
};
