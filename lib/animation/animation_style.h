#ifndef FLUTTER_LIB_ANIMATION_ANIMATION_STYLE_H
#define FLUTTER_LIB_ANIMATION_ANIMATION_STYLE_H

#include <memory>
#include <optional>
#include <string>
#include <cassert>
#include "curves.h"
#include "tween.h"

#include "duration.h"

namespace keels {

/// Used to override the default parameters of an animation.
///
/// Currently, this class is used by the following widgets:
/// - [ExpansionTile]
/// - [MaterialApp]
/// - [PopupMenuButton]
/// - [ScaffoldMessengerState.showSnackBar]
/// - [showBottomSheet]
/// - [showModalBottomSheet]
///
/// If [duration] and [reverseDuration] are set to [Duration.zero], the
/// corresponding animation will be disabled.
///
/// All of the parameters are optional. If no parameters are specified,
/// the default animation will be used.
class AnimationStyle {
    // TODO：dart中的AnimationStyle定义是with Diagnosticable，这里尚未包含
public:
    /// Creates an instance of Animation Style class.
    AnimationStyle(
        std::optional<Curve> curve = std::nullopt,
        std::optional<Duration> duration = std::nullopt,
        std::optional<Curve> reverseCurve = std::nullopt,
        std::optional<Duration> reverseDuration = std::nullopt
    );

    /// Creates an instance of Animation Style class with no animation.
    static AnimationStyle noAnimation;

    /// When specified, the animation will use this curve.
    std::optional<Curve> curve;

    /// When specified, the animation will use this duration.
    std::optional<Duration> duration;

    /// When specified, the reverse animation will use this curve.
    std::optional<Curve> reverseCurve;

    /// When specified, the reverse animation will use this duration.
    std::optional<Duration> reverseDuration;

    /// Creates a new [AnimationStyle] based on the current selection, with the
    /// provided parameters overridden.
    AnimationStyle copyWith(
        std::optional<Curve> curve = std::nullopt,
        std::optional<Duration> duration = std::nullopt,
        std::optional<Curve> reverseCurve = std::nullopt,
        std::optional<Duration> reverseDuration = std::nullopt
    ) const;

    /// Linearly interpolate between two animation styles.
    static std::optional<AnimationStyle> lerp(
        const std::optional<AnimationStyle>& a,
        const std::optional<AnimationStyle>& b,
        double t
    );

    // bool operator==(const AnimationStyle& other) const;
    // bool operator!=(const AnimationStyle& other) const;

    std::size_t hashCode() const;

    void debugFillProperties() const;
};
}   // namespace keels
#endif