#include "display_port.h"

#include <Wire.h>
#include <lvgl.h>
#include <esp_heap_caps.h>

#include "board_config.h"
#include "st7796_panel.h"

namespace display_port {
namespace {
// Two 32-row buffers keep the same total internal RAM budget as one 64-row
// buffer. Narrow numeric regions can still fit at their full glyph height.
constexpr uint16_t kBufferRows = 32;
alignas(64) uint8_t drawBuffer[board::kWidth * kBufferRows * sizeof(uint16_t)];
alignas(64) uint8_t nextDrawBuffer[sizeof(drawBuffer)];
int16_t touchX = 0;
int16_t touchY = 0;
bool touchPressed = false;
uint32_t flushCount = 0;
uint32_t flushedPixels = 0;
uint32_t renderBatches = 0;
uint32_t diagnosticStartedAt = 0;
uint16_t lastPixels[3] = {0, 0, 0};
lv_area_t lastArea = {0, 0, 0, 0};
uint16_t* capturePixels = nullptr;
uint32_t injectedUntil = 0;
int16_t injectedX = 0, injectedY = 0;

bool readTouch(int16_t& x, int16_t& y) {
  Wire.beginTransmission(board::kTouchAddress);
  Wire.write(0x02);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom(board::kTouchAddress, static_cast<uint8_t>(5)) != 5)
    return false;

  const uint8_t touches = Wire.read() & 0x0F;
  const uint16_t rawX = ((Wire.read() & 0x0F) << 8) | Wire.read();
  const uint16_t rawY = ((Wire.read() & 0x0F) << 8) | Wire.read();
  if (touches == 0) return false;

  // ES3C40P is physically portrait; the product UI is rotation 1 landscape.
  // These two lines are the only calibration transform to change if a board
  // revision reports the opposite axis direction.
  x = constrain(static_cast<int16_t>(rawY), 0, board::kWidth - 1);
  y = constrain(static_cast<int16_t>(319 - rawX), 0, board::kHeight - 1);
  return true;
}

void flush(lv_display_t* display, const lv_area_t* area, uint8_t* pixels) {
  const int16_t width = lv_area_get_width(area);
  const int16_t height = lv_area_get_height(area);
  const uint16_t* words = reinterpret_cast<uint16_t*>(pixels);
  ++flushCount;
  // One batch can contain many DMA regions. This is not optical panel FPS.
  if(lv_display_flush_is_last(display)) ++renderBatches;
  flushedPixels += static_cast<uint32_t>(width) * height;
  lastArea = *area;
  lastPixels[0] = words[0];
  lastPixels[1] = words[1];
  lastPixels[2] = words[2];
  if (capturePixels) for (int row=0;row<height;++row)
    memcpy(capturePixels+(area->y1+row)*board::kWidth+area->x1,
           words+row*width,width*sizeof(uint16_t));
  lv_draw_sw_rgb565_swap(pixels, static_cast<uint32_t>(width)*height);
  st7796_panel::drawPixels(area->x1, area->y1, width, height,
                           words);
}

void waitForFlush(lv_display_t*) { st7796_panel::waitForTransfer(); }

void readPointer(lv_indev_t*, lv_indev_data_t* data) {
  if (injectedUntil) {
    data->point.x=injectedX;data->point.y=injectedY;
    data->state=millis()<injectedUntil?LV_INDEV_STATE_PRESSED:LV_INDEV_STATE_RELEASED;
    if (millis()>=injectedUntil)injectedUntil=0;
    return;
  }
  touchPressed = readTouch(touchX, touchY);
  data->state = touchPressed ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
  if (touchPressed) {
    data->point.x = touchX;
    data->point.y = touchY;
  }
}
}  // namespace

bool begin() {
  pinMode(board::kTouchReset, OUTPUT);
  digitalWrite(board::kTouchReset, LOW);
  delay(5);
  digitalWrite(board::kTouchReset, HIGH);
  pinMode(board::kTouchInterrupt, INPUT_PULLUP);
  Wire.begin(board::kTouchSda, board::kTouchScl, 400000);

  pinMode(board::kBacklight, OUTPUT);
  digitalWrite(board::kBacklight, HIGH);
  const bool started = st7796_panel::begin();
  ledcAttach(board::kBacklight, 5000, 8);
  setBrightness(85);
  return started;
}

void registerWithLvgl() {
  lv_display_t* display = lv_display_create(board::kWidth, board::kHeight);
  lv_display_set_color_format(display, LV_COLOR_FORMAT_RGB565);
  lv_display_set_flush_cb(display, flush);
  lv_display_set_flush_wait_cb(display, waitForFlush);
  lv_display_set_buffers(display, drawBuffer, nextDrawBuffer, sizeof(drawBuffer),
                         LV_DISPLAY_RENDER_MODE_PARTIAL);

  lv_indev_t* pointer = lv_indev_create();
  lv_indev_set_type(pointer, LV_INDEV_TYPE_POINTER);
  lv_indev_set_read_cb(pointer, readPointer);
}

void setBrightness(uint8_t percent) {
  percent = constrain(percent, 5, 100);
  ledcWrite(board::kBacklight, map(percent, 0, 100, 0, 255));
}

bool touchDetected() {
  Wire.beginTransmission(board::kTouchAddress);
  return Wire.endTransmission() == 0;
}

void lastTouch(int16_t& x, int16_t& y, bool& pressed) {
  x = touchX;
  y = touchY;
  pressed = touchPressed;
}

void reportDiagnostics() {
  lv_display_t* display = lv_display_get_default();
  const uint32_t elapsed = max<uint32_t>(millis() - diagnosticStartedAt, 1);
  const uint32_t pixelsPerSecond =
      static_cast<uint64_t>(flushedPixels) * 1000 / elapsed;
  Serial.printf("DISPLAY_DIAG elapsed_ms=%lu flushes=%lu render_batches=%lu redraw_hz=%.2f pixels=%lu px_s=%lu area=%d,%d-%d,%d "
                "format=%d buffer=%p bytes=%lu sample=%04X,%04X,%04X active=%p\n",
                static_cast<unsigned long>(elapsed),
                static_cast<unsigned long>(flushCount),
                static_cast<unsigned long>(renderBatches),renderBatches*1000.f/elapsed,
                static_cast<unsigned long>(flushedPixels),
                static_cast<unsigned long>(pixelsPerSecond), static_cast<int>(lastArea.x1),
                static_cast<int>(lastArea.y1), static_cast<int>(lastArea.x2),
                static_cast<int>(lastArea.y2),
                display ? static_cast<int>(lv_display_get_color_format(display)) : -1,
                display ? lv_display_get_buf_active(display) : nullptr,
                display ? static_cast<unsigned long>(lv_display_get_draw_buf_size(display)) : 0,
                lastPixels[0], lastPixels[1], lastPixels[2], lv_screen_active());
}

void resetDiagnostics() {
  flushCount = 0;
  flushedPixels = 0;
  renderBatches = 0;
  diagnosticStartedAt = millis();
  lastArea = {0, 0, 0, 0};
}

void captureFrame() {
  const size_t bytes=board::kWidth*board::kHeight*sizeof(uint16_t);
  capturePixels=static_cast<uint16_t*>(heap_caps_calloc(1,bytes,MALLOC_CAP_SPIRAM));
  if(!capturePixels){Serial.println("ERROR capture allocation");return;}
  lv_obj_invalidate(lv_screen_active());lv_refr_now(nullptr);
  Serial.printf("FRAME %u %u %u\n",board::kWidth,board::kHeight,static_cast<unsigned>(bytes));
  const auto* payload = reinterpret_cast<const uint8_t*>(capturePixels);
  uint32_t hash = 2166136261U, progressAt = millis();
  for (size_t i = 0; i < bytes; ++i) hash = (hash ^ payload[i]) * 16777619U;
  size_t sent = 0;
  while (sent < bytes && millis() - progressAt < 5000) {
    // USB CDC may accept fewer bytes than requested under host backpressure.
    const size_t written = Serial.write(payload + sent, min<size_t>(1024, bytes - sent));
    if (written) { sent += written; progressAt = millis(); }
    else delay(1);
  }
  if (sent == bytes) Serial.printf("\nFRAME_END %08lx\n", static_cast<unsigned long>(hash));
  else Serial.println("\nFRAME_ABORT");
  heap_caps_free(capturePixels);capturePixels=nullptr;
}
void injectTouch(int16_t x,int16_t y) {
  injectedX=constrain(x,0,board::kWidth-1);injectedY=constrain(y,0,board::kHeight-1);
  injectedUntil=millis()+150;
}
}  // namespace display_port
