#include "geometry.h"
#include "flutter/lib/base/geometry.h"
#include "flutter/lib/base/clamp.h"
#include <algorithm>

namespace keels {
Offset positionDependentBox(const Size &size, const Size &childSize,
                            const Offset &target, bool preferBelow,
                            double verticalOffset, double margin) {
    // VERTICAL DIRECTION
    bool fitsBelow =
        target.dy() + verticalOffset + childSize.height() <= size.height() - margin;

    bool fitsAbove = target.dy() - verticalOffset - childSize.height() >= margin;

    bool tooltipBelow = fitsAbove == fitsBelow ? preferBelow : fitsBelow;

    double y;

    if (tooltipBelow) {
        y = std::min(target.dy() + verticalOffset, size.height() - margin);
    } else {
        y = std::max(target.dy() - verticalOffset - childSize.height(), margin);
    }

    // HORIZONTAL DIRECTION
    double flexibleSpace = size.width() - childSize.width();

    double x;

    if (flexibleSpace <= 2 * margin) {
        x = flexibleSpace / 2.0;
    } else {
        x = clampDouble(target.dx() - childSize.width() / 2, margin,
                        flexibleSpace - margin);
    }

    return Offset(x, y);
}
} // namespace keels