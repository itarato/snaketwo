#pragma once

#include "../mod.h"

struct FoodMod : Mod {
  FoodMod() = default;

  void update(GameContext &ctx) override;
};
