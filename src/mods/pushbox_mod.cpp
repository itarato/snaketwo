#include "pushbox_mod.h"

#include "../map.h"
#include "../util.h"

constexpr const char *PUSHBOX_MARKS[3] = {"A", "B", "C"};

void PushBoxMod::update(GameContext &ctx) {
  if (!first_run) return;
  first_run = false;

  for (const auto &mark : PUSHBOX_MARKS) {
    auto lhs = ctx.map.get_free_coord(ctx);
    if (!lhs.has_value()) return;

    auto rhs = ctx.map.get_free_coord(ctx);
    if (!rhs.has_value()) return;

    ctx.map.pushboxes.emplace_back(lhs.value(), rhs.value(), mark);
  }
}
