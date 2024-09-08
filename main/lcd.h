#pragma once

#include <algorithm>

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
  bool swappedXY;

  // 240 * 24 * 2 = 11520 = 320 * 18 * 2
  static const uint8_t buffersCount = 2;
  static const uint8_t bufferLinesCount = 24;
  uint32_t pixelsPerBuffer;
  LcdColor* buffersMemory;
  uint8_t nextBufferIndex;

  LcdPanel(esp_lcd_panel_io_handle_t lcdIo,
           esp_lcd_panel_handle_t lcdPanel,
           uint16_t width,
           uint16_t height)
      : lcdIo(lcdIo),
        lcdPanel(lcdPanel),
        screenWidth(width),
        screenHeight(height),
        swappedXY(false) {
    allocateBuffers();
  }

  void allocateBuffers() {
    pixelsPerBuffer = bufferLinesCount * screenWidth;
    const uint32_t rawBuffersSize =
        buffersCount * pixelsPerBuffer * sizeof(LcdColor);
    const auto rawLineBuffers =
        heap_caps_malloc(rawBuffersSize, MALLOC_CAP_DMA);
    buffersMemory = reinterpret_cast<LcdColor*>(rawLineBuffers);
    nextBufferIndex = 0;
  }

  LcdColor* getNextBuffer() {
    const auto buffer = &buffersMemory[nextBufferIndex * pixelsPerBuffer];
    nextBufferIndex = (nextBufferIndex + 1) % buffersCount;
    return buffer;
  }

  inline uint16_t fixXStart(uint16_t xStart) {
    return std::min<uint16_t>(xStart, getScreenWidth() - 1);
  }

  inline uint16_t fixXEnd(uint16_t xStart, uint16_t xEnd) {
    xEnd = std::min<uint16_t>(xEnd, getScreenWidth());
    xEnd = std::max<uint16_t>(xEnd, xStart + 1);
    return xEnd;
  }

  inline uint16_t fixYStart(uint16_t yStart) {
    return std::min<uint16_t>(yStart, getScreenHeight() - 1);
  }

  inline uint16_t fixYEnd(uint16_t yStart, uint16_t yEnd) {
    yEnd = std::min<uint16_t>(yEnd, getScreenHeight());
    yEnd = std::max<uint16_t>(yEnd, yStart + 1);
    return yEnd;
  }

 public:
  static LcdPanel init();

  uint16_t getScreenWidth() {
    if (swappedXY) {
      return screenHeight;
    } else {
      return screenWidth;
    }
  }

  uint16_t getScreenHeight() {
    if (swappedXY) {
      return screenWidth;
    } else {
      return screenHeight;
    }
  }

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
