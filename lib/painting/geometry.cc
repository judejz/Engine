#include "geometry.h"
#include <algorithm>

namespace keels {
Offset positionDependentBox(const Size &size, const Size &childSize,
                            const Offset &target, bool preferBelow,
                            double verticalOffset = 0.0, double margin = 10.0) {
    // VERTICAL DIRECTION
    bool fitsBelow =
        target.y + verticalOffset + childSize.height <= size.height - margin;

    bool fitsAbove = target.y - verticalOffset - childSize.height >= margin;

    bool tooltipBelow = fitsAbove == fitsBelow ? preferBelow : fitsBelow;

    double y;

    if (tooltipBelow) {
        y = std::min(target.y + verticalOffset, size.height - margin);
    } else {
        y = std::max(target.y - verticalOffset - childSize.height, margin);
    }

    // HORIZONTAL DIRECTION
    double flexibleSpace = size.width - childSize.width;

    double x;

    if (flexibleSpace <= 2 * margin) {
        x = flexibleSpace / 2.0;
    } else {
        x = clampDouble(target.x - childSize.width / 2, margin,
                        flexibleSpace - margin);
    }

    return Offset(x, y);
}
} // namespace keels