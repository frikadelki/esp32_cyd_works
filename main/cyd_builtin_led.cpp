#include "cyd_builtin_led.h"
#include <driver/ledc.h>

static const gpio_num_t ledsGpioPins[] = {
    CydBuiltinLeds::gpioPinLed1,
    CydBuiltinLeds::gpioPinLed2,
    CydBuiltinLeds::gpioPinLed3,
};
static const auto ledsGpioPinsCount = sizeof(ledsGpioPins) / sizeof(gpio_num_t);

const ledc_mode_t ledcSpeedMode = LEDC_HIGH_SPEED_MODE;
const ledc_timer_bit_t ledcDutyResolution = LEDC_TIMER_13_BIT;
const uint32_t ledcDutyMaxValue = ((1 << ledcDutyResolution) - 1);
const ledc_timer_t ledcTimer = LEDC_TIMER_0;
const uint32_t ledcFrequency = 4000;
static const ledc_channel_t ledcLedsChannels[] = {
    LEDC_CHANNEL_0,
    LEDC_CHANNEL_1,
    LEDC_CHANNEL_2,
};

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

void CydBuiltinLeds::pwmInitTimer() {
  ledc_timer_config_t ledc_timer = {
      .speed_mode = ledcSpeedMode,
      .duty_resolution = ledcDutyResolution,
      .timer_num = ledcTimer,
      .freq_hz = ledcFrequency,
      .clk_cfg = LEDC_AUTO_CLK,
      .deconfigure = false,
  };
  ESP_ERROR_CHECK(ledc_timer_config(&ledc_timer));
}

void CydBuiltinLeds::pwmStartLed(CydBuiltinLed led) {
  if (led >= ledsGpioPinsCount) {
    return;
  }
  const auto pin = ledsGpioPins[led];
  const auto channel = ledcLedsChannels[led];
  ledc_channel_config_t ledc_channel = {
      .gpio_num = pin,
      .speed_mode = ledcSpeedMode,
      .channel = channel,
      .intr_type = LEDC_INTR_DISABLE,
      .timer_sel = ledcTimer,
      .duty = 0,
      .hpoint = 0,
      .flags = {.output_invert = 1},
  };
  ESP_ERROR_CHECK(ledc_channel_config(&ledc_channel));
}

void CydBuiltinLeds::pwmStopLed(CydBuiltinLed led) {
  if (led >= ledsGpioPinsCount) {
    return;
  }
  const auto channel = ledcLedsChannels[led];
  ESP_ERROR_CHECK(ledc_stop(ledcSpeedMode, channel, 0));
}

void CydBuiltinLeds::pwmSetDuty(CydBuiltinLed led, uint32_t duty) {
  duty = duty > ledcDutyMaxValue ? ledcDutyMaxValue : duty;
  const auto channel = ledcLedsChannels[led];
  ESP_ERROR_CHECK(ledc_set_duty(ledcSpeedMode, channel, duty));
  ESP_ERROR_CHECK(ledc_update_duty(ledcSpeedMode, channel));
}

void CydBuiltinLeds::pwmSetDutyPercent(CydBuiltinLed led, uint32_t percent) {
  percent = percent > 100 ? 100 : percent;
  const auto duty = ledcDutyMaxValue * percent / 100;
  pwmSetDuty(led, duty);
}
