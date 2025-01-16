#ifndef CUPERTINO_DYNAMIC_COLOR_H
#define CUPERTINO_DYNAMIC_COLOR_H

#include <string>
#include <optional>
#include <memory>
#include <cstdint>

// Define brightness enumeration
enum class Brightness {
    Light,
    Dark
};

// Define user interface level enumeration
enum class CupertinoUserInterfaceLevel {
    Base,
    Elevated
};

class BuildContext {
public:
    BuildContext(Brightness brightness = Brightness::Light, bool highContrast = false)
        : brightness(brightness), highContrast(highContrast) {}

    Brightness getBrightness() const {
        return brightness;
    }

    bool isHighContrast() const {
        return highContrast;
    }

private:
    Brightness brightness;
    bool highContrast;
};

// Define base color class
class Color {
public:
    Color(uint32_t value) : value(value) {}

    uint32_t getValue() const {
        return value;
    }

    bool operator==(const Color& other) const {
        return value == other.value;
    }

    bool operator!=(const Color& other) const {
        return !(*this == other);
    }

protected:
    uint32_t value;
};

// CupertinoDynamicColor class, inheriting from Color
class CupertinoDynamicColor : public Color {
public:
    // Constructor
    CupertinoDynamicColor(
        const std::string& debugLabel,
        const Color& color,
        const Color& darkColor,
        const Color& highContrastColor,
        const Color& darkHighContrastColor,
        const Color& elevatedColor,
        const Color& darkElevatedColor,
        const Color& highContrastElevatedColor,
        const Color& darkHighContrastElevatedColor
    );

    // Resolve color
    static Color resolve(const Color& color, const BuildContext& context);

    // Resolve color, allowing for null return
    static std::optional<Color> maybeResolve(const std::optional<Color>& color, const BuildContext& context);

    // Overload equality operator
    bool operator==(const CupertinoDynamicColor& other) const;

    // Overload inequality operator
    bool operator!=(const CupertinoDynamicColor& other) const;

    // Get debug label
    std::string getDebugLabel() const;

private:
    std::string debugLabel;
    Color color;
    Color darkColor;
    Color highContrastColor;
    Color darkHighContrastColor;
    Color elevatedColor;
    Color darkElevatedColor;
    Color highContrastElevatedColor;
    Color darkHighContrastElevatedColor;
};

#endif // CUPERTINO_DYNAMIC_COLOR_H