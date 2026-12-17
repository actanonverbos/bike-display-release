#pragma once

#include <Arduino.h>

namespace st7796_panel {
bool begin();
void waitForTransfer();
void drawPixels(int16_t x, int16_t y, int16_t width, int16_t height,
                const uint16_t* pixels);
}  // namespace st7796_panel
