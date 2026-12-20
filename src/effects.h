#pragma once

#include "game_context.h"
#include "interactor.h"
#include "util.h"

constexpr double SIMPLE_SCAN_RATE{0.01};
constexpr double SIMPLE_SCAN_LIFETIME{0.3};

constexpr double EXPLOSION_SCAN_RATE{0.02};
constexpr double EXPLOSION_SCAN_LIFETIME{0.08};

struct SimpleScan : Interactor {
  SimpleScan() = default;

  void update(GameContext &ctx);
  void draw(const GameContext &ctx) const;

  private:
  Stopwatch stopwatch{};
};

struct ModTransition : Interactor {
  ModTransition() = default;

  void update(GameContext &ctx);
  void draw(const GameContext &ctx) const;

  private:
  Stopwatch stopwatch{};
  bool is_phase_start{true};
};

struct Explosion : Interactor {
  Explosion(VectorInt2 coord) : Interactor(), coord(coord) {};

  void update(GameContext &ctx);
  void draw(const GameContext &ctx) const;

  private:
  VectorInt2 coord;
  Timeout timeout{0.5};
  Stopwatch stopwatch{};
};
