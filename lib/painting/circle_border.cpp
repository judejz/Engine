#include <iostream>
#include <algorithm>
#include <vector>
#include <utility>
#include <cassert>
#include <sstream>
#include "circle_border.h"

namespace keels {
template <typename T>
constexpr const T& clamp(const T& v, const T& lo, const T& hi) {
    return v < lo ? lo : hi < v ? hi : v;
}

CircleBorder::CircleBorder(const BorderSide& side, double eccentricity)
    : OutlinedBorder(side), eccentricity(eccentricity) {
    assert(eccentricity >= 0.0 && eccentricity <= 1.0);
}

ShapeBorder* CircleBorder::scale(double t) {
    return new CircleBorder(side_.scale(t), eccentricity);
}

ShapeBorder* CircleBorder::lerpFrom(ShapeBorder* a, double t) {
    CircleBorder* aCircle = static_cast<CircleBorder*>(a);
    if (aCircle) {
        BorderSide newSide = BorderSide::lerp(aCircle->side_, side_, t);
        double newEccentricity = clamp(aCircle->eccentricity + t * (eccentricity - aCircle->eccentricity), 0.0, 1.0);
        return new CircleBorder(newSide, newEccentricity);
    }
    return scale(t);
}

ShapeBorder* CircleBorder::lerpTo(ShapeBorder* b, double t) {
    CircleBorder* bCircle = static_cast<CircleBorder*>(b);
    if (bCircle) {
        BorderSide newSide = BorderSide::lerp(side_, bCircle->side_, t);
        double newEccentricity = clamp(eccentricity + t * (bCircle->eccentricity - eccentricity), 0.0, 1.0);
        return new CircleBorder(newSide, newEccentricity);
    }
    return scale(1.0 - t);
}

// Rect CircleBorder::getInnerPath(const Rect& rect, const TextDirection& textDirection) const {
//     // Implement the logic to get the inner path
//     Rect adjustedRect = _adjustRect(rect);
//     return adjustedRect.deflate(side_.strokeInset);
// }

// Rect CircleBorder::getOuterPath(const Rect& rect, const TextDirection& textDirection) const {
//     // Implement the logic to get the outer path
//     return _adjustRect(rect);
// }

std::string CircleBorder::getOuterPath(const std::string& rect, const std::string& textDirection) const {
    return "circle outer path";
}
std::string CircleBorder::getInnerPath(const std::string& rect, const std::string& textDirection) const {
    return "circle inner path";
}

void CircleBorder::paintInterior(const std::string& canvas, const Rect& rect, const std::string& paint, const TextDirection& textDirection) const {
    // Implement the logic to paint the interior
    std::stringstream ss;
    if (eccentricity == 0.0) {
        ss << "canvas.drawCircle(" << rect.center() << ", " << rect.shortestSide() / 2.0 << ", " << paint << ")";
    } else {
        ss << "canvas.drawOval(_adjustRect(" << rect << "), " << paint << ")";
    }
    std::cout << ss.str() << std::endl;
}

bool CircleBorder::getPreferPaintInterior() const {
    return true;
}

CircleBorder CircleBorder::copyWith(const BorderSide& side, double eccentricity) const {
    return CircleBorder(side, eccentricity);
}

void CircleBorder::paint(const std::string& canvas, const Rect& rect, const TextDirection& textDirection) const {
    // Implement the logic to paint
    std::stringstream ss;
    switch (side_.style) {
        case BorderStyle::none:
            break;
        case BorderStyle::solid:
            if (eccentricity == 0.0) {
                ss << "canvas.drawCircle(" << rect.center() << ", (" << rect.shortestSide() + side_.strokeOffset << ") / 2, " << side_.toPaint() << ")";
            } else {
                Rect borderRect = _adjustRect(rect);
                ss << "canvas.drawOval(borderRect.inflate(" << side_.strokeOffset / 2 << "), " << side_.toPaint() << ")";
            }
            break;
    }
    std::cout << ss.str() << std::endl;
}

Rect CircleBorder::_adjustRect(const Rect& rect) const {
    if (eccentricity == 0.0 || rect.width == rect.height) {
        return Rect::fromCircle(rect.center(), rect.shortestSide() / 2.0);
    }
    if (rect.width < rect.height) {
        double delta = (1.0 - eccentricity) * (rect.height - rect.width) / 2.0;
        return Rect::fromLTRB(
            rect.left,
            rect.top + delta,
            rect.right,
            rect.bottom - delta
        );
    } else {
        double delta = (1.0 - eccentricity) * (rect.width - rect.height) / 2.0;
        return Rect::fromLTRB(
            rect.left + delta,
            rect.top,
            rect.right - delta,
            rect.bottom
        );
    }
}

bool CircleBorder::operator==(const CircleBorder& other) const {
    return side_ == other.side_ && eccentricity == other.eccentricity;
}

bool CircleBorder::operator!=(const CircleBorder& other) const {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& os, const CircleBorder& border) {
    os << "CircleBorder(" << border.side_ << ", eccentricity: " << border.eccentricity << ")";
    return os;
}
}  // namespace keels