#pragma once

#include <unordered_set>

#include "game.h"
#include "raylib.h"

enum class AppState {
  Init,
  Game,
  NextGameTransition,
};

struct App {
  App() = default;
  ~App() {
    game.deinit();
    asset_manager.deinit();

    CloseAudioDevice();
    CloseWindow();
  }

  void init(const int start_level);
  void run();

  private:
  AppState state{AppState::Init};
  Game game{};

  void reset();
  void update();
  void draw() const;
  std::unordered_set<int> keyboard_control_joins{};
  std::unordered_set<int> gamepad_control_joins{};
  void update__state_init();
};
