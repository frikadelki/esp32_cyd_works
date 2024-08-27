#pragma once

#include <esp_err.h>
#include <esp_heap_caps.h>
#include <esp_lcd_types.h>

esp_err_t lcdBacklightInit(void);
esp_err_t lcdBacklightSetBrightness(uint32_t percent);
esp_err_t lcdBacklightOn(void);
esp_err_t lcdBacklightOff(void);

typedef uint16_t LcdColor;

inline LcdColor lcdColor(uint8_t r, uint8_t g, uint8_t b) {
  const uint16_t rgb = static_cast<uint16_t>((r & 0b011111) << 11) |
                       static_cast<uint16_t>((g & 0b111111) << 5) |
                       static_cast<uint16_t>((b & 0b011111) << 0);
  return ((rgb & 0xFF) << 8) | ((rgb >> 8) & 0xFF);
}

class LcdPanel {
  const esp_lcd_panel_io_handle_t lcdIo;
  const esp_lcd_panel_handle_t lcdPanel;

  const uint16_t width;
  const uint16_t height;

  static const uint8_t buffersCount = 2;
  static const uint8_t bufferLinesCount = 16;
  uint16_t bufferSize;
  LcdColor* buffersMemory;
  uint8_t nextBufferIndex;

  LcdPanel(esp_lcd_panel_io_handle_t lcdIo,
           esp_lcd_panel_handle_t lcdPanel,
           uint16_t width,
           uint16_t height)
      : lcdIo(lcdIo), lcdPanel(lcdPanel), width(width), height(height) {
    allocateBuffers();
  }

  void allocateBuffers() {
    bufferSize = bufferLinesCount * width * sizeof(LcdColor);
    const uint16_t buffersSize = buffersCount * bufferSize;
    auto rawLineBuffers = heap_caps_malloc(buffersSize, MALLOC_CAP_DMA);
    buffersMemory = reinterpret_cast<LcdColor*>(rawLineBuffers);
    nextBufferIndex = 0;
  }

  LcdColor* getNextBuffer() {
    const auto buffer = &buffersMemory[nextBufferIndex * bufferSize];
    nextBufferIndex = (nextBufferIndex + 1) % buffersCount;
    return buffer;
  }

 public:
  static LcdPanel init();

  uint16_t getWidth() { return width; }

  uint16_t getHeight() { return height; }

  void mirror(bool mirrorX, bool mirrorY);

  void swapXY(bool swap);

  void drawBitmap(uint16_t xStart,
                  uint16_t yStart,
                  uint16_t xEnd,
                  uint16_t yEnd,
                  const void* colorData);

  void fillRect(uint16_t xStart,
                uint16_t yStart,
                uint16_t xEnd,
                uint16_t yEnd,
                LcdColor color);

  void clear(LcdColor color);
};
