#include "lcd.h"

#include <algorithm>

#include <driver/gpio.h>
#include <driver/ledc.h>
#include <driver/spi_master.h>
#include <esp_check.h>
#include <esp_lcd_ili9341.h>
#include <esp_lcd_panel_io.h>
#include <esp_lcd_panel_ops.h>
#include <esp_lcd_panel_vendor.h>
#include <esp_log.h>

static const char* TAG = "lcd";

static const gpio_num_t backlightGpioPin = GPIO_NUM_21;
const ledc_mode_t backlightLedcSpeedMode = LEDC_LOW_SPEED_MODE;
const ledc_timer_bit_t backlightLedcDutyResolution = LEDC_TIMER_10_BIT;
const uint32_t backlightLedcDutyMaxValue =
    (1 << backlightLedcDutyResolution) - 1;
const ledc_timer_t backlightLedcTimer = LEDC_TIMER_0;
const uint32_t backlightLedcFrequency = 5000;
const ledc_channel_t backlightLedcChannel = LEDC_CHANNEL_0;

esp_err_t lcdBacklightInit(void) {
  const ledc_timer_config_t ledcTimerConfig = {
      .speed_mode = backlightLedcSpeedMode,
      .duty_resolution = backlightLedcDutyResolution,
      .timer_num = backlightLedcTimer,
      .freq_hz = backlightLedcFrequency,
      .clk_cfg = LEDC_AUTO_CLK,
      .deconfigure = false,
  };
  ESP_ERROR_CHECK(ledc_timer_config(&ledcTimerConfig));

  const ledc_channel_config_t ledcChannelConfig = {
      .gpio_num = backlightGpioPin,
      .speed_mode = backlightLedcSpeedMode,
      .channel = backlightLedcChannel,
      .intr_type = LEDC_INTR_DISABLE,
      .timer_sel = backlightLedcTimer,
      .duty = 0,
      .hpoint = 0,
      .flags = {.output_invert = 0},
  };
  ESP_ERROR_CHECK(ledc_channel_config(&ledcChannelConfig));

  return ESP_OK;
}

esp_err_t lcdBacklightSetBrightness(uint32_t percent) {
  percent = percent > 100 ? 100 : percent;
  const uint32_t duty = (backlightLedcDutyMaxValue * percent) / 100;
  ESP_ERROR_CHECK(
      ledc_set_duty(backlightLedcSpeedMode, backlightLedcChannel, duty));
  ESP_ERROR_CHECK(
      ledc_update_duty(backlightLedcSpeedMode, backlightLedcChannel));
  return ESP_OK;
}

esp_err_t lcdBacklightOn(void) {
  return lcdBacklightSetBrightness(100);
}

esp_err_t lcdBacklightOff(void) {
  return lcdBacklightSetBrightness(0);
}

#define LCD_H_RES 240
#define LCD_V_RES 320
#define LCD_BUF_LINES 24
#define LCD_BUF_SIZE (LCD_H_RES * LCD_BUF_LINES * sizeof(uint16_t))
#define LCD_BITS_PIXEL (sizeof(uint16_t) * 8)

#define LCD_PIXEL_CLOCK_HZ (40 * 1000 * 1000)
#define LCD_CMD_BITS (8)
#define LCD_PARAM_BITS (8)

#define LCD_SPI_HOST SPI2_HOST
#define LCD_SPI_CLK (gpio_num_t) GPIO_NUM_14
#define LCD_SPI_MOSI (gpio_num_t) GPIO_NUM_13
#define LCD_SPI_MISO (gpio_num_t) GPIO_NUM_12
#define LCD_DC (gpio_num_t) GPIO_NUM_2
#define LCD_CS (gpio_num_t) GPIO_NUM_15
#define LCD_RESET (gpio_num_t) GPIO_NUM_4
#define LCD_BUSY (gpio_num_t) GPIO_NUM_NC

esp_err_t lcdPanelInit(esp_lcd_panel_io_handle_t* io,
                       esp_lcd_panel_handle_t* panel) {
  // SPI bus init
  const spi_bus_config_t spiBusConfig = {
      .mosi_io_num = LCD_SPI_MOSI,
      .miso_io_num = LCD_SPI_MISO,
      .sclk_io_num = LCD_SPI_CLK,
      .data2_io_num = GPIO_NUM_NC,
      .data3_io_num = GPIO_NUM_NC,
      .data4_io_num = GPIO_NUM_NC,
      .data5_io_num = GPIO_NUM_NC,
      .data6_io_num = GPIO_NUM_NC,
      .data7_io_num = GPIO_NUM_NC,
      .max_transfer_sz = LCD_BUF_SIZE,
      .flags = 0,
      .isr_cpu_id = ESP_INTR_CPU_AFFINITY_AUTO,
      .intr_flags = 0,
  };
  const auto spiInitResult =
      spi_bus_initialize(LCD_SPI_HOST, &spiBusConfig, SPI_DMA_CH_AUTO);
  ESP_RETURN_ON_ERROR(spiInitResult, TAG, "SPI init failed");

  // LCD io create
  const esp_lcd_panel_io_spi_config_t ioConfig = {
      .cs_gpio_num = LCD_CS,
      .dc_gpio_num = LCD_DC,
      .spi_mode = 0,
      .pclk_hz = LCD_PIXEL_CLOCK_HZ,
      .trans_queue_depth = 10,
      .on_color_trans_done = nullptr,
      .user_ctx = nullptr,
      .lcd_cmd_bits = LCD_CMD_BITS,
      .lcd_param_bits = LCD_PARAM_BITS,
      .flags = {},
  };
  const auto ioCreateResult = esp_lcd_new_panel_io_spi(
      (esp_lcd_spi_bus_handle_t)LCD_SPI_HOST, &ioConfig, io);
  ESP_RETURN_ON_ERROR(ioCreateResult, TAG, "New LCD io failed");

  // specific LCD panel create
  const esp_lcd_panel_dev_config_t panelConfig = {
      .reset_gpio_num = LCD_RESET,
      // this seems to be inverted BGR => RGB and vise versa
      .rgb_ele_order = LCD_RGB_ELEMENT_ORDER_BGR,
      // this seems to have no effect, so we switch ending manually when
      // composing color
      .data_endian = LCD_RGB_DATA_ENDIAN_LITTLE,
      .bits_per_pixel = LCD_BITS_PIXEL,
      .flags = {.reset_active_high = 1},
      .vendor_config = nullptr,
  };
  const auto panelCreateResult =
      esp_lcd_new_panel_ili9341(*io, &panelConfig, panel);
  ESP_RETURN_ON_ERROR(panelCreateResult, TAG, "New ili9341 LCD panel failed");

  // panel reset & init
  const auto panelResetResult = esp_lcd_panel_reset(*panel);
  ESP_RETURN_ON_ERROR(panelResetResult, TAG, "Panel reset failed");
  const auto panelInitResult = esp_lcd_panel_init(*panel);
  ESP_RETURN_ON_ERROR(panelInitResult, TAG, "Panel init failed");

  // turn it on
  const auto panelTurnOnResult = esp_lcd_panel_disp_on_off(*panel, true);
  ESP_RETURN_ON_ERROR(panelTurnOnResult, TAG, "Panel turn on failed");

  return ESP_OK;
}

LcdPanel LcdPanel::init() {
  esp_lcd_panel_io_handle_t lcdIo;
  esp_lcd_panel_handle_t lcdPanel;
  lcdPanelInit(&lcdIo, &lcdPanel);
  return LcdPanel(lcdIo, lcdPanel, LCD_H_RES, LCD_V_RES);
}

void LcdPanel::mirror(bool mirrorX, bool mirrorY) {
  esp_lcd_panel_mirror(lcdPanel, mirrorX, mirrorY);
}

void LcdPanel::swapXY(bool swap) {
  swappedXY = swap;
  esp_lcd_panel_swap_xy(lcdPanel, swap);
}

void LcdPanel::drawBitmap(uint16_t xStart,
                          uint16_t yStart,
                          uint16_t xEnd,
                          uint16_t yEnd,
                          const void* colorData) {
  esp_lcd_panel_draw_bitmap(lcdPanel, xStart, yStart, xEnd, yEnd, colorData);
}

void LcdPanel::drawSpriteX(const OffsetVec2 offset, const Sprite& sprite) {

}

void LcdPanel::drawSprite(const OffsetVec2 offset, const Sprite& sprite) {
  uint16_t xStart = std::max<int16_t>(0, offset.x().v());
  uint16_t yStart = std::max<int16_t>(0, offset.y().v());
  xStart = fixXStart(xStart);
  yStart = fixYStart(yStart);
  const uint16_t xEnd = fixXEnd(xStart, xStart + sprite.size().width().v());
  const uint16_t yEnd = fixYEnd(yStart, yStart + sprite.size().height().v());
  const uint16_t drawWidth = xEnd - xStart;
  const uint16_t drawHeight = yEnd - yStart;
  const uint16_t linesPerBuffer = pixelsPerBuffer / drawWidth;
  uint16_t sentLines = 0;
  while (sentLines != drawHeight) {
    const auto buffer = getNextBuffer();
    const uint16_t bufferYStart = yStart + sentLines;
    const uint16_t bufferYEnd =
        std::min<uint16_t>(bufferYStart + linesPerBuffer, yEnd);
    const uint16_t bufferLines = bufferYEnd - bufferYStart;
    for (int y = 0; y < bufferLines; y++) {
      const uint16_t absoluteLineY = sentLines + y;
      const auto spriteLine = sprite.getLine(absoluteLineY);
      for (int x = 0; x < drawWidth; x++) {
        buffer[y * drawWidth + x] = spriteLine[x];
      }
    }
    esp_lcd_panel_draw_bitmap(lcdPanel, xStart, bufferYStart, xEnd, bufferYEnd,
                              buffer);
    sentLines += bufferLines;
  }
}

void LcdPanel::fillRect(const Rect2& rect, const LcdColor color) {
  const auto start = rect.start();
  uint16_t xStart = std::max<int16_t>(0, start.x().v());
  uint16_t yStart = std::max<int16_t>(0, start.y().v());
  xStart = fixXStart(xStart);
  yStart = fixYStart(yStart);

  const auto end = rect.start() + rect.size();
  uint16_t xEnd = std::max<int16_t>(0, end.x().v());
  uint16_t yEnd = std::max<int16_t>(0, end.y().v());
  xEnd = fixXEnd(xStart, xEnd);
  yEnd = fixYEnd(yStart, yEnd);

  const uint16_t rWidth = xEnd - xStart;
  const uint16_t rHeight = yEnd - yStart;
  const uint32_t rectPixels = rWidth * rHeight;
  const uint16_t linesPerBuffer = pixelsPerBuffer / rWidth;
  uint16_t sentLines = 0;
  while (sentLines != rHeight) {
    const auto buffer = getNextBuffer();
    for (int i = 0; i < pixelsPerBuffer && i < rectPixels; i++) {
      buffer[i] = color;
    }
    const uint16_t bufferYStart = yStart + sentLines;
    const uint16_t bufferYEnd =
        std::min<uint16_t>(bufferYStart + linesPerBuffer, yEnd);
    esp_lcd_panel_draw_bitmap(lcdPanel, xStart, bufferYStart, xEnd, bufferYEnd,
                              buffer);
    sentLines += bufferYEnd - bufferYStart;
  }
}

void LcdPanel::clear(LcdColor color) {
  fillRect(
      Rect2(OffsetVec2(0, 0), SizeVec2(getScreenWidth(), getScreenHeight())),
      color);
}
