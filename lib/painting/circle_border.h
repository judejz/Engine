#ifndef CIRCLE_BORDER_H
#define CIRCLE_BORDER_H

#include <iostream>
#include <algorithm>
#include <vector>
#include <utility>
#include <string>
#include "flutter/lib/base/geometry.h"
#include "alignment.h"
#include "borders.h"

namespace keels {
class CircleBorder : public OutlinedBorder {
public:
    CircleBorder(const BorderSide& side, double eccentricity);

    ShapeBorder* scale(double t) override;

    ShapeBorder* lerpFrom(ShapeBorder* a, double t) override;

    ShapeBorder* lerpTo(ShapeBorder* b, double t) override;

    // Rect getInnerPath(const Rect& rect, const TextDirection& textDirection) const override;

    // Rect getOuterPath(const Rect& rect, const TextDirection& textDirection) const override;

    std::string getOuterPath(const std::string& rect, const std::string& textDirection) const override;
    std::string getInnerPath(const std::string& rect, const std::string& textDirection) const override;

    void paintInterior(const std::string& canvas, const Rect& rect, const std::string& paint, const TextDirection& textDirection) const override;

    bool getPreferPaintInterior() const;

    CircleBorder copyWith(const BorderSide& side, double eccentricity) const;

    void paint(const std::string& canvas, const Rect& rect, const TextDirection& textDirection) const override;

    bool operator==(const CircleBorder& other) const;

    bool operator!=(const CircleBorder& other) const;

    friend std::ostream& operator<<(std::ostream& os, const CircleBorder& border);

    // Implement getBorderType method
    BorderType getBorderType() const override {
        return BorderType::Circle;
    }

private:
    double eccentricity;
    Rect _adjustRect(const Rect& rect) const;
};
} // namespace keels
#endif // CIRCLE_BORDER_H