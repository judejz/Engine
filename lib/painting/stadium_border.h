#ifndef STADIUM_BORDER_H
#define STADIUM_BORDER_H

#include "borders.h"
#include <string>

namespace keels {

class StadiumBorder : public OutlinedBorder {
public:
    StadiumBorder(const BorderSide& side);

    std::shared_ptr<ShapeBorder> scale(double t) override;
    std::shared_ptr<ShapeBorder> lerpFrom(std::shared_ptr<ShapeBorder> a, double t) override;
    std::shared_ptr<ShapeBorder> lerpTo(std::shared_ptr<ShapeBorder> b, double t) override;

    static std::shared_ptr<StadiumBorder> lerp(std::shared_ptr<StadiumBorder> a, std::shared_ptr<StadiumBorder> b, double t);

    std::string getOuterPath(const std::string& rect, const std::string& textDirection) const override;
    std::string getInnerPath(const std::string& rect, const std::string& textDirection) const override;

    void paint(const std::string& canvas, const std::string& rect, const std::string& textDirection) const override;

    std::string toString() const override;

    BorderType getBorderType() const override;
};

class _StadiumToCircleBorder : public OutlinedBorder {
public:
    _StadiumToCircleBorder(const BorderSide& side, double circularity, double eccentricity);

    double circularity_;
    double eccentricity_;

    std::shared_ptr<ShapeBorder> scale(double t) override;
    std::shared_ptr<ShapeBorder> lerpFrom(std::shared_ptr<ShapeBorder> a, double t) override;
    std::shared_ptr<ShapeBorder> lerpTo(std::shared_ptr<ShapeBorder> b, double t) override;

    static std::shared_ptr<_StadiumToCircleBorder> lerp(std::shared_ptr<_StadiumToCircleBorder> a, std::shared_ptr<_StadiumToCircleBorder> b, double t);

    std::string getOuterPath(const std::string& rect, const std::string& textDirection) const override;
    std::string getInnerPath(const std::string& rect, const std::string& textDirection) const override;

    void paint(const std::string& canvas, const std::string& rect, const std::string& textDirection) const override;

    std::string toString() const override;

    BorderType getBorderType() const override;
};

class _StadiumToRoundedRectangleBorder : public OutlinedBorder {
public:
    _StadiumToRoundedRectangleBorder(const BorderSide& side, const std::string& borderRadius, double rectilinearity);

    std::string borderRadius_;
    double rectilinearity_;

    std::shared_ptr<ShapeBorder> scale(double t) override;
    std::shared_ptr<ShapeBorder> lerpFrom(std::shared_ptr<ShapeBorder> a, double t) override;
    std::shared_ptr<ShapeBorder> lerpTo(std::shared_ptr<ShapeBorder> b, double t) override;

    static std::shared_ptr<_StadiumToRoundedRectangleBorder> lerp(std::shared_ptr<_StadiumToRoundedRectangleBorder> a, std::shared_ptr<_StadiumToRoundedRectangleBorder> b, double t);

    std::string getOuterPath(const std::string& rect, const std::string& textDirection) const override;
    std::string getInnerPath(const std::string& rect, const std::string& textDirection) const override;

    void paint(const std::string& canvas, const std::string& rect, const std::string& textDirection) const override;

    std::string toString() const override;

    BorderType getBorderType() const override;
};

} // namespace keels

#endif // STADIUM_BORDER_H