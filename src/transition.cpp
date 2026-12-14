#include "transition.h"

#include <algorithm>
#include <cmath>

#include "map.h"
#include "raylib.h"

void SimpleScan::update(GameContext &ctx) {
  double t = stopwatch.elapsed();
  int line_count{ctx.map.get_unit_height()};
  int lhs = std::max(static_cast<int>(std::floor((t - SIMPLE_SCAN_LIFETIME) / SIMPLE_SCAN_RATE)), 0);

  if (lhs >= line_count) {
    mark_removable();
    return;
  }
}

void SimpleScan::draw(const GameContext &ctx) const {
  int line_count{ctx.map.get_unit_height()};
  int unit_size = ctx.setup.unit_size;
  int unit_width = ctx.map.get_unit_width();

  double t = stopwatch.elapsed();

  int lhs = std::max(static_cast<int>(std::floor((t - SIMPLE_SCAN_LIFETIME) / SIMPLE_SCAN_RATE)), 0);
  int rhs = std::min(static_cast<int>(std::floor(t / SIMPLE_SCAN_RATE)), line_count);

  float midpoint = static_cast<float>((lhs + rhs) / 2);
  float r = static_cast<float>(rhs) - midpoint;

  for (int y = lhs; y < rhs; y++) {
    float dist{std::fabs(midpoint - y)};
    float fade{1.f - (dist / r)};

    DrawRectangleRec({MAP_BORDER_WIDTH, static_cast<float>(y) * unit_size + MAP_BORDER_WIDTH, static_cast<float>(unit_width * unit_size), static_cast<float>(unit_size)}, Fade(GOLD, fade));
  }
}
