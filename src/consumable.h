#pragma once

#include "game_context.h"
#include "util.h"

enum class ConsumableKind {
  Increaser,
  Decreaser,
};

struct Consumable : Removable {
  Consumable(VectorInt2 coord, ConsumableKind kind, int value) : Removable(), coord(coord), kind(kind), value(value) {}

  void update(GameContext &ctx);
  void draw(const GameContext &ctx) const;

  constexpr int get_value() const { return value; }

  private:
  VectorInt2 coord;
  ConsumableKind kind;
  int value;
};
