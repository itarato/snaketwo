#pragma once

#include "game_context.h"
#include "util.h"

struct Portal {
  Portal(VectorInt2 lhs, VectorInt2 rhs) : lhs(lhs), rhs(rhs) {}

  void update(GameContext &ctx);
  void draw(const GameContext &ctx) const;

  constexpr const VectorInt2 &get_lhs() const { return lhs; }
  constexpr const VectorInt2 &get_rhs() const { return rhs; }

  private:
  VectorInt2 lhs;
  VectorInt2 rhs;
  bool highlighted{false};
};
