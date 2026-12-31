#pragma once

#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <memory>

#include "asset_manager.h"
#include "raylib.h"

struct GameContext;
struct Snake;

#define LOG(...) log("\x1b[90mINFO\x1b[0m", __FILE__, __LINE__, __VA_ARGS__)
#define PANIC(...) log_and_panic(__FILE__, __LINE__, __VA_ARGS__)

constexpr Color COLOR_UI_BACKGROUND{RAYWHITE};
constexpr Color COLOR_UI_DARK{DARKBLUE};
constexpr Color COLOR_UI_TEXT{RAYWHITE};
constexpr Color COLOR_PUSHBOX{DARKGREEN};
constexpr Color COLOR_PUSHBOX_CONTRAST{WHITE};
constexpr Color COLOR_CONSUMABLE_INC{RED};
constexpr Color COLOR_CONSUMABLE_DEC{BLUE};
constexpr Color COLOR_CONSUMABLE_AMMO{VIOLET};
constexpr Color COLOR_OBSTACLE{BLACK};
constexpr Color COLOR_SNAKE{MAROON};
constexpr Color COLOR_BULLET{PINK};
constexpr Color COLOR_PORTAL{DARKBROWN};
constexpr Color COLOR_PORTAL_CONTRAST{BEIGE};
constexpr Color COLOR_GAME_TITLE_VICTORY{ORANGE};
constexpr Color COLOR_GAME_TITLE_DEATH{BLACK};
constexpr Color COLOR_GHOST{YELLOW};

constexpr int RAND_FINDER_MAX_TRY{16};

constexpr int DIR_NORTH{0};
constexpr int DIR_EAST{1};
constexpr int DIR_SOUTH{2};
constexpr int DIR_WEST{3};

constexpr int DIRS[4] = {DIR_NORTH, DIR_EAST, DIR_SOUTH, DIR_WEST};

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
    reset();
  }

  double elapsed() const;
  void reset() { start_time = GetTime(); }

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

template<typename T>
  requires std::derived_from<T, Removable>
void remove_removable_sptr(std::vector<std::shared_ptr<T>> &items) {
  std::erase_if(items, [](const auto &e) { return e->removable(); });
}

void draw_text_hcenter(int font_size, const char *text, Color color, int y);

struct AlignHelper {
  AlignHelper(Vector2 pos, float horizontal_padding = 8.f) : pos(pos), horizontal_padding(horizontal_padding) {}

  AlignHelper(const AlignHelper &) = delete;
  AlignHelper &operator=(const AlignHelper &) = delete;

  AlignHelper(AlignHelper &&) = delete;
  AlignHelper &operator=(AlignHelper &&) = delete;

  AlignHelper &draw_text(const char *text, int font_size, Color color);
  AlignHelper &move(Vector2 offset);
  AlignHelper &draw_texture(AssetImage image_id, Color color = WHITE);

  private:
  Vector2 pos;
  float horizontal_padding;
};

int freeway_length(const GameContext &ctx, VectorInt2 coord, int dir);
