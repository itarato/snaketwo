#pragma once

#include "game_context.h"
#include "util.h"

constexpr double SIMPLE_SCAN_RATE{0.001};
constexpr double SIMPLE_SCAN_LIFETIME{1.0};

struct Transition : Removable {
  Transition() = default;
  ~Transition() = default;

  virtual void update(GameContext &ctx) = 0;
  virtual void draw(const GameContext &ctx) const = 0;
};

struct SimpleScan : Transition {
  SimpleScan() : Transition() {}

  void update(GameContext &ctx);
  void draw(const GameContext &ctx) const;

  private:
  Stopwatch stopwatch{};
};
