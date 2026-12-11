#pragma once

struct GameContext;

struct Mod {
  Mod() = default;
  ~Mod() = default;

  virtual void update(GameContext &ctx) = 0;
};
