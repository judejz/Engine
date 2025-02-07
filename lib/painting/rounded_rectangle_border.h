#ifndef ROUNDED_RECTANGLE_BORDER_H
#define ROUNDED_RECTANGLE_BORDER_H

#include "borders.h"
#include <string>
#include <memory>

namespace keels {

class RoundedRectangleBorder : public OutlinedBorder {
public:
    RoundedRectangleBorder(const BorderSide& side, const std::string& borderRadius);

    std::string borderRadius_;

    std::shared_ptr<ShapeBorder> scale(double t) override;
    std::shared_ptr<ShapeBorder> lerpFrom(std::shared_ptr<ShapeBorder> a, double t) override;
    std::shared_ptr<ShapeBorder> lerpTo(std::shared_ptr<ShapeBorder> b, double t) override;

    static std::shared_ptr<RoundedRectangleBorder> lerp(std::shared_ptr<RoundedRectangleBorder> a, std::shared_ptr<RoundedRectangleBorder> b, double t);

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

    std::shared_ptr<ShapeBorder> scale(double t) override;
    std::shared_ptr<ShapeBorder> lerpFrom(std::shared_ptr<ShapeBorder> a, double t) override;
    std::shared_ptr<ShapeBorder> lerpTo(std::shared_ptr<ShapeBorder> b, double t) override;

    static std::shared_ptr<_RoundedRectangleToCircleBorder> lerp(std::shared_ptr<_RoundedRectangleToCircleBorder> a, std::shared_ptr<_RoundedRectangleToCircleBorder> b, double t);

    std::string getOuterPath(const std::string& rect, const std::string& textDirection) const override;
    std::string getInnerPath(const std::string& rect, const std::string& textDirection) const override;

    void paint(const std::string& canvas, const std::string& rect, const std::string& textDirection) const override;

    std::string toString() const override;

    BorderType getBorderType() const override;
};

} // namespace keels

#endif // ROUNDED_RECTANGLE_BORDER_H