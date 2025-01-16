#include "circleBorder.h"
#include <iostream>
#include <algorithm>
#include <vector>
#include <utility>
#include <cassert>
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
    return nullptr;
}

ShapeBorder* CircleBorder::lerpTo(ShapeBorder* b, double t) {
    CircleBorder* bCircle = static_cast<CircleBorder*>(b);
    if (bCircle) {
        BorderSide newSide = BorderSide::lerp(side_, bCircle->side_, t);
        double newEccentricity = clamp(eccentricity + t * (bCircle->eccentricity - eccentricity), 0.0, 1.0);
        return new CircleBorder(newSide, newEccentricity);
    }
    return nullptr;
}

std::string CircleBorder::getInnerPath(const std::string& rect, const std::string& textDirection) const {
    // Implement the logic to get the inner path
    return "";
}

std::string CircleBorder::getOuterPath(const std::string& rect, const std::string& textDirection) const {
    // Implement the logic to get the outer path
    return "";
}

void CircleBorder::paintInterior(const std::string& canvas, const std::string& rect, const std::string& paint, const std::string& textDirection) const {
    // Implement the logic to paint the interior
}

bool CircleBorder::getPreferPaintInterior() const {
    return true;
}

CircleBorder CircleBorder::copyWith(const BorderSide& side, double eccentricity) const {
    return CircleBorder(side, eccentricity);
}

void CircleBorder::paint(const std::string& canvas, const std::string& rect, const std::string& textDirection) const {
    // Implement the logic to paint
}

std::pair<double, double> CircleBorder::_adjustRect(const std::pair<double, double>& rect) const {
    if (eccentricity == 0.0 || rect.first == rect.second) {
        return std::make_pair(std::min(rect.first, rect.second) / 2.0, std::min(rect.first, rect.second) / 2.0);
    }
    if (rect.first < rect.second) {
        double delta = (1.0 - eccentricity) * (rect.second - rect.first) / 2.0;
        return std::make_pair(rect.first, rect.second - 2.0 * delta);
    } else {
        double delta = (1.0 - eccentricity) * (rect.first - rect.second) / 2.0;
        return std::make_pair(rect.first - 2.0 * delta, rect.second);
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