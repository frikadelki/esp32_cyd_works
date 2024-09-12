#pragma once

#include <malloc.h>
#include <cstdint>

#include "lcd_color.h"
#include "vec2.h"

class Sprite {
  SizeVec2 _size;

  uint32_t bufferSize;

  LcdColor* buffer;

 public:
  Sprite(const SizeVec2& size) : _size(size) {
    bufferSize = size.width().v() * size.height().v() * sizeof(LcdColor);
    buffer = reinterpret_cast<LcdColor*>(malloc(bufferSize));
  }

  ~Sprite() { free(buffer); }

  SizeVec2 size() { return _size; }

  LcdColor* getLine(uint16_t y) { return &buffer[y * _size.width().v()]; }

  void fill(LcdColor color) {
    const uint32_t pixelsPerBuffer = bufferSize / sizeof(LcdColor);
    for (int i = 0; i < pixelsPerBuffer; i++) {
      buffer[i] = color;
    }
    const auto width = _size.width().v();
    const auto height = _size.height().v();
    for (int x = 0; x < width; x++) {
      for (int y = 0; y < height; y++) {
        if (x == y || x == width - 1 - y) {
          buffer[y * width + x] = 0;
        }
      }
    }
  }
};
