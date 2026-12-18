#pragma once

#include <memory>
#include <vector>

#include "fog_of_war.h"
#include "game_setup.h"
#include "map.h"
#include "mod.h"
#include "snake.h"
#include "transition.h"

constexpr int TOOLBAR_HEIGHT{46};
constexpr int TOOLBAR_PADDING{16};

enum class GameState {
  Active,
  PostActiveWait,
};

struct GameContext;

struct Game {
  Game() = default;

  Game(const Game &) = delete;
  Game &operator=(const Game &) = delete;

  void reset();
  void deinit();
  void update();
  void draw() const;

  private:
  Map map{};
  Snake snake{};
  GameSetup setup{};
  int score;
  bool paused;
  std::vector<std::shared_ptr<Mod>> mods{};
  std::shared_ptr<Transition> transition{nullptr};
  GameState state{GameState::Active};
  FogOfWar fog_of_war{};
  Camera2D camera{};
  bool fog_of_war_enabled{false};

  void draw_toolbar(const GameContext &ctx) const;
  constexpr int map_width() const;
  constexpr int map_height() const;
};
