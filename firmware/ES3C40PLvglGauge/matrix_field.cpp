#include "matrix_field.h"
#include "gauge_ui.h"
#include "pattern_raster.h"
#include "radar_native.h"
#include <esp_heap_caps.h>
#include <cstring>

namespace matrix_field {
namespace {
constexpr size_t kBytes = pattern_raster::kWidth * pattern_raster::kHeight * 2;
uint16_t* scratch = nullptr;
uint32_t frames=0,renderUs=0,measuredSince=0;

void renderRadar(Field& field, uint32_t now, bool copyAll) {
  uint8_t touched[radar_native::kTileCount];
  // Draw into the existing native canvas. Tracking affected tiles avoids a
  // second full-frame allocation, comparison and copy through PSRAM.
  radar_native::draw(field.pixels, now / 1000.f, field.tint, field.opacity, touched);
  for (int y = 0; y < 320; y += 16) {
    int start = -1;
    for (int x = 0; x <= 480; x += 24) {
      const int tile = (y / 16) * 20 + x / 24;
      const bool changed = x < 480 && (copyAll || touched[tile] || field.radarTiles[tile]);
      if (changed && start < 0) start = x;
      if ((!changed || x == 480) && start >= 0) {
        const lv_area_t area = {start, y, x - 1, y + 15};
        lv_obj_invalidate_area(lv_obj_get_parent(field.layer), &area);
        start = -1;
      }
    }
  }
  memcpy(field.radarTiles, touched, sizeof(touched));
}

void rendered(Field& field, uint32_t now, uint32_t started) {
  field.lastFrame = now;
  field.dirty = false;
  ++frames;renderUs += micros() - started;
}

void renderNative(Field& field, uint32_t now, bool copyAll) {
  uint32_t hashes[400];
  pattern_raster::Canvas canvas(field.pixels, hashes);
  canvas.tint = field.tint; canvas.level = field.opacity;
  canvas.keepHorizon = field.pattern == design_catalog::Pattern::NightDrive && !copyAll && !field.dirty;
  if (canvas.keepHorizon) memcpy(hashes, field.nativeHashes, 200 * sizeof(uint32_t));
  pattern_raster::draw(canvas, field.pattern, now / 1000.f);
  for (int y = 0; y < 320; y += 16) {
    int start = -1;
    for (int x = 0; x <= 480; x += 24) {
      const int tile = (y / 16) * 20 + x / 24;
      const bool changed = x < 480 && (copyAll || hashes[tile] != field.nativeHashes[tile]);
      if (changed && start < 0) start = x;
      if ((!changed || x == 480) && start >= 0) {
        const lv_area_t area = {start, y, x - 1, y + 15};
        lv_obj_invalidate_area(lv_obj_get_parent(field.layer), &area);
        start = -1;
      }
    }
  }
  memcpy(field.nativeHashes, hashes, sizeof(hashes));
}

void render(Field& field, uint32_t now) {
  if (!field.pixels || !field.samples || !scratch) return;
  const uint32_t started=micros();
  const auto nextPattern = gauge_ui::state().pattern;
  const bool copyAll = field.pattern != nextPattern;
  field.pattern = nextPattern;
  if (field.pattern == design_catalog::Pattern::Radar) {
    renderRadar(field, now, copyAll);
    rendered(field, now, started);
    return;
  }
  if (pattern_raster::usesNative(field.pattern)) {
    renderNative(field, now, copyAll);
    rendered(field, now, started);
    return;
  }
  pattern_raster::Canvas canvas(scratch);
  canvas.tint = field.tint;
  canvas.level = field.opacity;
  pattern_raster::draw(canvas, field.pattern, now / 1000.f);
  // Compare 8 x 8 source tiles, merging adjacent changed tiles into one span.
  // Invalidate the final display coordinates, never the whole canvas per tick.
  for (int y = 0; y < 120; y += 8) {
    int start = -1;
    for (int x = 0; x <= 160; x += 8) {
      bool changed = x < 160 && copyAll;
      if (x < 160 && !changed) for (int row = y; row < y + 8; ++row)
        if (memcmp(field.samples + row * 160 + x, scratch + row * 160 + x, 16)) { changed = true; break; }
      if (changed) {
        for (int row = y; row < y + 8; ++row) {
          memcpy(field.samples + row * 160 + x, scratch + row * 160 + x, 16);
          uint16_t expanded[24];
          for (int xx = 0; xx < 8; ++xx)
            expanded[xx*3] = expanded[xx*3+1] = expanded[xx*3+2] = scratch[row*160+x+xx];
          for(int yy=row*320/120;yy<(row+1)*320/120;++yy)
            memcpy(field.pixels+yy*480+x*3, expanded, sizeof(expanded));
        }
        if (start < 0) start = x;
      }
      if ((!changed || x == 160) && start >= 0) {
        const lv_area_t area = {start * 3, y * 320 / 120,
                                x * 3 - 1, (y + 8) * 320 / 120 - 1};
        lv_obj_invalidate_area(lv_obj_get_parent(field.layer), &area);
        start = -1;
      }
    }
  }
  rendered(field, now, started);
}
}  // namespace
void create(Field& field, lv_obj_t* parent, uint8_t opacity) {
  if (!scratch) scratch = static_cast<uint16_t*>(heap_caps_calloc(1, kBytes, MALLOC_CAP_SPIRAM));
  field.samples = static_cast<uint16_t*>(heap_caps_calloc(1, kBytes, MALLOC_CAP_SPIRAM));
  field.pixels = static_cast<uint16_t*>(heap_caps_calloc(480*320, 2, MALLOC_CAP_SPIRAM));
  if (!scratch || !field.pixels || !field.samples) { Serial.println("ERROR background PSRAM allocation"); return; }
  field.layer = lv_canvas_create(parent);
  lv_canvas_set_buffer(field.layer, field.pixels, 480, 320, LV_COLOR_FORMAT_RGB565);
  lv_obj_set_pos(field.layer, 0, 0);
  lv_obj_set_clickable(field.layer, false);
  lv_obj_set_scrollable(field.layer, false);
  field.opacity = opacity;
}
void setOpacity(Field& field, uint8_t opacity) {
  if (field.opacity != opacity) { field.opacity = opacity; field.dirty = true; }
}
void setColour(Field& field, uint32_t rgb) {
  if (field.tint != rgb) { field.tint = rgb; field.dirty = true; }
}
void sync(Field& field, uint32_t now) { render(field, now); }
void tick(Field& field, uint32_t now) {
  if (!field.layer) return;
  if (field.pattern != gauge_ui::state().pattern) field.dirty = true;
  if (field.dirty || (field.opacity && now - field.lastFrame >= 83)) render(field, now);
}
void reportDiagnostics() {
  const uint32_t elapsed=max<uint32_t>(1,millis()-measuredSince);
  Serial.printf("PATTERN_DIAG elapsed_ms=%lu updates=%lu updates_hz=%.2f render_avg_us=%lu free_heap=%lu free_psram=%lu\n",
      static_cast<unsigned long>(elapsed),static_cast<unsigned long>(frames),frames*1000.f/elapsed,
      static_cast<unsigned long>(frames?renderUs/frames:0),
      static_cast<unsigned long>(ESP.getFreeHeap()),
      static_cast<unsigned long>(ESP.getFreePsram()));
}
void resetDiagnostics() { frames=0;renderUs=0;measuredSince=millis(); }
}  // namespace matrix_field
