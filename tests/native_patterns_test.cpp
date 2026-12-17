#include "pattern_raster.h"
#include <array>
#include <cassert>
#include <cstring>
#include <fstream>
#include <iostream>
#include <string>

int main(int argc, char** argv) {
  constexpr int count = 480 * 320;
  static std::array<uint16_t, count + 2> pixels;
  static std::array<uint16_t, count> previous;
  static std::array<uint16_t, count> cached;
  std::array<uint32_t, 400> cachedHashes;
  std::array<uint32_t, 402> hashes;
  std::array<uint32_t, 400> oldHashes;
  int patterns = 0;
  for (int p = 0; p < design_catalog::kPatternCount; ++p) {
    const auto pattern = static_cast<design_catalog::Pattern>(p);
    if (!pattern_raster::usesNative(pattern)) continue;
    ++patterns;
    previous.fill(0); oldHashes.fill(0);
    for (int frame = 0; frame < 40; ++frame) {
      pixels.fill(0xA55A); hashes.fill(0x12345678);
      pattern_raster::Canvas canvas(pixels.data() + 1, hashes.data() + 1);
      canvas.level = 170;
      pattern_raster::draw(canvas, pattern, frame * .083f);
      assert(pixels.front() == 0xA55A && pixels.back() == 0xA55A);
      assert(hashes.front() == 0x12345678 && hashes.back() == 0x12345678);
      int visible = 0;
      for (int tile = 0; tile < 400; ++tile) {
        const int x = (tile % 20) * 24, y = (tile / 20) * 16;
        bool changed = false;
        for (int row = y; row < y + 16; ++row)
          changed |= memcmp(previous.data() + row * 480 + x,
                            pixels.data() + 1 + row * 480 + x, 48) != 0;
        // Verify the fingerprints never suppress a real changed tile in the
        // tested scene sequence, including erasure of its previous position.
        assert(changed == (oldHashes[tile] != hashes[tile + 1]));
      }
      for (int i = 0; i < count; ++i) visible += pixels[i + 1] != 0;
      assert(visible > 50);
      std::copy(pixels.begin() + 1, pixels.end() - 1, previous.begin());
      std::copy(hashes.begin() + 1, hashes.end() - 1, oldHashes.begin());
      pattern_raster::draw(canvas, pattern, frame * .083f);
      assert(!memcmp(previous.data(), pixels.data() + 1, count * 2));
      assert(!memcmp(oldHashes.data(), hashes.data() + 1, 400 * 4));
      if (pattern == design_catalog::Pattern::NightDrive) {
        pattern_raster::Canvas horizon(cached.data(), cachedHashes.data());
        horizon.level = 170; horizon.keepHorizon = frame != 0;
        pattern_raster::draw(horizon, pattern, frame * .083f);
        assert(!memcmp(cached.data(), previous.data(), count * 2));
        assert(!memcmp(cachedHashes.data(), oldHashes.data(), 400 * 4));
      }
    }
    if (argc > 1) {
      const auto path = std::string(argv[1]) + "/native-" + design_catalog::patternId(pattern) + ".ppm";
      std::ofstream out(path, std::ios::binary); out << "P6\n480 320\n255\n";
      for (auto v : previous) {
        const char rgb[] = {char(((v >> 11) & 31) * 255 / 31),
                           char(((v >> 5) & 63) * 255 / 63), char((v & 31) * 255 / 31)};
        out.write(rgb, 3);
      }
    }
    pattern_raster::Canvas canvas(pixels.data() + 1, hashes.data() + 1);
    canvas.tint = 0xFF0000;
    for (float t : {0.f, 65535.f, 4294967.f}) {
      pattern_raster::draw(canvas, pattern, t);
      for (int i = 1; i <= count; ++i) assert((pixels[i] & 0x07FF) == 0);
    }
    canvas.level = 0;
    pattern_raster::draw(canvas, pattern, 1.25f);
    for (int i = 1; i <= count; ++i) assert(pixels[i] == 0);
    for (int i = 1; i <= 400; ++i) assert(hashes[i] == 0);
  }
  assert(patterns == 12);
  std::cout << "12 native scenes: 480 animated frames, bounds, exact tile changes, determinism, tint and off-state passed\n";
}
