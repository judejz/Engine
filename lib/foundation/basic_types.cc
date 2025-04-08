#include "flutter/lib/foundation/basic_types.h"

namespace keels {
    Duration lerpDuration(const Duration& a, const Duration& b, const double t) {
        return Duration(static_cast<int64_t>(std::round(a.inMicroseconds() + (b.inMicroseconds() - a.inMicroseconds()) * t)));
    }
} // namespace keels