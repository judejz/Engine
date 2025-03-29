#ifndef CIRCLE_BORDER_H
#define CIRCLE_BORDER_H

#include "borders.h"
#include "flutter/lib/base/lerp.h"
#include <memory>
#include <string>

namespace keels {

class CircleBorder : public OutlinedBorder {
public:
    CircleBorder(const BorderSide& side = BorderSide::none, double eccentricity = 0.0);

    double eccentricity() const { return eccentricity_; }

    std::shared_ptr<ShapeBorder> scale(double t) override;
    std::shared_ptr<ShapeBorder> lerpFrom(std::shared_ptr<ShapeBorder> a, double t) override;
    std::shared_ptr<ShapeBorder> lerpTo(std::shared_ptr<ShapeBorder> b, double t) override;

    std::shared_ptr<OutlinedBorder> copyWith(const BorderSide& side) override;
    std::shared_ptr<OutlinedBorder> copyWith(std::optional<BorderSide> side, std::optional<double> eccentricity);

    fml::RefPtr<Path> getInnerPath(const Rect& rect,
                                   const std::optional<TextDirection>& textDirection = std::nullopt) const override;
    fml::RefPtr<Path> getOuterPath(const Rect& rect,
                                   const std::optional<TextDirection>& textDirection = std::nullopt) const override;

    void paintInterior(flutter::Canvas& canvas, const Rect& rect, const Paint& paint,
                       const std::optional<TextDirection>& textDirection = std::nullopt) const override;
    bool preferPaintInterior() const override { return true; }

    void paint(flutter::Canvas& canvas, const Rect& rect,
               const std::optional<TextDirection>& textDirection = std::nullopt) const override;

    BorderType getBorderType() const override { return BorderType::Circle; }

    bool operator==(const ShapeBorder& other) const override;
    bool operator!=(const ShapeBorder& other) const override { return !(*this == other); }
    size_t getHashCode() const override;
    std::string toString() const override;

private:
    double eccentricity_;

    Rect adjustRect(const Rect& rect) const;
};

} // namespace keels

#endif // CIRCLE_BORDER_H
