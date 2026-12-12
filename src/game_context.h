#pragma once

struct Map;
struct Snake;
struct GameSetup;

struct GameContext {
  Map &map;
  Snake &snake;
  GameSetup &game_setup;

  GameContext(Map &map, Snake &snake, GameSetup &game_setup) : map(map), snake(snake), game_setup(game_setup) {}
};
