#pragma once

#include <algorithm>
#include <cstdint>

template <typename T>
class Scalar {
  T value;

 public:
  Scalar(T value) : value(value) {}

  T v() { return value; }

  Scalar operator-() const { return Scalar(-value); }

  bool operator==(const Scalar& other) const { return value == other.value; }

  bool operator<(const Scalar& other) const { return value < other.value; }

  bool operator<=(const Scalar& other) const { return value <= other.value; }

  bool operator>(const Scalar& other) const { return value > other.value; }

  Scalar operator+(const Scalar& other) const {
    return Scalar(value + other.value);
  }

  Scalar operator-(const Scalar& other) const {
    return Scalar(value - other.value);
  }

  Scalar operator/(const Scalar& scalar) const {
    return Scalar(value / scalar.value);
  }
};

typedef Scalar<uint16_t> SizeScalar;

typedef Scalar<int16_t> AxisScalar;

class Vec2 {
  AxisScalar _x;

  AxisScalar _y;

 public:
  Vec2() : _x(0), _y(0) {}

  Vec2(AxisScalar x, AxisScalar y) : _x(x), _y(y) {}

  AxisScalar x() const { return _x; }

  AxisScalar y() const { return _y; }

  AxisScalar width() const { return _x; }

  AxisScalar height() const { return _y; }

  Vec2 operator-(const Vec2& other) const {
    return Vec2(_x - other._x, _y - other._y);
  }

  Vec2 operator/(const AxisScalar& scalar) const {
    return Vec2(_x / scalar, _y / scalar);
  }
};
