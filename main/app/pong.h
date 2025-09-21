#pragma once

#include <algorithm>
#include <cstdint>

#include "lcd.h"
#include "sprite.h"
#include "vec2.h"
#include "w_box.h"

const SizeVec2 _ballInitialSize = SizeVec2(64, 64);

OffsetVec2 _ballInitialStart(const SizeVec2& gridSize,
                             const SizeVec2& ballSize) {
  return (sizeToOffsetVec2(gridSize) - sizeToOffsetVec2(ballSize)) / 2;
}

class AutoPongGame {
  SizeVec2 gridSize;

  Rect2 ballRect;

  OffsetVec2 ballSpeed;

  Sprite ballSprite;

  bool evenOdd;

 public:
  AutoPongGame(const SizeVec2& gridSize)
      : gridSize(gridSize),
        ballRect(_ballInitialStart(gridSize, _ballInitialSize),
                 _ballInitialSize),
        ballSpeed(1, 1),
        ballSprite(ballRect.size()),
        evenOdd(false) {}

  void step() {
    const auto bordersChecker =
        BoxBordersCollisionChecker(Rect2(OffsetVec2(0, 0), gridSize));
    const auto borderCollisionResult =
        bordersChecker.checkCollision(ballRect, ballSpeed);

    bool bounceX = false;
    bool advanceX = false;
    {
      if (borderCollisionResult.left.isBounce() ||
          borderCollisionResult.right.isBounce()) {
        bounceX = true;
      }
      if (borderCollisionResult.left.isNoCollision() &&
          borderCollisionResult.right.isNoCollision()) {
        advanceX = true;
      }
    }

    bool bounceY = false;
    bool advanceY = false;
    {
      if (borderCollisionResult.top.isBounce() ||
          borderCollisionResult.bottom.isBounce()) {
        bounceY = true;
      }
      if (borderCollisionResult.top.isNoCollision() &&
          borderCollisionResult.bottom.isNoCollision()) {
        advanceY = true;
      }
    }

    const auto ballD =
        OffsetVec2(advanceX ? ballSpeed.x() : 0, advanceY ? ballSpeed.y() : 0);
    ballRect = ballRect + ballD;
    ballSpeed = OffsetVec2(bounceX ? -ballSpeed.x() : ballSpeed.x(),
                           bounceY ? -ballSpeed.y() : ballSpeed.y());
  }

  void drawX(LcdPanel& lcd) {
    ballSprite.fill(0);
    ballSprite.drawRect(
        Rect2(OffsetVec2(1, 1), ballSprite.size() - SizeVec2(2, 2)),
        lcdColor(31, 11, 0));
    ballSprite.drawCross(lcdColor(0, 20, 20));
    lcd.drawSprite(OffsetVec2(-20, -20), ballSprite);
  }

  void draw(LcdPanel& lcd) {
    /*
    if (evenOdd) {
      ballSprite.fill(lcdColor(0, 31, 31));
    } else {
      ballSprite.fill(lcdColor(31, 31, 0));
    }
    */
    ballSprite.fill(0);
    ballSprite.drawRect(
        Rect2(OffsetVec2(1, 1), ballSprite.size() - SizeVec2(2, 2)),
        lcdColor(31, 11, 0));
    ballSprite.drawCross(lcdColor(0, 20, 20));
    evenOdd = !evenOdd;
    lcd.drawSprite(ballRect.start(), ballSprite);
  }
};
