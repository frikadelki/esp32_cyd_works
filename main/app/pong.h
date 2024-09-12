#pragma once

#include <algorithm>
#include <cstdint>

#include "lcd.h"
#include "sprite.h"
#include "vec2.h"

typedef enum {
  CollisionFailedBInsideA,
  CollisionNoCollision,
  CollisionBounce,
} CollisionType;

class CollisionResult {
 private:
  CollisionType type;

  CollisionResult(CollisionType type) : type(type) {}

 public:
  static CollisionResult failedBInsideA() {
    return CollisionResult(CollisionFailedBInsideA);
  }

  static CollisionResult noCollision() {
    return CollisionResult(CollisionNoCollision);
  }

  static CollisionResult bounce() { return CollisionResult(CollisionBounce); }

  bool isNoCollision() const { return CollisionNoCollision == type; }

  bool isBounce() const { return CollisionBounce == type; }
};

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
    bool bounceX = false;
    bool advanceX = false;
    {
      const auto leftBoundRectX = Rect1(-1, 0);
      const auto leftBounceResult =
          checkCollision(leftBoundRectX, ballRect.xRect(), ballSpeed.x());

      const auto rightBoundRectX = Rect1(gridSize.width(), 0);
      const auto rightBounceResult =
          checkCollision(rightBoundRectX, ballRect.xRect(), ballSpeed.x());

      if (leftBounceResult.isBounce() || rightBounceResult.isBounce()) {
        bounceX = true;
      }
      if (leftBounceResult.isNoCollision() &&
          rightBounceResult.isNoCollision()) {
        advanceX = true;
      }
    }

    bool bounceY = false;
    bool advanceY = false;
    {
      const auto topBoundRectY = Rect1(-1, 0);
      const auto topBounceResult =
          checkCollision(topBoundRectY, ballRect.yRect(), ballSpeed.y());

      const auto bottomBoundRectY = Rect1(gridSize.height(), 0);
      const auto bottomBounceResult =
          checkCollision(bottomBoundRectY, ballRect.yRect(), ballSpeed.y());

      if (topBounceResult.isBounce() || bottomBounceResult.isBounce()) {
        bounceY = true;
      }
      if (topBounceResult.isNoCollision() &&
          bottomBounceResult.isNoCollision()) {
        advanceY = true;
      }
    }

    const auto ballD =
        OffsetVec2(advanceX ? ballSpeed.x() : 0, advanceY ? ballSpeed.y() : 0);
    ballRect = ballRect + ballD;
    ballSpeed = OffsetVec2(bounceX ? -ballSpeed.x() : ballSpeed.x(),
                           bounceY ? -ballSpeed.y() : ballSpeed.y());
  }

  void draw(LcdPanel& lcd) {
    if (evenOdd) {
      ballSprite.fill(lcdColor(0, 31, 31));
    } else {
      ballSprite.fill(lcdColor(31, 31, 0));
    }
    ballSprite.drawRect(
        Rect2(OffsetVec2(1, 1), ballSprite.size() - SizeVec2(2, 2)),
        lcdColor(31, 11, 0));
    ballSprite.drawCross(0);
    evenOdd = !evenOdd;
    lcd.drawSprite(ballRect.start(), ballSprite);
  }

 private:
  static CollisionResult checkCollision(Rect1 aRect,
                                        Rect1 bRect,
                                        OffsetScalar bd) {
    if (aRect.checkOverlap(bRect)) {
      return CollisionResult::failedBInsideA();
    }
    const auto nextBRect = bRect + bd;
    if (aRect.checkOverlap(nextBRect)) {
      return CollisionResult::bounce();
    }
    return CollisionResult::noCollision();
  }
};
