#include "portal.h"

#include "asset_manager.h"
#include "raylib.h"
#include "snake.h"

void Portal::update(GameContext &ctx) {
  highlighted = false;
  if (ctx.snake.head().square_distance(lhs) <= 4) highlighted = true;
  if (ctx.snake.head().square_distance(rhs) <= 4) highlighted = true;
}

void Portal::draw(const GameContext &ctx) const {
  int unit_size = ctx.setup.unit_size;

  Rectangle rec_lhs{static_cast<float>(lhs.x) * unit_size, static_cast<float>(lhs.y) * unit_size, static_cast<float>(unit_size), static_cast<float>(unit_size)};
  Rectangle rec_rhs{static_cast<float>(rhs.x) * unit_size, static_cast<float>(rhs.y) * unit_size, static_cast<float>(unit_size), static_cast<float>(unit_size)};

  DrawRectangleRec(rec_lhs, ORANGE);
  DrawRectangleRec(rec_rhs, ORANGE);

  if (highlighted) {
    int offs = static_cast<int>(GetTime() * 20) % (unit_size / 2 + 1);
    DrawRectangleLinesEx({static_cast<float>(lhs.x) * unit_size + offs, static_cast<float>(lhs.y) * unit_size + offs, static_cast<float>(unit_size - offs * 2), static_cast<float>(unit_size - offs * 2)}, 4.f, YELLOW);
    DrawRectangleLinesEx({static_cast<float>(rhs.x) * unit_size + offs, static_cast<float>(rhs.y) * unit_size + offs, static_cast<float>(unit_size - offs * 2), static_cast<float>(unit_size - offs * 2)}, 4.f, YELLOW);

    offs = static_cast<int>(GetTime() * 20 + unit_size / 4) % (unit_size / 2 + 1);
    DrawRectangleLinesEx({static_cast<float>(lhs.x) * unit_size + offs, static_cast<float>(lhs.y) * unit_size + offs, static_cast<float>(unit_size - offs * 2), static_cast<float>(unit_size - offs * 2)}, 4.f, YELLOW);
    DrawRectangleLinesEx({static_cast<float>(rhs.x) * unit_size + offs, static_cast<float>(rhs.y) * unit_size + offs, static_cast<float>(unit_size - offs * 2), static_cast<float>(unit_size - offs * 2)}, 4.f, YELLOW);
  } else {
    DrawTextureRec(asset_manager.image(AssetImage::Portal), rec_lhs, {rec_lhs.x, rec_lhs.y}, WHITE);
    DrawTextureRec(asset_manager.image(AssetImage::Portal), rec_rhs, {rec_rhs.x, rec_rhs.y}, WHITE);
  }
}
