#include "pushbox_mod.h"

#include "../map.h"
#include "../util.h"

void PushBoxMod::update(GameContext &ctx) {
  if (!first_run) return;
  first_run = false;

  for (int i = 0; i < count; i++) {
    auto lhs = ctx.map.get_free_coord(ctx);
    if (!lhs.has_value()) return;

    auto rhs = ctx.map.get_free_coord(ctx);
    if (!rhs.has_value()) return;

    ctx.map.pushboxes.emplace_back(lhs.value(), rhs.value(), 'A' + static_cast<char>(i));
  }
}
