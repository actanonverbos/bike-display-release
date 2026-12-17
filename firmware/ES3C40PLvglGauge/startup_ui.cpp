#include "startup_ui.h"

#include <Arduino.h>
#include <lvgl.h>

#include "matrix_field.h"
#include "gauge_ui.h"
#include "nova_mark.h"

namespace startup_ui {
namespace {
constexpr uint16_t kDurationMs = 3200;
lv_obj_t* screen;
lv_obj_t* startupMark;
lv_obj_t* accentRule;
lv_obj_t* progress;
lv_obj_t* status;
matrix_field::Field matrix;
uint32_t startedAt = 0;
bool held = false;

void tapEvent(lv_event_t*) {
  if (held) gauge_ui::showStartupSettings();
}

void setLogoColour(uint8_t red, uint8_t green, uint8_t blue) {
  const uint32_t colour = (static_cast<uint32_t>(red) << 16) |
                          (static_cast<uint32_t>(green) << 8) | blue;
  nova_mark::setColour(startupMark,colour);
  lv_obj_set_style_bg_color(accentRule,lv_color_hex(colour),0);
  lv_obj_set_style_bg_color(progress,lv_color_hex(colour),0);
}
lv_obj_t* block(lv_obj_t* parent,int x,int y,int width,int height,uint32_t colour) {
  auto* item=lv_obj_create(parent);lv_obj_remove_style_all(item);
  lv_obj_set_pos(item,x,y);lv_obj_set_size(item,width,height);
  lv_obj_set_style_bg_color(item,lv_color_hex(colour),0);
  lv_obj_set_style_bg_opa(item,LV_OPA_COVER,0);lv_obj_set_clickable(item,false);
  return item;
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

  startupMark=nova_mark::create(screen,121,105);
  accentRule=block(screen,121,175,nova_mark::kWidth,2,0xFFFFFF);
  auto* descriptor=lv_label_create(screen);lv_label_set_text(descriptor,"RIDER DISPLAY");
  lv_obj_set_style_text_font(descriptor,&lv_font_montserrat_14,0);
  lv_obj_set_style_text_color(descriptor,lv_color_hex(0xABB8C0),0);
  lv_obj_set_style_text_letter_space(descriptor,2,0);lv_obj_set_width(descriptor,300);
  lv_obj_set_style_text_align(descriptor,LV_TEXT_ALIGN_CENTER,0);lv_obj_set_pos(descriptor,90,190);
  block(screen,140,246,200,3,0x253038);progress=block(screen,140,246,0,3,0xFFFFFF);
  status=lv_label_create(screen);lv_obj_set_style_text_font(status,&lv_font_montserrat_14,0);
  lv_obj_set_style_text_color(status,lv_color_hex(0xABB8C0),0);lv_obj_set_width(status,300);
  lv_obj_set_style_text_align(status,LV_TEXT_ALIGN_CENTER,0);lv_obj_set_pos(status,90,262);
  setLogoColour(255, 255, 255);
}

void refresh() {
  matrix_field::setColour(matrix,
      design_options::colour(gauge_ui::state().animationColour, 0));
  matrix_field::setOpacity(matrix, 48);
  const auto& state = gauge_ui::state();
  const uint32_t colour = design_options::colour(state.logoColour,
      design_options::accent(state.theme));
  setLogoColour(colour >> 16, colour >> 8, colour);
}

void show(bool hold) {
  held = hold;
  startedAt = millis();
  lv_label_set_text(status,held?"HOLD  /  TAP FOR SETTINGS":"STARTING");
  lv_obj_set_width(progress,held?200:0);
  refresh();
  matrix_field::sync(matrix, startedAt);
  lv_screen_load(screen);
}

bool tick() {
  const uint32_t now = millis();
  const uint32_t elapsed = now - startedAt;
  if(!held)lv_obj_set_width(progress,min<uint32_t>(200,elapsed*200/kDurationMs));
  matrix_field::tick(matrix, now);
  return !held && elapsed >= kDurationMs;
}
void cancelHold() { held = false; }
bool holding() { return held; }
}  // namespace startup_ui
