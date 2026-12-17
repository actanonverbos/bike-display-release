#include "rpm_scale.h"
#include <cassert>
#include <cstring>
#include <iostream>

int main() {
  assert(!rpm_scale::valid(0) && !rpm_scale::valid(-4000));
  assert(!rpm_scale::valid(3999) && !rpm_scale::valid(20500));
  assert(!rpm_scale::valid(9123));
  assert(rpm_scale::ticks(0).count == 0);
  for (int maximum = 4000; maximum <= 20000; maximum += 500) {
    const auto scale = rpm_scale::ticks(maximum);
    assert(scale.count >= 5 && scale.count <= 12);
    assert(scale.values[0] == 0 && scale.values[scale.count - 1] == maximum);
    for (int i = 1; i < scale.count; ++i) {
      assert(scale.values[i] > scale.values[i - 1]);
      // At the 447 px native bar width, centred tick labels must not collide.
      assert((scale.values[i] - scale.values[i - 1]) * 447.f / maximum >= 30);
    }
    assert(rpm_scale::warning(maximum) < maximum);
  }
  assert(rpm_scale::warning(9000) == 7500);
  char label[8];
  rpm_scale::label(label, sizeof(label), 9500); assert(strcmp(label, "9.5") == 0);
  rpm_scale::label(label, sizeof(label), 20000); assert(strcmp(label, "20") == 0);
  rpm_scale::label(label, sizeof(label), 0); assert(strcmp(label, "0") == 0);
  std::cout << "RPM scale: all 33 maxima, endpoint spacing and warning ratios passed\n";
}
