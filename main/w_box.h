#pragma once

#include "vec2.h"

typedef enum {
  CollisionFailedInitialOverlap,
  CollisionNoCollision,
  CollisionBounce,
} CollisionType;

class CollisionResult {
 private:
  CollisionType type;

  CollisionResult(CollisionType type) : type(type) {}

 public:
  static CollisionResult initialOverlap() {
    return CollisionResult(CollisionFailedInitialOverlap);
  }

  static CollisionResult noCollision() {
    return CollisionResult(CollisionNoCollision);
  }

  static CollisionResult bounce() { return CollisionResult(CollisionBounce); }

  bool isNoCollision() const { return CollisionNoCollision == type; }

  bool isBounce() const { return CollisionBounce == type; }
};

class CollisionChecker {
 public:
  static CollisionResult checkCollision(Rect1 aRect,
                                        Rect1 bRect,
                                        OffsetScalar bd) {
    if (aRect.checkOverlap(bRect)) {
      return CollisionResult::initialOverlap();
    }
    const auto nextBRect = bRect + bd;
    if (aRect.checkOverlap(nextBRect)) {
      return CollisionResult::bounce();
    }
    return CollisionResult::noCollision();
  }
};

struct BoxBordersCollisionResult {
  CollisionResult left;

  CollisionResult right;

  CollisionResult top;

  CollisionResult bottom;
};

class BoxBordersCollisionChecker {
  Rect2 _rect;

 public:
  BoxBordersCollisionChecker(const Rect2& rect) : _rect(rect) {}

  BoxBordersCollisionResult checkCollision(const Rect2& rect,
                                           const OffsetVec2& d) const {
    return BoxBordersCollisionResult{
      .left = checkLeftBorderCollision(rect.xRect(), d.x()),
      .right = checkRightBorderCollision(rect.xRect(), d.x()),
      .top = checkTopBorderCollision(rect.yRect(), d.y()),
      .bottom = checkBottomBorderCollision(rect.yRect(), d.y()),
    };
  }

  CollisionResult checkLeftBorderCollision(const Rect1& rectX,
                                           const OffsetScalar dx) const {
    const auto leftBorderRectX = Rect1(_rect.start().x() - 1, 1);
    return CollisionChecker::checkCollision(leftBorderRectX, rectX, dx);
  }

  CollisionResult checkRightBorderCollision(const Rect1& rectX,
                                            const OffsetScalar dx) const {
    const auto rightBorderRectX = Rect1(_rect.end().x() + OffsetScalar(1), 1);
    return CollisionChecker::checkCollision(rightBorderRectX, rectX, dx);
  }

  CollisionResult checkTopBorderCollision(const Rect1& rectY,
                                          const OffsetScalar dy) const {
    const auto topBorderRectY = Rect1(_rect.start().y() - 1, 1);
    return CollisionChecker::checkCollision(topBorderRectY, rectY, dy);
  }

  CollisionResult checkBottomBorderCollision(const Rect1& rectY,
                                             const OffsetScalar dy) const {
    const auto bottomBorderRectY = Rect1(_rect.end().y() + OffsetScalar(1), 1);
    return CollisionChecker::checkCollision(bottomBorderRectY, rectY, dy);
  }
};