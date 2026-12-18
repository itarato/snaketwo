#include "pushbox.h"

#include "raylib.h"
#include "snake.h"
#include "util.h"

constexpr int PUSHBOX_MARK_FONT_SIZE{20};

void PushBox::update(GameContext &ctx) {
}

void PushBox::draw(const GameContext &ctx) const {
  int unit_size = ctx.setup.unit_size;
  Rectangle rec{static_cast<float>(box_coord.x) * unit_size, static_cast<float>(box_coord.y) * unit_size, static_cast<float>(unit_size), static_cast<float>(unit_size)};

  DrawRectangleLinesEx(rec, 4.f, COLOR_HERBERT);
  DrawRectangleRec(rec, Fade(COLOR_HERBERT, 0.2f));

  int mark_width = MeasureText(mark, PUSHBOX_MARK_FONT_SIZE);
  DrawText(mark, rec.x + (unit_size - mark_width) / 2, rec.y + (unit_size - PUSHBOX_MARK_FONT_SIZE) / 2, PUSHBOX_MARK_FONT_SIZE, COLOR_HERBERT);

  if (!is_solved()) {
    rec = Rectangle{static_cast<float>(target_coord.x) * unit_size, static_cast<float>(target_coord.y) * unit_size, static_cast<float>(unit_size), static_cast<float>(unit_size)};
    DrawRectangleLinesEx(rec, 4.f, COLOR_HERBERT);
    DrawRectangleRec(rec, Fade(COLOR_HERBERT, 0.2f));

    mark_width = MeasureText(mark, PUSHBOX_MARK_FONT_SIZE);
    DrawText(mark, rec.x + (unit_size - mark_width) / 2, rec.y + (unit_size - PUSHBOX_MARK_FONT_SIZE) / 2, PUSHBOX_MARK_FONT_SIZE, COLOR_HERBERT);
  }
}
