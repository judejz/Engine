#ifndef FLUTTER_LIB_ANIMATION_ANIMATION_STYLE_H
#define FLUTTER_LIB_ANIMATION_ANIMATION_STYLE_H

#include <memory>
#include <optional>
#include <string>
#include <cassert>
#include "curves.h"
#include "tween.h"

#include "flutter/lib/base/duration.h"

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
    // TODO：AnimationStyle with Diagnosticable
public:
    /// Creates an instance of Animation Style class.
    AnimationStyle(
        std::shared_ptr<const Curve> curve = nullptr,
        std::optional<Duration> duration = std::nullopt,
        std::shared_ptr<const Curve> reverseCurve = nullptr,
        std::optional<Duration> reverseDuration = std::nullopt
    );

    /// Creates an instance of Animation Style class with no animation.
    static const AnimationStyle& noAnimation();

    /// Creates a new [AnimationStyle] based on the current selection, with the
    /// provided parameters overridden.
    AnimationStyle copyWith(
        std::shared_ptr<const Curve> curve = nullptr,
        std::optional<Duration> duration = std::nullopt,
        std::shared_ptr<const Curve> reverseCurve = nullptr,
        std::optional<Duration> reverseDuration = std::nullopt
    ) const;

    /// Linearly interpolate between two animation styles.
    static std::optional<AnimationStyle> lerp(
        const AnimationStyle* a,
        const AnimationStyle* b,
        double t
    );

    std::shared_ptr<const Curve> getCurve() const { return curve; }
    std::optional<Duration> getDuration() const { return duration; }
    std::shared_ptr<const Curve> getReverseCurve() const { return reverseCurve; }
    std::optional<Duration> getReverseDuration() const { return reverseDuration; }

    bool operator==(const AnimationStyle& other) const;
    bool operator!=(const AnimationStyle& other) const;

    std::size_t hashCode() const;

    void debugFillProperties() const;

private:
    /// When specified, the animation will use this curve.
    std::shared_ptr<const Curve> curve;

    /// When specified, the animation will use this duration.
    std::optional<Duration> duration;

    /// When specified, the reverse animation will use this curve.
    std::shared_ptr<const Curve> reverseCurve;

    /// When specified, the reverse animation will use this duration.
    std::optional<Duration> reverseDuration;
};
}   // namespace keels
#endif