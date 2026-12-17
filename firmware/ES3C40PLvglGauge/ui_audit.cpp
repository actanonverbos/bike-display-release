#include "ui_audit.h"
#include <Arduino.h>
#include <lvgl.h>
#include <algorithm>

namespace ui_audit {
namespace {
void quoted(const char* text) {
  Serial.write('"');
  while (*text) {
    if (*text == '"' || *text == '\\') Serial.write('\\');
    if (*text == '\n') Serial.print("\\n");
    else Serial.write(*text);
    ++text;
  }
  Serial.write('"');
}

void walk(lv_obj_t* object) {
  if (!lv_obj_is_visible(object)) return;
  if (lv_obj_check_type(object, &lv_label_class)) {
    const char* text = lv_label_get_text(object);
    lv_point_t size;
    lv_text_get_size(&size, text, lv_obj_get_style_text_font(object, LV_PART_MAIN),
                    lv_obj_get_style_text_letter_space(object, LV_PART_MAIN),
                    lv_obj_get_style_text_line_space(object, LV_PART_MAIN), 32767, LV_TEXT_FLAG_NONE);
    lv_area_t box;
    lv_obj_get_content_coords(object, &box);
    const int width = box.x2 - box.x1 + 1;
    int x = box.x1;
    const auto align = lv_obj_get_style_text_align(object, LV_PART_MAIN);
    if (align == LV_TEXT_ALIGN_CENTER) x += (width - size.x) / 2;
    else if (align == LV_TEXT_ALIGN_RIGHT) x += width - size.x;
    lv_area_t clip = {0, 0, 479, 319};
    for (auto* parent = object; parent; parent = lv_obj_get_parent(parent)) {
      if (parent != object && lv_obj_is_overflow_visible(parent)) continue;
      lv_area_t bounds;
      lv_obj_get_coords(parent, &bounds);
      clip.x1 = std::max(clip.x1, bounds.x1); clip.y1 = std::max(clip.y1, bounds.y1);
      clip.x2 = std::min(clip.x2, bounds.x2); clip.y2 = std::min(clip.y2, bounds.y2);
    }
    const bool clipped = size.x > width || x < clip.x1 || box.y1 < clip.y1 ||
        x + size.x - 1 > clip.x2 || box.y1 + size.y - 1 > clip.y2;
    Serial.print("UI_AUDIT {\"text\":"); quoted(text);
    Serial.printf(",\"x\":%d,\"y\":%d,\"w\":%ld,\"h\":%ld,\"clip\":%s}\n",
                  x, int(box.y1), long(size.x), long(size.y), clipped ? "true" : "false");
  }
  for (uint32_t i = 0; i < lv_obj_get_child_count(object); ++i)
    walk(lv_obj_get_child(object, i));
}
}  // namespace

void report() {
  auto* screen = lv_screen_active();
  lv_obj_update_layout(screen);
  // A full-screen opaque picker occludes the settings page beneath it.
  auto* top = lv_obj_get_child(screen, -1);
  if (top && lv_obj_is_visible(top) && lv_obj_get_width(top) == 480 &&
      lv_obj_get_height(top) == 320 && lv_obj_get_style_bg_opa(top, LV_PART_MAIN) == LV_OPA_COVER)
    walk(top);
  else walk(screen);
}
}  // namespace ui_audit
