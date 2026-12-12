#pragma once

#include "game_setup.h"

struct Map;
struct Snake;

struct GameContext {
  Map &map;
  Snake &snake;
  GameSetup &setup;

  GameContext(Map &map, Snake &snake, GameSetup &game_setup) : map(map), snake(snake), setup(game_setup) {}
};
