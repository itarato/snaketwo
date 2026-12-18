#pragma once

#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <functional>

#include "raylib.h"

#define LOG(...) log("\x1b[90mINFO\x1b[0m", __FILE__, __LINE__, __VA_ARGS__)
#define PANIC(...) log_and_panic(__FILE__, __LINE__, __VA_ARGS__)

constexpr Color COLOR_GREY{0x1a, 0x14, 0x23, 0xff};
constexpr Color COLOR_VIOLET{0x37, 0x25, 0x49, 0xff};
constexpr Color COLOR_BROWN{0x77, 0x4c, 0x60, 0xff};
constexpr Color COLOR_RED{0xb7, 0x5d, 0x69, 0xff};
constexpr Color COLOR_ALMOND{0xea, 0xcd, 0xc2, 0xff};
constexpr Color COLOR_VELVET{0xef, 0x43, 0x53, 0xff};
constexpr Color COLOR_BLUE{0x45, 0x84, 0xd2, 0xff};
constexpr Color COLOR_GREEN{0x38, 0xd3, 0x62, 0xff};
constexpr Color COLOR_HERBERT{0x88, 0x23, 0xa2, 0xff};

constexpr int RAND_FINDER_MAX_TRY{16};

constexpr int DIR_NORTH{0};
constexpr int DIR_EAST{1};
constexpr int DIR_SOUTH{2};
constexpr int DIR_WEST{3};

constexpr int DIRS[4] = {DIR_NORTH, DIR_EAST, DIR_SOUTH, DIR_WEST};
constexpr int DIR_KEYS[4] = {KEY_UP, KEY_RIGHT, KEY_DOWN, KEY_LEFT};

constexpr int DIR_OFFSETS[4][2] = {{0, -1}, {1, 0}, {0, 1}, {-1, 0}};

void log_va_list(const char *level, const char *fileName, int lineNo, const char *s, va_list args);
void log(const char *level, const char *fileName, int lineNo, const char *s, ...);
void log_and_panic(const char *fileName, int lineNo, const char *s, ...);

struct Repeater {
  Repeater(double interval) : interval(interval) {}

  bool update_and_check();
  void restart();
  void advance(double value);

  private:
  double interval;
  double world_elapsed{GetTime()};
  double timer{0.0};
};

struct Timeout {
  Timeout(double length) : length(length) {
    reset();
  }

  void reset();
  bool is_timed_out() const;
  float percentage() const;

  private:
  double length;
  double deadline;
};

struct VectorInt2 {
  int x{};
  int y{};

  VectorInt2() = default;
  VectorInt2(int x, int y) : x(x), y(y) {}

  bool operator==(const VectorInt2 &other) const;
  int square_distance(const VectorInt2 &other) const;

  void debug(const char *s) {
    LOG("%s: <VectorInt2 x:%d y:%d>", s, x, y);
  }
};

struct Removable {
  Removable() = default;

  void mark_removable() {
    is_removable = true;
  }

  constexpr bool removable() const {
    return is_removable;
  }

  private:
  bool is_removable{false};
};

struct Stopwatch {
  Stopwatch() {
    start_time = GetTime();
  }

  double elapsed() const;

  private:
  double start_time;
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

template<typename T>
  requires std::derived_from<T, Removable>
void remove_removable(std::vector<T> &items) {
  std::erase_if(items, [](const auto &e) { return e.removable(); });
}
