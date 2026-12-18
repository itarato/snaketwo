#include "obstacle.h"

#include <cmath>

bool Obstacle::enabled() const {
  return enable_timeout.is_timed_out();
}

void Obstacle::update(GameContext &ctx) {
}

void Obstacle::draw(const GameContext &ctx) const {
  int unit_size = ctx.setup.unit_size;

  if (enabled()) {
    DrawRectangleRec({static_cast<float>(coord.x) * unit_size, static_cast<float>(coord.y) * unit_size, static_cast<float>(unit_size), static_cast<float>(unit_size)}, COLOR_GREY);
  } else {
    DrawRectangleRec({static_cast<float>(coord.x) * unit_size, static_cast<float>(coord.y) * unit_size, static_cast<float>(unit_size), static_cast<float>(unit_size)}, Fade(COLOR_GREY, 0.8f));
    DrawRing({(static_cast<float>(coord.x) + 0.5f) * unit_size, (static_cast<float>(coord.y) + 0.5f) * unit_size}, unit_size / 4.f, unit_size / 2.f - 4.f, 0.f, 360.f * enable_timeout.percentage(), 32, COLOR_ALMOND);
  }
}
