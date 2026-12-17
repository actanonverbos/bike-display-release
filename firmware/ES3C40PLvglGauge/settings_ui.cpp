#include "settings_ui.h"
#include "matrix_field.h"
#include "settings_controls.h"
#include "rpm_scale.h"

namespace settings_ui {
namespace {
using namespace settings_controls;
using gauge_ui::State;
enum Choice : uint8_t { Theme, Warning, Animation, Logo, Visibility, Layout, Pattern };
lv_obj_t* root;
lv_obj_t* panels[4];
lv_obj_t* tabs[4];
lv_obj_t* choices[7];
lv_obj_t* speeds[2];
lv_obj_t* rpmMaximum;
lv_obj_t* rpmButtons[2];
lv_obj_t* demoSwitch;
lv_obj_t* backgroundSwitch;
lv_obj_t* sliders[2];
lv_obj_t* sliderValues[2];
lv_obj_t* picker;
lv_obj_t* pickerTitle;
lv_obj_t* pickerOptions[6];
lv_obj_t* pageLabel;
lv_obj_t* previousPage;
lv_obj_t* nextPage;
matrix_field::Field matrix;
State previous;
bool valid=false;
uint8_t activeTab=0,pickerPage=0;
Choice picking=Theme;
const char* const themeNames[]={"Rally Amber","Matrix Green","Circuit Lime","Ice Blue","Redline","Mono"};
const char* const colourNames[]={"Match theme","Red","Amber","Pink","Blue","Green","White"};
const char* const visibilityNames[]={"Subtle 12%","Balanced 25%","Bold 40%"};
const char* const titles[]={"DASHBOARD COLOUR","HIGH RPM COLOUR","ANIMATION PALETTE","LOGO COLOUR",
                          "VISIBILITY","LAYOUT","PATTERN"};
uint32_t accent() { return design_options::accent(gauge_ui::state().theme); }
void hidePicker(lv_event_t*) { lv_obj_set_hidden(picker,true); }
void styleTab(uint8_t index,bool active) {
  selected(tabs[index],false,accent());
  lv_obj_set_style_bg_color(tabs[index],lv_color_hex(active?0x172126:0x090E11),0);
  lv_obj_set_style_border_width(tabs[index],active?2:1,0);
  lv_obj_set_style_border_color(tabs[index],lv_color_hex(active?accent():0x2A373E),0);
  lv_obj_set_style_text_color(lv_obj_get_child(tabs[index],0),
      lv_color_hex(active?accent():0xB7C1C8),0);
}
void showTab(uint8_t tab) {
  activeTab=tab;
  for(uint8_t i=0;i<4;++i) {
    lv_obj_set_hidden(panels[i],i!=tab);
    styleTab(i,i==tab);
  }
}
void tabEvent(lv_event_t* e) { showTab(reinterpret_cast<intptr_t>(lv_event_get_user_data(e))); }
void backEvent(lv_event_t*) { gauge_ui::showDashboard(); }
void replayEvent(lv_event_t*) { gauge_ui::replayStartup(); }
void holdStartupEvent(lv_event_t*) { gauge_ui::holdStartup(); }
void toggleEvent(lv_event_t* e) {
  const bool on=lv_obj_has_state(lv_event_get_target_obj(e),LV_STATE_CHECKED);
  if(lv_event_get_target_obj(e)==demoSwitch)gauge_ui::setDemo(on);
  else gauge_ui::setBackgroundEnabled(on);
}
void sliderEvent(lv_event_t* e) {
  const uint8_t value=lv_slider_get_value(lv_event_get_target_obj(e));
  if(lv_event_get_target_obj(e)==sliders[0])gauge_ui::setBrightness(value);
  else gauge_ui::setBackgroundIntensity(value);
}
void rpmEvent(lv_event_t* e) {
  const int direction=lv_event_get_user_data(e)?1:-1;
  gauge_ui::setRpmMax(gauge_ui::state().rpmMax+direction*rpm_scale::kStep);
}
void speedEvent(lv_event_t* e) { gauge_ui::setFastDemo(lv_event_get_user_data(e)!=nullptr); }
uint8_t chosen(const State& state,Choice choice) {
  switch(choice) {
    case Theme:return static_cast<uint8_t>(state.theme);
    case Warning:return static_cast<uint8_t>(state.warningColour);
    case Animation:return static_cast<uint8_t>(state.animationColour);
    case Logo:return static_cast<uint8_t>(state.logoColour);
    case Layout:return static_cast<uint8_t>(state.layout);
    case Pattern:return static_cast<uint8_t>(state.pattern);
    case Visibility:return state.backgroundIntensity==12?0:state.backgroundIntensity==25?1
        :state.backgroundIntensity==40?2:255;
  }
  return 0;
}
uint8_t choiceCount() {
  return picking==Theme?6:picking==Visibility?3:picking==Layout?design_catalog::kLayoutCount
      :picking==Pattern?design_catalog::kPatternCount:7;
}
const char* optionName(Choice choice,uint8_t value) {
  if(choice==Theme)return themeNames[value];
  if(choice==Visibility)return value<3?visibilityNames[value]:"Custom";
  if(choice==Layout)return design_catalog::layoutName(static_cast<design_catalog::Layout>(value));
  if(choice==Pattern)return design_catalog::patternName(static_cast<design_catalog::Pattern>(value));
  if(choice==Animation && value==0)return "Original";
  return colourNames[value];
}
void refreshPicker() {
  const uint8_t count=choiceCount();
  lv_label_set_text(pickerTitle,titles[picking]);
  for(uint8_t i=0;i<6;++i) {
    const uint8_t value=pickerPage*6+i;
    if(value>=count)lv_obj_set_hidden(pickerOptions[i],true);
    else {
      lv_obj_set_hidden(pickerOptions[i],false);
      caption(pickerOptions[i],optionName(picking,value));
      selected(pickerOptions[i],value==chosen(gauge_ui::state(),picking),accent());
    }
  }
  char label[16];snprintf(label,sizeof(label),"%u / %u",pickerPage+1,(count+5)/6);
  lv_label_set_text(pageLabel,label);
  if(pickerPage==0)lv_obj_add_state(previousPage,LV_STATE_DISABLED);
  else lv_obj_remove_state(previousPage,LV_STATE_DISABLED);
  if((pickerPage+1)*6>=count)lv_obj_add_state(nextPage,LV_STATE_DISABLED);
  else lv_obj_remove_state(nextPage,LV_STATE_DISABLED);
}
void pageEvent(lv_event_t* e) {
  const bool forward=lv_event_get_user_data(e)!=nullptr;
  if(forward && (pickerPage+1)*6<choiceCount())++pickerPage;
  else if(!forward && pickerPage)--pickerPage;
  refreshPicker();
}
void applyChoice(lv_event_t* e) {
  const uint8_t value=pickerPage*6+reinterpret_cast<intptr_t>(lv_event_get_user_data(e));
  if(value>=choiceCount())return;
  hidePicker(nullptr);
  if(picking==Theme)gauge_ui::setTheme(static_cast<gauge_ui::Theme>(value));
  else if(picking==Layout)gauge_ui::setLayout(static_cast<gauge_ui::Layout>(value));
  else if(picking==Pattern)gauge_ui::setPattern(static_cast<design_catalog::Pattern>(value));
  else if(picking==Visibility) {
    static const uint8_t levels[]={12,25,40};gauge_ui::setBackgroundIntensity(levels[value]);
  } else gauge_ui::setDesignColour(static_cast<design_options::Target>(picking-1),static_cast<gauge_ui::Colour>(value));
}
void openChoice(lv_event_t* e) {
  picking=static_cast<Choice>(reinterpret_cast<intptr_t>(lv_event_get_user_data(e)));
  const uint8_t value=chosen(gauge_ui::state(),picking);
  pickerPage=value<choiceCount()?value/6:0;
  refreshPicker();lv_obj_set_hidden(picker,false);
}
lv_obj_t* row(lv_obj_t* parent,int y,const char* title) {
  auto* item=surface(parent,12,y,456,44);
  lv_obj_set_style_bg_color(item,lv_color_hex(0x080D10),0);
  lv_obj_set_style_border_width(item,1,0);
  lv_obj_set_style_border_color(item,lv_color_hex(0x1F2B31),0);
  auto* label=text(item,title,14,13);
  lv_obj_set_style_text_color(label,lv_color_hex(0xC6D0D5),0);
  return item;
}
void choiceRow(lv_obj_t* parent,int y,Choice choice) {
  auto* item=row(parent,y,titles[choice]);
  choices[choice]=button(item,"",244,2,200,openChoice,choice);
}
void toggleRow(lv_obj_t* parent,int y,const char* title,lv_obj_t*& control) {
  auto* item=row(parent,y,title);control=lv_switch_create(item);
  lv_obj_set_pos(control,382,8);lv_obj_set_size(control,58,28);lv_obj_set_ext_click_area(control,6);
  lv_obj_set_style_anim_duration(control,0,0);
  lv_obj_add_event_cb(control,toggleEvent,LV_EVENT_VALUE_CHANGED,nullptr);
}
void sliderRow(lv_obj_t* parent,int y,const char* title,uint8_t index) {
  auto* item=row(parent,y,title);sliders[index]=lv_slider_create(item);
  lv_obj_set_pos(sliders[index],211,17);lv_obj_set_size(sliders[index],164,10);
  lv_obj_set_ext_click_area(sliders[index],15);lv_slider_set_range(sliders[index],index==0?5:0,100);
  lv_obj_add_event_cb(sliders[index],sliderEvent,LV_EVENT_VALUE_CHANGED,nullptr);
  sliderValues[index]=text(item,"",389,13);lv_obj_set_width(sliderValues[index],50);
  lv_obj_set_style_text_align(sliderValues[index],LV_TEXT_ALIGN_RIGHT,0);
}
void syncSwitch(lv_obj_t* item,bool on) {
  if(on)lv_obj_add_state(item,LV_STATE_CHECKED);else lv_obj_remove_state(item,LV_STATE_CHECKED);
  lv_obj_set_style_bg_color(item,lv_color_hex(0x273036),LV_PART_MAIN);
  lv_obj_set_style_bg_color(item,lv_color_hex(accent()),
      static_cast<lv_style_selector_t>(LV_PART_INDICATOR) |
      static_cast<lv_style_selector_t>(LV_STATE_CHECKED));
  lv_obj_set_style_bg_color(item,lv_color_hex(0xF4F7F8),LV_PART_KNOB);
}
}
void begin() {
  root=surface(nullptr,0,0,480,320);lv_obj_set_style_bg_color(root,lv_color_black(),0);
  lv_obj_set_style_radius(root,0,0);matrix_field::create(matrix,root,0);
  button(root,LV_SYMBOL_LEFT " BACK",12,4,88,backEvent);
  auto* eyebrow=text(root,"NOVA",0,3);
  lv_obj_set_width(eyebrow,480);lv_obj_set_style_text_align(eyebrow,LV_TEXT_ALIGN_CENTER,0);
  lv_obj_set_style_text_color(eyebrow,lv_color_hex(accent()),0);
  lv_obj_set_style_text_letter_space(eyebrow,2,0);
  auto* title=text(root,"SETTINGS",0,19,&lv_font_montserrat_20);
  lv_obj_set_width(title,480);lv_obj_set_style_text_align(title,LV_TEXT_ALIGN_CENTER,0);
  const char* names[]={"DISPLAY","BACKGROUND","STARTUP","DEMO"};
  for(uint8_t i=0;i<4;++i) {
    tabs[i]=button(root,names[i],8+i*118,48,112,tabEvent,i);
    panels[i]=surface(root,0,90,480,230);lv_obj_set_style_bg_opa(panels[i],LV_OPA_TRANSP,0);
  }
  choiceRow(panels[0],0,Layout);choiceRow(panels[0],46,Theme);
  choiceRow(panels[0],92,Warning);sliderRow(panels[0],138,"BRIGHTNESS",0);
  auto* rpmRow=row(panels[0],184,"RPM SCALE MAX");
  rpmButtons[0]=button(rpmRow,"-",244,2,48,rpmEvent,0);
  rpmButtons[1]=button(rpmRow,"+",396,2,48,rpmEvent,1);
  rpmMaximum=text(rpmRow,"",298,13);lv_obj_set_width(rpmMaximum,92);
  lv_obj_set_style_text_align(rpmMaximum,LV_TEXT_ALIGN_CENTER,0);
  choiceRow(panels[1],0,Pattern);choiceRow(panels[1],46,Animation);
  toggleRow(panels[1],92,"KEEP BACKGROUND",backgroundSwitch);
  choiceRow(panels[1],138,Visibility);sliderRow(panels[1],184,"BACKGROUND LEVEL",1);
  choiceRow(panels[2],0,Logo);
  button(panels[2],"REPLAY STARTUP",12,56,456,replayEvent);
  button(panels[2],"HOLD STARTUP",12,104,456,holdStartupEvent);
  text(panels[2],"MOVING BACKGROUND  /  STATIC NOVA MARK",24,163);
  text(panels[2],"HELD STARTUP: TAP TO RETURN HERE",24,192);
  toggleRow(panels[3],0,"DEMO LOOP",demoSwitch);
  auto* speed=row(panels[3],46,"SWEEP SPEED");
  speeds[0]=button(speed,"NORMAL",244,2,96,speedEvent,0);
  speeds[1]=button(speed,"FAST",348,2,96,speedEvent,1);
  button(panels[3],"REPLAY STARTUP",12,102,456,replayEvent);
  text(panels[3],"INSTANT PAGE CHANGES  /  NO FADES",24,165);
  text(panels[3],"SETTINGS SAVE AUTOMATICALLY",24,194);
  picker=surface(root,0,0,480,320);lv_obj_set_style_radius(picker,0,0);
  lv_obj_set_clickable(picker,true);pickerTitle=text(picker,"",18,16,&lv_font_montserrat_20);
  button(picker,"CLOSE",380,6,88,hidePicker);
  for(uint8_t i=0;i<6;++i)pickerOptions[i]=button(picker,"",12+(i%2)*232,62+(i/2)*54,224,applyChoice,i);
  previousPage=button(picker,"PREVIOUS",12,258,120,pageEvent,0);
  nextPage=button(picker,"NEXT",348,258,120,pageEvent,1);
  pageLabel=text(picker,"",155,271);lv_obj_set_width(pageLabel,170);
  lv_obj_set_style_text_align(pageLabel,LV_TEXT_ALIGN_CENTER,0);
  hidePicker(nullptr);showTab(0);
}
void tick(uint32_t now) {
  if(lv_obj_is_hidden(picker))matrix_field::tick(matrix,now);
}
void sync(const State& state) {
  if(!valid || state.rpmMax!=previous.rpmMax) {
    char value[8];snprintf(value,sizeof(value),"%u",state.rpmMax);
    lv_label_set_text(rpmMaximum,value);
    const bool atEnd[]={state.rpmMax==rpm_scale::kMinimum,state.rpmMax==rpm_scale::kMaximum};
    for(uint8_t i=0;i<2;++i) {
      if(atEnd[i])lv_obj_add_state(rpmButtons[i],LV_STATE_DISABLED);
      else lv_obj_remove_state(rpmButtons[i],LV_STATE_DISABLED);
    }
  }
  const bool themeChanged=!valid || state.theme!=previous.theme;
  for(uint8_t i=0;i<7;++i)caption(choices[i],optionName(static_cast<Choice>(i),chosen(state,static_cast<Choice>(i))));
  if(themeChanged) {
    for(uint8_t i=0;i<4;++i)styleTab(i,i==activeTab);
    for(auto* slider:sliders) {
      lv_obj_set_style_bg_color(slider,lv_color_hex(0x273036),LV_PART_MAIN);
      lv_obj_set_style_bg_color(slider,lv_color_hex(accent()),LV_PART_INDICATOR);
      lv_obj_set_style_bg_color(slider,lv_color_hex(0xF4F7F8),LV_PART_KNOB);
    }
  }
  if(themeChanged || state.fastDemo!=previous.fastDemo) {
    selected(speeds[0],!state.fastDemo,accent());selected(speeds[1],state.fastDemo,accent());
  }
  if(themeChanged || state.demo!=previous.demo)syncSwitch(demoSwitch,state.demo);
  if(themeChanged || state.backgroundEnabled!=previous.backgroundEnabled)syncSwitch(backgroundSwitch,state.backgroundEnabled);
  const uint8_t levels[]={state.brightness,state.backgroundIntensity};
  const uint8_t oldLevels[]={previous.brightness,previous.backgroundIntensity};
  for(uint8_t i=0;i<2;++i) {
    if(valid && levels[i]==oldLevels[i])continue;
    lv_slider_set_value(sliders[i],levels[i],LV_ANIM_OFF);
    char value[8];snprintf(value,sizeof(value),"%u%%",levels[i]);lv_label_set_text(sliderValues[i],value);
  }
  matrix_field::setOpacity(matrix,state.backgroundEnabled?design_options::backgroundOpacity(state.backgroundIntensity):0);
  matrix_field::setColour(matrix,design_options::colour(state.animationColour,0));
  previous=state;valid=true;
}
lv_obj_t* screen() { return root; }
void selectStartupTab() { hidePicker(nullptr);showTab(2); }
}  // namespace settings_ui
