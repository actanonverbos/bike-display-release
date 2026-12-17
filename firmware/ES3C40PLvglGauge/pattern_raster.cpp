#include "pattern_raster.h"
#include <algorithm>
#include <cmath>
#include <cstring>
namespace pattern_raster {
namespace {
uint64_t abstractGlyph(unsigned index, bool rain) {
  // Project-owned procedural symbols. These intentionally avoid embedded font
  // glyphs so the pattern catalogue has no system-font redistribution burden.
  uint64_t seed = 0x9E3779B97F4A7C15ULL ^
                  (static_cast<uint64_t>(index + (rain ? 97U : 11U)) *
                   0xBF58476D1CE4E5B9ULL);
  uint64_t bits = 0;
  for (int y = 0; y < 8; ++y) {
    for (int x = 0; x < 7; ++x) {
      seed ^= seed >> 12;
      seed ^= seed << 25;
      seed ^= seed >> 27;
      const bool spine = x == static_cast<int>((index + y / 2) % 7);
      const bool pixel = spine || ((seed * 0x2545F4914F6CDD1DULL) >> 62) == 0;
      if (pixel) bits |= 1ULL << (y * 7 + x);
    }
  }
  return bits;
}
}  // namespace

void Canvas::clear() {
  if (hashes && keepHorizon) {
    memset(pixels + 480 * 160, 0, 480 * 160 * sizeof(uint16_t));
    memset(hashes + 200, 0, 200 * sizeof(uint32_t));
    return;
  }
  memset(pixels, 0, (hashes ? 480 * 320 : kWidth * kHeight) * sizeof(uint16_t));
  if (hashes) memset(hashes, 0, 400 * sizeof(uint32_t));
}
void Canvas::ink(uint32_t rgb, float opacity) {
  int r = (rgb >> 16) & 255, g = (rgb >> 8) & 255, b = rgb & 255;
  if (tint) {
    const int light = std::max({r, g, b});
    r = ((tint >> 16) & 255) * light / 255;
    g = ((tint >> 8) & 255) * light / 255;
    b = (tint & 255) * light / 255;
  }
  const float scale = std::clamp(opacity, 0.f, 1.f) * level / 255.f;
  r *= scale; g *= scale; b *= scale;
  red = r; green = g; blue = b;
  colour = ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3);
}
void Canvas::pixel(int x, int y) {
  if (hashes) { nativePixel(x * 3, y * 320 / 120); return; }
  if (x >= 0 && x < kWidth && y >= 0 && y < kHeight) pixels[y * kWidth + x] = colour;
}
void Canvas::rect(float x, float y, float w, float h) {
  if (hashes) { nativeRect(x, y, w, h); return; }
  for (int yy = std::max(0, (int)y); yy < std::min(kHeight, (int)ceilf(y + h)); ++yy)
    for (int xx = std::max(0, (int)x); xx < std::min(kWidth, (int)ceilf(x + w)); ++xx) pixel(xx, yy);
}
void Canvas::line(float ax, float ay, float bx, float by) {
  if (hashes) { nativeLine(ax, ay, bx, by); return; }
  int x = lroundf(ax), y = lroundf(ay), x2 = lroundf(bx), y2 = lroundf(by);
  const int dx = abs(x2 - x), sx = x < x2 ? 1 : -1;
  const int dy = -abs(y2 - y), sy = y < y2 ? 1 : -1;
  int error = dx + dy;
  for (;;) {
    pixel(x, y);
    if (x == x2 && y == y2) break;
    const int twice = 2 * error;
    if (twice >= dy) { error += dy; x += sx; }
    if (twice <= dx) { error += dx; y += sy; }
  }
}
void Canvas::arc(float x, float y, float radius, float start, float end) {
  if (hashes) { nativeArc(x, y, radius, start, end); return; }
  const int steps = std::max(2, (int)(fabsf(end - start) * radius / 2));
  float px = x + cosf(start) * radius, py = y + sinf(start) * radius;
  for (int i = 1; i <= steps; ++i) {
    const float a = start + (end - start) * i / steps;
    const float nx = x + cosf(a) * radius, ny = y + sinf(a) * radius;
    line(px, py, nx, ny); px = nx; py = ny;
  }
}
void Canvas::glyph(int x, int y, unsigned index, bool rain) {
  const uint64_t bits = abstractGlyph(index, rain);
  for (int yy = 0; yy < 8; ++yy)
    for (int xx = 0; xx < 7; ++xx)
      if (bits & (1ULL << (yy * 7 + xx))) pixel(x + xx, y + yy);
}
}  // namespace pattern_raster
