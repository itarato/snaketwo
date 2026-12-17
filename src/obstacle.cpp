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
    DrawRectangleRec({static_cast<float>(coord.x) * unit_size, static_cast<float>(coord.y) * unit_size, static_cast<float>(unit_size), static_cast<float>(unit_size)}, BLACK);
  } else {


    float alpha{std::fmodf(static_cast<float>(GetTime()) * 5.0, 1.0f)};
    DrawRectangleRec({static_cast<float>(coord.x) * unit_size, static_cast<float>(coord.y) * unit_size, static_cast<float>(unit_size), static_cast<float>(unit_size) * enable_timeout.percentage()}, Fade(BLACK, alpha));
  }
}
