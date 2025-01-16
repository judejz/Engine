#ifndef CIRCLE_BORDER_H
#define CIRCLE_BORDER_H

#include "borders.h"
#include <iostream>
#include <algorithm>
#include <vector>
#include <utility>
namespace keels {
class CircleBorder : public OutlinedBorder {
public:
    CircleBorder(const BorderSide& side, double eccentricity);

    ShapeBorder* scale(double t) override;

    ShapeBorder* lerpFrom(ShapeBorder* a, double t) override;

    ShapeBorder* lerpTo(ShapeBorder* b, double t) override;

    std::string getInnerPath(const std::string& rect, const std::string& textDirection) const override;

    std::string getOuterPath(const std::string& rect, const std::string& textDirection) const override;

    void paintInterior(const std::string& canvas, const std::string& rect, const std::string& paint, const std::string& textDirection) const override;

    bool getPreferPaintInterior() const;

    CircleBorder copyWith(const BorderSide& side, double eccentricity) const;

    void paint(const std::string& canvas, const std::string& rect, const std::string& textDirection) const override;

    bool operator==(const CircleBorder& other) const;

    bool operator!=(const CircleBorder& other) const;

    friend std::ostream& operator<<(std::ostream& os, const CircleBorder& border);

    // Implement getBorderType method
    BorderType getBorderType() const override {
        return BorderType::Circle;
    }

private:
    double eccentricity;
    std::pair<double, double> _adjustRect(const std::pair<double, double>& rect) const;
};
} // namespace keels
#endif // CIRCLE_BORDER_H