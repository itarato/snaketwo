#pragma once

#include <cstdlib>

#include "../map.h"
#include "../mod.h"

struct FoodMod : Mod {
  FoodMod() = default;

  void visit_map(GameContext &ctx) {
    if (ctx.map.food_count() == 0) {
      ctx.map.add_random_food(ctx, rand() % 8 + 1);
    }
  }
};
