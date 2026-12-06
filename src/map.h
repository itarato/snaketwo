#pragma once

#include "game_setup.h"
#include "raylib.h"

constexpr float BORDER_WIDTH{4.f};

struct Map {
  Map() = default;

  void reset() {}

  void update() {
  }

  void draw(GameSetup const &game_setup) const {
    DrawRectangleLinesEx(Rectangle{-BORDER_WIDTH, -BORDER_WIDTH, static_cast<float>(unit_width) * game_setup.unit_size + (BORDER_WIDTH * 2.f), static_cast<float>(unit_height) * game_setup.unit_size + (BORDER_WIDTH * 2.f)}, BORDER_WIDTH, BLACK);
  }

  constexpr int get_unit_width() const {
    return unit_width;
  }

  constexpr int get_unit_height() const {
    return unit_height;
  }

  private:
  int unit_width{32};
  int unit_height{32};
};
