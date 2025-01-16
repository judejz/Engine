// box_fit.h
#ifndef BOX_FIT_H
#define BOX_FIT_H

#include <iostream>
#include <cmath>
#include <cassert>
#include <string>
#include "flutter/shell/platform/common/geometry.h"

namespace flutter {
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
    Size source;
    Size destination;

    FittedSizes(const Size& source, const Size& destination)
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

FittedSizes applyBoxFit(BoxFit fit, const Size& inputSize, const Size& outputSize);
} // namespace flutter
#endif // BOX_FIT_H