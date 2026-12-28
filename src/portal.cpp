#include "portal.h"

#include "asset_manager.h"
#include "raylib.h"
#include "snake.h"

void Portal::update(GameContext &ctx) {
  highlighted = false;

  for (const auto &[_, snake] : ctx.snakes) {
    if (snake.head().square_distance(lhs) <= 4) highlighted = true;
    if (snake.head().square_distance(rhs) <= 4) highlighted = true;
  }
}

void Portal::draw(const GameContext &ctx) const {
  int unit_size = ctx.setup.unit_size;

  Rectangle rec_lhs{static_cast<float>(lhs.x) * unit_size, static_cast<float>(lhs.y) * unit_size, static_cast<float>(unit_size), static_cast<float>(unit_size)};
  Rectangle rec_rhs{static_cast<float>(rhs.x) * unit_size, static_cast<float>(rhs.y) * unit_size, static_cast<float>(unit_size), static_cast<float>(unit_size)};

  DrawRectangleRec(rec_lhs, COLOR_PORTAL_CONTRAST);
  DrawRectangleRec(rec_rhs, COLOR_PORTAL_CONTRAST);

  if (highlighted) {
    int offs = static_cast<int>(GetTime() * 20) % (unit_size / 2 + 1);
    DrawRectangleLinesEx({static_cast<float>(lhs.x) * unit_size + offs, static_cast<float>(lhs.y) * unit_size + offs, static_cast<float>(unit_size - offs * 2), static_cast<float>(unit_size - offs * 2)}, 4.f, COLOR_PORTAL);
    DrawRectangleLinesEx({static_cast<float>(rhs.x) * unit_size + offs, static_cast<float>(rhs.y) * unit_size + offs, static_cast<float>(unit_size - offs * 2), static_cast<float>(unit_size - offs * 2)}, 4.f, COLOR_PORTAL);

    offs = static_cast<int>(GetTime() * 20.0 + unit_size / 4.0) % (unit_size / 2 + 1);
    DrawRectangleLinesEx({static_cast<float>(lhs.x) * unit_size + offs, static_cast<float>(lhs.y) * unit_size + offs, static_cast<float>(unit_size - offs * 2), static_cast<float>(unit_size - offs * 2)}, 4.f, COLOR_PORTAL);
    DrawRectangleLinesEx({static_cast<float>(rhs.x) * unit_size + offs, static_cast<float>(rhs.y) * unit_size + offs, static_cast<float>(unit_size - offs * 2), static_cast<float>(unit_size - offs * 2)}, 4.f, COLOR_PORTAL);
  } else {
    DrawTextureRec(asset_manager.image(AssetImage::Portal), rec_lhs, {rec_lhs.x, rec_lhs.y}, COLOR_PORTAL);
    DrawTextureRec(asset_manager.image(AssetImage::Portal), rec_rhs, {rec_rhs.x, rec_rhs.y}, COLOR_PORTAL);
  }
}
