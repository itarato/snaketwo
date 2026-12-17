#pragma once

#include "game_context.h"
#include "util.h"

struct PushBox {
  public:
  VectorInt2 target_coord;
  VectorInt2 box_coord;

  PushBox(VectorInt2 target_coord, VectorInt2 box_coord) : target_coord(target_coord), box_coord(box_coord) {}

  void update(GameContext &ctx);
  void draw(const GameContext &ctx) const;

  private:
};
