#pragma once
#include <Arduino.h>
#include <lvgl.h>
#include "design_catalog.h"
namespace matrix_field {
// Legacy module name retained; now hosts all 21 /design patterns.
struct Field {
  lv_obj_t* layer = nullptr;
  uint16_t* pixels = nullptr;
  uint16_t* samples = nullptr;
  uint8_t radarTiles[400] = {};
  uint32_t nativeHashes[400] = {};
  uint32_t lastFrame = 0;
  uint32_t tint = 0;
  uint8_t opacity = 0;
  bool dirty = true;
  design_catalog::Pattern pattern = design_catalog::Pattern::Matrix;
};
void create(Field& field, lv_obj_t* parent, uint8_t opacity);
void setOpacity(Field& field, uint8_t opacity);
void setColour(Field& field, uint32_t rgb);
void sync(Field& field, uint32_t now);
void tick(Field& field, uint32_t now);
void reportDiagnostics();
void resetDiagnostics();
}  // namespace matrix_field
