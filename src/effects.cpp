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

// MOD TRANSITION /////////////////////////////////////////////////////////////

constexpr double MOD_TRANSITION_LIFETIME{0.03};

void ModTransition::update(GameContext &ctx) {
  int mod = std::min(ctx.map.get_unit_width(), ctx.map.get_unit_height());
  int curr_mod = static_cast<int>(stopwatch.elapsed() / MOD_TRANSITION_LIFETIME);

  if (is_phase_start) {
    if (curr_mod >= mod) {
      is_phase_start = false;
      stopwatch.reset();
    }
  } else {
    if (curr_mod >= mod) {
      bus.send(Event{.kind = EventKind::TransitionOver, .data_int = 0});
      mark_removable();
    }
  }
}

void ModTransition::draw(const GameContext &ctx) const {
  int mod = std::min(ctx.map.get_unit_width(), ctx.map.get_unit_height());
  int unit_size = ctx.setup.unit_size;

  for (int y = 0; y < ctx.map.get_unit_height(); y++) {
    for (int x = 0; x < ctx.map.get_unit_width(); x++) {
      int tile_mod = (y * x) % mod;
      int curr_mod = static_cast<int>(stopwatch.elapsed() / MOD_TRANSITION_LIFETIME);

      bool should_draw{false};

      if (is_phase_start) {
        should_draw = tile_mod < curr_mod;
      } else {
        should_draw = tile_mod > curr_mod;
      }

      if (should_draw) {
        DrawRectangleRec({1.f * x * unit_size, 1.f * y * unit_size, 1.f * unit_size, 1.f * unit_size}, GOLD);
      }
    }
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

// LIGHTNING //////////////////////////////////////////////////////////////////

void Lightning::update(GameContext &ctx) {
  if (timeout.is_timed_out()) mark_removable();

  if (repeater.update_and_check()) {
    for (int i = 0; i < 4; i++) {
      for (auto &coord : units_list[i]) {
        int offs = rand() % 2;
        int dir = (i + offs) % 4;
        coord.x += DIR_OFFSETS[dir][0];
        coord.y += DIR_OFFSETS[dir][1];
      }
      units_list[i].emplace_back(coord.x + DIR_OFFSETS[i][0], coord.y + DIR_OFFSETS[i][1]);
    }
  }
}

void Lightning::draw(const GameContext &ctx) const {
  int unit_size = ctx.setup.unit_size;

  for (const auto &units : units_list) {
    for (const auto &unit : units) {
      if (ctx.map.out_of_map(unit)) continue;

      DrawRectangleRec({1.f * unit.x * unit_size, 1.f * unit.y * unit_size, 1.f * unit_size, 1.f * unit_size}, GOLD);
    }
  }
}
