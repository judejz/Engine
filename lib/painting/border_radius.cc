#include "border_radius.h"
namespace keels {
Radius Radius::operator+(const Radius& other) const {
    return Radius(x + other.x, y + other.y);
}

Radius Radius::operator-(const Radius& other) const {
    return Radius(x - other.x, y - other.y);
}

Radius Radius::operator*(double factor) const {
    return Radius(x * factor, y * factor);
}

Radius Radius::operator/(double factor) const {
    return Radius(x / factor, y / factor);
}

Radius Radius::operator%(double factor) const {
    return Radius(std::fmod(x, factor), std::fmod(y, factor));
}

Radius Radius::operator/(int factor) const {
    return Radius(static_cast<int>(x) / factor, static_cast<int>(y) / factor);
}

Radius Radius::clamp(const Radius& minimum) const {
    return Radius(std::max(x, minimum.x), std::max(y, minimum.y));
}

Radius Radius::lerp(const Radius& a, const Radius& b, double t) {
    return Radius(a.x + t * (b.x - a.x), a.y + t * (b.y - a.y));
}

bool Radius::operator==(const Radius& other) const {
    return x == other.x && y == other.y;
}

bool Radius::operator!=(const Radius& other) const {
    return !(*this == other);
}

constexpr Radius Radius::elliptical(const double radius) {
    return Radius(x, y);
}

constexpr Radius Radius::circular(const double radius) {
    return Radius(radius, radius);
}

const Radius Radius::zero = circular(0.0);

std::ostream& operator<<(std::ostream& os, const Radius& radius) {
    os << "Radius(" << radius.x << ", " << radius.y << ")";
    return os;
}

Rect::Rect(double left, double top, double right, double bottom)
    : left(left), top(top), right(right), bottom(bottom) {}

double Rect::getWidth() const {
    return right - left;
}

double Rect::getHeight() const {
    return bottom - top;
}

std::ostream& operator<<(std::ostream& os, const Rect& rect) {
    os << "Rect(" << rect.left << ", " << rect.top << ", " << rect.right << ", " << rect.bottom << ")";
    return os;
}

RRect::RRect(const Rect& rect, const Radius& topLeft, const Radius& topRight, const Radius& bottomLeft, const Radius& bottomRight)
    : rect(rect), topLeft(topLeft), topRight(topRight), bottomLeft(bottomLeft), bottomRight(bottomRight) {}

RRect RRect::fromRectAndCorners(const Rect& rect, const Radius& topLeft, const Radius& topRight, const Radius& bottomLeft, const Radius& bottomRight) {
    return RRect(rect, topLeft, topRight, bottomLeft, bottomRight);
}

std::ostream& operator<<(std::ostream& os, const RRect& rrect) {
    os << "RRect(" << rrect.rect << ", " << rrect.topLeft << ", " << rrect.topRight << ", " << rrect.bottomLeft << ", " << rrect.bottomRight << ")";
    return os;
}

BorderRadius::BorderRadius(const Radius& topLeft, const Radius& topRight, const Radius& bottomLeft, const Radius& bottomRight)
    : topLeft(topLeft), topRight(topRight), bottomLeft(bottomLeft), bottomRight(bottomRight) {}

BorderRadius BorderRadius::all(const Radius& radius) {
    return BorderRadius(radius, radius, radius, radius);
}

BorderRadius BorderRadius::circular(double radius) {
    return all(Radius(radius, radius));
}

BorderRadius BorderRadius::vertical(const Radius& top, const Radius& bottom) {
    return BorderRadius(top, top, bottom, bottom);
}

BorderRadius BorderRadius::horizontal(const Radius& left, const Radius& right) {
    return BorderRadius(left, right, left, right);
}

BorderRadius BorderRadius::only(const Radius& topLeft, const Radius& topRight, const Radius& bottomLeft, const Radius& bottomRight) {
    return BorderRadius(topLeft, topRight, bottomLeft, bottomRight);
}

const BorderRadius BorderRadius::zero = BorderRadius::all(Radius(0, 0));

BorderRadius BorderRadius::copyWith(const Radius& topLeft, const Radius& topRight, const Radius& bottomLeft, const Radius& bottomRight) const {
    return BorderRadius(topLeft, topRight, bottomLeft, bottomRight);
}

RRect BorderRadius::toRRect(const Rect& rect) const {
    return RRect::fromRectAndCorners(
        rect,
        topLeft.clamp(Radius(0, 0)),
        topRight.clamp(Radius(0, 0)),
        bottomLeft.clamp(Radius(0, 0)),
        bottomRight.clamp(Radius(0, 0))
    );
}

BorderRadiusGeometry* BorderRadius::subtract(const BorderRadiusGeometry& other) const {
    if (other.getType() == "BorderRadius") {
        const BorderRadius* otherRadius = static_cast<const BorderRadius*>(&other);
        return new BorderRadius(
            topLeft - otherRadius->topLeft,
            topRight - otherRadius->topRight,
            bottomLeft - otherRadius->bottomLeft,
            bottomRight - otherRadius->bottomRight
        );
    }
    return nullptr;
}

BorderRadiusGeometry* BorderRadius::add(const BorderRadiusGeometry& other) const {
    if (other.getType() == "BorderRadius") {
        const BorderRadius* otherRadius = static_cast<const BorderRadius*>(&other);
        return new BorderRadius(
            topLeft + otherRadius->topLeft,
            topRight + otherRadius->topRight,
            bottomLeft + otherRadius->bottomLeft,
            bottomRight + otherRadius->bottomRight
        );
    }
    return nullptr;
}

BorderRadiusGeometry* BorderRadius::scale(double factor) const {
    return new BorderRadius(topLeft * factor, topRight * factor, bottomLeft * factor, bottomRight * factor);
}

BorderRadiusGeometry* BorderRadius::divide(double factor) const {
    return new BorderRadius(topLeft / factor, topRight / factor, bottomLeft / factor, bottomRight / factor);
}

BorderRadiusGeometry* BorderRadius::integerDivide(double factor) const {
    return new BorderRadius(topLeft / static_cast<int>(factor), topRight / static_cast<int>(factor), bottomLeft / static_cast<int>(factor), bottomRight / static_cast<int>(factor));
}

BorderRadiusGeometry* BorderRadius::remainder(double factor) const {
    return new BorderRadius(topLeft % factor, topRight % factor, bottomLeft % factor, bottomRight % factor);
}

BorderRadius BorderRadius::lerp(const BorderRadius& a, const BorderRadius& b, double t) {
    return BorderRadius(
        Radius::lerp(a.topLeft, b.topLeft, t),
        Radius::lerp(a.topRight, b.topRight, t),
        Radius::lerp(a.bottomLeft, b.bottomLeft, t),
        Radius::lerp(a.bottomRight, b.bottomRight, t)
    );
}

BorderRadiusGeometry* BorderRadius::resolve(TextDirection direction) const {
    return new BorderRadius(*this);
}

Radius BorderRadius::getTopLeft() const {
    return topLeft;
}

Radius BorderRadius::getTopRight() const {
    return topRight;
}

Radius BorderRadius::getBottomLeft() const {
    return bottomLeft;
}

Radius BorderRadius::getBottomRight() const {
    return bottomRight;
}

Radius BorderRadius::getTopStart() const {
    return Radius(0, 0);
}

Radius BorderRadius::getTopEnd() const {
    return Radius(0, 0);
}

Radius BorderRadius::getBottomStart() const {
    return Radius(0, 0);
}

Radius BorderRadius::getBottomEnd() const {
    return Radius(0, 0);
}

bool BorderRadius::operator==(const BorderRadiusGeometry& other) const {
    if (other.getType() == "BorderRadius") {
        const BorderRadius* otherRadius = static_cast<const BorderRadius*>(&other);
        return topLeft == otherRadius->topLeft && topRight == otherRadius->topRight &&
               bottomLeft == otherRadius->bottomLeft && bottomRight == otherRadius->bottomRight;
    }
    return false;
}

bool BorderRadius::operator!=(const BorderRadiusGeometry& other) const {
    return !(*this == other);
}

std::string BorderRadius::getType() const {
    return "BorderRadius";
}

std::ostream& operator<<(std::ostream& os, const BorderRadius& radius) {
    os << "BorderRadius(" << radius.topLeft << ", " << radius.topRight << ", "
       << radius.bottomLeft << ", " << radius.bottomRight << ")";
    return os;
}

BorderRadiusDirectional::BorderRadiusDirectional(const Radius& topStart, const Radius& topEnd, const Radius& bottomStart, const Radius& bottomEnd)
    : topStart(topStart), topEnd(topEnd), bottomStart(bottomStart), bottomEnd(bottomEnd) {}

BorderRadiusDirectional BorderRadiusDirectional::all(const Radius& radius) {
    return BorderRadiusDirectional(radius, radius, radius, radius);
}

BorderRadiusDirectional BorderRadiusDirectional::circular(double radius) {
    return all(Radius(radius, radius));
}

BorderRadiusDirectional BorderRadiusDirectional::vertical(const Radius& top, const Radius& bottom) {
    return BorderRadiusDirectional(top, top, bottom, bottom);
}

BorderRadiusDirectional BorderRadiusDirectional::horizontal(const Radius& start, const Radius& end) {
    return BorderRadiusDirectional(start, end, start, end);
}

BorderRadiusDirectional BorderRadiusDirectional::only(const Radius& topStart, const Radius& topEnd, const Radius& bottomStart, const Radius& bottomEnd) {
    return BorderRadiusDirectional(topStart, topEnd, bottomStart, bottomEnd);
}

const BorderRadiusDirectional BorderRadiusDirectional::zero = BorderRadiusDirectional::all(Radius(0, 0));

BorderRadiusGeometry* BorderRadiusDirectional::subtract(const BorderRadiusGeometry& other) const {
    if (other.getType() == "BorderRadiusDirectional") {
        const BorderRadiusDirectional* otherRadius = static_cast<const BorderRadiusDirectional*>(&other);
        return new BorderRadiusDirectional(
            topStart - otherRadius->topStart,
            topEnd - otherRadius->topEnd,
            bottomStart - otherRadius->bottomStart,
            bottomEnd - otherRadius->bottomEnd
        );
    }
    return nullptr;
}

BorderRadiusGeometry* BorderRadiusDirectional::add(const BorderRadiusGeometry& other) const {
    if (other.getType() == "BorderRadiusDirectional") {
        const BorderRadiusDirectional* otherRadius = static_cast<const BorderRadiusDirectional*>(&other);
        return new BorderRadiusDirectional(
            topStart + otherRadius->topStart,
            topEnd + otherRadius->topEnd,
            bottomStart + otherRadius->bottomStart,
            bottomEnd + otherRadius->bottomEnd
        );
    }
    return nullptr;
}

BorderRadiusGeometry* BorderRadiusDirectional::scale(double factor) const {
    return new BorderRadiusDirectional(topStart * factor, topEnd * factor, bottomStart * factor, bottomEnd * factor);
}

BorderRadiusGeometry* BorderRadiusDirectional::divide(double factor) const {
    return new BorderRadiusDirectional(topStart / factor, topEnd / factor, bottomStart / factor, bottomEnd / factor);
}

BorderRadiusGeometry* BorderRadiusDirectional::integerDivide(double factor) const {
    return new BorderRadiusDirectional(topStart / static_cast<int>(factor), topEnd / static_cast<int>(factor), bottomStart / static_cast<int>(factor), bottomEnd / static_cast<int>(factor));
}

BorderRadiusGeometry* BorderRadiusDirectional::remainder(double factor) const {
    return new BorderRadiusDirectional(topStart % factor, topEnd % factor, bottomStart % factor, bottomEnd % factor);
}

BorderRadiusDirectional BorderRadiusDirectional::lerp(const BorderRadiusDirectional& a, const BorderRadiusDirectional& b, double t) {
    return BorderRadiusDirectional(
        Radius::lerp(a.topStart, b.topStart, t),
        Radius::lerp(a.topEnd, b.topEnd, t),
        Radius::lerp(a.bottomStart, b.bottomStart, t),
        Radius::lerp(a.bottomEnd, b.bottomEnd, t)
    );
}

BorderRadiusGeometry* BorderRadiusDirectional::resolve(TextDirection direction) const {
    switch (direction) {
        case TextDirection::rtl:
            return new BorderRadiusDirectional(topEnd, topStart, bottomEnd, bottomStart);
        case TextDirection::ltr:
            return new BorderRadiusDirectional(topStart, topEnd, bottomStart, bottomEnd);
    }
    return nullptr;
}

Radius BorderRadiusDirectional::getTopLeft() const {
    return Radius(0, 0);
}

Radius BorderRadiusDirectional::getTopRight() const {
    return Radius(0, 0);
}

Radius BorderRadiusDirectional::getBottomLeft() const {
    return Radius(0, 0);
}

Radius BorderRadiusDirectional::getBottomRight() const {
    return Radius(0, 0);
}

Radius BorderRadiusDirectional::getTopStart() const {
    return topStart;
}

Radius BorderRadiusDirectional::getTopEnd() const {
    return topEnd;
}

Radius BorderRadiusDirectional::getBottomStart() const {
    return bottomStart;
}

Radius BorderRadiusDirectional::getBottomEnd() const {
    return bottomEnd;
}

bool BorderRadiusDirectional::operator==(const BorderRadiusGeometry& other) const {
    if (other.getType() == "BorderRadiusDirectional") {
        const BorderRadiusDirectional* otherRadius = static_cast<const BorderRadiusDirectional*>(&other);
        return topStart == otherRadius->topStart && topEnd == otherRadius->topEnd &&
               bottomStart == otherRadius->bottomStart && bottomEnd == otherRadius->bottomEnd;
    }
    return false;
}

bool BorderRadiusDirectional::operator!=(const BorderRadiusGeometry& other) const {
    return !(*this == other);
}

std::string BorderRadiusDirectional::getType() const {
    return "BorderRadiusDirectional";
}

std::ostream& operator<<(std::ostream& os, const BorderRadiusDirectional& radius) {
    os << "BorderRadiusDirectional(" << radius.topStart << ", " << radius.topEnd << ", "
       << radius.bottomStart << ", " << radius.bottomEnd << ")";
    return os;
}
} // namespace keels