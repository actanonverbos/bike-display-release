#include "gauge_ui.h"
#include <lvgl.h>
#include "dashboard_view.h"
#include "display_port.h"
#include "matrix_field.h"
#include "settings_ui.h"
#include "state_store.h"
#include "startup_ui.h"
#include "rpm_scale.h"

namespace gauge_ui {
namespace {
State current;
lv_obj_t* dashboardScreen;
matrix_field::Field dashboardBackground;
bool onSettings=false,startupFinished=false;
uint32_t lastAnimation=0,demoLegStarted=0;
bool demoRising=true;
uint8_t completedSweeps=0;
void resetDemo(uint32_t now) {
  current.rpm=900;current.speed=7;current.throttle=4;
  demoRising=true;demoLegStarted=now;completedSweeps=0;
}
void background() {
  matrix_field::setOpacity(dashboardBackground,current.backgroundEnabled
      ?design_options::backgroundOpacity(current.backgroundIntensity):0);
  matrix_field::setColour(dashboardBackground,design_options::colour(current.animationColour,0));
  matrix_field::sync(dashboardBackground,millis());
}
}
void begin() {
  state_store::begin(current);
  display_port::setBrightness(current.brightness);
  startup_ui::begin();
  dashboardScreen=lv_obj_create(nullptr);
  lv_obj_remove_style_all(dashboardScreen);
  lv_obj_set_style_bg_color(dashboardScreen,lv_color_black(),0);
  lv_obj_set_style_bg_opa(dashboardScreen,LV_OPA_COVER,0);
  lv_obj_set_scrollable(dashboardScreen,false);
  matrix_field::create(dashboardBackground,dashboardScreen,0);
  dashboard_view::begin(dashboardScreen);
  dashboard_view::refresh();
  settings_ui::begin();
  background();settings_ui::sync(current);
  startup_ui::show();
}
void tick() {
  const uint32_t now=millis();
  state_store::tick(current,now);
  if(!startupFinished) {
    if(startup_ui::tick()) {
      startupFinished=true;
      if(current.demo)resetDemo(now);
      showDashboard();
    }
    return;
  }
  if(onSettings)settings_ui::tick(now);
  else matrix_field::tick(dashboardBackground,now);
  if(current.demo && now-lastAnimation>=25) {
    lastAnimation=now;
    const uint16_t duration=current.fastDemo?1400:2200;
    uint32_t elapsed=now-demoLegStarted;
    if(elapsed>=duration) {
      elapsed=duration;
      if(!demoRising && ++completedSweeps>=2 && !onSettings) {
        replayStartup();return;
      }
      demoRising=!demoRising;demoLegStarted=now;
    }
    const uint32_t progress=elapsed*1000/duration;
    const uint32_t eased=static_cast<uint64_t>(progress)*progress*(3000-2*progress)/1000000ULL;
    const uint32_t sweep=(current.rpmMax-900)*eased/1000;
    current.rpm=demoRising?900+sweep:current.rpmMax-sweep;
    if(elapsed==duration)current.rpm=demoRising?900:current.rpmMax;
    current.speed=current.rpm/115;current.throttle=map(current.rpm,900,current.rpmMax,4,100);
  }
  dashboard_view::record(now);
  if(!onSettings)dashboard_view::refresh();
}
State& state() { return current; }
void showDashboard() {
  startup_ui::cancelHold();
  if(!startupFinished && current.demo)resetDemo(millis());
  startupFinished=true;onSettings=false;
  matrix_field::sync(dashboardBackground,millis());
  dashboard_view::refresh();
  lv_screen_load(dashboardScreen);
}
void showSettings() {
  startup_ui::cancelHold();
  if(!startupFinished && current.demo)resetDemo(millis());
  startupFinished=true;onSettings=true;
  settings_ui::sync(current);
  lv_screen_load(settings_ui::screen());
}
void showStartupSettings() {
  showSettings();
  settings_ui::selectStartupTab();
}
void setRpm(uint16_t rpm) {
  current.rpm=rpm;
  if(!onSettings)dashboard_view::refresh();
}
void setRpmMax(uint16_t maximum) {
  if(!rpm_scale::valid(maximum) || current.rpmMax==maximum)return;
  current.rpmMax=maximum;state_store::markDirty();
  if(current.demo)resetDemo(millis());
  preferencesChanged();
}
void setSpeed(uint8_t speed) {
  current.speed=speed;
  if(!onSettings)dashboard_view::refresh();
}
void setDemo(bool enabled) {
  if(current.demo==enabled)return;
  current.demo=enabled;state_store::markDirty();
  if(enabled)resetDemo(millis());
  settings_ui::sync(current);
}
void setFastDemo(bool enabled) {
  if(current.fastDemo==enabled)return;
  // Preserve progress within the current sweep when changing its duration.
  const uint32_t oldDuration=current.fastDemo?1400:2200;
  const uint32_t newDuration=enabled?1400:2200;
  const uint32_t now=millis(),elapsed=min(now-demoLegStarted,oldDuration);
  demoLegStarted=now-elapsed*newDuration/oldDuration;
  current.fastDemo=enabled;state_store::markDirty();settings_ui::sync(current);
}
void preferencesChanged(bool, bool updateBackground) {
  if(updateBackground)background();
  settings_ui::sync(current);
  dashboard_view::refresh();
  if(!startupFinished)startup_ui::refresh();
}
void replayStartup() {
  startupFinished=false;onSettings=false;
  startup_ui::show();
}
void holdStartup() {
  startupFinished=false;onSettings=false;
  startup_ui::show(true);
}
const char* pageName() {
  if(!startupFinished)return "STARTUP";
  return onSettings?"SETTINGS":"DASH";
}
const char* themeName() { return design_options::themeName(current.theme); }
}  // namespace gauge_ui
