#include "radar_native.h"
#include <array>
#include <cassert>
#include <cstring>
#include <fstream>
#include <iostream>

int main(int argc, char** argv) {
  constexpr int count = radar_native::kWidth * radar_native::kHeight;
  static std::array<uint16_t, count + 2> pixels;
  static std::array<uint16_t, count> repeat;
  std::array<uint8_t, radar_native::kTileCount + 2> tiles;
  uint64_t prior = 0;
  for (float t : {0.f, .083f, 1.25f, 3.2f, 9.8f, 65535.f, 4294967.f}) {
    pixels.fill(0xA55A);
    tiles.fill(0xA5);
    radar_native::draw(pixels.data() + 1, t, 0, 170, tiles.data() + 1);
    assert(tiles.front() == 0xA5 && tiles.back() == 0xA5);
    radar_native::draw(repeat.data(), t, 0, 170);
    assert(pixels.front() == 0xA55A && pixels.back() == 0xA55A);
    assert(!memcmp(pixels.data() + 1, repeat.data(), count * 2));
    uint64_t hash = 1469598103934665603ULL;
    int visible = 0, subpixelEdges = 0;
    for (int i = 0; i < count; ++i) {
      hash = (hash ^ repeat[i]) * 1099511628211ULL;
      visible += repeat[i] != 0;
      if (repeat[i]) assert(tiles[1 + ((i / 480) / 16) * 20 + (i % 480) / 24]);
      if (i % 3 < 2) subpixelEdges += repeat[i] != repeat[i + 1];
    }
    assert(visible > 500 && subpixelEdges > 100);
    assert(hash != prior); prior = hash;
    radar_native::draw(pixels.data() + 1, t, 0xFF0000, 255);
    for (int i = 1; i <= count; ++i) assert((pixels[i] & 0x07FF) == 0);
    radar_native::draw(pixels.data() + 1, t, 0, 0, tiles.data() + 1);
    for (int i = 1; i <= count; ++i) assert(pixels[i] == 0);
    for (int i = 1; i <= radar_native::kTileCount; ++i) assert(tiles[i] == 0);
  }
  if (argc > 1) {
    radar_native::draw(repeat.data(), 1.25f, 0, 170);
    std::ofstream out(argv[1], std::ios::binary);
    out << "P6\n480 320\n255\n";
    for (auto v : repeat) {
      const char rgb[] = {static_cast<char>(((v >> 11) & 31) * 255 / 31),
                         static_cast<char>(((v >> 5) & 63) * 255 / 63),
                         static_cast<char>((v & 31) * 255 / 31)};
      out.write(rgb, 3);
    }
  }
  std::cout << "Native radar: bounds, deterministic animation, native edges, tint and off-state passed\n";
}
