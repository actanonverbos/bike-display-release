#include "dashboard_widgets.h"
#include "design_digits.h"
#include "rev_block_alpha.h"
#include "rpm_scale.h"
#include <cmath>
#include <algorithm>
#include <cstring>

namespace dashboard_widgets {
lv_obj_t* root;
namespace {
struct Reading { lv_obj_t* label; Metric metric; char previous[24]; } values[16];
struct Bar { lv_obj_t* object; float threshold; Metric metric; bool arc; bool shaped=false; } bars[80];
uint8_t valueCount=0,barCount=0;
lv_obj_t* strip[40];
lv_obj_t* chart=nullptr;
lv_chart_series_t* series=nullptr;
uint16_t samples[120] = {};
uint16_t sampleCount=0, sampleIndex=0;
uint32_t lastSample=0,lastStrip=0;
bool hasStrip=false;
int previousLit[80];
float measurement(Metric metric) {
  const auto& s=gauge_ui::state();
  switch(metric) {
    case Rpm:return s.rpm;
    case Speed:return s.speed;
    case Coolant:return s.coolant;
    case Voltage:return s.voltageTenths/10.f;
    case Throttle:return s.throttle;
    case Intake:return 34;
    case Load:return s.throttle*.8f;
    case Elapsed:return millis()/1000;
  }
  return 0;
}
}
uint32_t accent() { return design_options::accent(gauge_ui::state().theme); }
void reset() {
  valueCount=barCount=0; hasStrip=false; chart=nullptr; series=nullptr;
  memset(values,0,sizeof(values));
  for (int& lit:previousLit) lit=-1;
}
lv_obj_t* box(float x,float y,float w,float h,uint32_t colour,uint8_t opacity) {
  lv_obj_t* item=lv_obj_create(root);
  lv_obj_remove_style_all(item);
  lv_obj_set_pos(item,lroundf(x*1.5f),lroundf(y*4/3));
  lv_obj_set_size(item,lroundf(w*1.5f),lroundf(h*4/3));
  lv_obj_set_style_bg_color(item,lv_color_hex(colour),0);
  lv_obj_set_style_bg_opa(item,opacity,0);
  lv_obj_set_clickable(item,false);
  lv_obj_set_scrollable(item,false);
  return item;
}
void rule(float x,float y,float w,float h,uint32_t colour) {
  auto* line=box(x,y,w,h,colour);
  // Hairlines are measured in physical pixels, not stretched design units.
  if(w<=1)lv_obj_set_width(line,1);
  if(h<=1)lv_obj_set_height(line,1);
}
lv_obj_t* text(const char* title,float x,float y,float width,int size,uint32_t colour,bool centre) {
  lv_obj_t* item=lv_label_create(root);
  lv_label_set_text(item,title);
  lv_obj_set_style_text_color(item,lv_color_hex(colour),0);
  const lv_font_t* font=size>=46?&lv_font_montserrat_48:size>=38?&lv_font_montserrat_40
      :size>=30?&lv_font_montserrat_32:size>=25?&lv_font_montserrat_28
      :size>=18?&lv_font_montserrat_20:&lv_font_montserrat_14;
  lv_obj_set_style_text_font(item,font,0);
  lv_obj_set_pos(item,lroundf(x*1.5f),lroundf(y*4/3));
  lv_obj_set_width(item,lroundf(width*1.5f));
  lv_label_set_long_mode(item,LV_LABEL_LONG_CLIP);
  if(centre)lv_obj_set_style_text_align(item,LV_TEXT_ALIGN_CENTER,0);
  return item;
}
void reading(Metric metric,float x,float y,float width,int height,bool digital,uint32_t colour) {
  if(valueCount>=16)return;
  lv_obj_t* label=text("",x,y,width,height*4/3,colour,true);
  if(digital || height>=55) {
    const lv_font_t* font=height>=70?&design_digits_96:height>=45?&design_digits_64
        :height>=27?&design_digits_40:&design_digits_28;
    const auto layout=gauge_ui::state().layout;
    if(metric==Speed && height>=70 && layout>=design_catalog::Layout::MatrixSpeed)
      font=layout==design_catalog::Layout::AmberConsole?&design_digits_96_scan:&design_digits_96_dot;
    lv_obj_set_style_text_font(label,font,0);
  }
  values[valueCount++]={label,metric,{0}};
}
void cell(Metric metric,const char* title,float x,float y,float width) {
  box(x,y,width,43,0x10191F,210);
  rule(x,y+43,width,1);
  text(title,x+6,y+4,width-12,14,0xB7C1C8);
  const char* units[]={"RPM","km/h","C","V","%","C","%","s"};
  const int unitWidth=(metric==Speed || metric==Rpm)?36:22;
  reading(metric,x+5,y+17,width-unitWidth-5,22);
  text(units[metric],x+width-unitWidth,y+23,unitWidth,14,accent());
}
void channels(float y) {
  cell(Coolant,"COOLANT",10,y,96);cell(Voltage,"VOLTAGE",112,y,96);
  cell(Throttle,"THROTTLE",214,y,96);
}
void revBar(float y,bool ramp,int count,bool ticks) {
  const bool shaped=gauge_ui::state().layout==design_catalog::Layout::Performance;
  for(int i=0;i<count;++i) {
    const float h=ramp?12+std::min(i,20)*1.65f:14;
    lv_obj_t* item;
    if(shaped) {
      item=lv_canvas_create(root);
      lv_canvas_set_buffer(item,const_cast<uint8_t*>(kRevBlockAlpha),
                          kRevBlockWidth,kRevBlockHeight,LV_COLOR_FORMAT_A8);
      lv_obj_set_pos(item,15+i*kRevBlockWidth,lroundf(y*4/3));
      lv_obj_set_clickable(item,false);
    } else item=box(10+i*(300.f/count),y+(ramp?45-h:0),300.f/count-2,h,0x283139);
    bars[barCount++]={item,(i+1)*gauge_ui::state().rpmMax/static_cast<float>(count),Rpm,false,shaped};
  }
  if(!ticks)return;
  const float left=15,right=shaped?465:462;
  const auto scale=rpm_scale::ticks(gauge_ui::state().rpmMax);
  for(uint8_t i=0;i<scale.count;++i) {
    char value[8];rpm_scale::label(value,sizeof(value),scale.values[i]);
    const bool last=i==scale.count-1;
    const float anchor=left+scale.values[i]*(right-left)/gauge_ui::state().rpmMax;
    const int nativeX=lroundf(anchor-(i==0?0:last?30:15));
    auto* tick=text(value,nativeX/1.5f,y+(ramp?55:shaped?26:22),20,14,0xABB8C0,true);
    lv_obj_set_style_text_align(tick,i==0?LV_TEXT_ALIGN_LEFT:last?LV_TEXT_ALIGN_RIGHT:LV_TEXT_ALIGN_CENTER,0);
  }
}
void dial(Metric metric,float cx,float cy,float radius,int maximum) {
  if(metric==Rpm)maximum=gauge_ui::state().rpmMax;
  // Fit circles to the display's 3:2 shape without stretching the instruments.
  const float nativeRadius=radius*4/3;
  for(int i=0;i<30;++i) {
    lv_obj_t* arc=lv_arc_create(root);
    lv_obj_remove_style_all(arc);
    lv_obj_set_size(arc,nativeRadius*2,nativeRadius*2);
    lv_obj_set_pos(arc,cx*1.5f-nativeRadius,cy*4/3-nativeRadius);
    lv_arc_set_bg_angles(arc,135+i*9,142+i*9);
    lv_obj_set_style_arc_width(arc,7,LV_PART_MAIN);
    lv_obj_set_style_arc_rounded(arc,false,LV_PART_MAIN);
    lv_obj_set_style_arc_color(arc,lv_color_hex(0x283139),LV_PART_MAIN);
    lv_obj_set_style_arc_opa(arc,LV_OPA_TRANSP,LV_PART_INDICATOR);
    lv_obj_set_clickable(arc,false);
    lv_obj_set_scrollable(arc,false);
    bars[barCount++]={arc,(i+1)*maximum/30.f,metric,true};
  }
  const auto scale=rpm_scale::ticks(gauge_ui::state().rpmMax);
  const uint8_t count=metric==Rpm?scale.count:10;
  for(uint8_t i=0;i<count;++i) {
    const uint16_t value=metric==Rpm?scale.values[i]:i*maximum/9;
    const float a=(135+270.f*value/maximum)*3.14159265f/180;
    const float rx=(radius-16)*4/3/1.5f;
    char label[8];
    if(metric==Rpm)rpm_scale::label(label,sizeof(label),value);
    else snprintf(label,sizeof(label),"%u",value);
    text(label,cx+cosf(a)*rx-12,cy+sinf(a)*(radius-16)-5,24,14,0xABB8C0,true);
  }
  text(metric==Rpm?"RPM x1000":"SPEED",cx-40,cy-22,80,14,accent(),true);
  reading(metric,cx-radius*.65f,cy-4,radius*1.3f,radius>75?32:27);
  text(metric==Rpm?"RPM":"km/h",cx-30,cy+(radius>75?35:28),60,14,0xABB8C0,true);
}
void history() {
  chart=lv_chart_create(root);
  lv_obj_set_pos(chart,52,125);lv_obj_set_size(chart,406,115);
  lv_obj_set_style_bg_opa(chart,0,0);lv_obj_set_style_border_width(chart,0,0);
  lv_obj_set_style_line_color(chart,lv_color_hex(0x29353C),0);
  lv_obj_set_style_size(chart,0,0,LV_PART_INDICATOR);
  lv_chart_set_type(chart,LV_CHART_TYPE_LINE);
  lv_chart_set_point_count(chart,120);lv_chart_set_range(chart,LV_CHART_AXIS_PRIMARY_Y,0,gauge_ui::state().rpmMax);
  lv_obj_set_style_line_width(chart,1,LV_PART_MAIN);
  lv_chart_set_div_line_count(chart,7,7);
  series=lv_chart_add_series(chart,lv_color_hex(accent()),LV_CHART_AXIS_PRIMARY_Y);
  for(int i=0;i<120;++i) {
    const int oldest=(sampleIndex+120-sampleCount)%120;
    lv_chart_set_next_value(chart,series,i<120-sampleCount?LV_CHART_POINT_NONE:samples[(oldest+i-(120-sampleCount))%120]);
  }
}
void spectrum(float y) {
  hasStrip=true;
  for(int i=0;i<40;++i)strip[i]=box(i*8,y+40,5,1,accent());
}
void record(uint32_t now) {
  if(now-lastSample<500)return;
  lastSample=now;samples[sampleIndex]=gauge_ui::state().rpm;
  sampleIndex=(sampleIndex+1)%120;if(sampleCount<120)++sampleCount;
  if(chart)lv_chart_set_next_value(chart,series,gauge_ui::state().rpm);
}
void update(uint32_t now) {
  for(uint8_t i=0;i<valueCount;++i) {
    char value[24];
    if(values[i].metric==Voltage)snprintf(value,sizeof(value),"%.1f",measurement(Voltage));
    else snprintf(value,sizeof(value),"%u",static_cast<unsigned>(measurement(values[i].metric)));
    if(strcmp(value,values[i].previous)) {
      lv_label_set_text(values[i].label,value);strcpy(values[i].previous,value);
    }
  }
  for(uint8_t i=0;i<barCount;++i) {
    const bool lit=measurement(bars[i].metric)>=bars[i].threshold;
    if(previousLit[i]==lit)continue;
    previousLit[i]=lit;
    const auto& s=gauge_ui::state();
    const uint32_t rgb=!lit?0x283139:bars[i].metric==Rpm && bars[i].threshold>rpm_scale::warning(s.rpmMax)
        ?design_options::warning(s.theme,s.warningColour):accent();
    if(bars[i].arc)lv_obj_set_style_arc_color(bars[i].object,lv_color_hex(rgb),LV_PART_MAIN);
    else if(bars[i].shaped)lv_obj_set_style_image_recolor(bars[i].object,lv_color_hex(rgb),0);
    else lv_obj_set_style_bg_color(bars[i].object,lv_color_hex(rgb),0);
  }
  if(hasStrip && now-lastStrip>=100) {
    lastStrip=now;
    for(int i=0;i<40;++i) {
      const int h=4+38*fabsf(sinf(i*.16f+now*.0017f)*cosf(i*.07f-now*.001f));
      lv_obj_set_height(strip[i],h);lv_obj_set_y(strip[i],317-h);
    }
  }
}
}  // namespace dashboard_widgets
