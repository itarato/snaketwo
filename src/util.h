#pragma once

#include <functional>

#include "raylib.h"

constexpr int RAND_FINDER_MAX_TRY{16};

struct Repeater {
  Repeater(double interval) : interval(interval) {}

  bool update_and_check() {
    timer += GetTime() - world_elapsed;
    world_elapsed = GetTime();

    if (timer >= interval) {
      timer = 0.0;
      return true;
    }

    return false;
  }

  void restart() {
    timer = 0.0;
  }

  void advance(double value) {
    timer += value;
  }

  private:
  double interval;
  double world_elapsed{GetTime()};
  double timer{0.0};
};

struct Timeout {
  Timeout(double length) : length(length) {
    reset();
  }

  void reset() {
    deadline = GetTime() + length;
  }

  bool is_timed_out() {
    return GetTime() >= deadline;
  }

  private:
  double length;
  double deadline;
};

struct VectorInt2 {
  int x;
  int y;

  VectorInt2(int x, int y) : x(x), y(y) {}

  bool operator==(const VectorInt2 &other) const {
    return x == other.x && y == other.y;
  }
};

namespace std {
  template<>
  struct hash<VectorInt2> {
    size_t operator()(const VectorInt2 &v) const noexcept {
      size_t h1 = hash<int>{}(v.x);
      size_t h2 = hash<int>{}(v.y);

      return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
    }
  };
}// namespace std
