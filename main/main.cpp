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

  auto activeLedIndex = 0;
  while (true) {
    const auto led = cycleLeds[activeLedIndex];
    activeLedIndex = (activeLedIndex + 1) % cycleLedsCount;
    leds.setEnabled(led, true);
    vTaskDelay(pdMS_TO_TICKS(1000));
    leds.setEnabled(led, false);
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

