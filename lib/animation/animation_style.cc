#include "animation_style.h"

namespace keels
{
// Static member initialization
const AnimationStyle& AnimationStyle::noAnimation() {
    static const AnimationStyle instance(
        nullptr,
        Duration(0),
        nullptr,
        Duration(0)
    );
    return instance;
}

// Constructor
AnimationStyle::AnimationStyle(
    std::shared_ptr<const Curve> curve_,
    std::optional<Duration> duration_,
    std::shared_ptr<const Curve> reverseCurve_,
    std::optional<Duration> reverseDuration_
) : curve(curve_), duration(duration_), reverseCurve(reverseCurve_), reverseDuration(reverseDuration_) {}

// Copy with new parameters
AnimationStyle AnimationStyle::copyWith(
    std::shared_ptr<const Curve> curve_,
    std::optional<Duration> duration_,
    std::shared_ptr<const Curve> reverseCurve_,
    std::optional<Duration> reverseDuration_
) const {
    return AnimationStyle(
        curve_ ? curve_ : curve,
        duration_.has_value() ? duration_ : duration,
        reverseCurve_ ? reverseCurve_ : reverseCurve,
        reverseDuration_.has_value() ? reverseDuration_ : reverseDuration
    );
}

// Linear interpolation
std::optional<AnimationStyle> AnimationStyle::lerp(
    const AnimationStyle* a,
    const AnimationStyle* b,
    double t
) {
    if (a == b) {
        return a ? std::optional<AnimationStyle>(*a) : std::nullopt;
    }
    return AnimationStyle(
        t < 0.5 ? (a ? a->curve : nullptr) : (b ? b->curve : nullptr),
        t < 0.5 ? (a ? a->duration : std::nullopt) : (b ? b->duration : std::nullopt),
        t < 0.5 ? (a ? a->reverseCurve : nullptr) : (b ? b->reverseCurve : nullptr),
        t < 0.5 ? (a ? a->reverseDuration : std::nullopt) : (b ? b->reverseDuration : std::nullopt)
    );
}

// Equality operator
bool AnimationStyle::operator==(const AnimationStyle& other) const {
    // TODO: Curve == override
    return curve == other.curve &&
           duration == other.duration &&
           reverseCurve == other.reverseCurve &&
           reverseDuration == other.reverseDuration;
    return false;
}

// Inequality operator
bool AnimationStyle::operator!=(const AnimationStyle& other) const {
    return !(*this == other);
}

// Hash code
std::size_t AnimationStyle::hashCode() const {
    // TODO: Style::HashCode 
    // return std::hash<std::optional<Curve>>()(curve) ^
    //        std::hash<std::optional<Duration>>()(duration) ^
    //        std::hash<std::optional<Curve>>()(reverseCurve) ^
    //        std::hash<std::optional<Duration>>()(reverseDuration);
    return 0;
}

void AnimationStyle::debugFillProperties() const {
    // TODO: Style::debugFillProperties
    // std::string result = "AnimationStyle(";
    // if (curve) result += "curve: " + curve->debugDescription() + ", ";
    // if (duration) result += "duration: " + std::to_string(duration->milliseconds) + "ms, ";
    // if (reverseCurve) result += "reverseCurve: " + reverseCurve->debugDescription() + ", ";
    // if (reverseDuration) result += "reverseDuration: " + std::to_string(reverseDuration->milliseconds) + "ms";
    // result += ")";
    // return result;
}
} // namespace keels
