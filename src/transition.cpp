#include "transition.h"

#include <algorithm>
#include <cmath>

#include "map.h"
#include "raylib.h"

void SimpleScan::update(GameContext &ctx) {
  double t = stopwatch.elapsed();
  int square_count{ctx.map.get_unit_height() * ctx.map.get_unit_width()};
  int lhs = std::max(static_cast<int>(std::floor((t - SIMPLE_SCAN_LIFETIME) / SIMPLE_SCAN_RATE)), 0);

  if (lhs >= square_count) {
    mark_removable();
    return;
  }
}

void SimpleScan::draw(const GameContext &ctx) const {
  int square_count{ctx.map.get_unit_height() * ctx.map.get_unit_width()};
  int unit_size = ctx.setup.unit_size;

  double t = stopwatch.elapsed();

  int lhs = std::max(static_cast<int>(std::floor((t - SIMPLE_SCAN_LIFETIME) / SIMPLE_SCAN_RATE)), 0);
  int rhs = std::min(static_cast<int>(std::floor(t / SIMPLE_SCAN_RATE)), square_count);

  float midpoint = static_cast<float>((lhs + rhs) / 2);
  float r = static_cast<float>(rhs) - midpoint;

  for (int i = lhs; i < rhs; i++) {
    int x = i % ctx.map.get_unit_width();
    int y = i / ctx.map.get_unit_height();

    float dist{std::fabs(midpoint - i)};
    float fade{1.f - (dist / r)};

    DrawRectangleRec({static_cast<float>(x) * unit_size + MAP_BORDER_WIDTH, static_cast<float>(y) * unit_size + MAP_BORDER_WIDTH, static_cast<float>(unit_size), static_cast<float>(unit_size)}, Fade(GOLD, fade));
  }
}
