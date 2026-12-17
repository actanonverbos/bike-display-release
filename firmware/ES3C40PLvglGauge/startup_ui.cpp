#include "startup_ui.h"

#include <Arduino.h>
#include <lvgl.h>

#include "matrix_field.h"
#include "gauge_ui.h"

namespace startup_ui {
namespace {
constexpr uint16_t kDurationMs = 3200;
lv_obj_t* screen;
lv_obj_t* startupMark;
matrix_field::Field matrix;
uint32_t startedAt = 0;
bool held = false;

void tapEvent(lv_event_t*) {
  if (held) gauge_ui::showStartupSettings();
}

void setLogoColour(uint8_t red, uint8_t green, uint8_t blue) {
  const uint32_t colour = (static_cast<uint32_t>(red) << 16) |
                          (static_cast<uint32_t>(green) << 8) | blue;
  lv_obj_set_style_text_color(startupMark, lv_color_hex(colour), 0);
  lv_obj_invalidate(startupMark);
}
}  // namespace

void begin() {
  screen = lv_obj_create(nullptr);
  lv_obj_set_style_bg_color(screen, lv_color_hex(0x000000), 0);
  lv_obj_set_style_border_width(screen, 0, 0);
  lv_obj_set_scrollable(screen, false);
  lv_obj_set_clickable(screen, true);
  lv_obj_add_event_cb(screen, tapEvent, LV_EVENT_CLICKED, nullptr);
  matrix_field::create(matrix, screen, 0);

  startupMark = lv_label_create(screen);
  lv_label_set_text(startupMark, "NOVA");
  lv_obj_set_style_text_font(startupMark, &lv_font_montserrat_48, 0);
  lv_obj_set_style_text_letter_space(startupMark, 8, 0);
  lv_obj_center(startupMark);
  setLogoColour(255, 255, 255);
}

void refresh() {
  matrix_field::setColour(matrix,
      design_options::colour(gauge_ui::state().animationColour, 0));
  matrix_field::setOpacity(matrix, 170);
  const auto& state = gauge_ui::state();
  const uint32_t colour = design_options::colour(state.logoColour,
      design_options::accent(state.theme));
  setLogoColour(colour >> 16, colour >> 8, colour);
}

void show(bool hold) {
  held = hold;
  startedAt = millis();
  refresh();
  matrix_field::sync(matrix, startedAt);
  lv_screen_load(screen);
}

bool tick() {
  const uint32_t now = millis();
  const uint32_t elapsed = now - startedAt;
  matrix_field::tick(matrix, now);
  return !held && elapsed >= kDurationMs;
}
void cancelHold() { held = false; }
bool holding() { return held; }
}  // namespace startup_ui
