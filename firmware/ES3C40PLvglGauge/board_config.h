#pragma once

#include <Arduino.h>

namespace board {
constexpr int8_t kLcdCs = 10;
constexpr int8_t kLcdDc = 46;
constexpr int8_t kLcdSck = 12;
constexpr int8_t kLcdMosi = 11;
constexpr int8_t kLcdMiso = 13;
constexpr int8_t kBacklight = 45;
constexpr int8_t kTouchSda = 16;
constexpr int8_t kTouchScl = 15;
constexpr int8_t kTouchReset = 18;
constexpr int8_t kTouchInterrupt = 17;
constexpr uint8_t kTouchAddress = 0x38;
constexpr uint16_t kWidth = 480;
constexpr uint16_t kHeight = 320;
constexpr uint32_t kLcdClockHz = 40000000;
}  // namespace board
