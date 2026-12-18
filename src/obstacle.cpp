#include "obstacle.h"

#include <cmath>

#include "asset_manager.h"

bool Obstacle::enabled() const {
  return enable_timeout.is_timed_out();
}

void Obstacle::update(GameContext &ctx) {
}

void Obstacle::draw(const GameContext &ctx) const {
  int unit_size = ctx.setup.unit_size;

  Rectangle rec{static_cast<float>(coord.x) * unit_size, static_cast<float>(coord.y) * unit_size, static_cast<float>(unit_size), static_cast<float>(unit_size)};
  DrawRectangleRec(rec, COLOR_OBSTACLE);
  DrawTextureRec(asset_manager.image(AssetImage::Obstacle), rec, {rec.x, rec.y}, WHITE);

  if (!enabled()) {
    DrawRing({(static_cast<float>(coord.x) + 0.5f) * unit_size, (static_cast<float>(coord.y) + 0.5f) * unit_size}, unit_size / 6.f, unit_size / 2.f - 4.f, 0.f, 360.f * enable_timeout.percentage(), 32, COLOR_UI_TEXT);
  }
}
