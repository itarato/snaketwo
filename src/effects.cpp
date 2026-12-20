#include "effects.h"

#include <algorithm>
#include <cmath>

#include "event_bus.h"
#include "map.h"
#include "raylib.h"

// SIMPLE SCAN ////////////////////////////////////////////////////////////////

void SimpleScan::update(GameContext &ctx) {
  double t = stopwatch.elapsed();
  int line_count{ctx.map.get_unit_height()};
  int lhs = std::max(static_cast<int>(std::floor((t - SIMPLE_SCAN_LIFETIME) / SIMPLE_SCAN_RATE)), 0);

  if (lhs >= line_count) {
    bus.send(Event{.kind = EventKind::TransitionOver, .data_int = 0});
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

    DrawRectangleRec({0, static_cast<float>(y) * unit_size, static_cast<float>(unit_width * unit_size), static_cast<float>(unit_size)}, Fade(GOLD, fade));
  }
}

// EXPLOSION //////////////////////////////////////////////////////////////////

void Explosion::update(GameContext &) {
  if (timeout.is_timed_out()) mark_removable();
}

void Explosion::draw(const GameContext &ctx) const {
  double t = stopwatch.elapsed();
  int unit_size = ctx.setup.unit_size;

  int lhs = std::max(static_cast<int>(std::floor((t - EXPLOSION_SCAN_LIFETIME) / EXPLOSION_SCAN_RATE)), 1);
  int rhs = static_cast<int>(std::floor(t / EXPLOSION_SCAN_RATE));

  for (int d = 0; d < 4; d++) {
    for (int i = lhs; i < rhs; i++) {
      VectorInt2 tile_coord{coord.x + DIR_OFFSETS[d][0] * i, coord.y + DIR_OFFSETS[d][1] * i};
      if (ctx.map.out_of_map(tile_coord)) continue;

      DrawRectangleRec({1.f * tile_coord.x * unit_size, 1.f * tile_coord.y * unit_size, 1.f * unit_size, 1.f * unit_size}, BLACK);
    }
  }
}
