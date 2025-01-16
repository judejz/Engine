#ifndef BOX_FIT_H
#define BOX_FIT_H

#include <iostream>
#include <cmath>
#include <cassert>
#include <string>
#include "flutter/shell/platform/common/geometry.h"

namespace keels {
enum class BoxFit {
    fill,
    contain,
    cover,
    fitWidth,
    fitHeight,
    none,
    scaleDown
};

class FittedSizes {
public:
    flutter::Size source;
    flutter::Size destination;

    FittedSizes(const flutter::Size& source, const flutter::Size& destination)
        : source(source), destination(destination) {}

    bool operator==(const FittedSizes& other) const {
        return source == other.source && destination == other.destination;
    }

    bool operator!=(const FittedSizes& other) const {
        return !(*this == other);
    }

    friend std::ostream& operator<<(std::ostream& os, const FittedSizes& fittedSizes) {
        // os << "FittedSizes(" << fittedSizes.source << ", " << fittedSizes.destination << ")";
        return os;
    }
};

FittedSizes applyBoxFit(BoxFit fit, const flutter::Size& inputSize, const flutter::Size& outputSize);
} // namespace keels
#endif // BOX_FIT_H