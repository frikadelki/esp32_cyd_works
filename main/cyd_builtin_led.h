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

  void pwmInitTimer();

  void pwmStartLed(CydBuiltinLed led);

  void pwmStopLed(CydBuiltinLed led);

  void pwmSetDuty(CydBuiltinLed led, uint32_t duty);

  void pwmSetDutyPercent(CydBuiltinLed led, uint32_t percent);
};
