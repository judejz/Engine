#ifndef TEXT_PAINTER_H
#define TEXT_PAINTER_H

#include <string>
#include <cstdint>
#include <cmath>
#include "flutter/lib/base/geometry.h"

namespace keels {
enum class PlaceholderAlignment {
    baseline,
    aboveBaseline,
    belowBaseline,
    top,
    bottom,
    middle,
};

enum class TextBaseline {
    alphabetic,
    ideographic,
};

class PlaceholderDimensions {
public:
    PlaceholderDimensions(
        Size size,
        PlaceholderAlignment alignment,
        double baselineOffset = 0.0,
        TextBaseline baseline = TextBaseline::alphabetic
    );

    static const PlaceholderDimensions empty;
    Size size;
    PlaceholderAlignment alignment;
    double baselineOffset;
    TextBaseline baseline;
    bool operator==(const PlaceholderDimensions& other) const;
    bool operator!=(const PlaceholderDimensions& other) const;
    size_t hash() const;
    std::string toString() const;
};

/// How overflowing text should be handled.
///
/// A [TextOverflow] can be passed to [Text] and [RichText] via their
/// [Text.overflow] and [RichText.overflow] properties respectively.
enum class TextOverflow {
    /// Clip the overflowing text to fix its container.
    clip,

    /// Fade the overflowing text to transparent.
    fade,

    /// Use an ellipsis to indicate that the text has overflowed.
    ellipsis,

    /// Render overflowing text outside of its container.
    visible,
};
} // namespace keels
#endif // TEXT_PAINTER_H