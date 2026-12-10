#pragma once

struct Map;
struct Snake;

struct GameContext {
  Map &map;
  Snake &snake;

  GameContext(Map &map, Snake &snake) : map(map), snake(snake) {}
};
