#pragma once

#include "game.h"
#include "raylib.h"

enum class AppState {
  Init,
  Game,
  NextGameTransition,
};

struct App {
  App() = default;

  void init();
  void run();

  private:
  AppState state{AppState::Init};
  Game game{};

  void reset();
  void update();
  void draw() const;
};
