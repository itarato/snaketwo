#pragma once

#include "../mod.h"

struct PortalMod : Mod {
  void update(GameContext &ctx) override;

  private:
  bool first_run{true};
};
