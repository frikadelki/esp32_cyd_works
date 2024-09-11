#pragma once

#include <malloc.h>
#include <cstdint>

#include "lcd_color.h"

class Sprite {
 public:
  const uint16_t width;
  const uint16_t height;

 private:
  uint32_t bufferSize;
  LcdColor* buffer;

 public:
  Sprite(uint16_t width, uint16_t height) : width(width), height(height) {
    bufferSize = width * height * sizeof(LcdColor);
    buffer = reinterpret_cast<LcdColor*>(malloc(bufferSize));
  }

  ~Sprite() { free(buffer); }

  LcdColor* getLine(uint16_t y) { return &buffer[y * width]; }

  void fill(LcdColor color) {
    const uint32_t pixelsPerBuffer = bufferSize / sizeof(LcdColor);
    for (int i = 0; i < pixelsPerBuffer; i++) {
      buffer[i] = color;
    }
    for (int x = 0; x < width; x++) {
      for (int y = 0; y < height; y++) {
        if (x == y || x == width - 1 - y) {
          buffer[y * width + x] = 0;
        }
      }
    }
  }
};
