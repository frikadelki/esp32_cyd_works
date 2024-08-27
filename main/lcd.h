#pragma once

#include <esp_err.h>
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

  static const uint8_t lineBuffersCount = 2;
  LcdColor* lineBuffers;
  uint8_t nextLineBufferIndex;

  LcdPanel(esp_lcd_panel_io_handle_t lcdIo,
           esp_lcd_panel_handle_t lcdPanel,
           uint16_t width,
           uint16_t height)
      : lcdIo(lcdIo), lcdPanel(lcdPanel), width(width), height(height) {
    auto rawLineBuffers = malloc(lineBuffersCount * width * sizeof(LcdColor));
    lineBuffers = reinterpret_cast<LcdColor*>(rawLineBuffers);
    nextLineBufferIndex = 0;
  }

  LcdColor* getNextLineBuffer() {
     const auto buffer = &lineBuffers[nextLineBufferIndex * width];
     nextLineBufferIndex = (nextLineBufferIndex + 1) % lineBuffersCount;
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
};
