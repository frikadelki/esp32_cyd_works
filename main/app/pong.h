#pragma once

#include <algorithm>
#include <cstdint>

#include "lcd.h"
#include "sprite.h"
#include "vec2.h"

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
        ballSprite(ballSize.x().v(), ballSize.y().v()),
        evenOdd(false) {}

  void step() {
    AxisScalar ballSpeedX = ballSpeed.x();
    AxisScalar nextXStart =
        doo(0, gridSize.width(), ballSize.width(), ballStart.x(), ballSpeedX);
    if (nextXStart == ballStart.x()) {
      ballSpeedX = -ballSpeedX;
    }

    AxisScalar ballSpeedY = ballSpeed.y();
    AxisScalar nextYStart =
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
    lcd.drawSprite(ballStart.x().v(), ballStart.y().v(), ballSprite);
  }

 private:
  static AxisScalar doo(AxisScalar min,
                        AxisScalar max,
                        AxisScalar size,
                        AxisScalar start,
                        AxisScalar d) {
    if (max - min < size) {
      return ((max - min) - size) / 2;
    } else {
      AxisScalar nextStart = start + d;
      nextStart = std::max(min, nextStart);
      nextStart = std::min(nextStart, max - size);
      return nextStart;
    }
  }
};
