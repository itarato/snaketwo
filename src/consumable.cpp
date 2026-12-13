#include "consumable.h"

void Consumable::update(GameContext &ctx) {}

void Consumable::draw(const GameContext &ctx) const {
  int unit_size = ctx.setup.unit_size;

  DrawRectangleRec({static_cast<float>(coord.x) * unit_size, static_cast<float>(coord.y) * unit_size, static_cast<float>(unit_size), static_cast<float>(unit_size)}, CONSUMABE_BGR_COLORS[static_cast<int>(kind)]);
  DrawText(TextFormat("%d", value), coord.x * unit_size + 2, coord.y * unit_size + 2, 10, WHITE);
}
