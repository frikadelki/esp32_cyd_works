#pragma once

#include <algorithm>
#include <cstdint>

template <typename T>
class Scalar {
  T value;

 public:
  Scalar(T value) : value(value) {}

  T v() const { return value; }

  Scalar operator-() const { return Scalar(-value); }

  bool operator==(const Scalar& other) const { return value == other.value; }

  bool operator<(const Scalar& other) const { return value < other.value; }

  bool operator<=(const Scalar& other) const { return value <= other.value; }

  bool operator>(const Scalar& other) const { return value > other.value; }

  bool operator>=(const Scalar& other) const { return value >= other.value; }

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

class SizeScalar : public Scalar<uint16_t> {
 public:
  SizeScalar() : Scalar(0) {}

  SizeScalar(int16_t value) : Scalar(value) {}

  SizeScalar(const Scalar<uint16_t>& other) : Scalar(other) {}
};

class OffsetScalar : public Scalar<int16_t> {
 public:
  OffsetScalar() : Scalar(0) {}

  OffsetScalar(int16_t value) : Scalar(value) {}

  OffsetScalar(const Scalar<int16_t>& other) : Scalar(other) {}

  OffsetScalar(const SizeScalar& other) : Scalar(other.v()) {}

  OffsetScalar operator+(const OffsetScalar& other) const {
    return v() + other.v();
  }

  OffsetScalar operator+(const SizeScalar& size) const {
    return v() + size.v();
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

  Vec2x operator+(const Vec2x& other) const {
    return Vec2x(_x - other._x, _y - other._y);
  }

  Vec2x operator-(const Vec2x& other) const {
    return Vec2x(_x - other._x, _y - other._y);
  }

  Vec2x operator/(const T& scalar) const {
    return Vec2x(_x / scalar, _y / scalar);
  }
};

class SizeVec2 : public Vec2x<SizeScalar> {
 public:
  SizeVec2() : Vec2x() {}

  SizeVec2(SizeScalar x, SizeScalar y) : Vec2x(x, y) {}

  SizeVec2(const Vec2x<SizeScalar>& other) : Vec2x(other) {}
};

class OffsetVec2 : public Vec2x<OffsetScalar> {
 public:
  OffsetVec2() : Vec2x() {}

  OffsetVec2(OffsetScalar x, OffsetScalar y) : Vec2x(x, y) {}

  OffsetVec2(const Vec2x<OffsetScalar>& other) : Vec2x(other) {}

  OffsetVec2 operator+(const OffsetVec2& other) const {
    return OffsetVec2(x() + other.x(), y() + other.y());
  }

  OffsetVec2 operator-(const OffsetVec2& other) const {
    return OffsetVec2(x() - other.x(), y() - other.y());
  }

  OffsetVec2 operator+(const SizeVec2& size) const {
    return OffsetVec2(x().v() + size.x().v(), y().v() + size.y().v());
  }

  OffsetVec2 operator-(const SizeVec2& size) const {
    return OffsetVec2(x().v() - size.x().v(), y().v() - size.y().v());
  }
};

OffsetVec2 sizeToOffsetVec2(const SizeVec2& size);

class Rect1 {
  OffsetScalar _start;

  SizeScalar _size;

 public:
  Rect1(OffsetScalar start, SizeScalar size) : _start(start), _size(size) {}

  OffsetScalar start() const { return _start; }

  SizeScalar size() const { return _size; }

  OffsetScalar end() const { return _start + _size - 1; }

  Rect1 operator+(const OffsetScalar& d) const {
    return Rect1(_start + d, _size);
  }

  bool checkOverlap(const Rect1& other) const {
    const auto thisStart = _start;
    const auto thisEnd = end();
    const auto otherStart = other._start;
    const auto otherEnd = other.end();
    if (otherStart > thisEnd || otherEnd < thisStart) {
      // no overlap
      return false;
    } else {
      // overlap
      return true;
    }
  }
};

class Rect2 {
  OffsetVec2 _start;

  SizeVec2 _size;

 public:
  Rect2(const OffsetVec2& start, const SizeVec2& size)
      : _start(start), _size(size) {}

  OffsetVec2 start() const { return _start; }

  SizeVec2 size() const { return _size; }

  OffsetVec2 end() const { return _start + _size - SizeVec2(1, 1); }

  Rect1 xRect() const { return Rect1(_start.x(), _size.width()); }

  Rect1 yRect() const { return Rect1(_start.y(), _size.height()); }

  Rect2 operator+(const OffsetVec2& d) const {
    return Rect2(_start + d, _size);
  }

  bool checkOverlap(const Rect2& other) const {
    return xRect().checkOverlap(other.xRect()) ||
           yRect().checkOverlap(other.yRect());
  }
};
