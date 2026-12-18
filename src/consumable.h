#pragma once

#include "asset_manager.h"
#include "game_context.h"
#include "raylib.h"
#include "util.h"

constexpr int CONSUMABLE_KIND_COUNT{3};
enum class ConsumableKind {
  Increaser,
  Decreaser,
  Ammo,
};

constexpr Color CONSUMABE_BGR_COLORS[3] = {COLOR_CONSUMABLE_INC, COLOR_CONSUMABLE_DEC, COLOR_CONSUMABLE_AMMO};
constexpr AssetImage CONSUMABLE_ICONS[3] = {AssetImage::Plus, AssetImage::Minus, AssetImage::Ammo};

struct Consumable : Removable {
  Consumable(VectorInt2 coord, ConsumableKind kind, int value) : Removable(), coord(coord), kind(kind), value(value) {}

  void update(GameContext &ctx);
  void draw(const GameContext &ctx) const;

  constexpr int get_value() const { return value; }
  constexpr VectorInt2 get_coord() const { return coord; }
  constexpr ConsumableKind get_kind() const { return kind; }

  private:
  VectorInt2 coord;
  ConsumableKind kind;
  int value;
};
