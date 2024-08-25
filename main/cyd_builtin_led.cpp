#include "cyd_builtin_led.h"

static const gpio_num_t ledsGpioPins[] = {
    CydBuiltinLeds::gpioPinLed1,
    CydBuiltinLeds::gpioPinLed2,
    CydBuiltinLeds::gpioPinLed3,
};
static const auto ledsGpioPinsCount = sizeof(ledsGpioPins) / sizeof(gpio_num_t);

CydBuiltinLeds::CydBuiltinLeds() {}

void CydBuiltinLeds::reset() {
  for (int i = 0; i < ledsGpioPinsCount; i++) {
    const auto led = ledsGpioPins[i];
    gpio_reset_pin(led);
    gpio_set_direction(led, GPIO_MODE_OUTPUT);
    gpio_set_level(led, 1);
  }
}

void CydBuiltinLeds::setEnabled(CydBuiltinLed led, bool enabled) {
  if (led >= ledsGpioPinsCount) {
    return;
  }
  const auto pin = ledsGpioPins[led];
  gpio_set_level(pin, enabled ? 0 : 1);
}
