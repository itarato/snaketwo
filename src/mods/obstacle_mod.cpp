#include "obstacle_mod.h"

#include "../game_context.h"
#include "../map.h"

void ObstacleMod::update(GameContext &ctx) {
  if (repeater.update_and_check()) {
    ctx.map.add_random_obstacle(ctx);
  }
}

void OneTimeObstacleMod::update(GameContext &ctx) {
  if (is_first) {
    is_first = false;

    for (int i = 0; i < count; i++) {
      ctx.map.add_random_obstacle(ctx);
    }
  }
}
