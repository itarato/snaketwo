#pragma once

#include "game_context.h"
#include "util.h"

struct PushBox {
  public:
  VectorInt2 target_coord;
  VectorInt2 box_coord;

  PushBox(VectorInt2 target_coord, VectorInt2 box_coord, const char *mark) : target_coord(target_coord), box_coord(box_coord), mark(mark) {}

  void update(GameContext &ctx);
  void draw(const GameContext &ctx) const;
  constexpr bool is_solved() const { return target_coord == box_coord; }

  private:
  const char *mark;
};
