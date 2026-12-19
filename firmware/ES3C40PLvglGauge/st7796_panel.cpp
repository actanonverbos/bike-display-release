#include "st7796_panel.h"

#include <driver/spi_master.h>

#include "board_config.h"
#include "st7796s_init.h"

namespace st7796_panel {
namespace {
spi_device_handle_t lcd = nullptr;
// ESP32-S3's DMA transfer-length register is 18 bits (32 KiB per transfer).
constexpr uint32_t kDmaPixels = 16384;
spi_transaction_t transfers[2];
uint8_t pendingTransfers = 0;

void transferByte(uint8_t value) {
  spi_transaction_t transaction = {};
  transaction.flags = SPI_TRANS_USE_TXDATA;
  transaction.length = 8;
  transaction.tx_data[0] = value;
  ESP_ERROR_CHECK(spi_device_polling_transmit(lcd, &transaction));
}

void command(uint8_t value) {
  digitalWrite(board::kLcdDc, LOW);
  digitalWrite(board::kLcdCs, LOW);
  transferByte(value);
  digitalWrite(board::kLcdCs, HIGH);
}

void data(uint8_t value) {
  digitalWrite(board::kLcdDc, HIGH);
  digitalWrite(board::kLcdCs, LOW);
  transferByte(value);
  digitalWrite(board::kLcdCs, HIGH);
}

void commandData(uint8_t cmd, const uint8_t* values, size_t count) {
  command(cmd);
  for (size_t index = 0; index < count; ++index) data(values[index]);
}

void initRegisters() {
  st7796s_init::apply(commandData, command,
                     [](uint32_t milliseconds) { delay(milliseconds); });
}

void setWindow(uint16_t x, uint16_t y, uint16_t width, uint16_t height) {
  const uint16_t x2 = x + width - 1;
  const uint16_t y2 = y + height - 1;
  const uint8_t columns[] = {static_cast<uint8_t>(x >> 8), static_cast<uint8_t>(x),
                             static_cast<uint8_t>(x2 >> 8), static_cast<uint8_t>(x2)};
  const uint8_t rows[] = {static_cast<uint8_t>(y >> 8), static_cast<uint8_t>(y),
                          static_cast<uint8_t>(y2 >> 8), static_cast<uint8_t>(y2)};
  commandData(0x2A, columns, sizeof(columns));
  commandData(0x2B, rows, sizeof(rows));
  command(0x2C);
}
}  // namespace

bool begin() {
  pinMode(board::kLcdCs, OUTPUT);
  pinMode(board::kLcdDc, OUTPUT);
  digitalWrite(board::kLcdCs, HIGH);
  spi_bus_config_t bus = {};
  bus.mosi_io_num = board::kLcdMosi;
  bus.miso_io_num = board::kLcdMiso;
  bus.sclk_io_num = board::kLcdSck;
  bus.quadwp_io_num = -1;
  bus.quadhd_io_num = -1;
  bus.max_transfer_sz = kDmaPixels * sizeof(uint16_t);
  if (spi_bus_initialize(SPI2_HOST, &bus, SPI_DMA_CH_AUTO) != ESP_OK) return false;
  spi_device_interface_config_t device = {};
  device.clock_speed_hz = board::kLcdClockHz;
  device.mode = 0;
  device.spics_io_num = -1;
  device.queue_size = 2;
  if (spi_bus_add_device(SPI2_HOST, &device, &lcd) != ESP_OK) return false;
  initRegisters();
  return true;
}

void waitForTransfer() {
  while (pendingTransfers) {
    spi_transaction_t* completed = nullptr;
    const esp_err_t result = spi_device_get_trans_result(lcd, &completed, portMAX_DELAY);
    if (result != ESP_OK) Serial.printf("ERROR display DMA wait %d\n", result);
    --pendingTransfers;
  }
  digitalWrite(board::kLcdCs, HIGH);
}

void drawPixels(int16_t x, int16_t y, int16_t width, int16_t height,
                const uint16_t* pixels) {
  if (!lcd) return;
  waitForTransfer();
  setWindow(x, y, width, height);
  digitalWrite(board::kLcdDc, HIGH);
  digitalWrite(board::kLcdCs, LOW);
  const uint32_t count = static_cast<uint32_t>(width) * height;
  // display_port supplies big-endian RGB565 in aligned internal RAM.
  // Keep CS asserted across chunks if the caller supplies a larger region.
  // Each DMA chunk replaces hundreds of CPU-polled 64-byte bursts.
  for (uint32_t offset = 0; offset < count; offset += kDmaPixels) {
    spi_transaction_t& transaction = transfers[pendingTransfers];
    transaction = {};
    transaction.length = min(kDmaPixels, count - offset) * 16;
    transaction.tx_buffer = pixels + offset;
    const esp_err_t result = spi_device_queue_trans(lcd, &transaction, portMAX_DELAY);
    if (result != ESP_OK) {
      Serial.printf("ERROR display DMA transfer %d\n", result);
      break;
    }
    ++pendingTransfers;
  }
}
}  // namespace st7796_panel
