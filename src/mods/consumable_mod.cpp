#include "consumable_mod.h"

#include <cstdlib>

#include "../game_context.h"
#include "../map.h"

void ConsumableMod::update(GameContext &ctx) {
  if (ctx.map.food_count() == 0) {
    auto maybe_coord = ctx.map.get_free_coord(ctx);
    if (!maybe_coord.has_value()) return;

    ctx.map.add_consumable(Consumable{maybe_coord.value(), ConsumableKind::Increaser, rand() % 8 + 1});
  }

  if (is_first_run) {
    is_first_run = false;

    for (int i = 0; i < 3; i++) {
      auto maybe_coord = ctx.map.get_free_coord(ctx);
      if (!maybe_coord.has_value()) return;

      ctx.map.add_consumable(Consumable{maybe_coord.value(), ConsumableKind::Decreaser, rand() % 8 + 1});
    }
  }
}
