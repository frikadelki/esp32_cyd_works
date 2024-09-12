#include "vec2.h"

OffsetVec2 sizeToOffsetVec2(const SizeVec2& size) {
  return OffsetVec2(size.x().v(), size.y().v());
}