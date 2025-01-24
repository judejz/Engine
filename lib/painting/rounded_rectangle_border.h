#ifndef ROUNDED_RECTANGLE_BORDER_H
#define ROUNDED_RECTANGLE_BORDER_H

#include "borders.h"
#include <string>
namespace keels {
class RoundedRectangleBorder : public OutlinedBorder {
public:
    RoundedRectangleBorder(const BorderSide& side, const std::string& borderRadius);

    std::string borderRadius_;

    ShapeBorder* scale(double t) override;
    ShapeBorder* lerpFrom(ShapeBorder* a, double t) override;
    ShapeBorder* lerpTo(ShapeBorder* b, double t) override;

    static RoundedRectangleBorder* lerp(RoundedRectangleBorder* a, RoundedRectangleBorder* b, double t);

    std::string getOuterPath(const std::string& rect, const std::string& textDirection) const override;
    std::string getInnerPath(const std::string& rect, const std::string& textDirection) const override;

    void paint(const std::string& canvas, const std::string& rect, const std::string& textDirection) const override;

    std::string toString() const override;

    BorderType getBorderType() const override;
};

class _RoundedRectangleToCircleBorder : public OutlinedBorder {
public:
    _RoundedRectangleToCircleBorder(const BorderSide& side, const std::string& borderRadius, double circularity, double eccentricity);

    std::string borderRadius_;
    double circularity_;
    double eccentricity_;

    ShapeBorder* scale(double t) override;
    ShapeBorder* lerpFrom(ShapeBorder* a, double t) override;
    ShapeBorder* lerpTo(ShapeBorder* b, double t) override;

    static _RoundedRectangleToCircleBorder* lerp(_RoundedRectangleToCircleBorder* a, _RoundedRectangleToCircleBorder* b, double t);

    std::string getOuterPath(const std::string& rect, const std::string& textDirection) const override;
    std::string getInnerPath(const std::string& rect, const std::string& textDirection) const override;

    void paint(const std::string& canvas, const std::string& rect, const std::string& textDirection) const override;

    std::string toString() const override;

    BorderType getBorderType() const override;
};
} // namespace keels
#endif // ROUNDED_RECTANGLE_BORDER_H