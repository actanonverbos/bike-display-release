#include "display_port.h"

namespace display_port {
namespace { uint8_t brightness = 85; }
bool begin() { return true; }
void registerWithLvgl() {}
void setBrightness(uint8_t percent) { brightness = constrain<uint8_t>(percent, 5, 100); }
bool touchDetected() { return true; }
void lastTouch(int16_t& x, int16_t& y, bool& pressed) { x = y = 0; pressed = false; }
void reportDiagnostics() { Serial.printf("SIM brightness=%u\n", brightness); }
void resetDiagnostics() {}
void captureFrame() {}
void injectTouch(int16_t, int16_t) {}
}
