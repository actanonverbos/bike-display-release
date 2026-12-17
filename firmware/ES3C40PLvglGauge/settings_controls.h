#pragma once
#include <lvgl.h>
namespace settings_controls {
lv_obj_t* text(lv_obj_t* parent, const char* value, int x, int y,
               const lv_font_t* font = &lv_font_montserrat_14);
lv_obj_t* surface(lv_obj_t* parent, int x, int y, int width, int height);
lv_obj_t* button(lv_obj_t* parent, const char* title, int x, int y,
                 int width, lv_event_cb_t callback, intptr_t id = 0);
void selected(lv_obj_t* button, bool active, uint32_t accent);
void caption(lv_obj_t* button, const char* title);
}  // namespace settings_controls
