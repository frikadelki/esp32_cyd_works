#include "touch.h"

#include <algorithm>

#include <esp_check.h>
#include <esp_err.h>
#include <esp_lcd_touch_xpt2046.h>
#include <esp_log.h>
#include <esp_timer.h>

#include <driver/gpio.h>
#include <driver/spi_master.h>

static const char* TAG = "touch";

#define TOUCH_WIDTH 240
#define TOUCH_HEIGHT 320

#define TOUCH_CLOCK_HZ ESP_LCD_TOUCH_SPI_CLOCK_HZ
#define TOUCH_SPI SPI3_HOST
#define TOUCH_SPI_CLK (gpio_num_t) GPIO_NUM_25
#define TOUCH_SPI_MOSI (gpio_num_t) GPIO_NUM_32
#define TOUCH_SPI_MISO (gpio_num_t) GPIO_NUM_39
#define TOUCH_CS (gpio_num_t) GPIO_NUM_33
#define TOUCH_DC (gpio_num_t) GPIO_NUM_NC
#define TOUCH_RST (gpio_num_t) GPIO_NUM_NC
/* XPT driver is working better (for me) without IRQ */
#define TOUCH_IRQ (gpio_num_t) GPIO_NUM_NC /* GPIO_NUM_36 */

#define TOUCH_SWAP_XY (true)
#define TOUCH_MIRROR_X (true)
#define TOUCH_MIRROR_Y (true)

esp_err_t touchPanelInit(esp_lcd_touch_handle_t* tp) {
  // SPI bus init
  const spi_bus_config_t spiBusConfig = {
      .mosi_io_num = TOUCH_SPI_MOSI,
      .miso_io_num = TOUCH_SPI_MISO,
      .sclk_io_num = TOUCH_SPI_CLK,
      .data2_io_num = GPIO_NUM_NC,
      .data3_io_num = GPIO_NUM_NC,
      .data4_io_num = GPIO_NUM_NC,
      .data5_io_num = GPIO_NUM_NC,
      .data6_io_num = GPIO_NUM_NC,
      .data7_io_num = GPIO_NUM_NC,
      .max_transfer_sz = 4096,
      .flags = SPICOMMON_BUSFLAG_SCLK | SPICOMMON_BUSFLAG_MISO |
               SPICOMMON_BUSFLAG_MOSI | SPICOMMON_BUSFLAG_MASTER |
               SPICOMMON_BUSFLAG_GPIO_PINS,
      .isr_cpu_id = ESP_INTR_CPU_AFFINITY_AUTO,
      .intr_flags = ESP_INTR_FLAG_LOWMED | ESP_INTR_FLAG_IRAM,
  };
  const auto spiInitResult =
      spi_bus_initialize(TOUCH_SPI, &spiBusConfig, SPI_DMA_CH_AUTO);
  ESP_RETURN_ON_ERROR(spiInitResult, TAG, "SPI init failed");

  // IO
  const esp_lcd_panel_io_spi_config_t ioConfig = {
      .cs_gpio_num = TOUCH_CS,
      .dc_gpio_num = TOUCH_DC,
      .spi_mode = 0,
      .pclk_hz = TOUCH_CLOCK_HZ,
      .trans_queue_depth = 3,
      .on_color_trans_done = nullptr,
      .user_ctx = nullptr,
      .lcd_cmd_bits = 8,
      .lcd_param_bits = 8,
      .flags = {},
  };
  esp_lcd_panel_io_handle_t ioHandle = NULL;
  const auto ioInitResult = esp_lcd_new_panel_io_spi(
      (esp_lcd_spi_bus_handle_t)TOUCH_SPI, &ioConfig, &ioHandle);
  ESP_RETURN_ON_ERROR(ioInitResult, TAG, "New touch panel io failed");

  // Touch panel
  const esp_lcd_touch_config_t touchConfig = {
      .x_max = TOUCH_WIDTH,
      .y_max = TOUCH_HEIGHT,
      .rst_gpio_num = TOUCH_RST,
      .int_gpio_num = TOUCH_IRQ,
      .levels = {.reset = 0, .interrupt = 0},
      .flags =
          {
              .swap_xy = TOUCH_SWAP_XY,
              .mirror_x = TOUCH_MIRROR_X,
              .mirror_y = TOUCH_MIRROR_Y,
          },
      .process_coordinates = nullptr,
      .interrupt_callback = nullptr,
      .user_data = nullptr,
      .driver_data = nullptr,
  };
  const auto touchCreateResult =
      esp_lcd_touch_new_spi_xpt2046(ioHandle, &touchConfig, tp);
  ESP_RETURN_ON_ERROR(touchCreateResult, TAG, "New xpt2046 touch panel failed");

  return ESP_OK;
}

TouchPanel TouchPanel::init() {
  esp_lcd_touch_handle_t touchPanel;
  ESP_ERROR_CHECK(touchPanelInit(&touchPanel));
  return TouchPanel(touchPanel, TOUCH_WIDTH, TOUCH_HEIGHT, TOUCH_SWAP_XY);
}

const uint16_t activeYStart = 17;
const uint16_t activeYEnd = 227;
const uint16_t edgeBarXEnd = 25;
const uint16_t activeXStart = 33;
const uint16_t activeXEnd = 308;

TouchPoint TouchPanel::readPoint() {
  const auto readDataResult = esp_lcd_touch_read_data(touchPanel);
  ESP_ERROR_CHECK(readDataResult);

  uint16_t x, y;
  uint8_t pointsCount;
  const auto gotResult = esp_lcd_touch_get_coordinates(
      touchPanel, &x, &y, nullptr, &pointsCount, 1);
  if (!gotResult) {
    return TouchPoint(TouchPointEmpty, 0, 0);
  }
  y = std::max<uint16_t>(y, activeYStart);
  y = std::min<uint16_t>(y, activeYEnd);
  y = (y - activeYStart) * getPanelHeight() / (activeYEnd - activeYStart);
  if (x < edgeBarXEnd) {
    return TouchPoint(TouchPointEdgeBar, 0, y);
  } else {
    x = std::max<uint16_t>(x, activeXStart);
    x = std::min<uint16_t>(x, activeXEnd);
    x = (x - activeXStart) * getPanelWidth() / (activeXEnd - activeXStart);
    return TouchPoint(TouchPointLcd, x, y);
  }
}

void TouchPanel::readAndPrintPoint() {
  const auto point = readPoint();
  const auto x = point.x;
  const auto y = point.y;
  switch (point.event) {
    case TouchPointEmpty:
      ESP_LOGI(TAG, "Point is empty.");
      break;
    case TouchPointEdgeBar:
      ESP_LOGI(TAG, "Point at edge bar: x:%d, y:%d", x, y);
      break;
    case TouchPointLcd:
      ESP_LOGI(TAG, "Point on lcd: x:%d, y:%d", x, y);
      break;
  }
}
