#include "settings_controls.h"
#include <cstring>
namespace settings_controls {
lv_obj_t* text(lv_obj_t* parent, const char* value, int x, int y,
               const lv_font_t* font) {
  lv_obj_t* item = lv_label_create(parent);
  lv_label_set_text(item, value);
  lv_obj_set_style_text_font(item, font, 0);
  lv_obj_set_style_text_color(item, lv_color_hex(0xF4F7F8), 0);
  lv_obj_set_pos(item, x, y);
  lv_obj_set_clickable(item, false);
  return item;
}
lv_obj_t* surface(lv_obj_t* parent, int x, int y, int width, int height) {
  lv_obj_t* item = lv_obj_create(parent);
  lv_obj_set_pos(item, x, y);
  lv_obj_set_size(item, width, height);
  lv_obj_set_style_bg_color(item, lv_color_hex(0x0B0F11), 0);
  lv_obj_set_style_bg_opa(item, LV_OPA_COVER, 0);
  lv_obj_set_style_border_width(item, 0, 0);
  lv_obj_set_style_radius(item, 5, 0);
  lv_obj_set_style_pad_all(item, 0, 0);
  lv_obj_set_scrollable(item, false);
  lv_obj_set_clickable(item, false);
  return item;
}
lv_obj_t* button(lv_obj_t* parent, const char* title, int x, int y,
                 int width, lv_event_cb_t callback, intptr_t id) {
  lv_obj_t* item = surface(parent, x, y, width, 40);
  lv_obj_set_clickable(item, true);
  lv_obj_set_ext_click_area(item, 2);
  lv_obj_add_event_cb(item, callback, LV_EVENT_CLICKED, reinterpret_cast<void*>(id));
  lv_obj_t* label = text(item, title, 0, 0);
  lv_obj_center(label);
  lv_obj_set_style_bg_color(item, lv_color_hex(0x354149), LV_STATE_PRESSED);
  lv_obj_set_style_opa(item, LV_OPA_40, LV_STATE_DISABLED);
  selected(item, false, 0xFFFFFF);
  return item;
}
void selected(lv_obj_t* button, bool active, uint32_t accent) {
  lv_obj_set_style_bg_color(button, lv_color_hex(active ? accent : 0x10171B), 0);
  lv_obj_set_style_border_width(button, 1, 0);
  lv_obj_set_style_border_color(button, lv_color_hex(active ? accent : 0x354149), 0);
  lv_obj_set_style_text_color(lv_obj_get_child(button, 0),
      lv_color_hex(active ? 0x050708 : 0xF4F7F8), 0);
}
void caption(lv_obj_t* button, const char* title) {
  lv_obj_t* label = lv_obj_get_child(button, 0);
  if (strcmp(lv_label_get_text(label), title) != 0) {
    lv_label_set_text(label, title);
    lv_obj_center(label);
  }
}
}  // namespace settings_controls
