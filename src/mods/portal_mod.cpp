#include "portal_mod.h"

#include "../game_context.h"
#include "../map.h"
#include "../util.h"

void PortalMod::update(GameContext &ctx) {
  if (!first_run) return;

  first_run = false;
  ctx.map.add_random_portal(ctx);
}
