#include "nova_mark.h"

namespace nova_mark {
namespace {
struct Point { float x; float y; };
constexpr Point kN[]={{0,36},{0,0},{8,0},{28,23},{28,0},{36,0},{36,36},{28,36},{8,13},{8,36}};
constexpr Point kO[]={{45,0},{71,0},{76,5},{76,31},{71,36},{45,36},{40,31},{40,5}};
constexpr Point kOHole[]={{49,8},{48,9},{48,27},{49,28},{67,28},{68,27},{68,9},{67,8}};
constexpr Point kV[]={{78,0},{87,0},{98,25},{109,0},{118,0},{102,36},{94,36}};
constexpr Point kA[]={{119,36},{133,0},{144,0},{158,36},{149,36},{146,28},{131,28},{128,36}};
constexpr Point kAHole[]={{134,20},{143,20},{138.5f,8}};
constexpr int kStride=((kWidth+7)/8+LV_DRAW_BUF_STRIDE_ALIGN-1)/
    LV_DRAW_BUF_STRIDE_ALIGN*LV_DRAW_BUF_STRIDE_ALIGN;
alignas(LV_DRAW_BUF_ALIGN) uint8_t pixels[kStride*kHeight];
bool ready=false;

template <size_t N>
bool inside(float x,float y,const Point (&points)[N]) {
  bool result=false;
  for(size_t i=0,j=N-1;i<N;j=i++) {
    const bool crosses=(points[i].y>y)!=(points[j].y>y);
    if(crosses && x<(points[j].x-points[i].x)*(y-points[i].y)/
        (points[j].y-points[i].y)+points[i].x)result=!result;
  }
  return result;
}
void rasterise(lv_obj_t* mark) {
  if(ready)return;
  const uint32_t stride=lv_canvas_get_draw_buf(mark)->header.stride;
  for(int y=0;y<kHeight;++y)for(int x=0;x<kWidth;++x) {
    const float px=(x+.5f)/1.5f,py=(y+.5f)/1.5f;
    const bool filled=inside(px,py,kN) || (inside(px,py,kO) && !inside(px,py,kOHole)) ||
        inside(px,py,kV) || (inside(px,py,kA) && !inside(px,py,kAHole));
    if(filled)pixels[y*stride+x/8]|=1u<<(7-x%8);
  }
  ready=true;
}
}  // namespace

lv_obj_t* create(lv_obj_t* parent,int x,int y) {
  auto* mark=lv_canvas_create(parent);
  lv_canvas_set_buffer(mark,pixels,kWidth,kHeight,LV_COLOR_FORMAT_A1);
  rasterise(mark);
  lv_obj_set_pos(mark,x,y);lv_obj_set_clickable(mark,false);
  lv_obj_set_style_image_recolor_opa(mark,LV_OPA_COVER,0);
  return mark;
}
void setColour(lv_obj_t* mark,uint32_t rgb) {
  lv_obj_set_style_image_recolor(mark,lv_color_hex(rgb),0);lv_obj_invalidate(mark);
}
}  // namespace nova_mark
