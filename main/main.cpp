#include <driver/ledc.h>
#include <esp_log.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <rom/ets_sys.h>
#include "driver/gpio.h"

#include "cyd_builtin_led.h"

const CydBuiltinLed cycleLeds[] = {
    CydBuiltinLedRed,
    CydBuiltinLedGreen,
    CydBuiltinLedBlue,
};
const auto cycleLedsCount = sizeof(cycleLeds) / sizeof(CydBuiltinLed);

extern "C" void app_main(void) {
  CydBuiltinLeds leds;
  leds.reset();

  leds.pwmInitTimer();
  leds.pwmStartLed(CydBuiltinLedGreen);
  for (int i = 0; i < 10; i++) {
    leds.pwmSetDutyPercent(CydBuiltinLedGreen, i * 10);
    vTaskDelay(pdMS_TO_TICKS(1000));
  }

  leds.setEnabled(CydBuiltinLedRed, true);
  vTaskDelay(pdMS_TO_TICKS(1000));
  leds.pwmStopLed(CydBuiltinLedGreen);

  while (true) {
    vTaskDelay(pdMS_TO_TICKS(1000));
    leds.setEnabled(CydBuiltinLedBlue, true);
    vTaskDelay(pdMS_TO_TICKS(1000));
    leds.setEnabled(CydBuiltinLedBlue, false);
  }
}
