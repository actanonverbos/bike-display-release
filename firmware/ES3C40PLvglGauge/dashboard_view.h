#pragma once
#include <lvgl.h>
#include "gauge_ui.h"
namespace dashboard_view {
void begin(lv_obj_t* screen);
void refresh();
void record(uint32_t now);
}
