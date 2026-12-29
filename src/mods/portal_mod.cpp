#include "portal_mod.h"

#include "../game_context.h"
#include "../map.h"
#include "../util.h"

void PortalMod::update(GameContext &ctx) {
  if (!first_run) return;

  int w = ctx.map.get_unit_width();
  int h = ctx.map.get_unit_height();

  VectorInt2 p1open{w / 4, h / 4};
  VectorInt2 p1close{(w * 3) / 4, (h * 3) / 4};
  VectorInt2 p2open{w / 4, (h * 3) / 4};
  VectorInt2 p2close{(w * 3) / 4, h / 4};

  if (!ctx.map.is_coord_steppable(p1open, ctx)) PANIC("Cannot place portal");
  if (!ctx.map.is_coord_steppable(p1close, ctx)) PANIC("Cannot place portal");

  ctx.map.add_portal(ctx, p1open, p1close);
  ctx.map.add_portal(ctx, p2open, p2close);

  first_run = false;
}
