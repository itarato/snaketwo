#pragma once

#include "../consumable.h"
#include "../mod.h"
#include "../util.h"

struct AllConsumableMod : Mod {
  AllConsumableMod() = default;

  void update(GameContext &ctx) override;
  void reset() {
    is_first_run = true;
    ammo_repeater.restart();
  }

  private:
  bool is_first_run{true};
  Repeater ammo_repeater{3.0};
};

struct TimedReleaseConsumableMod : Mod {
  TimedReleaseConsumableMod(ConsumableKind kind, double interval, int min_value, int max_value) : Mod(), kind(kind), repeater(interval), min_value(min_value), max_value(max_value) {
  }

  void update(GameContext &ctx) override;
  void reset() {
    repeater.restart();
  }

  private:
  ConsumableKind kind;
  Repeater repeater;
  int min_value;
  int max_value;
};

struct SameCountConsumableMod : Mod {
  SameCountConsumableMod(ConsumableKind kind, int count, int min_value, int max_value) : Mod(), kind(kind), count(count), min_value(min_value), max_value(max_value) {
  }

  void update(GameContext &ctx) override;
  void reset() {}

  private:
  ConsumableKind kind;
  int count;
  int min_value;
  int max_value;
};
