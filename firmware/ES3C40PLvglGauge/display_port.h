#pragma once

#include <Arduino.h>

namespace display_port {
bool begin();
void registerWithLvgl();
void setBrightness(uint8_t percent);
bool touchDetected();
void lastTouch(int16_t& x, int16_t& y, bool& pressed);
void reportDiagnostics();
void resetDiagnostics();
void captureFrame();
void injectTouch(int16_t x,int16_t y);
}  // namespace display_port
