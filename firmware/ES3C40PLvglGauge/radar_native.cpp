#include "radar_native.h"
#include <algorithm>
#include <cmath>
#include <cstring>

namespace radar_native {
namespace {
constexpr float kPi = 3.14159265f, kTau = 2 * kPi;
constexpr float kScaleX = 3, kScaleY = 320.f / 120;

class Pen {
 public:
  Pen(uint16_t* pixels, uint32_t tint, uint8_t level, uint8_t* touchedTiles)
      : pixels_(pixels), tint_(tint), tiles_(touchedTiles), level_(level) {}

  void ink(uint32_t rgb, float opacity) {
    int r = (rgb >> 16) & 255, g = (rgb >> 8) & 255, b = rgb & 255;
    if (tint_) {
      const int light = std::max({r, g, b});
      r = ((tint_ >> 16) & 255) * light / 255;
      g = ((tint_ >> 8) & 255) * light / 255;
      b = (tint_ & 255) * light / 255;
    }
    const float scale = std::clamp(opacity, 0.f, 1.f) * level_ / 255.f;
    red_ = r * scale; green_ = g * scale; blue_ = b * scale;
  }

  void pixel(int x, int y, unsigned coverage) {
    if (x < 0 || y < 0 || x >= kWidth || y >= kHeight) return;
    auto& target = pixels_[y * kWidth + x];
    // Max coverage avoids bright seams at joins between antialiased segments.
    const int r = std::max<int>((target >> 11) & 31, (red_ * coverage) >> 11);
    const int g = std::max<int>((target >> 5) & 63, (green_ * coverage) >> 10);
    const int b = std::max<int>(target & 31, (blue_ * coverage) >> 11);
    target = (r << 11) | (g << 5) | b;
    if (tiles_ && target) tiles_[(y / kTileHeight) * 20 + x / kTileWidth] = 1;
  }

  void line(float ax, float ay, float bx, float by) {
    ax *= kScaleX; bx *= kScaleX; ay *= kScaleY; by *= kScaleY;
    const bool steep = fabsf(by - ay) > fabsf(bx - ax);
    if (steep) { std::swap(ax, ay); std::swap(bx, by); }
    if (ax > bx) { std::swap(ax, bx); std::swap(ay, by); }
    const float dx = bx - ax;
    if (dx < .001f) return;
    const float slope = (by - ay) / dx;
    const int limit = steep ? kHeight : kWidth;
    const int first = std::max(0, int(floorf(ax)));
    const int last = std::min(limit - 1, int(ceilf(bx)));
    // Fixed-point coverage keeps the native antialiasing cheap on the S3.
    int32_t minor = static_cast<int32_t>((ay + (first - ax) * slope) * 65536.f);
    const int32_t step = static_cast<int32_t>(slope * 65536.f);
    for (int major = first; major <= last; ++major) {
      const int low = minor >> 16;
      const unsigned fraction = (minor & 65535) >> 8;
      if (steep) {
        pixel(low, major, 256 - fraction); pixel(low + 1, major, fraction);
      } else {
        pixel(major, low, 256 - fraction); pixel(major, low + 1, fraction);
      }
      minor += step;
    }
  }

  void arc(float x, float y, float radius, float start, float end) {
    // Bound chord error below 0.04 native pixels without redundant subpixel
    // segments. The AA line routine fills the intervening panel pixels.
    const int steps = std::max(2, int(ceilf(fabsf(end - start) * sqrtf(radius * 3) * 2)));
    const float delta = (end - start) / steps;
    const float cosine = cosf(delta), sine = sinf(delta);
    float rx = cosf(start) * radius, ry = sinf(start) * radius;
    for (int i = 0; i < steps; ++i) {
      const float nx = rx * cosine - ry * sine, ny = rx * sine + ry * cosine;
      line(x + rx, y + ry, x + nx, y + ny);
      rx = nx; ry = ny;
    }
  }

  void target(float x, float y) {
    const int left = lroundf(x * kScaleX), top = lroundf(y * kScaleY);
    for (int yy = top; yy < top + 5; ++yy)
      for (int xx = left; xx < left + 6; ++xx) pixel(xx, yy, 256);
  }

 private:
  uint16_t* pixels_;
  uint32_t tint_;
  uint8_t* tiles_;
  uint8_t level_, red_ = 0, green_ = 0, blue_ = 0;
};
}  // namespace

void draw(uint16_t* pixels, float t, uint32_t tint, uint8_t level, uint8_t* tiles) {
  memset(pixels, 0, kWidth * kHeight * sizeof(uint16_t));
  if (tiles) memset(tiles, 0, kTileCount);
  if (!level) return;
  Pen pen(pixels, tint, level, tiles);
  const float angle = fmodf(t * 1.7f, kTau);
  for (int trail = 0; trail < 18; ++trail) {
    const float a = angle - trail * .025f;
    pen.ink(0x36EC7D, (1 - trail / 18.f) * .25f);
    pen.line(80, 60, 80 + cosf(a) * 110, 60 + sinf(a) * 110);
  }
  for (int pulse = 0; pulse < 3; ++pulse) {
    const float p = fmodf(t * .22f + pulse / 3.f, 1);
    pen.ink(0x5BDB90, sinf(p * kPi) * .22f);
    pen.arc(80, 60, 8 + p * 100, angle - .9f, angle + 3.3f);
  }
  for (int i = 0; i < 16; ++i) {
    const float a = i * 2.4f, r = 20 + i * 4;
    const float age = fmodf(fmodf(angle - a, kTau) + kTau, kTau);
    const float x = 80 + cosf(a) * r, y = 60 + sinf(a) * r;
    pen.ink(0xC3FFE0, std::max(0.f, 1 - age / 1.5f));
    pen.target(x, y);
    if (age < 1) {
      pen.ink(0x36EC7D, 1 - age);
      pen.arc(x, y, 1 + age * 7, 0, kTau);
    }
  }
}
}  // namespace radar_native
