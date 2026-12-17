#pragma once

#include <Arduino.h>
#include <lvgl.h>
#include "gauge_ui.h"

namespace settings_ui {
void begin();
void tick(uint32_t now);
void sync(const gauge_ui::State& state);
void selectStartupTab();
lv_obj_t* screen();
}  // namespace settings_ui
