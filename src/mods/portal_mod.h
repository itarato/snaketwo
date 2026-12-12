#pragma once

#include "../game_context.h"
#include "../mod.h"

struct PortalMod : Mod {
  void update(GameContext &ctx) {
    if (!first_run) return;

    first_run = false;
  }

  private:
  bool first_run{true};
};
