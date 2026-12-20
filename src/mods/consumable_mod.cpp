#include "consumable_mod.h"

#include <cstdlib>

#include "../game_context.h"
#include "../map.h"

void AllConsumableMod::update(GameContext &ctx) {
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

void TimedReleaseConsumableMod::update(GameContext &ctx) {
  if (!repeater.update_and_check()) return;

  auto maybe_coord = ctx.map.get_free_coord(ctx);
  if (!maybe_coord.has_value()) return;

  ctx.map.add_consumable(Consumable{maybe_coord.value(), kind, (rand() % (max_value - min_value + 1)) + min_value});
}

void SameCountConsumableMod::update(GameContext &ctx) {
  int current_count{0};

  for (const auto &kv : ctx.map.get_consumables()) {
    if (kv.second.get_kind() == kind) current_count++;
  }

  if (current_count >= count) return;

  auto maybe_coord = ctx.map.get_free_coord(ctx);
  if (!maybe_coord.has_value()) return;

  ctx.map.add_consumable(Consumable{maybe_coord.value(), kind, (rand() % (max_value - min_value + 1)) + min_value});
}
