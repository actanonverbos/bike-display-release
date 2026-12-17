#pragma once
#include <stdint.h>
#include "design_catalog.h"
namespace pattern_raster {
constexpr int kWidth = 160;
constexpr int kHeight = 120;
class Canvas {
 public:
  uint16_t* pixels;
  uint32_t tint = 0;
  uint8_t level = 255;
  bool keepHorizon = false;
  Canvas(uint16_t* data, uint32_t* tileHashes = nullptr)
      : pixels(data), hashes(tileHashes) {}
  void clear();
  void ink(uint32_t colour, float opacity = 1);
  void pixel(int x, int y);
  void rect(float x, float y, float w, float h);
  void line(float x1, float y1, float x2, float y2);
  void arc(float x, float y, float radius, float start, float end);
  void glyph(int x, int y, unsigned index, bool rain = false);
 private:
  uint16_t colour = 0;
  uint8_t red = 0, green = 0, blue = 0;
  uint32_t* hashes = nullptr;
  void nativePixel(int x, int y, unsigned coverage = 256);
  void nativeRect(float x, float y, float w, float h);
  void nativeLine(float x1, float y1, float x2, float y2);
  void nativeArc(float x, float y, float radius, float start, float end);
};
bool usesNative(design_catalog::Pattern style);
void draw(Canvas& c, design_catalog::Pattern style, float time);
void scenes(Canvas& c, design_catalog::Pattern style, float time);
void deck(Canvas& c, design_catalog::Pattern style, float time);
}  // namespace pattern_raster
