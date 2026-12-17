#include <lvgl.h>

#include "display_port.h"
#include "gauge_ui.h"
#include "serial_control.h"

namespace {
uint32_t tickSource() { return millis(); }
}

void setup() {
  Serial.begin(115200);
  delay(100);
  const bool displayReady = display_port::begin();

  lv_init();
  lv_tick_set_cb(tickSource);
  display_port::registerWithLvgl();
  gauge_ui::begin();
  serial_control::begin();

  Serial.printf("DISPLAY %s TOUCH %s PSRAM %lu FLASH %lu\n",
                displayReady ? "READY" : "FAILED",
                display_port::touchDetected() ? "READY" : "NOT_FOUND",
                static_cast<unsigned long>(ESP.getPsramSize()),
                static_cast<unsigned long>(ESP.getFlashChipSize()));
}

void loop() {
  serial_control::poll();
  gauge_ui::tick();
  lv_timer_handler();
  delay(5);
}
