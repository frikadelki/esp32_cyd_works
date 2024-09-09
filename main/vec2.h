#pragma once

#include <algorithm>
#include <cstdint>

typedef int16_t AxisScalar;

class AxisValue {
  AxisScalar value;

 public:
  AxisValue(AxisScalar value) : value(value) {}

  AxisScalar v() { return value; }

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
