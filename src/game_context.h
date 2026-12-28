#pragma once

#include <memory>
#include <unordered_map>
#include <vector>

#include "game_setup.h"

struct Map;
struct Snake;
struct Interactor;

struct GameContext {
  Map &map;
  std::unordered_map<int, Snake> &snakes;
  GameSetup &setup;
  std::vector<std::shared_ptr<Interactor>> &map_interactors;

  GameContext(Map &map, std::unordered_map<int, Snake> &snakes, GameSetup &game_setup, std::vector<std::shared_ptr<Interactor>> &map_interactors) : map(map), snakes(snakes), setup(game_setup), map_interactors(map_interactors) {}
};
