#include "consumable_mod.h"

#include <cstdlib>

#include "../game_context.h"
#include "../map.h"

void ConsumableMod::update(GameContext &ctx) {
  int counts[CONSUMABLE_KIND_COUNT]{};

  for (const auto &kv : ctx.map.get_consumables()) counts[static_cast<int>(kv.second.get_kind())]++;

  if (counts[static_cast<int>(ConsumableKind::Increaser)] == 0) {
    auto maybe_coord = ctx.map.get_free_coord(ctx);
    if (maybe_coord.has_value()) {
      ctx.map.add_consumable(Consumable{maybe_coord.value(), ConsumableKind::Increaser, rand() % 6 + 4});
    }
  }

  if (is_first_run) {
    is_first_run = false;

    for (int i = 0; i < 16; i++) {
      auto maybe_coord = ctx.map.get_free_coord(ctx);
      if (!maybe_coord.has_value()) break;

      ctx.map.add_consumable(Consumable{maybe_coord.value(), ConsumableKind::Decreaser, rand() % 4 + 1});
    }
  }

  if (ammo_repeater.update_and_check()) {
    if (counts[static_cast<int>(ConsumableKind::Ammo)] < 5) {
      auto maybe_coord = ctx.map.get_free_coord(ctx);
      if (maybe_coord.has_value()) {
        ctx.map.add_consumable(Consumable{maybe_coord.value(), ConsumableKind::Ammo, 1});
      }
    }
  }
}
