#pragma once

#include <Arduino.h>
#include "design_options.h"
#include "design_catalog.h"

namespace gauge_ui {
using Theme = design_options::Theme;
using Colour = design_options::Colour;
using Layout = design_catalog::Layout;

struct State {
  uint16_t rpm = 1200;
  uint16_t rpmMax = 9000;
  uint8_t speed = 0;
  uint8_t coolant = 86;
  uint16_t voltageTenths = 142;
  uint8_t throttle = 4;
  uint8_t brightness = 85;
  uint8_t backgroundIntensity = 12;
  bool demo = true;
  bool backgroundEnabled = true;
  bool smoothTransitions = false;
  bool fastDemo = false;
  Theme theme = Theme::Amber;
  Layout layout = Layout::Performance;
  design_catalog::Pattern pattern = design_catalog::Pattern::Matrix;
  Colour warningColour = Colour::Automatic;
  Colour animationColour = Colour::Automatic;
  Colour logoColour = Colour::Green;
};

void begin();
void tick();
State& state();
void showDashboard();
void showSettings();
void showStartupSettings();
void setRpm(uint16_t rpm);
void setRpmMax(uint16_t maximum);
void setSpeed(uint8_t speed);
void setDemo(bool enabled);
void setTheme(Theme theme);
void setLayout(Layout layout);
void setPattern(design_catalog::Pattern pattern);
void setBrightness(uint8_t percent);
void setBackgroundEnabled(bool enabled);
void setBackgroundIntensity(uint8_t percent);
void setSmoothTransitions(bool enabled);
void setFastDemo(bool enabled);
void setDesignColour(design_options::Target target, Colour colour);
void preferencesChanged(bool appearance = false, bool background = false);
void replayStartup();
void holdStartup();
const char* pageName();
const char* themeName();
}  // namespace gauge_ui
