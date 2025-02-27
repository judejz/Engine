#ifndef TEXT_PAINTER_H
#define TEXT_PAINTER_H

#include <string>
#include <cstdint>
#include <cmath>
#include "flutter/lib/base/geometry.h"
#include "flutter/lib/ui/text.h"

namespace keels {

class PlaceholderDimensions {
public:
    PlaceholderDimensions(
        Size size,
        PlaceholderAlignment alignment,
        double baselineOffset = 0.0,
        TextBaseline baseline = TextBaseline::ALPHABETIC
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
    CLIP,

    /// Fade the overflowing text to transparent.
    FADE,

    /// Use an ellipsis to indicate that the text has overflowed.
    ELIPSIS,

    /// Render overflowing text outside of its container.
    VISIBLE,
};
} // namespace keels
#endif // TEXT_PAINTER_H