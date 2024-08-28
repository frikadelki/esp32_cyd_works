#pragma once

#include <esp_err.h>
#include <esp_heap_caps.h>
#include <esp_lcd_types.h>

#include "lcd_color.h"
#include "sprite.h"

esp_err_t lcdBacklightInit(void);
esp_err_t lcdBacklightSetBrightness(uint32_t percent);
esp_err_t lcdBacklightOn(void);
esp_err_t lcdBacklightOff(void);

class LcdPanel {
  const esp_lcd_panel_io_handle_t lcdIo;
  const esp_lcd_panel_handle_t lcdPanel;

  const uint16_t screenWidth;
  const uint16_t screenHeight;

  static const uint8_t buffersCount = 2;
  static const uint8_t bufferLinesCount = 16;
  uint32_t bufferSize;
  LcdColor* buffersMemory;
  uint8_t nextBufferIndex;

  LcdPanel(esp_lcd_panel_io_handle_t lcdIo,
           esp_lcd_panel_handle_t lcdPanel,
           uint16_t width,
           uint16_t height)
      : lcdIo(lcdIo),
        lcdPanel(lcdPanel),
        screenWidth(width),
        screenHeight(height) {
    allocateBuffers();
  }

  void allocateBuffers() {
    bufferSize = bufferLinesCount * screenWidth * sizeof(LcdColor);
    const uint16_t buffersSize = buffersCount * bufferSize;
    auto rawLineBuffers = heap_caps_malloc(buffersSize, MALLOC_CAP_DMA);
    buffersMemory = reinterpret_cast<LcdColor*>(rawLineBuffers);
    nextBufferIndex = 0;
  }

  LcdColor* getNextBuffer() {
    const auto buffer =
        &buffersMemory[nextBufferIndex * bufferSize / sizeof(LcdColor)];
    nextBufferIndex = (nextBufferIndex + 1) % buffersCount;
    return buffer;
  }

 public:
  static LcdPanel init();

  uint16_t getScreenWidth() { return screenWidth; }

  uint16_t getScreenHeight() { return screenHeight; }

  void mirror(bool mirrorX, bool mirrorY);

  void swapXY(bool swap);

  void drawBitmap(uint16_t xStart,
                  uint16_t yStart,
                  uint16_t xEnd,
                  uint16_t yEnd,
                  const void* colorData);

  void drawSprite(uint16_t xStart, uint16_t yStart, Sprite& sprite);

  void fillRect(uint16_t xStart,
                uint16_t yStart,
                uint16_t xEnd,
                uint16_t yEnd,
                LcdColor color);

  void clear(LcdColor color);
};
