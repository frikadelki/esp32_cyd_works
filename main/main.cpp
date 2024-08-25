#include <esp_log.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <rom/ets_sys.h>
#include "driver/gpio.h"

const gpio_num_t led1 = GPIO_NUM_4;
const gpio_num_t led2 = GPIO_NUM_16;
const gpio_num_t led3 = GPIO_NUM_17;

const gpio_num_t allLeds[] = {led1, led2, led3};
const auto allLedsCount = sizeof(allLeds) / sizeof(gpio_num_t);

const gpio_num_t leds[] = {led1, led2, led3};
const auto ledsCount = sizeof(leds) / sizeof(gpio_num_t);

extern "C" void app_main(void) {
  for (int i = 0; i < allLedsCount; i++) {
    const auto led = allLeds[i];
    gpio_reset_pin(led);
    gpio_set_direction(led, GPIO_MODE_OUTPUT);
    gpio_set_level(led, 1);
  }

  auto activeLed = 0;
  while (true) {
    const auto led = leds[activeLed];
    activeLed = (activeLed + 1) % ledsCount;
    gpio_set_level(led, 0);
    vTaskDelay(pdMS_TO_TICKS(1000));
    gpio_set_level(led, 1);
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}
