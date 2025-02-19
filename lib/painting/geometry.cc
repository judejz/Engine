#include "geometry.h"
#include <algorithm>


namespace keels {
    Offset positionDependentBox(const Size& size, const Size& childSize, const Offset& target, bool preferBelow, double verticalOffset, double margin) {
        // VERTICAL DIRECTION
        // Checks if the child box fits below the target considering verticalOffset and margin.
        bool fitsBelow = target.y + verticalOffset + childSize.height <= size.height - margin;
    
        // Checks if the child box fits above the target considering verticalOffset and margin.
        bool fitsAbove = target.y - verticalOffset - childSize.height >= margin;
    
        // Determines whether the tooltip should be below the target or not.
        // When both fitsBelow and fitsAbove are possible, preferBelow preference is taken into consideration.
        bool tooltipBelow = fitsAbove == fitsBelow ? preferBelow : fitsBelow;
    
        double y;
    
        if (tooltipBelow) {
            // Ensure that the child box does not exceed the bottom margin of the size.
            y = std::min(target.y + verticalOffset, size.height - margin);
        } else {
            // Ensure that the child box does not exceed the top margin of the size.
            y = std::max(target.y - verticalOffset - childSize.height, margin);
        }
    
        // HORIZONTAL DIRECTION
        // Calculates the space available horizontally around the target.
        double flexibleSpace = size.width - childSize.width;
    
        double x;
    
        if (flexibleSpace <= 2 * margin) {
            // If there's not enough horizontal space for margin + child, center the child.
            x = flexibleSpace / 2.0;
        } else {
            // Clamp the center of the child to be within the margins.
            // FIXME: Could possibly use constexpr for better performance if these are compile time constants.
            x = clampDouble(target.x - childSize.width / 2, margin, flexibleSpace - margin);
        }
    
        // Return the calculated Offset of the child box.
        return Offset(x, y);
    }
}