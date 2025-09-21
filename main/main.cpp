#include <driver/gpio.h>
#include <driver/ledc.h>
#include <esp_lcd_panel_ops.h>
#include <esp_log.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <rom/ets_sys.h>

#include "app/pong.h"
#include "cyd_builtin_led.h"
#include "lcd.h"
#include "touch.h"
#include "utils.h"

const CydBuiltinLed cycleLeds[] = {
    CydBuiltinLedRed,
    CydBuiltinLedGreen,
    CydBuiltinLedBlue,
};
const auto cycleLedsCount = sizeof(cycleLeds) / sizeof(CydBuiltinLed);

CydBuiltinLeds leds;

void cycleLed(CydBuiltinLed led, uint32_t timeMs) {
  const auto percents = 100;
  const auto stepMs = timeMs / (percents * 2);
  for (int i = 1; i <= percents; i++) {
    leds.pwmSetDutyPercent(led, i);
    ets_delay_us(stepMs * 1000);
  }
  for (int i = 1; i <= percents; i++) {
    leds.pwmSetDutyPercent(led, percents - i);
    ets_delay_us(stepMs * 1000);
  }
}

void runAutoPong(LcdPanel& lcd, TouchPanel& touch);

extern "C" void app_main(void) {
  printChipInfo();
  printMemoryInfo("Start");

  lcdBacklightInit();
  lcdBacklightSetBrightness(75);
  printMemoryInfo("After LCD backlight");

  auto lcdPanel = LcdPanel::init();
  lcdPanel.swapXY(true);
  lcdPanel.mirror(true, true);
  printMemoryInfo("After LCD panel init");

  auto touchPanel = TouchPanel::init();
  printMemoryInfo("After touch panel init");

  const uint16_t c1 = lcdColor(21, 63, 0);
  const uint16_t c2 = lcdColor(31, 63, 31);
  lcdPanel.fillRect(Rect2(OffsetVec2(10, 10), SizeVec2(220, 100)), c1);
  lcdPanel.fillRect(Rect2(OffsetVec2(10, 130), SizeVec2(250, 100)), c2);
  printMemoryInfo("After 2 fill rects");
  vTaskDelay(pdMS_TO_TICKS(2000));

  lcdPanel.clear(lcdColor(21, 21, 21));
  printMemoryInfo("After clear");
  vTaskDelay(pdMS_TO_TICKS(2000));

  runAutoPong(lcdPanel, touchPanel);

  // leds blinking
  leds.reset();
  leds.pwmInitTimer();
  leds.pwmStartLed(CydBuiltinLedRed);
  leds.pwmStartLed(CydBuiltinLedGreen);
  leds.pwmStartLed(CydBuiltinLedBlue);
  while (true) {
    cycleLed(CydBuiltinLedRed, 1000);
    cycleLed(CydBuiltinLedGreen, 1000);
    cycleLed(CydBuiltinLedBlue, 1000);
  }
}

void runAutoPong(LcdPanel& lcd, TouchPanel& touch) {
  const auto gridSize = SizeVec2(lcd.getScreenWidth(), lcd.getScreenHeight());
  AutoPongGame game = AutoPongGame(gridSize);
  printMemoryInfo("After pong init");

  game.drawX(lcd);
  vTaskDelay(pdMS_TO_TICKS(1000));

  game.draw(lcd);
  vTaskDelay(pdMS_TO_TICKS(1000));

  while (true) {
    game.step();
    game.draw(lcd);
    touch.readAndPrintPoint();
    vTaskDelay(5);
  }
}
