#pragma once

#include <memory>
#include <unordered_map>
#include <vector>

#include "fog_of_war.h"
#include "game_setup.h"
#include "interactor.h"
#include "level.h"
#include "map.h"
#include "mod.h"
#include "snake.h"

constexpr int TOOLBAR_FONT_SIZE{28};
constexpr int TOOLBAR_ICON_SIZE{32};
constexpr int TOOLBAR_WIDTH{256};
constexpr int TOOLBAR_PADDING{8};
constexpr int GAME_TITLE_FONT_SIZE{64};
constexpr int GAME_TITLE_BGR_PADDING{16};

enum class GameState {
  ShowLevelTitle,
  Play,
  GameOverWait,
  TransitionScreen,
};

struct GameContext;

struct Game {
  std::unordered_map<int, Snake> snakes{};
  std::unordered_map<int, std::shared_ptr<BotControl>> bot_controllers{};
  Map map{};

  Game() {
    camera.zoom = 1.0;
    camera.rotation = 0.0;
    camera.target = {0.0, 0.0};
    camera.offset = {1.f * MAP_BORDER_WIDTH, 1.f * MAP_BORDER_WIDTH};
  }

  Game(const Game &) = delete;
  Game &operator=(const Game &) = delete;

  void reset();
  void deinit();
  void update();
  void draw() const;
  void set_start_level(const int i) { current_level = i; }
  int min_width() const;
  int min_height() const;

  private:
  GameSetup setup{};
  bool paused;
  std::vector<std::shared_ptr<Mod>> mods{};
  std::vector<std::shared_ptr<Interactor>> map_interactors{};
  std::vector<std::shared_ptr<Interactor>> game_interactors{};
  GameState state{GameState::ShowLevelTitle};
  FogOfWar fog_of_war{};
  Camera2D camera{};
  bool fog_of_war_enabled{false};
  LevelManager level_manager{};
  int current_level{0};
  Timeout level_title_timeout{3.0};
  Timeout game_over_wait_timeout{3.0};
  void clear_state();
  bool is_victory{true};
  bool camera_follow_speed_fast{false};

  void draw_toolbar(const GameContext &ctx) const;
  void change_state(GameState state);
  void draw_title(const char *title, const Timeout &timeout, const Color bgr_color) const;
  void update__state__player_connection();
  void update__snake_check();

  void draw__state__game_over_wait(const GameContext &ctx) const;
};
