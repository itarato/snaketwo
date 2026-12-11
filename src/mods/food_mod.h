#pragma once

#include <cstdlib>

#include "../game_context.h"
#include "../mod.h"

struct FoodMod : Mod {
  FoodMod() = default;

  void update(GameContext &ctx) {
    if (ctx.map.food_count() == 0) {
      ctx.map.add_random_food(ctx, rand() % 8 + 1);
    }
  }
};
