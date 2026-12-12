#include "food_mod.h"

#include <cstdlib>

#include "../game_context.h"
#include "../map.h"

void FoodMod::update(GameContext &ctx) {
  if (ctx.map.food_count() == 0) {
    ctx.map.add_random_food(ctx, rand() % 8 + 1);
  }
}
