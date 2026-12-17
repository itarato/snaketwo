#include "pushbox.h"

#include "raylib.h"
#include "snake.h"
#include "util.h"

void PushBox::update(GameContext &ctx) {
}

void PushBox::draw(const GameContext &ctx) const {
  int unit_size = ctx.setup.unit_size;
  DrawRectangleRec({static_cast<float>(box_coord.x) * unit_size, static_cast<float>(box_coord.y) * unit_size, static_cast<float>(unit_size), static_cast<float>(unit_size)}, PINK);
  DrawRectangleLinesEx({static_cast<float>(target_coord.x) * unit_size, static_cast<float>(target_coord.y) * unit_size, static_cast<float>(unit_size), static_cast<float>(unit_size)}, 4.f, PINK);
}
