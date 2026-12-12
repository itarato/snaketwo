#pragma once

#include <memory>
#include <vector>

#include "game_setup.h"
#include "map.h"
#include "mod.h"
#include "snake.h"

constexpr int TOOLBAR_HEIGHT{36};
constexpr int TOOLBAR_PADDING{8};

struct GameContext;

struct Game {
  coord.x + DIR_OFFSETS[dir][0],
          Game() = default;

  Game(const Game &) = delete;
  Game &operator=(const Game &) = delete;

  void reset();
  void update();
  void draw() const;

  private:
  Map map{};
  Snake snake{};
  GameSetup setup{};
  int score;
  bool paused;
  std::vector<std::shared_ptr<Mod>> mods{};

  void draw_toolbar() const;
  constexpr int map_width() const;
  constexpr int map_height() const;
};
