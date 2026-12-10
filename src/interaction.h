#pragma once

struct Map;

struct Interaction {
  Interaction() = default;
  ~Interaction() = default;

  virtual void visit_map(Map *map) = 0;
};
