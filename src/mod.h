#pragma once

struct Map;

struct Mod {
  Mod() = default;
  ~Mod() = default;

  virtual void visit_map(Map *map) = 0;
};
