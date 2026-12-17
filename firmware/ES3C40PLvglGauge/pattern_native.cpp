#include "pattern_raster.h"
#include <algorithm>
#include <cmath>

namespace pattern_raster {
bool usesNative(design_catalog::Pattern p) {
  using P = design_catalog::Pattern;
  // Deliberately block-based glyphs, meters and pixel scenes keep their source
  // raster. Vector scenes use panel pixels, without changing their choreography.
  return p == P::Scope || p == P::Disc || p == P::NightDrive || p == P::Ignition ||
      p == P::Stars || p == P::Grid || p == P::Tape || p == P::Vortex ||
      p == P::Cassette || p == P::Laser || p == P::Orbit || p == P::Spark;
}

void Canvas::nativePixel(int x, int y, unsigned coverage) {
  if (x < 0 || y < 0 || x >= 480 || y >= 320) return;
  const int index = y * 480 + x;
  const uint16_t old = pixels[index];
  const unsigned r = std::max<unsigned>((old >> 11) & 31, (red * coverage) >> 11);
  const unsigned g = std::max<unsigned>((old >> 5) & 63, (green * coverage) >> 10);
  const unsigned b = std::max<unsigned>(old & 31, (blue * coverage) >> 11);
  const uint16_t value = (r << 11) | (g << 5) | b;
  if (old == value) return;
  pixels[index] = value;
  // Position-weighted fingerprints are accumulated while drawing, avoiding a
  // second full-frame scan/copy. Unchanged static artwork need not be flushed.
  uint32_t weight = (static_cast<uint32_t>(index) + 1) * 0x45d9f3bU;
  weight = ((weight >> 16) ^ weight) * 0x45d9f3bU;
  weight ^= weight >> 16;
  hashes[(y / 16) * 20 + x / 24] += (uint32_t(value) - old) * weight;
}

void Canvas::nativeRect(float x, float y, float w, float h) {
  const int left = std::max(0, int(lroundf(x * 3)));
  const int top = std::max(0, int(lroundf(y * 320 / 120)));
  const int right = std::min(480, int(lroundf((x + w) * 3)));
  const int bottom = std::min(320, int(lroundf((y + h) * 320 / 120)));
  for (int yy = top; yy < bottom; ++yy)
    for (int xx = left; xx < right; ++xx) nativePixel(xx, yy);
}

void Canvas::nativeLine(float ax, float ay, float bx, float by) {
  ax *= 3; bx *= 3; ay *= 320.f / 120; by *= 320.f / 120;
  const bool steep = fabsf(by - ay) > fabsf(bx - ax);
  if (steep) { std::swap(ax, ay); std::swap(bx, by); }
  if (ax > bx) { std::swap(ax, bx); std::swap(ay, by); }
  const float dx = bx - ax;
  if (dx < .001f) return;
  const float slope = (by - ay) / dx;
  const int first = std::max(0, int(floorf(ax)));
  const int last = std::min(steep ? 319 : 479, int(ceilf(bx)));
  int32_t minor = static_cast<int32_t>((ay + (first - ax) * slope) * 65536.f);
  const int32_t step = static_cast<int32_t>(slope * 65536.f);
  for (int major = first; major <= last; ++major) {
    const int low = minor >> 16;
    const unsigned fraction = (minor & 65535) >> 8;
    if (steep) {
      nativePixel(low, major, 256 - fraction); nativePixel(low + 1, major, fraction);
    } else {
      nativePixel(major, low, 256 - fraction); nativePixel(major, low + 1, fraction);
    }
    minor += step;
  }
}

void Canvas::nativeArc(float x, float y, float radius, float start, float end) {
  const int steps = std::max(2, int(ceilf(fabsf(end - start) * sqrtf(radius * 3) * 2)));
  const float delta = (end - start) / steps, cosine = cosf(delta), sine = sinf(delta);
  float rx = cosf(start) * radius, ry = sinf(start) * radius;
  for (int i = 0; i < steps; ++i) {
    const float nx = rx * cosine - ry * sine, ny = rx * sine + ry * cosine;
    nativeLine(x + rx, y + ry, x + nx, y + ny);
    rx = nx; ry = ny;
  }
}
}  // namespace pattern_raster
