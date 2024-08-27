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

const auto ballColor1 = lcdColor(0, 63, 31);
const auto ballColor2 = lcdColor(15, 31, 0);
bool ballColorFlip = false;
const uint16_t ballSize = 64;
uint16_t ballX = 0;
uint16_t ballY = 0;
int16_t ballDx = 1;
int16_t ballDy = 1;

void ballInit(LcdPanel& lcdPanel) {
  ballX = lcdPanel.getWidth() / 2 - ballSize / 2;
  ballY = lcdPanel.getHeight() / 2 - ballSize / 2;
}

void ballDraw(LcdPanel& lcdPanel) {
  const auto xEnd = ballX + ballSize + 1;
  const auto yEnd = ballY + ballSize + 1;
  LcdColor ballColor;
  if (ballColorFlip) {
    ballColor = ballColor1;
  } else {
    ballColor = ballColor2;
  }
  ballColorFlip = !ballColorFlip;
  lcdPanel.fillRect(ballX, ballY, xEnd, yEnd, ballColor);
}

void ballStep(LcdPanel& lcdPanel) {
  if ((ballDx < 0 && ballX < -ballDx) ||
      (ballX + ballSize >= lcdPanel.getWidth())) {
    ballDx = -ballDx;
  }
  if ((ballDy < 0 && ballY < -ballDy) ||
      (ballY + ballSize >= lcdPanel.getHeight())) {
    ballDy = -ballDy;
  }
  ballX += ballDx;
  ballY += ballDy;
}

extern "C" void app_main(void) {
  lcdBacklightInit();
  lcdBacklightSetBrightness(50);

  auto lcdPanel = LcdPanel::init();

  const uint16_t c1 = lcdColor(21, 63, 0);
  const uint16_t c2 = lcdColor(31, 63, 31);
  lcdPanel.fillRect(10, 10, 110, 310, c1);
  lcdPanel.fillRect(130, 10, 230, 310, c2);
  vTaskDelay(pdMS_TO_TICKS(2000));

  lcdPanel.clear(lcdColor(21, 21, 21));
  vTaskDelay(pdMS_TO_TICKS(2000));

  ballInit(lcdPanel);
  ballDraw(lcdPanel);
  vTaskDelay(pdMS_TO_TICKS(2000));

  while (true) {
    ballStep(lcdPanel);
    ballDraw(lcdPanel);
    vTaskDelay(pdMS_TO_TICKS(100));
  }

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
