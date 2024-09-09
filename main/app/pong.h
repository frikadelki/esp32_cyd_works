#pragma once

#include <algorithm>
#include <cstdint>

#include "lcd.h"
#include "sprite.h"
#include "vec2.h"

class AutoPongGame {
  // TODO:
  OffsetVec2 gridSize;

  // TODO:
  OffsetVec2 ballSize;

  OffsetVec2 ballStart;

  OffsetVec2 ballSpeed;

  Sprite ballSprite;

  bool evenOdd;

 public:
  AutoPongGame(OffsetVec2 gridSize)
      : gridSize(gridSize),
        ballSize(64, 64),
        ballStart((gridSize - ballSize) / 2),
        ballSpeed(1, 1),
        ballSprite(ballSize.x().v(), ballSize.y().v()),
        evenOdd(false) {}

  void step() {
    auto ballSpeedX = ballSpeed.x();
    const auto nextXStart =
        doo(0, gridSize.width(), ballSize.width(), ballStart.x(), ballSpeedX);
    if (nextXStart == ballStart.x()) {
      ballSpeedX = -ballSpeedX;
    }

    auto ballSpeedY = ballSpeed.y();
    const auto nextYStart =
        doo(0, gridSize.height(), ballSize.height(), ballStart.y(), ballSpeedY);
    if (nextYStart == ballStart.y()) {
      ballSpeedY = -ballSpeedY;
    }

    ballStart = OffsetVec2(nextXStart, nextYStart);
    ballSpeed = OffsetVec2(ballSpeedX, ballSpeedY);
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
  static OffsetScalar doo(OffsetScalar min,
                          OffsetScalar max,
                          OffsetScalar size,
                          OffsetScalar start,
                          OffsetScalar d) {
    if (max - min < size) {
      return ((max - min) - size) / 2;
    } else {
      auto nextStart = start + d;
      nextStart = std::max(min, nextStart);
      nextStart = std::min(nextStart, max - size);
      return nextStart;
    }
  }
};
