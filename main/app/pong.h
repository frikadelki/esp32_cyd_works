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

class AutoPongGame {
  SizeVec2 gridSize;

  SizeVec2 ballSize;

  OffsetVec2 ballStart;

  OffsetVec2 ballSpeed;

  Sprite ballSprite;

  bool evenOdd;

 public:
  AutoPongGame(SizeVec2 gridSize)
      : gridSize(gridSize),
        ballSize(64, 64),
        ballStart((sizeToOffsetVec2(gridSize) - sizeToOffsetVec2(ballSize)) /
                  2),
        ballSpeed(1, 1),
        ballSprite(ballSize.x().v(), ballSize.y().v()),
        evenOdd(false) {}

  void step() {
    bool bounceX = false;
    bool advanceX = false;
    const auto leftBounceResult =
        checkCollision(-1, 0, ballStart.x(), ballSize.width(), ballSpeed.x());
    const auto rightBounceResult = checkCollision(
        gridSize.width(), 0, ballStart.x(), ballSize.width(), ballSpeed.x());
    if (leftBounceResult.isBounce() || rightBounceResult.isBounce()) {
      bounceX = true;
    }
    if (leftBounceResult.isNoCollision() && rightBounceResult.isNoCollision()) {
      advanceX = true;
    }

    bool bounceY = false;
    bool advanceY = false;
    const auto topBounceResult =
        checkCollision(-1, 0, ballStart.y(), ballSize.height(), ballSpeed.y());
    const auto bottomBounceResult = checkCollision(
        gridSize.height(), 0, ballStart.y(), ballSize.height(), ballSpeed.y());
    if (topBounceResult.isBounce() || bottomBounceResult.isBounce()) {
      bounceY = true;
    }
    if (topBounceResult.isNoCollision() && bottomBounceResult.isNoCollision()) {
      advanceY = true;
    }

    ballStart =
        OffsetVec2(advanceX ? ballStart.x() + ballSpeed.x() : ballStart.x(),
                   advanceY ? ballStart.y() + ballSpeed.y() : ballStart.y());
    ballSpeed = OffsetVec2(bounceX ? -ballSpeed.x() : ballSpeed.x(),
                           bounceY ? -ballSpeed.y() : ballSpeed.y());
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
  static CollisionResult checkCollision(OffsetScalar aStart,
                                        SizeScalar aSize,
                                        OffsetScalar bStart,
                                        SizeScalar bSize,
                                        OffsetScalar bd) {
    const auto aEnd = aStart + aSize;
    const auto bEnd = bStart + bSize;
    if (checkInside(aStart, aEnd, bStart) || checkInside(aStart, aEnd, bEnd)) {
      return CollisionResult::failedBInsideA();
    }
    const auto nextBStart = bStart + bd;
    const auto nextBEnd = bEnd + bd;
    if (checkInside(aStart, aEnd, nextBStart) ||
        checkInside(aStart, aEnd, nextBEnd)) {
      return CollisionResult::bounce();
    }
    return CollisionResult::noCollision();
  }

  static bool checkInside(OffsetScalar start,
                          OffsetScalar end,
                          OffsetScalar point) {
    return point >= start && point <= end;
  }
};
