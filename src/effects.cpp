#include "effects.h"

#include <algorithm>
#include <cmath>

#include "event_bus.h"
#include "map.h"
#include "raylib.h"
#include "raymath.h"

// MOD TRANSITION /////////////////////////////////////////////////////////////

constexpr int MOD_TRANSITION_GRID_DIV{128};
constexpr double MOD_TRANSITION_LIFETIME{0.01};

void ModTransition::update(GameContext &) {
  int curr_mod = static_cast<int>(stopwatch.elapsed() / MOD_TRANSITION_LIFETIME);

  if (is_phase_start) {
    if (curr_mod >= MOD_TRANSITION_GRID_DIV) {
      is_phase_start = false;
      stopwatch.reset();
    }
  } else {
    if (curr_mod >= MOD_TRANSITION_GRID_DIV) {
      bus.send(Event{.kind = EventKind::TransitionOver, .data_int = 0});
      mark_removable();
    }
  }
}

void ModTransition::draw(const GameContext &) const {
  float w = (1.f * GetScreenWidth()) / MOD_TRANSITION_GRID_DIV;
  float h = (1.f * GetScreenHeight()) / MOD_TRANSITION_GRID_DIV;

  for (int y = 0; y < MOD_TRANSITION_GRID_DIV; y++) {
    for (int x = 0; x < MOD_TRANSITION_GRID_DIV; x++) {
      int tile_mod = (y * x) % MOD_TRANSITION_GRID_DIV;
      int curr_mod = static_cast<int>(stopwatch.elapsed() / MOD_TRANSITION_LIFETIME);

      bool should_draw{false};

      if (is_phase_start) {
        should_draw = tile_mod < curr_mod;
      } else {
        should_draw = tile_mod > curr_mod;
      }

      if (should_draw) {
        DrawRectangleRec({x * w, y * h, w, h}, COLOR_UI_DARK);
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

      int dist = tile_coord.square_distance(coord);
      float lerp = Clamp(dist / 12.f, 0.f, 1.f);
      Color color = ColorLerp(MAROON, YELLOW, lerp);
      DrawRectangleRec({1.f * tile_coord.x * unit_size, 1.f * tile_coord.y * unit_size, 1.f * unit_size, 1.f * unit_size}, color);
    }
  }
}

// LIGHTNING //////////////////////////////////////////////////////////////////

void Lightning::update(GameContext &) {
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
