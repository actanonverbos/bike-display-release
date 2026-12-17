#include "dashboard_view.h"
#include "dashboard_widgets.h"
#include "settings_controls.h"
namespace dashboard_view {
namespace {
lv_obj_t* host;
lv_obj_t* content=nullptr;
gauge_ui::State rendered;
bool valid=false;
void settingsEvent(lv_event_t*) { gauge_ui::showSettings(); }
void build() {
  if(content)lv_obj_delete(content);
  content=lv_obj_create(host);
  lv_obj_remove_style_all(content);lv_obj_set_size(content,480,320);
  lv_obj_set_scrollable(content,false);
  lv_obj_set_clickable(content,false);
  dashboard_widgets::root=content;
  dashboard_widgets::reset();
  using namespace dashboard_widgets;
  box(0,0,320,25,0x05080A,235);
  box(10,10,4,4,accent());
  text(gauge_ui::state().demo?"DEMO":"MANUAL",17,7,62,14,accent());
  text(design_catalog::layoutName(gauge_ui::state().layout),80,7,160,14,0xABB8C0,true);
  rule(0,25,320,1,0x27343A);rule(128,25,64,1,accent());
  // Real icon geometry and a single hit target, including its child strokes.
  lv_obj_t* control=settings_controls::surface(content,428,0,44,32);
  lv_obj_set_style_bg_color(control,lv_color_hex(0x10171B),0);
  lv_obj_set_style_bg_opa(control,LV_OPA_90,0);
  lv_obj_set_style_border_width(control,1,0);
  lv_obj_set_style_border_color(control,lv_color_hex(0x354149),0);
  lv_obj_set_clickable(control,true);lv_obj_set_ext_click_area(control,4);
  lv_obj_add_event_cb(control,settingsEvent,LV_EVENT_CLICKED,nullptr);
  for(int i=0;i<3;++i) {
    auto* line=settings_controls::surface(control,8,8+i*7,25,2);
    lv_obj_set_style_bg_color(line,lv_color_hex(0xF4F7F8),0);
    auto* knob=settings_controls::surface(control,12+(i%2)*10,6+i*7,6,6);
    lv_obj_set_style_bg_color(knob,lv_color_hex(accent()),0);
  }
  dashboard_widgets::build(gauge_ui::state().layout);
}
}
void begin(lv_obj_t* screen) { host=screen;valid=false; }
void refresh() {
  const auto& state=gauge_ui::state();
  if(!valid || state.layout!=rendered.layout || state.theme!=rendered.theme || state.warningColour!=rendered.warningColour || state.rpmMax!=rendered.rpmMax || state.demo!=rendered.demo)build();
  dashboard_widgets::update(millis());rendered=state;valid=true;
}
void record(uint32_t now) { dashboard_widgets::record(now); }
}  // namespace dashboard_view
