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

template <typename T>
class Vec2x {
  T _x;

  T _y;

 public:
  Vec2x() : _x(0), _y(0) {}

  Vec2x(T x, T y) : _x(x), _y(y) {}

  T x() const { return _x; }

  T y() const { return _y; }

  T width() const { return _x; }

  T height() const { return _y; }

  Vec2x operator-(const Vec2x& other) const {
    return Vec2x(_x - other._x, _y - other._y);
  }

  Vec2x operator/(const T& scalar) const {
    return Vec2x(_x / scalar, _y / scalar);
  }
};

typedef Scalar<int16_t> AxisScalar;

class Vec2y : public Vec2x<AxisScalar> {
 public:
  Vec2y() : Vec2x() {}

  Vec2y(AxisScalar x, AxisScalar y) : Vec2x(x, y) {}

  Vec2y(const Vec2x<AxisScalar>& other) : Vec2x(other) {}
};

typedef Vec2y Vec2;
