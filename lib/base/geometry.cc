#include "flutter/lib/base/geometry.h"
namespace keels {
const Offset Offset::zero = Offset(0.0, 0.0);
const Offset Offset::infinite = Offset(std::numeric_limits<double>::infinity(),
                                       std::numeric_limits<double>::infinity());

const Size Size::zero = Size(0.0, 0.0);
const Size Size::infinite = Size(std::numeric_limits<double>::infinity(),
                                 std::numeric_limits<double>::infinity());

const Rect Rect::zero = Rect(0.0, 0.0, 0.0, 0.0);
const Rect Rect::largest = Rect(-1.0E+9, -1.0E+9, 1.0E+9, 1.0E+9);

const Radius Radius::zero = Radius(0.0);

const RRect RRect::zero =
    RRect(0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);

OffsetBase::OffsetBase(double dx, double dy) : _dx(dx), _dy(dy) {}

bool OffsetBase::isInfinite() const {
  return _dx >= std::numeric_limits<double>::infinity() ||
         _dy >= std::numeric_limits<double>::infinity();
}

bool OffsetBase::isFinite() const {
  return std::isfinite(_dx) && std::isfinite(_dy);
}

bool OffsetBase::operator<(const OffsetBase& other) const {
  return _dx < other._dx && _dy < other._dy;
}

bool OffsetBase::operator<=(const OffsetBase& other) const {
  return _dx <= other._dx && _dy <= other._dy;
}

bool OffsetBase::operator>(const OffsetBase& other) const {
  return _dx > other._dx && _dy > other._dy;
}

bool OffsetBase::operator>=(const OffsetBase& other) const {
  return _dx >= other._dx && _dy >= other._dy;
}

bool OffsetBase::operator==(const OffsetBase& other) const {
  return other._dx == _dx && other._dy == _dy;
}

size_t OffsetBase::hashCode() const {
  return std::hash<double>()(_dx) ^ std::hash<double>()(_dy);
}

std::string OffsetBase::toString() const {
  return "OffsetBase(" + std::to_string(_dx) + ", " + std::to_string(_dy) + ")";
}

Offset::Offset() : OffsetBase(0.0, 0.0) {}
Offset::Offset(double dx, double dy) : OffsetBase(dx, dy) {}

Offset Offset::fromDirection(double direction, double distance) {
  return Offset(distance * std::cos(direction), distance * std::sin(direction));
}

double Offset::dx() const {
  return _dx;
}
double Offset::dy() const {
  return _dy;
}

double Offset::distance() const {
  return std::sqrt(_dx * _dx + _dy * _dy);
}

double Offset::distanceSquared() const {
  return _dx * _dx + _dy * _dy;
}

double Offset::direction() const {
  return std::atan2(_dy, _dx);
}

Offset Offset::scale(double scaleX, double scaleY) const {
  return Offset(_dx * scaleX, _dy * scaleY);
}

Offset Offset::translate(double translateX, double translateY) const {
  return Offset(_dx + translateX, _dy + translateY);
}

Offset Offset::operator-() const {
  return Offset(-_dx, -_dy);
}

Offset Offset::operator-(const Offset& other) const {
  return Offset(_dx - other._dx, _dy - other._dy);
}

Offset Offset::operator+(const Offset& other) const {
  return Offset(_dx + other._dx, _dy + other._dy);
}

Offset Offset::operator*(double operand) const {
  return Offset(_dx * operand, _dy * operand);
}

Offset Offset::operator/(double operand) const {
  return Offset(_dx / operand, _dy / operand);
}

Offset Offset::floorDiv(double operand) const {
  return Offset(std::floor(_dx / operand), std::floor(_dy / operand));
}

Offset Offset::operator%(double operand) const {
  return Offset(std::fmod(_dx, operand), std::fmod(_dy, operand));
}

Rect Offset::operator&(const Size& other) const {
  return Rect::fromLTWH(_dx, _dy, other.width(), other.height());
}

bool Offset::hasNaN() const {
  return std::isnan(_dx) || std::isnan(_dy);
}

Offset Offset::lerp(const Offset* a, const Offset* b, double t) {
  if (b == nullptr) {
    if (a == nullptr) {
      return Offset(0.0, 0.0);
    } else {
      return *a * (1.0 - t);
    }
  } else {
    if (a == nullptr) {
      return *b * t;
    } else {
      return Offset(lerpDouble(a->_dx, b->_dx, t),
                    lerpDouble(a->_dy, b->_dy, t));
    }
  }
}

bool Offset::operator==(const Offset& other) const {
  return other._dx == _dx && other._dy == _dy;
}

bool Offset::operator!=(const Offset& other) const {
  return !(*this == other);
}

size_t Offset::hashCode() const {
  return std::hash<double>()(_dx) ^ std::hash<double>()(_dy);
}

std::string Offset::toString() const {
  return "Offset(" + std::to_string(_dx) + ", " + std::to_string(_dy) + ")";
}

Size::Size(double width, double height) : OffsetBase(width, height) {}

Size::Size(const Size& source) : OffsetBase(source.width(), source.height()) {}

const Size Size::square(double dimension) {
  return Size(dimension, dimension);
}

const Size Size::fromWidth(double width) {
  return Size(width, std::numeric_limits<double>::infinity());
}

const Size Size::fromHeight(double height) {
  return Size(std::numeric_limits<double>::infinity(), height);
}

const Size Size::fromRadius(double radius) {
  return Size(radius * 2.0, radius * 2.0);
}

double Size::width() const {
  return _dx;
}
double Size::height() const {
  return _dy;
}

double Size::aspectRatio() const {
  if (_dy != 0.0) {
    return _dx / _dy;
  }
  if (_dx > 0.0) {
    return std::numeric_limits<double>::infinity();
  }
  if (_dx < 0.0) {
    return -std::numeric_limits<double>::infinity();
  }
  return 0.0;
}

bool Size::isEmpty() const {
  return _dx <= 0.0 || _dy <= 0.0;
}

Offset Size::operator-(const Size& other) const {
  return Offset(_dx - other._dx, _dy - other._dy);
}

Size Size::operator-(const Offset& other) const {
  return Size(_dx - other._dx, _dy - other._dy);
}

Size Size::operator+(const Offset& other) const {
  return Size(_dx + other._dx, _dy + other._dy);
}

Size Size::operator*(double operand) const {
  return Size(_dx * operand, _dy * operand);
}

Size Size::operator/(double operand) const {
  return Size(_dx / operand, _dy / operand);
}

Size Size::floorDiv(double operand) const {
  return Size(std::floor(_dx / operand), std::floor(_dy / operand));
}

Size Size::operator%(double operand) const {
  return Size(std::fmod(_dx, operand), std::fmod(_dy, operand));
}

double Size::shortestSide() const {
  return std::min(std::abs(_dx), std::abs(_dy));
}

double Size::longestSide() const {
  return std::max(std::abs(_dx), std::abs(_dy));
}

Offset Size::topLeft(const Offset& origin) const {
  return origin;
}

Offset Size::topCenter(const Offset& origin) const {
  return Offset(origin._dx + _dx / 2.0, origin._dy);
}

Offset Size::topRight(const Offset& origin) const {
  return Offset(origin._dx + _dx, origin._dy);
}

Offset Size::centerLeft(const Offset& origin) const {
  return Offset(origin._dx, origin._dy + _dy / 2.0);
}

Offset Size::center(const Offset& origin) const {
  return Offset(origin._dx + _dx / 2.0, origin._dy + _dy / 2.0);
}

Offset Size::centerRight(const Offset& origin) const {
  return Offset(origin._dx + _dx, origin._dy + _dy / 2.0);
}

Offset Size::bottomLeft(const Offset& origin) const {
  return Offset(origin._dx, origin._dy + _dy);
}

Offset Size::bottomCenter(const Offset& origin) const {
  return Offset(origin._dx + _dx / 2.0, origin._dy + _dy);
}

Offset Size::bottomRight(const Offset& origin) const {
  return Offset(origin._dx + _dx, origin._dy + _dy);
}

bool Size::contains(const Offset& offset) const {
  return offset._dx >= 0.0 && offset._dx < _dx && offset._dy >= 0.0 &&
         offset._dy < _dy;
}

Size Size::flipped() const {
  return Size(_dy, _dx);
}

Size Size::lerp(const Size* a, const Size* b, double t) {
  if (b == nullptr) {
    if (a == nullptr) {
      return Size(0.0, 0.0);
    } else {
      return *a * (1.0 - t);
    }
  } else {
    if (a == nullptr) {
      return *b * t;
    } else {
      return Size(lerpDouble(a->_dx, b->_dx, t), lerpDouble(a->_dy, b->_dy, t));
    }
  }
}

bool Size::operator==(const Size& other) const {
  return other._dx == _dx && other._dy == _dy;
}

size_t Size::hashCode() const {
  return std::hash<double>()(_dx) ^ std::hash<double>()(_dy);
}

std::string Size::toString() const {
  return "Size(" + std::to_string(_dx) + ", " + std::to_string(_dy) + ")";
}

Rect::Rect(double left, double top, double right, double bottom)
    : left(left), top(top), right(right), bottom(bottom) {}

Rect Rect::fromLTRB(double left, double top, double right, double bottom) {
  return Rect(left, top, right, bottom);
}

Rect Rect::fromLTWH(double left, double top, double width, double height) {
  return Rect(left, top, left + width, top + height);
}

Rect Rect::fromCircle(const Offset& center, double radius) {
  return Rect(center._dx - radius, center._dy - radius, center._dx + radius,
              center._dy + radius);
}

Rect Rect::fromCenter(const Offset& center, double width, double height) {
  return Rect(center._dx - width / 2, center._dy - height / 2,
              center._dx + width / 2, center._dy + height / 2);
}

Rect Rect::fromPoints(const Offset& a, const Offset& b) {
  return Rect(std::min(a._dx, b._dx), std::min(a._dy, b._dy),
              std::max(a._dx, b._dx), std::max(a._dy, b._dy));
}

double Rect::width() const {
  return right - left;
}
double Rect::height() const {
  return bottom - top;
}
Size Rect::size() const {
  return Size(width(), height());
}

bool Rect::hasNaN() const {
  return std::isnan(left) || std::isnan(top) || std::isnan(right) ||
         std::isnan(bottom);
}

bool Rect::isInfinite() const {
  return left >= std::numeric_limits<double>::infinity() ||
         top >= std::numeric_limits<double>::infinity() ||
         right >= std::numeric_limits<double>::infinity() ||
         bottom >= std::numeric_limits<double>::infinity();
}

bool Rect::isFinite() const {
  return std::isfinite(left) && std::isfinite(top) && std::isfinite(right) &&
         std::isfinite(bottom);
}

bool Rect::isEmpty() const {
  return left >= right || top >= bottom;
}

Rect Rect::shift(const Offset& offset) const {
  return Rect(left + offset._dx, top + offset._dy, right + offset._dx,
              bottom + offset._dy);
}

Rect Rect::translate(double translateX, double translateY) const {
  return Rect(left + translateX, top + translateY, right + translateX,
              bottom + translateY);
}

Rect Rect::inflate(double delta) const {
  return Rect(left - delta, top - delta, right + delta, bottom + delta);
}

Rect Rect::deflate(double delta) const {
  return inflate(-delta);
}

Rect Rect::intersect(const Rect& other) const {
  return Rect(std::max(left, other.left), std::max(top, other.top),
              std::min(right, other.right), std::min(bottom, other.bottom));
}

Rect Rect::expandToInclude(const Rect& other) const {
  return Rect(std::min(left, other.left), std::min(top, other.top),
              std::max(right, other.right), std::max(bottom, other.bottom));
}

bool Rect::overlaps(const Rect& other) const {
  if (right <= other.left || other.right <= left) {
    return false;
  }
  if (bottom <= other.top || other.bottom <= top) {
    return false;
  }
  return true;
}

double Rect::shortestSide() const {
  return std::min(std::abs(width()), std::abs(height()));
}

double Rect::longestSide() const {
  return std::max(std::abs(width()), std::abs(height()));
}

Offset Rect::topLeft() const {
  return Offset(left, top);
}

Offset Rect::topCenter() const {
  return Offset(left + width() / 2.0, top);
}

Offset Rect::topRight() const {
  return Offset(right, top);
}

Offset Rect::centerLeft() const {
  return Offset(left, top + height() / 2.0);
}

Offset Rect::center() const {
  return Offset(left + width() / 2.0, top + height() / 2.0);
}

Offset Rect::centerRight() const {
  return Offset(right, top + height() / 2.0);
}

Offset Rect::bottomLeft() const {
  return Offset(left, bottom);
}

Offset Rect::bottomCenter() const {
  return Offset(left + width() / 2.0, bottom);
}

Offset Rect::bottomRight() const {
  return Offset(right, bottom);
}

bool Rect::contains(const Offset& offset) const {
  return offset._dx >= left && offset._dx < right && offset._dy >= top &&
         offset._dy < bottom;
}

Rect Rect::lerp(const Rect* a, const Rect* b, double t) {
  if (b == nullptr) {
    if (a == nullptr) {
      return Rect(0.0, 0.0, 0.0, 0.0);
    } else {
      const double k = 1.0 - t;
      return Rect(a->left * k, a->top * k, a->right * k, a->bottom * k);
    }
  } else {
    if (a == nullptr) {
      return Rect(b->left * t, b->top * t, b->right * t, b->bottom * t);
    } else {
      return Rect(lerpDouble(a->left, b->left, t),
                  lerpDouble(a->top, b->top, t),
                  lerpDouble(a->right, b->right, t),
                  lerpDouble(a->bottom, b->bottom, t));
    }
  }
}

bool Rect::operator==(const Rect& other) const {
  return other.left == left && other.top == top && other.right == right &&
         other.bottom == bottom;
}

bool Rect::operator!=(const Rect& other) const {
  return other.left != left || other.top != top || other.right != right ||
         other.bottom != bottom;
}

size_t Rect::hashCode() const {
  return std::hash<double>()(left) ^ std::hash<double>()(top) ^
         std::hash<double>()(right) ^ std::hash<double>()(bottom);
}

std::string Rect::toString() const {
  return "Rect.fromLTRB(" + std::to_string(left) + ", " + std::to_string(top) +
         ", " + std::to_string(right) + ", " + std::to_string(bottom) + ")";
}

Radius::Radius() : x(0.0), y(0.0) {}
Radius::Radius(double radius) : x(radius), y(radius) {}
Radius::Radius(double x, double y) : x(x), y(y) {}

Radius Radius::clamp(const Radius& minimum, const Radius& maximum) const {
  return Radius(std::clamp(x, minimum.x, maximum.x),
                std::clamp(y, minimum.y, maximum.y));
}

Radius Radius::clampValues(double minimumX,
                           double minimumY,
                           double maximumX,
                           double maximumY) const {
  return Radius(std::clamp(x, minimumX, maximumX),
                std::clamp(y, minimumY, maximumY));
}

Radius Radius::operator-() const {
  return Radius(-x, -y);
}

Radius Radius::operator-(const Radius& other) const {
  return Radius(x - other.x, y - other.y);
}

Radius Radius::operator+(const Radius& other) const {
  return Radius(x + other.x, y + other.y);
}

Radius Radius::operator*(double operand) const {
  return Radius(x * operand, y * operand);
}

Radius Radius::operator/(double operand) const {
  return Radius(x / operand, y / operand);
}

Radius Radius::floorDiv(double operand) const {
  return Radius(std::floor(x / operand), std::floor(y / operand));
}

Radius Radius::operator%(double operand) const {
  return Radius(std::fmod(x, operand), std::fmod(y, operand));
}

bool Radius::hasNaN() const {
  return std::isnan(x) || std::isnan(y);
}

Radius Radius::lerp(const Radius* a, const Radius* b, double t) {
  if (b == nullptr) {
    if (a == nullptr) {
      return Radius(0.0);
    } else {
      const double k = 1.0 - t;
      return Radius(a->x * k, a->y * k);
    }
  } else {
    if (a == nullptr) {
      return Radius(b->x * t, b->y * t);
    } else {
      return Radius(lerpDouble(a->x, b->x, t), lerpDouble(a->y, b->y, t));
    }
  }
}

bool Radius::operator==(const Radius& other) const {
  return other.x == x && other.y == y;
}

bool Radius::operator!=(const Radius& other) const {
  return !(*this == other);
}

size_t Radius::hashCode() const {
  return std::hash<double>()(x) ^ std::hash<double>()(y);
}

std::string Radius::toString() const {
  return x == y ? "Radius.circular(" + std::to_string(x) + ")"
                : "Radius.elliptical(" + std::to_string(x) + ", " +
                      std::to_string(y) + ")";
}

RRect::RRect(double left,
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
             double blRadiusY)
    : left(left),
      top(top),
      right(right),
      bottom(bottom),
      tlRadiusX(tlRadiusX),
      tlRadiusY(tlRadiusY),
      trRadiusX(trRadiusX),
      trRadiusY(trRadiusY),
      brRadiusX(brRadiusX),
      brRadiusY(brRadiusY),
      blRadiusX(blRadiusX),
      blRadiusY(blRadiusY) {}

RRect RRect::fromLTRBXY(double left,
                        double top,
                        double right,
                        double bottom,
                        double radiusX,
                        double radiusY) {
  return RRect(left, top, right, bottom, radiusX, radiusY, radiusX, radiusY,
               radiusX, radiusY, radiusX, radiusY);
}

RRect RRect::fromLTRBR(double left,
                       double top,
                       double right,
                       double bottom,
                       const Radius& radius) {
  return RRect(left, top, right, bottom, radius.x, radius.y, radius.x, radius.y,
               radius.x, radius.y, radius.x, radius.y);
}

RRect RRect::fromRectXY(const Rect& rect, double radiusX, double radiusY) {
  return RRect(rect.left, rect.top, rect.right, rect.bottom, radiusX, radiusY,
               radiusX, radiusY, radiusX, radiusY, radiusX, radiusY);
}

RRect RRect::fromRectAndRadius(const Rect& rect, const Radius& radius) {
  return RRect(rect.left, rect.top, rect.right, rect.bottom, radius.x, radius.y,
               radius.x, radius.y, radius.x, radius.y, radius.x, radius.y);
}

RRect RRect::fromLTRBAndCorners(double left,
                                double top,
                                double right,
                                double bottom,
                                const Radius& topLeft,
                                const Radius& topRight,
                                const Radius& bottomRight,
                                const Radius& bottomLeft) {
  return RRect(left, top, right, bottom, topLeft.x, topLeft.y, topRight.x,
               topRight.y, bottomRight.x, bottomRight.y, bottomLeft.x,
               bottomLeft.y);
}

RRect RRect::fromRectAndCorners(const Rect& rect,
                                const Radius& topLeft,
                                const Radius& topRight,
                                const Radius& bottomRight,
                                const Radius& bottomLeft) {
  return RRect(rect.left, rect.top, rect.right, rect.bottom, topLeft.x,
               topLeft.y, topRight.x, topRight.y, bottomRight.x, bottomRight.y,
               bottomLeft.x, bottomLeft.y);
}

RRect RRect::shift(const Offset& offset) const {
  return RRect(left + offset._dx, top + offset._dy, right + offset._dx,
               bottom + offset._dy, tlRadiusX, tlRadiusY, trRadiusX, trRadiusY,
               brRadiusX, brRadiusY, blRadiusX, blRadiusY);
}

RRect RRect::inflate(double delta) const {
  return RRect(
      left - delta, top - delta, right + delta, bottom + delta,
      std::max(0.0, tlRadiusX + delta), std::max(0.0, tlRadiusY + delta),
      std::max(0.0, trRadiusX + delta), std::max(0.0, trRadiusY + delta),
      std::max(0.0, brRadiusX + delta), std::max(0.0, brRadiusY + delta),
      std::max(0.0, blRadiusX + delta), std::max(0.0, blRadiusY + delta));
}

RRect RRect::deflate(double delta) const {
  return inflate(-delta);
}

double RRect::width() const {
  return right - left;
}
double RRect::height() const {
  return bottom - top;
}

Rect RRect::outerRect() const {
  return Rect::fromLTRB(left, top, right, bottom);
}

Rect RRect::safeInnerRect() const {
  const double kInsetFactor = 0.29289321881;  // 1-cos(pi/4)

  const double leftRadius = std::max(blRadiusX, tlRadiusX);
  const double topRadius = std::max(tlRadiusY, trRadiusY);
  const double rightRadius = std::max(trRadiusX, brRadiusX);
  const double bottomRadius = std::max(brRadiusY, blRadiusY);

  return Rect::fromLTRB(
      left + leftRadius * kInsetFactor, top + topRadius * kInsetFactor,
      right - rightRadius * kInsetFactor, bottom - bottomRadius * kInsetFactor);
}

Rect RRect::middleRect() const {
  const double leftRadius = std::max(blRadiusX, tlRadiusX);
  const double topRadius = std::max(tlRadiusY, trRadiusY);
  const double rightRadius = std::max(trRadiusX, brRadiusX);
  const double bottomRadius = std::max(brRadiusY, blRadiusY);
  return Rect::fromLTRB(left + leftRadius, top + topRadius, right - rightRadius,
                        bottom - bottomRadius);
}

Rect RRect::wideMiddleRect() const {
  const double topRadius = std::max(tlRadiusY, trRadiusY);
  const double bottomRadius = std::max(brRadiusY, blRadiusY);
  return Rect::fromLTRB(left, top + topRadius, right, bottom - bottomRadius);
}

Rect RRect::tallMiddleRect() const {
  const double leftRadius = std::max(blRadiusX, tlRadiusX);
  const double rightRadius = std::max(trRadiusX, brRadiusX);
  return Rect::fromLTRB(left + leftRadius, top, right - rightRadius, bottom);
}

bool RRect::isEmpty() const {
  return left >= right || top >= bottom;
}

bool RRect::isFinite() const {
  return std::isfinite(left) && std::isfinite(top) && std::isfinite(right) &&
         std::isfinite(bottom);
}

bool RRect::isRect() const {
  return (tlRadiusX == 0.0 || tlRadiusY == 0.0) &&
         (trRadiusX == 0.0 || trRadiusY == 0.0) &&
         (blRadiusX == 0.0 || blRadiusY == 0.0) &&
         (brRadiusX == 0.0 || brRadiusY == 0.0);
}

bool RRect::isStadium() const {
  return tlRadius() == trRadius() && trRadius() == brRadius() &&
         brRadius() == blRadius() &&
         (width() <= 2.0 * tlRadiusX || height() <= 2.0 * tlRadiusY);
}

bool RRect::isEllipse() const {
  return tlRadius() == trRadius() && trRadius() == brRadius() &&
         brRadius() == blRadius() && width() <= 2.0 * tlRadiusX &&
         height() <= 2.0 * tlRadiusY;
}

bool RRect::isCircle() const {
  return width() == height() && isEllipse();
}

double RRect::shortestSide() const {
  return std::min(std::abs(width()), std::abs(height()));
}

double RRect::longestSide() const {
  return std::max(std::abs(width()), std::abs(height()));
}

bool RRect::hasNaN() const {
  return std::isnan(left) || std::isnan(top) || std::isnan(right) ||
         std::isnan(bottom) || std::isnan(trRadiusX) || std::isnan(trRadiusY) ||
         std::isnan(tlRadiusX) || std::isnan(tlRadiusY) ||
         std::isnan(brRadiusX) || std::isnan(brRadiusY) ||
         std::isnan(blRadiusX) || std::isnan(blRadiusY);
}

Offset RRect::center() const {
  return Offset(left + width() / 2.0, top + height() / 2.0);
}

RRect RRect::scaleRadii() const {
  double scale = 1.0;
  scale = _getMin(scale, blRadiusY, tlRadiusY, height());
  scale = _getMin(scale, tlRadiusX, trRadiusX, width());
  scale = _getMin(scale, trRadiusY, brRadiusY, height());
  scale = _getMin(scale, brRadiusX, blRadiusX, width());

  if (scale < 1.0) {
    return RRect(left, top, right, bottom, tlRadiusX * scale, tlRadiusY * scale,
                 trRadiusX * scale, trRadiusY * scale, brRadiusX * scale,
                 brRadiusY * scale, blRadiusX * scale, blRadiusY * scale);
  }

  return *this;
}

bool RRect::contains(const Offset& point) const {
  if (point._dx < left || point._dx >= right || point._dy < top ||
      point._dy >= bottom) {
    return false;
  }

  const RRect scaled = scaleRadii();

  double x;
  double y;
  double radiusX;
  double radiusY;

  if (point._dx < left + scaled.tlRadiusX &&
      point._dy < top + scaled.tlRadiusY) {
    x = point._dx - left - scaled.tlRadiusX;
    y = point._dy - top - scaled.tlRadiusY;
    radiusX = scaled.tlRadiusX;
    radiusY = scaled.tlRadiusY;
  } else if (point._dx > right - scaled.trRadiusX &&
             point._dy < top + scaled.trRadiusY) {
    x = point._dx - right + scaled.trRadiusX;
    y = point._dy - top - scaled.trRadiusY;
    radiusX = scaled.trRadiusX;
    radiusY = scaled.trRadiusY;
  } else if (point._dx > right - scaled.brRadiusX &&
             point._dy > bottom - scaled.brRadiusY) {
    x = point._dx - right + scaled.brRadiusX;
    y = point._dy - bottom + scaled.brRadiusY;
    radiusX = scaled.brRadiusX;
    radiusY = scaled.brRadiusY;
  } else if (point._dx < left + scaled.blRadiusX &&
             point._dy > bottom - scaled.blRadiusY) {
    x = point._dx - left - scaled.blRadiusX;
    y = point._dy - bottom + scaled.blRadiusY;
    radiusX = scaled.blRadiusX;
    radiusY = scaled.blRadiusY;
  } else {
    return true;
  }

  x = x / radiusX;
  y = y / radiusY;

  if (x * x + y * y > 1.0) {
    return false;
  }
  return true;
}

RRect RRect::lerp(const RRect* a, const RRect* b, double t) {
  if (b == nullptr) {
    if (a == nullptr) {
      return RRect(0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
    } else {
      const double k = 1.0 - t;
      return RRect(
          a->left * k, a->top * k, a->right * k, a->bottom * k,
          std::max(0.0, a->tlRadiusX * k), std::max(0.0, a->tlRadiusY * k),
          std::max(0.0, a->trRadiusX * k), std::max(0.0, a->trRadiusY * k),
          std::max(0.0, a->brRadiusX * k), std::max(0.0, a->brRadiusY * k),
          std::max(0.0, a->blRadiusX * k), std::max(0.0, a->blRadiusY * k));
    }
  } else {
    if (a == nullptr) {
      return RRect(
          b->left * t, b->top * t, b->right * t, b->bottom * t,
          std::max(0.0, b->tlRadiusX * t), std::max(0.0, b->tlRadiusY * t),
          std::max(0.0, b->trRadiusX * t), std::max(0.0, b->trRadiusY * t),
          std::max(0.0, b->brRadiusX * t), std::max(0.0, b->brRadiusY * t),
          std::max(0.0, b->blRadiusX * t), std::max(0.0, b->blRadiusY * t));
    } else {
      return RRect(lerpDouble(a->left, b->left, t),
                   lerpDouble(a->top, b->top, t),
                   lerpDouble(a->right, b->right, t),
                   lerpDouble(a->bottom, b->bottom, t),
                   std::max(0.0, lerpDouble(a->tlRadiusX, b->tlRadiusX, t)),
                   std::max(0.0, lerpDouble(a->tlRadiusY, b->tlRadiusY, t)),
                   std::max(0.0, lerpDouble(a->trRadiusX, b->trRadiusX, t)),
                   std::max(0.0, lerpDouble(a->trRadiusY, b->trRadiusY, t)),
                   std::max(0.0, lerpDouble(a->brRadiusX, b->brRadiusX, t)),
                   std::max(0.0, lerpDouble(a->brRadiusY, b->brRadiusY, t)),
                   std::max(0.0, lerpDouble(a->blRadiusX, b->blRadiusX, t)),
                   std::max(0.0, lerpDouble(a->blRadiusY, b->blRadiusY, t)));
    }
  }
}

bool RRect::operator==(const RRect& other) const {
  return other.left == left && other.top == top && other.right == right &&
         other.bottom == bottom && other.tlRadiusX == tlRadiusX &&
         other.tlRadiusY == tlRadiusY && other.trRadiusX == trRadiusX &&
         other.trRadiusY == trRadiusY && other.blRadiusX == blRadiusX &&
         other.blRadiusY == blRadiusY && other.brRadiusX == brRadiusX &&
         other.brRadiusY == brRadiusY;
}

size_t RRect::hashCode() const {
  return std::hash<double>()(left) ^ std::hash<double>()(top) ^
         std::hash<double>()(right) ^ std::hash<double>()(bottom) ^
         std::hash<double>()(tlRadiusX) ^ std::hash<double>()(tlRadiusY) ^
         std::hash<double>()(trRadiusX) ^ std::hash<double>()(trRadiusY) ^
         std::hash<double>()(blRadiusX) ^ std::hash<double>()(blRadiusY) ^
         std::hash<double>()(brRadiusX) ^ std::hash<double>()(brRadiusY);
}

std::string RRect::toString() const {
  const std::string rect = std::to_string(left) + ", " + std::to_string(top) +
                           ", " + std::to_string(right) + ", " +
                           std::to_string(bottom);
  if (tlRadius() == trRadius() && trRadius() == brRadius() &&
      brRadius() == blRadius()) {
    if (tlRadius().x == tlRadius().y) {
      return "RRect.fromLTRBR(" + rect + ", " + std::to_string(tlRadius().x) +
             ")";
    }
    return "RRect.fromLTRBXY(" + rect + ", " + std::to_string(tlRadius().x) +
           ", " + std::to_string(tlRadius().y) + ")";
  }
  return "RRect.fromLTRBAndCorners(" + rect +
         ", topLeft: " + tlRadius().toString() +
         ", topRight: " + trRadius().toString() +
         ", bottomRight: " + brRadius().toString() +
         ", bottomLeft: " + blRadius().toString() + ")";
}

double RRect::_getMin(double min,
                      double radius1,
                      double radius2,
                      double limit) const {
  const double sum = radius1 + radius2;
  if (sum > limit && sum != 0.0) {
    return std::min(min, limit / sum);
  }
  return min;
}

Radius RRect::tlRadius() const {
  return Radius(tlRadiusX, tlRadiusY);
}
Radius RRect::trRadius() const {
  return Radius(trRadiusX, trRadiusY);
}
Radius RRect::brRadius() const {
  return Radius(brRadiusX, brRadiusY);
}
Radius RRect::blRadius() const {
  return Radius(blRadiusX, blRadiusY);
}

RSTransform::RSTransform(double scos, double ssin, double tx, double ty) {
  _value[0] = scos;
  _value[1] = ssin;
  _value[2] = tx;
  _value[3] = ty;
}

RSTransform RSTransform::fromComponents(double rotation,
                                        double scale,
                                        double anchorX,
                                        double anchorY,
                                        double translateX,
                                        double translateY) {
  const double scos = std::cos(rotation) * scale;
  const double ssin = std::sin(rotation) * scale;
  const double tx = translateX + -scos * anchorX + ssin * anchorY;
  const double ty = translateY + -ssin * anchorX - scos * anchorY;
  return RSTransform(scos, ssin, tx, ty);
}

double RSTransform::scos() const {
  return _value[0];
}
double RSTransform::ssin() const {
  return _value[1];
}
double RSTransform::tx() const {
  return _value[2];
}
double RSTransform::ty() const {
  return _value[3];
}

}  // namespace keels
