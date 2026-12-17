#pragma once
#include <cstdint>
#include <cstdio>

namespace rpm_scale {
constexpr uint16_t kMinimum = 4000, kMaximum = 20000, kStep = 500;
constexpr bool valid(long value) {
  return value >= kMinimum && value <= kMaximum && value % kStep == 0;
}
constexpr uint16_t warning(uint16_t maximum) { return uint32_t(maximum) * 5 / 6; }
struct Ticks { uint16_t values[12]{}; uint8_t count = 0; };
inline Ticks ticks(uint16_t maximum) {
  Ticks result;
  if (!valid(maximum)) return result;
  const uint16_t step = maximum <= 5000 ? 500 : maximum <= 10000 ? 1000 : 2000;
  result.values[result.count++] = 0;
  for (uint16_t value = step; value < maximum; value += step) {
    // Preserve space for the rightmost endpoint, including half-thousand scales.
    if (maximum - value >= step * 3 / 5) result.values[result.count++] = value;
  }
  result.values[result.count++] = maximum;
  return result;
}
inline void label(char* output, unsigned size, uint16_t value) {
  if (value % 1000 == 0) snprintf(output, size, "%u", value / 1000);
  else snprintf(output, size, "%u.%u", value / 1000, (value % 1000) / 100);
}
}  // namespace rpm_scale
