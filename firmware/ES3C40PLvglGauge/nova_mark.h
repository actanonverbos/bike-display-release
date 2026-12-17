#pragma once
#include <lvgl.h>

namespace nova_mark {
lv_obj_t* create(lv_obj_t* parent, int x, int y);
void setColour(lv_obj_t* mark, uint32_t rgb);
constexpr int kWidth = 237;
constexpr int kHeight = 54;
}  // namespace nova_mark
