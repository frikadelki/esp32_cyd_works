#pragma once

#include <algorithm>
#include <cstdint>

#include "lcd.h"
#include "sprite.h"

typedef int16_t AxisScalar;

struct AxisValue {
  AxisScalar value;

  AxisValue(AxisScalar value) : value(value) {}

  AxisValue operator-() const { return AxisValue(-value); }

  bool operator==(const AxisValue& other) const { return value == other.value; }

  bool operator<(const AxisValue& other) const { return value < other.value; }

  bool operator<=(const AxisValue& other) const { return value <= other.value; }

  bool operator>(const AxisValue& other) const { return value > other.value; }

  AxisValue operator+(const AxisValue& other) const {
    return AxisValue(value + other.value);
  }

  AxisValue operator-(const AxisValue& other) const {
    return AxisValue(value - other.value);
  }

  AxisValue operator/(AxisScalar scalar) const {
    return AxisValue(value / scalar);
  }
};

class Vec2 {
  AxisValue _x;

  AxisValue _y;

 public:
  Vec2() : _x(0), _y(0) {}

  Vec2(int16_t x, int16_t y) : _x(x), _y(y) {}

  Vec2(AxisValue x, AxisValue y) : _x(x), _y(y) {}

  AxisValue x() { return _x; }

  AxisValue y() { return _y; }

  AxisValue width() { return _x; }

  AxisValue height() { return _y; }

  Vec2 operator-(const Vec2& other) const {
    return Vec2(_x - other._x, _y - other._y);
  }

  Vec2 operator/(AxisScalar scalar) const {
    return Vec2(_x / scalar, _y / scalar);
  }
};

class AutoPongGame {
  Vec2 gridSize;

  Vec2 ballSize;

  Vec2 ballStart;

  Vec2 ballSpeed;

  Sprite ballSprite;

  bool evenOdd;

 public:
  AutoPongGame(Vec2 gridSize)
      : gridSize(gridSize),
        ballSize(64, 64),
        ballStart((gridSize - ballSize) / 2),
        ballSpeed(1, 1),
        ballSprite(ballSize.x().value, ballSize.y().value),
        evenOdd(false) {}

  void step() {
    AxisValue ballSpeedX = ballSpeed.x();
    AxisValue nextXStart =
        doo(0, gridSize.width(), ballSize.width(), ballStart.x(), ballSpeedX);
    if (nextXStart == ballStart.x()) {
      ballSpeedX = -ballSpeedX;
    }

    AxisValue ballSpeedY = ballSpeed.y();
    AxisValue nextYStart =
        doo(0, gridSize.height(), ballSize.height(), ballStart.y(), ballSpeedY);
    if (nextYStart == ballStart.y()) {
      ballSpeedY = -ballSpeedY;
    }

    ballStart = Vec2(nextXStart, nextYStart);
    ballSpeed = Vec2(ballSpeedX, ballSpeedY);
  }

  void draw(LcdPanel& lcd) {
    if (evenOdd) {
      ballSprite.fill(lcdColor(0, 31, 31));
    } else {
      ballSprite.fill(lcdColor(31, 31, 0));
    }
    evenOdd = !evenOdd;
    lcd.drawSprite(ballStart.x().value, ballStart.y().value, ballSprite);
  }

 private:
  static AxisValue doo(AxisValue min,
                       AxisValue max,
                       AxisValue size,
                       AxisValue start,
                       AxisValue d) {
    if (max - min < size) {
      return (max - min) / 2;
    } else {
      AxisValue nextStart = start + d;
      nextStart = std::max(min, nextStart);
      nextStart = std::min(nextStart, max - size);
      return nextStart;
    }
  }
};
