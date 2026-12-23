#include "pushbox.h"

#include "asset_manager.h"
#include "raylib.h"
#include "snake.h"
#include "util.h"

constexpr int PUSHBOX_MARK_FONT_SIZE{20};

void PushBox::update(GameContext &) {
}

void PushBox::draw(const GameContext &ctx) const {
  int unit_size = ctx.setup.unit_size;

  Rectangle rec{static_cast<float>(box_coord.x) * unit_size, static_cast<float>(box_coord.y) * unit_size, static_cast<float>(unit_size), static_cast<float>(unit_size)};
  DrawRectangleRec(rec, COLOR_PUSHBOX);

  const char *mark_text = TextFormat("%c", mark);
  int mark_width = MeasureText(mark_text, PUSHBOX_MARK_FONT_SIZE);
  DrawText(mark_text, rec.x + (unit_size - mark_width) / 2, rec.y + (unit_size - PUSHBOX_MARK_FONT_SIZE) / 2, PUSHBOX_MARK_FONT_SIZE, COLOR_PUSHBOX_CONTRAST);

  if (!is_solved()) {
    DrawTextureRec(asset_manager.image(AssetImage::Move), rec, {rec.x, rec.y}, COLOR_PUSHBOX_CONTRAST);

    rec = Rectangle{static_cast<float>(target_coord.x) * unit_size, static_cast<float>(target_coord.y) * unit_size, static_cast<float>(unit_size), static_cast<float>(unit_size)};
    DrawRectangleRec(rec, COLOR_PUSHBOX_CONTRAST);
    DrawRectangleLinesEx(rec, 4.f, COLOR_PUSHBOX);

    mark_width = MeasureText(mark_text, PUSHBOX_MARK_FONT_SIZE);
    DrawText(mark_text, rec.x + (unit_size - mark_width) / 2, rec.y + (unit_size - PUSHBOX_MARK_FONT_SIZE) / 2, PUSHBOX_MARK_FONT_SIZE, COLOR_PUSHBOX);
  }
}
