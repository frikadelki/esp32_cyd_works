#pragma once

#include <malloc.h>
#include <algorithm>
#include <cstdint>

#include "lcd_color.h"
#include "vec2.h"

class Sprite {
  SizeVec2 _size;

  uint32_t bufferSize;

  LcdColor* buffer;

  LcdColor* _getLine(uint16_t y) const {
    return &buffer[y * _size.width().v()];
  }

 public:
  Sprite(const SizeVec2& size) : _size(size) {
    bufferSize = size.width().v() * size.height().v() * sizeof(LcdColor);
    buffer = reinterpret_cast<LcdColor*>(malloc(bufferSize));
  }

  ~Sprite() { free(buffer); }

  SizeVec2 size() const { return _size; }

  LcdColor const* getLine(uint16_t y) const { return _getLine(y); }

  void fill(LcdColor color) {
    const uint32_t pixelsPerBuffer = bufferSize / sizeof(LcdColor);
    for (int i = 0; i < pixelsPerBuffer; i++) {
      buffer[i] = color;
    }
  }

  void drawLineX(const OffsetScalar& y,
                 const Rect1& xRect,
                 const LcdColor color) {
    if (y < 0 || y > OffsetScalar(_size.height())) {
      return;
    }
    for (int16_t x = xRect.start().v();
         x <= xRect.end().v() && x < _size.width().v(); x++) {
      if (x >= 0) {
        _getLine(y.v())[x] = color;
      }
    }
  }

  void drawLineY(const OffsetScalar& x,
                 const Rect1& yRect,
                 const LcdColor color) {
    if (x < 0 || x > OffsetScalar(_size.width())) {
      return;
    }
    for (int16_t y = yRect.start().v();
         y <= yRect.end().v() && y < _size.height().v(); y++) {
      if (y >= 0) {
        _getLine(y)[x.v()] = color;
      }
    }
  }

  void drawRect(const Rect2& rect, const LcdColor color) {
    drawLineX(rect.start().y(), rect.xRect(), color);
    drawLineX(rect.end().y(), rect.xRect(), color);
    drawLineY(rect.start().x(), rect.yRect(), color);
    drawLineY(rect.end().x(), rect.yRect(), color);
  }

  void drawCross(LcdColor color) {
    const auto width = _size.width().v();
    const auto height = _size.height().v();
    for (int x = 0; x < width; x++) {
      for (int y = 0; y < height; y++) {
        if (x == y || x == width - 1 - y) {
          buffer[y * width + x] = color;
        }
      }
    }
  }
};
