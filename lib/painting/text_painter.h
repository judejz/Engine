#ifndef TEXT_PAINTER_H
#define TEXT_PAINTER_H

#include <string>
#include <cstdint>
#include <cmath>
#include "flutter/shell/platform/common/geometry.h"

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
        flutter::Size size,
        PlaceholderAlignment alignment,
        double baselineOffset = 0.0,
        TextBaseline baseline = TextBaseline::alphabetic
    );

    static const PlaceholderDimensions empty;
    flutter::Size size;
    PlaceholderAlignment alignment;
    double baselineOffset;
    TextBaseline baseline;
    bool operator==(const PlaceholderDimensions& other) const;
    bool operator!=(const PlaceholderDimensions& other) const;
    size_t hash() const;
    std::string toString() const;
};
} // namespace keels
#endif // TEXT_PAINTER_H