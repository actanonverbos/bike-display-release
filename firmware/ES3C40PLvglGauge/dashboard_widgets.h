#pragma once
#include <lvgl.h>
#include "gauge_ui.h"
namespace dashboard_widgets {
enum Metric : uint8_t { Rpm, Speed, Coolant, Voltage, Throttle, Intake, Load, Elapsed };
extern lv_obj_t* root;
uint32_t accent();
void reset();
void update(uint32_t now);
void record(uint32_t now);
lv_obj_t* box(float x,float y,float w,float h,uint32_t colour,uint8_t opacity=255);
void rule(float x,float y,float w,float h,uint32_t colour=0x29353C);
lv_obj_t* text(const char* title,float x,float y,float width,int size=14,uint32_t colour=0xF4F7F8,bool centre=false);
void reading(Metric metric,float x,float y,float width,int height,bool digital=false,uint32_t colour=0xF4F7F8);
void channels(float y);
void cell(Metric metric,const char* title,float x,float y,float width);
void revBar(float y,bool ramp=false,int count=30,bool ticks=true);
void dial(Metric metric,float cx,float cy,float radius,int maximum);
void history();
void spectrum(float y);
void build(design_catalog::Layout layout);
}  // namespace dashboard_widgets
