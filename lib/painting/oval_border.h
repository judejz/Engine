#ifndef OVAL_BORDER_H
#define OVAL_BORDER_H

#include "circle_border.h"
#include <memory>
#include <string>

namespace keels {

class OvalBorder : public CircleBorder {
public:
    OvalBorder(const BorderSide& side = BorderSide::none, double eccentricity = 1.0);

    std::shared_ptr<ShapeBorder> scale(double t) override;
    std::shared_ptr<ShapeBorder> lerpFrom(std::shared_ptr<ShapeBorder> a, double t) override;
    std::shared_ptr<ShapeBorder> lerpTo(std::shared_ptr<ShapeBorder> b, double t) override;

    std::shared_ptr<OutlinedBorder> copyWith(const BorderSide& side) override;

    BorderType getBorderType() const override { return BorderType::Oval; }

    bool operator==(const ShapeBorder& other) const override;
    bool operator!=(const ShapeBorder& other) const override { return !(*this == other); }
    std::string toString() const override;
};

} // namespace keels

#endif // OVAL_BORDER_H
