#ifndef CONTINUOUS_RECTANGLE_BORDER_H
#define CONTINUOUS_RECTANGLE_BORDER_H

#include "borders.h"
#include "border_radius.h"
#include <memory>
#include <string>

namespace keels {

class ContinuousRectangleBorder : public OutlinedBorder {
public:
    ContinuousRectangleBorder(const BorderSide& side = BorderSide::none,
                              const BorderRadius& borderRadius = BorderRadius::zero);

    const BorderRadius& borderRadius() const { return borderRadius_; }

    std::shared_ptr<EdgeInsetsGeometry> getDimensions() const override;

    std::shared_ptr<ShapeBorder> scale(double t) override;
    std::shared_ptr<ShapeBorder> lerpFrom(std::shared_ptr<ShapeBorder> a, double t) override;
    std::shared_ptr<ShapeBorder> lerpTo(std::shared_ptr<ShapeBorder> b, double t) override;

    std::shared_ptr<OutlinedBorder> copyWith(const BorderSide& side) override;
    std::shared_ptr<OutlinedBorder> copyWith(std::optional<BorderSide> side, std::optional<BorderRadius> radius);

    fml::RefPtr<Path> getInnerPath(const Rect& rect,
                                   const std::optional<TextDirection>& textDirection = std::nullopt) const override;
    fml::RefPtr<Path> getOuterPath(const Rect& rect,
                                   const std::optional<TextDirection>& textDirection = std::nullopt) const override;

    void paint(flutter::Canvas& canvas, const Rect& rect,
               const std::optional<TextDirection>& textDirection = std::nullopt) const override;

    BorderType getBorderType() const override { return BorderType::ContinuousRectangleBorder; }

    bool operator==(const ShapeBorder& other) const override;
    bool operator!=(const ShapeBorder& other) const override { return !(*this == other); }
    size_t getHashCode() const override;
    std::string toString() const override;

private:
    BorderRadius borderRadius_;

    fml::RefPtr<Path> getPath(const RRect& rrect) const;
    double clampToShortest(const RRect& rrect, double value) const;
};

} // namespace keels

#endif // CONTINUOUS_RECTANGLE_BORDER_H
