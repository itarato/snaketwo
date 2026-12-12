#include "portal_mod.h"

void PortalMod::update(GameContext &) {
  if (!first_run) return;

  first_run = false;
}
