#include "animation_style.h"

namespace keels
{
// Static member initialization
AnimationStyle AnimationStyle::noAnimation = AnimationStyle();

// Constructor
AnimationStyle::AnimationStyle(
    std::optional<Curve> curve,
    std::optional<Duration> duration,
    std::optional<Curve> reverseCurve,
    std::optional<Duration> reverseDuration
) : curve(curve), duration(duration), reverseCurve(reverseCurve), reverseDuration(reverseDuration) {}

// Copy with new parameters
AnimationStyle AnimationStyle::copyWith(
    std::optional<Curve> curve_,
    std::optional<Duration> duration_,
    std::optional<Curve> reverseCurve_,
    std::optional<Duration> reverseDuration_
) const {
    return AnimationStyle(
        curve.value_or(this->curve_),
        duration.value_or(this->duration_),
        reverseCurve.value_or(this->reverseCurve_),
        reverseDuration.value_or(this->reverseDuration_)
    );
}

// Linear interpolation
std::optional<AnimationStyle> AnimationStyle::lerp(
    const std::optional<AnimationStyle>& a,
    const std::optional<AnimationStyle>& b,
    double t
) {
    if (a == b) {
        return a;
    }
    return AnimationStyle(
        t < 0.5 ? (a ? a->curve : std::nullopt) : (b ? b->curve : std::nullopt),
        t < 0.5 ? (a ? a->duration : std::nullopt) : (b ? b->duration : std::nullopt),
        t < 0.5 ? (a ? a->reverseCurve : std::nullopt) : (b ? b->reverseCurve : std::nullopt),
        t < 0.5 ? (a ? a->reverseDuration : std::nullopt) : (b ? b->reverseDuration : std::nullopt)
    );
}

// Equality operator
// bool AnimationStyle::operator==(const AnimationStyle& other) const {
//     // TODO: Curve的==并未重载
//     // return curve == other.curve &&
//     //        duration == other.duration &&
//     //        reverseCurve == other.reverseCurve &&
//     //        reverseDuration == other.reverseDuration;
//     return false;
// }

// Inequality operator
// bool AnimationStyle::operator!=(const AnimationStyle& other) const {
//     return !(*this == other);
// }

// Hash code
std::size_t AnimationStyle::hashCode() const {
    // TODO: 实现Style的HashCode 
    // return std::hash<std::optional<Curve>>()(curve) ^
    //        std::hash<std::optional<Duration>>()(duration) ^
    //        std::hash<std::optional<Curve>>()(reverseCurve) ^
    //        std::hash<std::optional<Duration>>()(reverseDuration);
    return 0;
}

void AnimationStyle::debugFillProperties() const {
    // TODO: 实现Style的debugFillProperties
    // std::string result = "AnimationStyle(";
    // if (curve) result += "curve: " + curve->debugDescription() + ", ";
    // if (duration) result += "duration: " + std::to_string(duration->milliseconds) + "ms, ";
    // if (reverseCurve) result += "reverseCurve: " + reverseCurve->debugDescription() + ", ";
    // if (reverseDuration) result += "reverseDuration: " + std::to_string(reverseDuration->milliseconds) + "ms";
    // result += ")";
    // return result;
}
} // namespace keels
