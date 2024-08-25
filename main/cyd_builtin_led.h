#pragma once

#include <driver/gpio.h>

typedef enum {
  CydBuiltinLedRed,
  CydBuiltinLedGreen,
  CydBuiltinLedBlue,
  CydBuiltinLedCount,
} CydBuiltinLed;

class CydBuiltinLeds {
 public:
  static const gpio_num_t gpioPinLed1 = GPIO_NUM_4;
  static const gpio_num_t gpioPinLed2 = GPIO_NUM_16;
  static const gpio_num_t gpioPinLed3 = GPIO_NUM_17;

  CydBuiltinLeds();

  void reset();

  void setEnabled(CydBuiltinLed led, bool enabled);
};
