#include <driver/gpio.h>
#include <driver/ledc.h>
#include <esp_lcd_panel_ops.h>
#include <esp_log.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <rom/ets_sys.h>

#include "cyd_builtin_led.h"
#include "lcd.h"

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

extern "C" void app_main(void) {
  lcdBacklightInit();
  lcdBacklightSetBrightness(50);

  auto lcdPanel = LcdPanel::init();

  const uint16_t c1 = lcdColor(21, 63, 0);
  const uint16_t c2 = lcdColor(31, 63, 31);
  lcdPanel.fillRect(10, 10, 110, 310, c1);
  lcdPanel.fillRect(130, 10, 230, 310, c2);

  // leds blinking
  leds.reset();

  leds.pwmInitTimer();
  leds.pwmStartLed(CydBuiltinLedRed);
  leds.pwmStartLed(CydBuiltinLedGreen);
  leds.pwmStartLed(CydBuiltinLedBlue);

  vTaskDelay(pdMS_TO_TICKS(2000));

  while (true) {
    cycleLed(CydBuiltinLedRed, 1000);
    cycleLed(CydBuiltinLedGreen, 1000);
    cycleLed(CydBuiltinLedBlue, 1000);
  }
}
