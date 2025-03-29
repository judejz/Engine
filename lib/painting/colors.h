#ifndef COLORS_H
#define COLORS_H

#include <iostream>
#include <map>
#include <cmath>
#include <cassert>
#include <algorithm>
#include "flutter/lib/base/clamp.h"
#include "flutter/lib/ui/painting.h"
#include "flutter/lib/foundation/diagnostics.h"
namespace keels {
class HSVColor {
public:
    HSVColor(double alpha, double hue, double saturation, double value)
        : alpha(alpha), hue(hue), saturation(saturation), value(value) {}

    static HSVColor fromColor(const Color& color);
    Color toColor() const;

    HSVColor withAlpha(double newAlpha) const {
        return HSVColor(newAlpha, hue, saturation, value);
    }

    HSVColor withHue(double newHue) const {
        return HSVColor(alpha, newHue, saturation, value);
    }

    HSVColor withSaturation(double newSaturation) const {
        return HSVColor(alpha, hue, newSaturation, value);
    }

    HSVColor withValue(double newValue) const {
        return HSVColor(alpha, hue, saturation, newValue);
    }

    static std::optional<HSVColor> lerp(const HSVColor* a, const HSVColor* b, double t);

    bool operator==(const HSVColor& other) const;

    double alpha;
    double hue;
    double saturation;
    double value;
};

class HSLColor {
public:
    HSLColor(double alpha, double hue, double saturation, double lightness)
        : alpha(alpha), hue(hue), saturation(saturation), lightness(lightness) {}

    static HSLColor fromColor(const Color& color);
    Color toColor() const;

    HSLColor withAlpha(double newAlpha) const {
        return HSLColor(newAlpha, hue, saturation, lightness);
    }

    HSLColor withHue(double newHue) const {
        return HSLColor(alpha, newHue, saturation, lightness);
    }

    HSLColor withSaturation(double newSaturation) const {
        return HSLColor(alpha, hue, newSaturation, lightness);
    }

    HSLColor withLightness(double newLightness) const {
        return HSLColor(alpha, hue, saturation, newLightness);
    }

    static std::optional<HSLColor> lerp(const HSLColor* a, const HSLColor* b, double t);

    bool operator==(const HSLColor& other) const;

    double alpha;
    double hue;
    double saturation;
    double lightness;
};

template <typename T>
class ColorSwatch {
public:
    ColorSwatch(const Color& primary, const std::unordered_map<T, Color>& swatch)
        : primary(primary), swatch(swatch) {}

    const Color* operator[](T index) const {
        auto it = swatch.find(index);
        return it != swatch.end() ? &it->second : nullptr;
    }

    bool operator==(const ColorSwatch& other) const {
        // return primary == other.primary && swatch == other.swatch;
        if (primary != other.primary) {
            return false;
        }
        if (swatch.size() != other.swatch.size()) {
            return false;
        }
        for (const auto& pair : swatch) {
            auto it = other.swatch.find(pair.first);
            if (it == other.swatch.end() || pair.second != it->second) {
                return false;
            }
        }
        return true;
    }

    ColorSwatch<T> withAlpha(int newAlpha) const {
        Color newPrimary = primary.withAlpha(newAlpha);
        std::unordered_map<T, Color> newSwatch;
        for (const auto& pair : swatch) {
            newSwatch[pair.first] = pair.second.withAlpha(newAlpha);
        }
        return ColorSwatch<T>(newPrimary, newSwatch);
    }


    static std::optional<ColorSwatch<T>> lerp(const ColorSwatch<T>* a, const ColorSwatch<T>* b, double t) {
        if (!a && !b) {
            return std::nullopt;
        }

        auto lerpColor = [](const Color* c1, const Color* c2, double t) -> Color {
            if(!c1 && !c2) return Color(0,0,0,0);
            if (!c1) {
                return c2->withAlpha(static_cast<int>(c2->getAlpha() * t));
            }
            if (!c2) {
                return c1->withAlpha(static_cast<int>(c1->getAlpha() * (1.0 - t)));
            }
            return Color::lerp(c1, c2, t).value();
        };

        Color newPrimary = lerpColor(a ? &a->primary : nullptr, b ? &b->primary : nullptr, t);

        std::unordered_map<T, Color> newSwatch;

            if(a){
                for (const auto& pair : a->swatch) {
                    const T& key = pair.first;
                    const Color& colorA = pair.second;
                    const Color* colorB = (b && b->swatch.count(key)) ? &b->swatch.at(key) : nullptr;
                    newSwatch[key] = lerpColor(&colorA, colorB, t);
                }
            }
            if(b){
            for(const auto& pair : b->swatch){
                const T& key = pair.first;
                    if(!a || a->swatch.find(key) == a->swatch.end()){
                        newSwatch[key] = lerpColor(nullptr, &pair.second, t);
                    }
            }
            }


        return ColorSwatch<T>(newPrimary, newSwatch);
}

    Color primary;
    std::unordered_map<T, Color> swatch;
};

class ColorProperty : public DiagnosticsProperty<Color> {
 public:
  /// Create a diagnostics property for [Color].
  ColorProperty(const std::string& name,
                const Color& value,
                bool showName = false,
                std::optional<Color> defaultValue = std::nullopt,
                DiagnosticsTreeStyle style = DiagnosticsTreeStyle::SINGLE_LINE,
                DiagnosticLevel level = DiagnosticLevel::INFO);

  ~ColorProperty() override = default;

  std::map<std::string, std::optional<std::any>> toJsonMap(
    const std::shared_ptr<DiagnosticsSerializationDelegate>& delegate) override;

 private:
  Color value;
};

} // namespace keels
#endif // COLORS_H