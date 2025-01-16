#include "colors.h"

// Constructor
CupertinoDynamicColor::CupertinoDynamicColor(
    const std::string& debugLabel,
    const Color& color,
    const Color& darkColor,
    const Color& highContrastColor,
    const Color& darkHighContrastColor,
    const Color& elevatedColor,
    const Color& darkElevatedColor,
    const Color& highContrastElevatedColor,
    const Color& darkHighContrastElevatedColor
) : Color(color.getValue()),  // Call base class constructor
    debugLabel(debugLabel),
    color(color),
    darkColor(darkColor),
    highContrastColor(highContrastColor),
    darkHighContrastColor(darkHighContrastColor),
    elevatedColor(elevatedColor),
    darkElevatedColor(darkElevatedColor),
    highContrastElevatedColor(highContrastElevatedColor),
    darkHighContrastElevatedColor(darkHighContrastElevatedColor) {}

// Resolve color
Color CupertinoDynamicColor::resolve(const Color& color, const BuildContext& context) {
    // Resolve color based on context
    // For example, select different colors based on brightness and contrast
    if (context.getBrightness() == Brightness::Dark) {
        return color; // Return dark color
    } else {
        return color; // Return light color
    }
}

// Resolve color, allowing for null return
std::optional<Color> CupertinoDynamicColor::maybeResolve(const std::optional<Color>& color, const BuildContext& context) {
    if (color.has_value()) {
        return resolve(color.value(), context);
    } else {
        return std::nullopt;
    }
}

// Overload equality operator
bool CupertinoDynamicColor::operator==(const CupertinoDynamicColor& other) const {
    return color == other.color &&
           darkColor == other.darkColor &&
           highContrastColor == other.highContrastColor &&
           darkHighContrastColor == other.darkHighContrastColor &&
           elevatedColor == other.elevatedColor &&
           darkElevatedColor == other.darkElevatedColor &&
           highContrastElevatedColor == other.highContrastElevatedColor &&
           darkHighContrastElevatedColor == other.darkHighContrastElevatedColor;
}

// Overload inequality operator
bool CupertinoDynamicColor::operator!=(const CupertinoDynamicColor& other) const {
    return !(*this == other);
}

// Get debug label
std::string CupertinoDynamicColor::getDebugLabel() const {
    return debugLabel;
}