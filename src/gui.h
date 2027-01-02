#pragma once

#include "raylib.h"

struct GuiStyle {
  float thickness{2.f};
  float padding{8.f};

  Color line_color{GRAY};
  Color background_color{RAYWHITE};
  Color font_color{RAYWHITE};
  Color button_hover_color{DARKBLUE};
  Color button_press_color{BLUE};
};

inline GuiStyle gui_style{};

void draw_text_hcenter(int font_size, const char *text, Color color, int y);
void draw_stepper(Rectangle frame, int *p_value, int min_value, int max_value, Font font, const char *label);
void draw_slider(Rectangle frame, int *p_value, int min_value, int max_value, Font font, const char *label);
