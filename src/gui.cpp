#include "gui.h"

#include "asset_manager.h"
#include "raylib.h"
#include "raymath.h"

void draw_text_hcenter(int font_size, const char *text, Color color, int y) {
  auto font = asset_manager.font(font_size);
  Vector2 frame = MeasureTextEx(font, text, font_size, 1.f);
  Vector2 pos{(1.f * GetScreenWidth() - frame.x) / 2.f, 1.f * y};
  DrawTextEx(font, text, pos, font_size, 1.f, color);
}

void draw_stepper(Rectangle frame, int *p_value, int min_value, int max_value, Font font, const char *label) {
  Rectangle frame_lhs_btn{frame.x, frame.y, frame.height, frame.height};
  Rectangle frame_mid{frame.x + frame.height - gui_style.thickness, frame.y, frame.width - frame.height * 2.f + gui_style.thickness * 2.f, frame.height};
  Rectangle frame_rhs_btn{frame.x + frame.width - frame.height, frame.y, frame.height, frame.height};

  if (CheckCollisionPointRec(GetMousePosition(), frame)) {
    float mouse_scroll = GetMouseWheelMove();
    *p_value = Clamp(*p_value - mouse_scroll, min_value, max_value);
  }

  Color lhs_btn_col{BLANK};
  Color rhs_btn_col{BLANK};

  if (CheckCollisionPointRec(GetMousePosition(), frame_lhs_btn)) {
    if (IsMouseButtonPressed(0)) *p_value = Clamp(*p_value - 1, min_value, max_value);
    lhs_btn_col = IsMouseButtonDown(0) ? gui_style.button_press_color : gui_style.button_hover_color;
  }
  if (CheckCollisionPointRec(GetMousePosition(), frame_rhs_btn)) {
    if (IsMouseButtonPressed(0)) *p_value = Clamp(*p_value + 1, min_value, max_value);
    rhs_btn_col = IsMouseButtonDown(0) ? gui_style.button_press_color : gui_style.button_hover_color;
  }

  DrawRectangleRec(frame_lhs_btn, lhs_btn_col);
  DrawRectangleRec(frame_rhs_btn, rhs_btn_col);

  DrawRectangleLinesEx(frame_lhs_btn, gui_style.thickness, gui_style.line_color);
  DrawRectangleLinesEx(frame_mid, gui_style.thickness, gui_style.line_color);
  DrawRectangleLinesEx(frame_rhs_btn, gui_style.thickness, gui_style.line_color);

  Vector2 lhs_txt_frame = MeasureTextEx(font, "<", font.baseSize, 1.f);
  Vector2 rhs_txt_frame = MeasureTextEx(font, ">", font.baseSize, 1.f);

  const char *txt_val = TextFormat("%d", *p_value);
  Vector2 txt_val_frame = MeasureTextEx(font, txt_val, font.baseSize, 1.f);

  DrawTextEx(font, "<", {frame_lhs_btn.x + (frame_lhs_btn.width - lhs_txt_frame.x) / 2.f, frame_lhs_btn.y + (frame_lhs_btn.height - lhs_txt_frame.y) / 2.f}, font.baseSize, 1.f, gui_style.font_color);
  DrawTextEx(font, txt_val, {frame_mid.x + (frame_mid.width - txt_val_frame.x) / 2.f, frame_mid.y + (frame_mid.height - txt_val_frame.y) / 2.f}, font.baseSize, 1.f, gui_style.font_color);
  DrawTextEx(font, ">", {frame_rhs_btn.x + (frame_rhs_btn.width - rhs_txt_frame.x) / 2.f, frame_rhs_btn.y + (frame_rhs_btn.height - rhs_txt_frame.y) / 2.f}, font.baseSize, 1.f, gui_style.font_color);

  Vector2 label_frame = MeasureTextEx(font, label, font.baseSize, 1.f);
  DrawTextEx(font, label, {frame.x - label_frame.x - gui_style.padding, frame.y + (frame.height - label_frame.y) / 2.f}, font.baseSize, 1.f, gui_style.font_color);
}

void draw_slider(Rectangle frame, int *p_value, int min_value, int max_value, Font font, const char *label) {
  static const float slider_rad{gui_style.thickness * 3.f};
  float slider_min_x{frame.x + slider_rad};
  float slider_max_x{frame.x + frame.width - slider_rad};

  Color slider_col{gui_style.line_color};

  DrawLineEx({frame.x, frame.y + frame.height / 2.f}, {frame.x + frame.width, frame.y + frame.height / 2.f}, gui_style.thickness, gui_style.line_color);

  if (CheckCollisionPointRec(GetMousePosition(), frame)) {
    if (IsMouseButtonDown(0)) {
      float percentage = Clamp((GetMousePosition().x - slider_min_x) / (slider_max_x - slider_min_x), 0.f, 1.f);
      *p_value = static_cast<int>(Clamp(min_value + (max_value - min_value) * percentage, min_value, max_value));
    }

    slider_col = IsMouseButtonDown(0) ? gui_style.button_press_color : gui_style.button_hover_color;
  }

  float slider_percentage{(1.f * *p_value - min_value) / (1.f * max_value - min_value)};
  float slider_pos_x{Clamp(slider_min_x + (slider_max_x - slider_min_x) * slider_percentage, slider_min_x, slider_max_x)};

  DrawCircle(slider_pos_x, frame.y + frame.height / 2.f, slider_rad, slider_col);

  const char *value_txt = TextFormat("%d", *p_value);
  Vector2 value_txt_frame = MeasureTextEx(font, value_txt, font.baseSize, 1.f);

  DrawTextEx(font, value_txt, {frame.x + frame.width + gui_style.padding, frame.y + (frame.height - value_txt_frame.y) / 2.f}, font.baseSize, 1.f, gui_style.font_color);

  Vector2 label_frame = MeasureTextEx(font, label, font.baseSize, 1.f);
  DrawTextEx(font, label, {frame.x - label_frame.x - gui_style.padding, frame.y + (frame.height - label_frame.y) / 2.f}, font.baseSize, 1.f, gui_style.font_color);
}
