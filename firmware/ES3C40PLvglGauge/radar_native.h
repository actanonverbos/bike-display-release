#pragma once
#include <stdint.h>

namespace radar_native {
constexpr int kWidth = 480;
constexpr int kHeight = 320;
constexpr int kTileWidth = 24, kTileHeight = 16, kTileCount = 400;
// Same /design sweep, echo and target scene, rasterized at panel resolution.
void draw(uint16_t* pixels, float seconds, uint32_t tint, uint8_t level,
          uint8_t* touchedTiles = nullptr);
}  // namespace radar_native
