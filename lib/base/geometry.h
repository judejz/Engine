#ifndef GEOMETRY_H
#define GEOMETRY_H

#include <algorithm>
#include <array>
#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <vector>
#include "flutter/lib/base/lerp.h"

namespace keels {
constexpr double MIN_RADIUS = -1e308;
constexpr double MAX_RADIUS = 1e308;

class OffsetBase {
 public:
  OffsetBase(double dx, double dy);

  bool isInfinite() const;
  bool isFinite() const;

  bool operator<(const OffsetBase& other) const;
  bool operator<=(const OffsetBase& other) const;
  bool operator>(const OffsetBase& other) const;
  bool operator>=(const OffsetBase& other) const;
  bool operator==(const OffsetBase& other) const;

  size_t hashCode() const;
  std::string toString() const;
  double _dx;
  double _dy;
};

class Size;
class Rect;

class Offset : public OffsetBase {
 public:
  Offset();
  Offset(double dx, double dy);

  static Offset fromDirection(double direction, double distance = 1.0);

  double dx() const;
  double dy() const;

  double distance() const;
  double distanceSquared() const;
  double direction() const;

  static const Offset zero;
  static const Offset infinite;

  Offset scale(double scaleX, double scaleY) const;
  Offset translate(double translateX, double translateY) const;

  Offset operator-() const;
  Offset operator-(const Offset& other) const;
  Offset operator+(const Offset& other) const;
  Offset operator*(double operand) const;
  Offset operator/(double operand) const;
  Offset floorDiv(double operand) const;
  Offset operator%(double operand) const;

  Rect operator&(const Size& other) const;

  static Offset lerp(const Offset* a, const Offset* b, double t);
  bool hasNaN() const;

  bool operator==(const Offset& other) const;
  bool operator!=(const Offset& other) const;
  size_t hashCode() const;
  std::string toString() const;
};

class Size : public OffsetBase {
 public:
  Size(double width = 0.0, double height = 0.0);
  Size(const Size& source);

  static const Size square(double dimension);
  static const Size fromWidth(double width);
  static const Size fromHeight(double height);
  static const Size fromRadius(double radius);

  double width() const;
  double height() const;

  double aspectRatio() const;

  static const Size zero;
  static const Size infinite;

  bool isEmpty() const;

  Offset operator-(const Size& other) const;
  Size operator-(const Offset& other) const;
  Size operator+(const Offset& other) const;
  Size operator*(double operand) const;
  Size operator/(double operand) const;
  Size floorDiv(double operand) const;
  Size operator%(double operand) const;

  double shortestSide() const;
  double longestSide() const;

  Offset topLeft(const Offset& origin) const;
  Offset topCenter(const Offset& origin) const;
  Offset topRight(const Offset& origin) const;
  Offset centerLeft(const Offset& origin) const;
  Offset center(const Offset& origin) const;
  Offset centerRight(const Offset& origin) const;
  Offset bottomLeft(const Offset& origin) const;
  Offset bottomCenter(const Offset& origin) const;
  Offset bottomRight(const Offset& origin) const;

  bool contains(const Offset& offset) const;
  Size flipped() const;

  static Size lerp(const Size* a, const Size* b, double t);

  bool operator==(const Size& other) const;
  size_t hashCode() const;
  std::string toString() const;
};

class Rect {
 public:
  Rect(double left, double top, double right, double bottom);
  // TODO FIXME add new constructor
  Rect() { Rect(0.0, 0.0, 0.0, 0.0); };

  static Rect fromLTRB(double left, double top, double right, double bottom);
  static Rect fromLTWH(double left, double top, double width, double height);
  static Rect fromCircle(const Offset& center, double radius);
  static Rect fromCenter(const Offset& center, double width, double height);
  static Rect fromPoints(const Offset& a, const Offset& b);

  double width() const;
  double height() const;
  Size size() const;

  bool hasNaN() const;

  static const Rect zero;
  static const Rect largest;

  bool isInfinite() const;
  bool isFinite() const;
  bool isEmpty() const;

  Rect shift(const Offset& offset) const;
  Rect translate(double translateX, double translateY) const;
  Rect inflate(double delta) const;
  Rect deflate(double delta) const;
  Rect intersect(const Rect& other) const;
  Rect expandToInclude(const Rect& other) const;
  bool overlaps(const Rect& other) const;

  double shortestSide() const;
  double longestSide() const;

  Offset topLeft() const;
  Offset topCenter() const;
  Offset topRight() const;
  Offset centerLeft() const;
  Offset center() const;
  Offset centerRight() const;
  Offset bottomLeft() const;
  Offset bottomCenter() const;
  Offset bottomRight() const;

  bool contains(const Offset& offset) const;

  static Rect lerp(const Rect* a, const Rect* b, double t);

  bool operator==(const Rect& other) const;
  bool operator!=(const Rect& other) const;
  size_t hashCode() const;
  std::string toString() const;

  double left;
  double top;
  double right;
  double bottom;
};

class Radius {
 public:
  Radius();
  Radius(double radius);
  Radius(double x, double y);

  static const Radius zero;

  Radius clamp(const Radius& minimum = Radius(MIN_RADIUS),
               const Radius& maximum = Radius(MAX_RADIUS)) const;
  Radius clampValues(double minimumX = MIN_RADIUS,
                     double minimumY = MIN_RADIUS,
                     double maximumX = MAX_RADIUS,
                     double maximumY = MAX_RADIUS) const;

  Radius operator-() const;
  Radius operator-(const Radius& other) const;
  Radius operator+(const Radius& other) const;
  Radius operator*(double operand) const;
  Radius operator/(double operand) const;
  Radius floorDiv(double operand) const;
  Radius operator%(double operand) const;

  static Radius lerp(const Radius* a, const Radius* b, double t);
  bool hasNaN() const;

  bool operator==(const Radius& other) const;
  bool operator!=(const Radius& other) const;
  size_t hashCode() const;
  std::string toString() const;

  double x;
  double y;
};

class RRect {
 public:
  RRect() = default;
  RRect(double left,
        double top,
        double right,
        double bottom,
        double tlRadiusX,
        double tlRadiusY,
        double trRadiusX,
        double trRadiusY,
        double brRadiusX,
        double brRadiusY,
        double blRadiusX,
        double blRadiusY);

  static RRect fromLTRBXY(double left,
                          double top,
                          double right,
                          double bottom,
                          double radiusX,
                          double radiusY);
  static RRect fromLTRBR(double left,
                         double top,
                         double right,
                         double bottom,
                         const Radius& radius);
  static RRect fromRectXY(const Rect& rect, double radiusX, double radiusY);
  static RRect fromRectAndRadius(const Rect& rect, const Radius& radius);
  static RRect fromLTRBAndCorners(double left,
                                  double top,
                                  double right,
                                  double bottom,
                                  const Radius& topLeft = Radius::zero,
                                  const Radius& topRight = Radius::zero,
                                  const Radius& bottomRight = Radius::zero,
                                  const Radius& bottomLeft = Radius::zero);
  static RRect fromRectAndCorners(const Rect& rect,
                                  const Radius& topLeft = Radius::zero,
                                  const Radius& topRight = Radius::zero,
                                  const Radius& bottomRight = Radius::zero,
                                  const Radius& bottomLeft = Radius::zero);

  static const RRect zero;

  RRect shift(const Offset& offset) const;
  RRect inflate(double delta) const;
  RRect deflate(double delta) const;

  double width() const;
  double height() const;

  Rect outerRect() const;
  Rect safeInnerRect() const;
  Rect middleRect() const;
  Rect wideMiddleRect() const;
  Rect tallMiddleRect() const;

  bool isEmpty() const;
  bool isFinite() const;
  bool isRect() const;
  bool isStadium() const;
  bool isEllipse() const;
  bool isCircle() const;

  double shortestSide() const;
  double longestSide() const;

  bool hasNaN() const;

  Offset center() const;

  RRect scaleRadii() const;
  bool contains(const Offset& point) const;

  static RRect lerp(const RRect* a, const RRect* b, double t);

  bool operator==(const RRect& other) const;
  size_t hashCode() const;
  std::string toString() const;

  double left;
  double top;
  double right;
  double bottom;
  double tlRadiusX;
  double tlRadiusY;
  double trRadiusX;
  double trRadiusY;
  double brRadiusX;
  double brRadiusY;
  double blRadiusX;
  double blRadiusY;

  double _getMin(double min,
                 double radius1,
                 double radius2,
                 double limit) const;

  Radius tlRadius() const;
  Radius trRadius() const;
  Radius brRadius() const;
  Radius blRadius() const;
};

class RSTransform {
 public:
  RSTransform(double scos, double ssin, double tx, double ty);

  static RSTransform fromComponents(double rotation,
                                    double scale,
                                    double anchorX,
                                    double anchorY,
                                    double translateX,
                                    double translateY);

  double scos() const;
  double ssin() const;
  double tx() const;
  double ty() const;

 private:
  double _value[4];
};
}  // namespace keels
#endif  // GEOMETRY_H
