#include "util.h"

#include <algorithm>
#include <climits>

#include "asset_manager.h"
#include "game_context.h"
#include "map.h"
#include "raymath.h"
#include "snake.h"

void log_va_list(const char *level, const char *fileName, int lineNo, const char *s, va_list args) {
  printf("[%s][\x1b[93m%s\x1b[39m:\x1b[96m%d\x1b[0m] \x1b[94m", level, fileName, lineNo);
  vprintf(s, args);
  printf("\x1b[0m\n");
}

void log(const char *level, const char *fileName, int lineNo, const char *s, ...) {
  va_list args;
  va_start(args, s);
  log_va_list(level, fileName, lineNo, s, args);
  va_end(args);
}

void log_and_panic(const char *fileName, int lineNo, const char *s, ...) {
  va_list args;
  va_start(args, s);
  log_va_list("\x1b[91mPANIC\x1b[0m", fileName, lineNo, s, args);
  va_end(args);

  exit(EXIT_FAILURE);
}

bool Repeater::update_and_check() {
  timer += GetTime() - world_elapsed;
  world_elapsed = GetTime();

  if (timer >= interval) {
    timer = 0.0;
    return true;
  }

  return false;
}

void Repeater::restart() {
  timer = 0.0;
}

void Repeater::advance(double value) {
  timer += value;
}

void Timeout::reset() {
  deadline = GetTime() + length;
}

bool Timeout::is_timed_out() const {
  return GetTime() >= deadline;
}

float Timeout::percentage() const {
  double current_time = GetTime();
  if (current_time >= deadline) return 1.f;

  return (length - (deadline - current_time)) / length;
}

bool VectorInt2::operator==(const VectorInt2 &other) const {
  return x == other.x && y == other.y;
}

int VectorInt2::square_distance(const VectorInt2 &other) const {
  return std::max(abs(x - other.x), abs(y - other.y));
}

double Stopwatch::elapsed() const {
  return GetTime() - start_time;
}

void draw_text_hcenter(int font_size, const char *text, Color color, int y) {
  auto font = asset_manager.font(font_size);
  Vector2 frame = MeasureTextEx(font, text, font_size, 1.f);
  Vector2 pos{(1.f * GetScreenWidth() - frame.x) / 2.f, 1.f * y};
  DrawTextEx(font, text, pos, font_size, 1.f, color);
}

AlignHelper &AlignHelper::draw_text(const char *text, int font_size, Color color) {
  Font font = asset_manager.font(font_size);
  Vector2 text_frame = MeasureTextEx(font, text, font_size, 1.f);

  DrawTextEx(font, text, pos, font_size, 1.f, color);

  pos.x += text_frame.x + horizontal_padding;

  return *this;
}

// UTILITY END ////////////////////////////////////////////////////////////////

AlignHelper &AlignHelper::move(Vector2 offset) {
  pos = Vector2Add(pos, offset);

  return *this;
}


AlignHelper &AlignHelper::draw_texture(AssetImage image_id, Color color) {
  const Texture2D &texture = asset_manager.image(image_id);
  DrawTextureEx(texture, pos, 0.f, 1.f, color);

  pos.x += texture.width + horizontal_padding;
  return *this;
}

int freeway_length(const GameContext &ctx, VectorInt2 coord, int dir) {
  int length{0};

  while (true) {
    coord.x += DIR_OFFSETS[dir][0];
    coord.y += DIR_OFFSETS[dir][1];

    if (!ctx.map.is_coord_steppable(coord, ctx)) break;

    length++;
  }

  return length;
}
