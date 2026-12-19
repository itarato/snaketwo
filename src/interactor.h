#pragma once

#include "game_context.h"
#include "util.h"

struct Interactor : Removable {
  Interactor() = default;
  ~Interactor() = default;

  virtual void update(GameContext &ctx) = 0;
  virtual void draw(const GameContext &ctx) const = 0;
};
