#pragma once

#include "../mod.h"

struct PortalMod : Mod {
  void update(GameContext &ctx) override;
  void reset() {
    first_run = true;
  }

  private:
  bool first_run{true};
};
