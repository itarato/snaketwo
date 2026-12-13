#pragma once

#include "game_context.h"
#include "raylib.h"
#include "util.h"

enum class ConsumableKind {
  Increaser,
  Decreaser,
  Ammo,
};

constexpr Color CONSUMABE_BGR_COLORS[3] = {DARKGREEN, DARKPURPLE, DARKBROWN};

struct Consumable : Removable {
  Consumable(VectorInt2 coord, ConsumableKind kind, int value) : Removable(), coord(coord), kind(kind), value(value) {}

  void update(GameContext &ctx);
  void draw(const GameContext &ctx) const;

  constexpr int get_value() const { return value; }
  constexpr VectorInt2 get_coord() const { return coord; }

  private:
  VectorInt2 coord;
  ConsumableKind kind;
  int value;
};
