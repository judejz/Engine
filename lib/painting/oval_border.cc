#include "oval_border.h"
#include <flutter/lib/base/lerp.h>  // For lerpDouble
#include <sstream>
#include <cmath>

namespace keels {

// OvalBorder Implementation
OvalBorder::OvalBorder(const BorderSide& side, double eccentricity)
    : CircleBorder(side, eccentricity) {}

std::shared_ptr<ShapeBorder> OvalBorder::scale(double t) {
    return std::make_shared<OvalBorder>(
        side_.scale(t),
        eccentricity() // Use public accessor
    );
}

std::shared_ptr<ShapeBorder> OvalBorder::lerpFrom(std::shared_ptr<ShapeBorder> a, double t) {
    if (a && a->getBorderType() == BorderType::Oval) {
        auto aOval = std::static_pointer_cast<OvalBorder>(a);
        return std::make_shared<OvalBorder>(
            BorderSide::lerp(aOval->side_, side_, t),
            clampDouble(lerpDouble(aOval->eccentricity(), eccentricity(), t), 0.0, 1.0)
        );
    }
    return CircleBorder::lerpFrom(a, t); // Fall back to CircleBorder's implementation
}

std::shared_ptr<ShapeBorder> OvalBorder::lerpTo(std::shared_ptr<ShapeBorder> b, double t) {
    if (b && b->getBorderType() == BorderType::Oval) {
        auto bOval = std::static_pointer_cast<OvalBorder>(b);
        return std::make_shared<OvalBorder>(
            BorderSide::lerp(side_, bOval->side_, t),
            clampDouble(lerpDouble(eccentricity(), bOval->eccentricity(), t), 0.0, 1.0)
        );
    }
    return CircleBorder::lerpTo(b, t); // Fall back to CircleBorder's implementation
}

std::shared_ptr<OutlinedBorder> OvalBorder::copyWith(const BorderSide& side) {
    return std::make_shared<OvalBorder>(side, eccentricity()); // Use public accessor
}

bool OvalBorder::operator==(const ShapeBorder& other) const {
    if (other.getBorderType() != BorderType::Oval) {
        return false;
    }
    const OvalBorder& otherOval = static_cast<const OvalBorder&>(other);
    return side_ == otherOval.side_ && eccentricity() == otherOval.eccentricity();
}

std::string OvalBorder::toString() const {
    std::ostringstream oss;
    oss << "OvalBorder(" << side_.toString();
    if (eccentricity() != 1.0) { // Use public accessor
        oss << ", eccentricity: " << eccentricity();
    }
    oss << ")";
    return oss.str();
}

} // namespace keels
