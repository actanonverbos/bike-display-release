#include "serial_control.h"

#include <Arduino.h>

#include "display_port.h"
#include "gauge_ui.h"
#include "matrix_field.h"
#include "rpm_scale.h"
#include "startup_ui.h"
#include "ui_audit.h"

namespace serial_control {
namespace {
String line;
uint32_t lastState = 0;

void sendState() {
  const gauge_ui::State& state = gauge_ui::state();
  Serial.printf(
      "STATE rpm=%u speed=%u coolant=%u voltage=%u.%u tps=%u demo=%u "
      "theme=%s layout=%s brightness=%u background=%u bg_level=%u "
      "transitions=%u sweep=%s page=%s pattern=%s warning=%s animation=%s logo=%s rpm_max=%u startup_hold=%u\n",
      state.rpm, state.speed, state.coolant, state.voltageTenths / 10,
      state.voltageTenths % 10, state.throttle, state.demo,
      gauge_ui::themeName(),
      design_catalog::layoutId(state.layout),
      state.brightness, state.backgroundEnabled, state.backgroundIntensity,
      state.smoothTransitions, state.fastDemo ? "FAST" : "NORMAL",
      gauge_ui::pageName(), design_catalog::patternId(state.pattern),
      design_options::colourName(state.warningColour),
      design_options::colourName(state.animationColour),
      design_options::colourName(state.logoColour),state.rpmMax,startup_ui::holding());
}

void execute(String command) {
  command.trim();
  command.toUpperCase();
  const int separator = command.indexOf(' ');
  const String name = separator < 0 ? command : command.substring(0, separator);
  const String value = separator < 0 ? "" : command.substring(separator + 1);

  if(name=="RPMMAX") {
    char* end=nullptr;
    const long maximum=strtol(value.c_str(),&end,10);
    if(end==value.c_str() || *end || !rpm_scale::valid(maximum)) {
      Serial.println("ERROR RPMMAX requires 4000..20000 in steps of 500");return;
    }
    gauge_ui::setRpmMax(maximum);
  } else if (name == "RPM") {
    char* end=nullptr;
    const long rpm=strtol(value.c_str(),&end,10);
    if(end==value.c_str() || *end || rpm<0 || rpm>30000) {
      Serial.println("ERROR RPM requires 0..30000");return;
    }
    gauge_ui::setDemo(false);
    gauge_ui::setRpm(rpm);
  } else if (name == "SPEED") {
    gauge_ui::setDemo(false);
    gauge_ui::setSpeed(value.toInt());
  } else if (name == "DEMO") {
    gauge_ui::setDemo(value == "1" || value == "ON");
  } else if (name == "THEME") {
    bool found = false;
    for (uint8_t i=0; i<design_options::kThemeCount; ++i) {
      const auto theme=static_cast<gauge_ui::Theme>(i);
      if (value==design_options::themeName(theme) || (value=="AMBER" && i==0)) {
        gauge_ui::setTheme(theme); found=true; break;
      }
    }
    if (!found) { Serial.println("ERROR invalid theme"); return; }
  } else if (name == "LAYOUT") {
    bool found=false;
    for (uint8_t i=0;i<design_catalog::kLayoutCount;++i) {
      const auto layout=static_cast<gauge_ui::Layout>(i);
      if (value==design_catalog::layoutId(layout) || (value=="TRACK" && i==0) || (value=="STREET" && i==1)) {
        gauge_ui::setLayout(layout);found=true;break;
      }
    }
    if (!found) { Serial.println("ERROR invalid layout"); return; }
  } else if (name == "PATTERN") {
    bool found=false;
    for (uint8_t i=0;i<design_catalog::kPatternCount;++i) {
      const auto pattern=static_cast<design_catalog::Pattern>(i);
      if (value==design_catalog::patternId(pattern)) { gauge_ui::setPattern(pattern);found=true;break; }
    }
    if (!found) { Serial.println("ERROR invalid pattern"); return; }
  } else if (name=="WARNING" || name=="ANIMATION" || name=="LOGO") {
    bool found=false;
    for (uint8_t i=0;i<design_options::kColourCount;++i) {
      const auto colour=static_cast<gauge_ui::Colour>(i);
      if (value==design_options::colourName(colour) || (value=="ORIGINAL" && i==0)) {
        gauge_ui::setDesignColour(name=="WARNING"?design_options::Target::Warning
            :name=="ANIMATION"?design_options::Target::Animation:design_options::Target::Logo,colour);
        found=true;break;
      }
    }
    if (!found) { Serial.println("ERROR invalid colour"); return; }
  } else if (name == "BRIGHTNESS") {
    gauge_ui::setBrightness(value.toInt());
  } else if (name == "BACKGROUND") {
    gauge_ui::setBackgroundEnabled(value == "1" || value == "ON");
  } else if (name == "BGLEVEL") {
    gauge_ui::setBackgroundIntensity(value.toInt());
  } else if (name == "TRANSITIONS") {
    gauge_ui::setSmoothTransitions(value == "1" || value == "ON");
  } else if (name == "SWEEPSPEED") {
    gauge_ui::setFastDemo(value == "FAST");
  } else if (name == "REPLAY") {
    gauge_ui::replayStartup();
  } else if (name == "STARTUP") {
    if (value == "HOLD") gauge_ui::holdStartup();
    else if (value == "EXIT") gauge_ui::showStartupSettings();
    else { Serial.println("ERROR STARTUP requires HOLD or EXIT"); return; }
  } else if (name == "DIAG") {
    display_port::reportDiagnostics();
    matrix_field::reportDiagnostics();
  } else if (name == "UIAUDIT") {
    ui_audit::report();
  } else if (name == "CAPTURE") {
    display_port::captureFrame();
  } else if (name == "TOUCH") {
    int x=0,y=0;
    if(sscanf(value.c_str(),"%d %d",&x,&y)!=2){Serial.println("ERROR TOUCH requires x y");return;}
    display_port::injectTouch(x,y);
  } else if (name == "DIAGRESET") {
    display_port::resetDiagnostics();
    matrix_field::resetDiagnostics();
  } else if (name == "PAGE") {
    if (value == "SETTINGS") gauge_ui::showSettings();
    else gauge_ui::showDashboard();
  } else if (name == "HELP") {
    Serial.println("COMMANDS RPM RPMMAX SPEED DEMO THEME LAYOUT BRIGHTNESS BACKGROUND "
                   "BGLEVEL PATTERN WARNING ANIMATION LOGO SWEEPSPEED REPLAY STARTUP DIAG DIAGRESET PAGE STATUS");
  } else if (name != "STATUS") {
    Serial.println("ERROR unknown command; send HELP");
    return;
  }
  sendState();
}
}  // namespace

void begin() {
  line.reserve(80);
  Serial.println("READY ES3C40P LVGL 9.6");
  Serial.println("COMMANDS RPM RPMMAX SPEED DEMO THEME LAYOUT BRIGHTNESS BACKGROUND "
                 "BGLEVEL PATTERN WARNING ANIMATION LOGO SWEEPSPEED REPLAY STARTUP DIAG DIAGRESET PAGE STATUS");
}

void poll() {
  while (Serial.available()) {
    const char character = Serial.read();
    if (character == '\n' || character == '\r') {
      if (!line.isEmpty()) execute(line);
      line = "";
    } else if (line.length() < 79) {
      line += character;
    }
  }
  if (millis() - lastState > 500) {
    lastState = millis();
    sendState();
  }
}
}  // namespace serial_control
