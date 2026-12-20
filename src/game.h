#pragma once

#include <memory>
#include <vector>

#include "fog_of_war.h"
#include "game_setup.h"
#include "interactor.h"
#include "level.h"
#include "map.h"
#include "mod.h"
#include "snake.h"

constexpr int TOOLBAR_HEIGHT{46};
constexpr int TOOLBAR_PADDING{16};
constexpr int LEVEL_TITLE_FONT_SIZE{20};
constexpr int LEVEL_TITLE_BGR_PADDING{16};

enum class GameState {
  LevelTitle,
  Active,
  PostActiveWait,
};

struct GameContext;

struct Game {
  Game() {
    camera.zoom = 1.0;
    camera.rotation = 0.0;
    camera.target = {0.0, 0.0};
    camera.offset = {MAP_BORDER_WIDTH, MAP_BORDER_WIDTH};
  }

  Game(const Game &) = delete;
  Game &operator=(const Game &) = delete;

  void reset();
  void deinit();
  void update();
  void draw() const;
  void set_start_level(const int i) { current_level = i; }

  private:
  Map map{};
  Snake snake{};
  GameSetup setup{};
  int score;
  bool paused;
  std::vector<std::shared_ptr<Mod>> mods{};
  std::vector<std::shared_ptr<Interactor>> interactors{};
  GameState state{GameState::LevelTitle};
  FogOfWar fog_of_war{};
  Camera2D camera{};
  bool fog_of_war_enabled{false};
  LevelManager level_manager{};
  int current_level{0};
  Timeout level_title_timeout{2.0};

  void draw_toolbar(const GameContext &ctx) const;
  constexpr int map_width() const;
  constexpr int map_height() const;
};
