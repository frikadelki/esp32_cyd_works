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

const auto ballColor1 = lcdColor(0, 63, 31);
const auto ballColor2 = lcdColor(15, 31, 0);
bool ballColorFlip = false;
const uint16_t ballSize = 64;
uint16_t ballX = 0;
uint16_t ballY = 0;
int16_t ballDx = 1;
int16_t ballDy = 1;
Sprite ballSprite(ballSize, ballSize);

void ballInit(LcdPanel& lcdPanel) {
  ballX = lcdPanel.getScreenWidth() / 2 - ballSize / 2;
  ballY = lcdPanel.getScreenHeight() / 2 - ballSize / 2;
}

void ballDraw(LcdPanel& lcdPanel) {
  LcdColor ballColor;
  if (ballColorFlip) {
    ballColor = ballColor1;
  } else {
    ballColor = ballColor2;
  }
  ballColorFlip = !ballColorFlip;
  ballSprite.fill(ballColor);
  lcdPanel.drawSprite(ballX, ballY, ballSprite);
}

void ballStep(LcdPanel& lcdPanel) {
  if ((ballDx < 0 && ballX < -ballDx) ||
      (ballX + ballSize >= lcdPanel.getScreenWidth())) {
    ballDx = -ballDx;
  }
  if ((ballDy < 0 && ballY < -ballDy) ||
      (ballY + ballSize >= lcdPanel.getScreenHeight())) {
    ballDy = -ballDy;
  }
  ballX += ballDx;
  ballY += ballDy;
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
  lcdPanel.fillRect(10, 10, 250, 110, c1);
  lcdPanel.fillRect(10, 130, 270, 230, c2);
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
  game.draw(lcd);
  vTaskDelay(pdMS_TO_TICKS(1000));
  while (true) {
    game.step();
    game.draw(lcd);
    touch.readAndPrintPoint();
    vTaskDelay(10);
  }
}
