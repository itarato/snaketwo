#pragma once

#include <memory>
#include <vector>

#include "game_setup.h"

struct Map;
struct Snake;
struct Interactor;

struct GameContext {
  Map &map;
  Snake &snake;
  GameSetup &setup;
  std::vector<std::shared_ptr<Interactor>> &interactors;
  int &score;

  GameContext(Map &map, Snake &snake, GameSetup &game_setup, std::vector<std::shared_ptr<Interactor>> &interactors, int &score) : map(map), snake(snake), setup(game_setup), interactors(interactors), score(score) {}
};
