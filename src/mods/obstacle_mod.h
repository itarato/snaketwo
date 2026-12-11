#pragma once

#include "../game_context.h"
#include "../mod.h"
#include "../util.h"

struct ObstacleMod : Mod {
  void update(GameContext &ctx) {
    if (repeater.update_and_check()) {
      ctx.map.add_random_obstacle(ctx);
    }
  }

  private:
  Repeater repeater{1.0};
};
