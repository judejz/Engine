#include "border_radius.h"

namespace keels {
BorderRadius BorderRadius::zero = BorderRadius(Radius::zero);
BorderRadius::BorderRadius(const Radius& radius)
    : topLeft_(radius), topRight_(radius), bottomLeft_(radius), bottomRight_(radius) {}

BorderRadius::BorderRadius(const Radius& topLeft, const Radius& topRight, const Radius& bottomLeft, const Radius& bottomRight)
    : topLeft_(topLeft), topRight_(topRight), bottomLeft_(bottomLeft), bottomRight_(bottomRight) {}

Radius BorderRadius::topLeft() const { return topLeft_; }
Radius BorderRadius::topRight() const { return topRight_; }
Radius BorderRadius::bottomLeft() const { return bottomLeft_; }
Radius BorderRadius::bottomRight() const { return bottomRight_; }
Radius BorderRadius::topStart() const { return Radius(); }
Radius BorderRadius::topEnd() const { return Radius(); }
Radius BorderRadius::bottomStart() const { return Radius(); }
Radius BorderRadius::bottomEnd() const { return Radius(); }

std::shared_ptr<BorderRadiusGeometry> BorderRadius::subtract(const BorderRadiusGeometry& other) const {
    if (other.getType() == BorderRadiusType::BorderRadius) {
        return std::make_shared<BorderRadius>(topLeft_ - other.topLeft(), topRight_ - other.topRight(),
                                bottomLeft_ - other.bottomLeft(), bottomRight_ - other.bottomRight());
    }
    return std::make_shared<_MixedBorderRadius>(topLeft_ - other.topLeft(), topRight_ - other.topRight(),
                                  bottomLeft_ - other.bottomLeft(), bottomRight_ - other.bottomRight(),
                                  Radius() - other.topStart(), Radius() - other.topEnd(),
                                  Radius() - other.bottomStart(), Radius() - other.bottomEnd());
}

std::shared_ptr<BorderRadiusGeometry> BorderRadius::add(const BorderRadiusGeometry& other) const {
    if (other.getType() == BorderRadiusType::BorderRadius) {
        return std::make_shared<BorderRadius>(topLeft_ + other.topLeft(), topRight_ + other.topRight(),
                                bottomLeft_ + other.bottomLeft(), bottomRight_ + other.bottomRight());
        }
    return std::make_shared<_MixedBorderRadius>(topLeft_ + other.topLeft(), topRight_ + other.topRight(),
                                  bottomLeft_ + other.bottomLeft(), bottomRight_ + other.bottomRight(),
                                  Radius() + other.topStart(), Radius() + other.topEnd(),
                                  Radius() + other.bottomStart(), Radius() + other.bottomEnd());
}

std::shared_ptr<BorderRadiusGeometry> BorderRadius::operator-() const {
    return std::make_shared<BorderRadius>(-topLeft_, -topRight_, -bottomLeft_, -bottomRight_);
}

std::shared_ptr<BorderRadiusGeometry> BorderRadius::operator*(double factor) const {
    return std::make_shared<BorderRadius>(topLeft_ * factor, topRight_ * factor, bottomLeft_ * factor, bottomRight_ * factor);
}

std::shared_ptr<BorderRadiusGeometry> BorderRadius::operator/(double factor) const {
    return std::make_shared<BorderRadius>(topLeft_ / factor, topRight_ / factor, bottomLeft_ / factor, bottomRight_ / factor);
}

std::shared_ptr<BorderRadiusGeometry> BorderRadius::floorDiv(double factor) const {
    return std::make_shared<BorderRadius>(Radius(std::floor(topLeft_.x / factor), std::floor(topLeft_.y / factor)),
                           Radius(std::floor(topRight_.x / factor), std::floor(topRight_.y / factor)),
                           Radius(std::floor(bottomLeft_.x / factor), std::floor(bottomLeft_.y / factor)),
                           Radius(std::floor(bottomRight_.x / factor), std::floor(bottomRight_.y / factor)));
}

std::shared_ptr<BorderRadiusGeometry> BorderRadius::operator%(double factor) const {
    return std::make_shared<BorderRadius>(topLeft_ % factor, topRight_ % factor, bottomLeft_ % factor, bottomRight_ % factor);
}

std::string BorderRadius::toString() const {
    return "BorderRadius(" + topLeft_.toString() + ", " + topRight_.toString() +
           ", " + bottomLeft_.toString() + ", " + bottomRight_.toString() + ")";
}

bool BorderRadius::operator==(const BorderRadiusGeometry& other) const {
    return topLeft_ == other.topLeft() && topRight_ == other.topRight() &&
           bottomLeft_ == other.bottomLeft() && bottomRight_ == other.bottomRight() && getType() == other.getType();
}

bool BorderRadius::operator!=(const BorderRadiusGeometry& other) const {
    return !(*this == other);
}

int BorderRadius::hashCode() const {
    return std::hash<Radius>()(topLeft_) ^ std::hash<Radius>()(topRight_) ^
           std::hash<Radius>()(bottomLeft_) ^ std::hash<Radius>()(bottomRight_);
}

std::shared_ptr<BorderRadius> BorderRadius::resolve(TextDirection direction) const {
    return std::make_shared<BorderRadius>(*this);
}

RRect BorderRadius::toRRect(const Rect& rect) const {
    return RRect::fromRectAndCorners(
        rect,
        topLeft_.clamp(Radius::zero, Radius(1e10)),
        topRight_.clamp(Radius::zero, Radius(1e10)),
        bottomLeft_.clamp(Radius::zero, Radius(1e10)),
        bottomRight_.clamp(Radius::zero, Radius(1e10))
    );
}

BorderRadius BorderRadius::copyWith(const Radius& topLeft, const Radius& topRight, const Radius& bottomLeft, const Radius& bottomRight) const {
    return BorderRadius(topLeft, topRight, bottomLeft, bottomRight);
}

BorderRadius BorderRadius::circular(double radius) {
    return BorderRadius(Radius(radius));
}

BorderRadius BorderRadiusDirectional::circular(double radius) {
    return BorderRadius(Radius(radius));
}

BorderRadiusDirectional::BorderRadiusDirectional(const Radius& radius)
    : topStart_(radius), topEnd_(radius), bottomStart_(radius), bottomEnd_(radius) {}

BorderRadiusDirectional::BorderRadiusDirectional(const Radius& topStart, const Radius& topEnd, const Radius& bottomStart, const Radius& bottomEnd)
    : topStart_(topStart), topEnd_(topEnd), bottomStart_(bottomStart), bottomEnd_(bottomEnd) {}

Radius BorderRadiusDirectional::topLeft() const { return Radius(); }
Radius BorderRadiusDirectional::topRight() const { return Radius(); }
Radius BorderRadiusDirectional::bottomLeft() const { return Radius(); }
Radius BorderRadiusDirectional::bottomRight() const { return Radius(); }
Radius BorderRadiusDirectional::topStart() const { return topStart_; }
Radius BorderRadiusDirectional::topEnd() const { return topEnd_; }
Radius BorderRadiusDirectional::bottomStart() const { return bottomStart_; }
Radius BorderRadiusDirectional::bottomEnd() const { return bottomEnd_; }

std::shared_ptr<BorderRadiusGeometry> BorderRadiusDirectional::subtract(const BorderRadiusGeometry& other) const {
    if (BorderRadiusType::BorderRadiusDirectional == other.getType()) {
        return std::make_shared<BorderRadiusDirectional>(topStart_ - other.topStart(), topEnd_ - other.topEnd(),
                                          bottomStart_ - other.bottomStart(), bottomEnd_ - other.bottomEnd());
    }
    return std::make_shared<_MixedBorderRadius>(Radius() - other.topLeft(), Radius() - other.topRight(),
                                  Radius() - other.bottomLeft(), Radius() - other.bottomRight(),
                                  topStart_ - other.topStart(), topEnd_ - other.topEnd(),
                                  bottomStart_ - other.bottomStart(), bottomEnd_ - other.bottomEnd());
}

std::shared_ptr<BorderRadiusGeometry> BorderRadiusDirectional::add(const BorderRadiusGeometry& other) const {
    if (BorderRadiusType::BorderRadiusDirectional == other.getType()) {
        return std::make_shared<BorderRadiusDirectional>(topStart_ + other.topStart(), topEnd_ + other.topEnd(),
                                          bottomStart_ + other.bottomStart(), bottomEnd_ + other.bottomEnd());
    }
    return std::make_shared<_MixedBorderRadius>(Radius() + other.topLeft(), Radius() + other.topRight(),
                                  Radius() + other.bottomLeft(), Radius() + other.bottomRight(),
                                  topStart_ + other.topStart(), topEnd_ + other.topEnd(),
                                  bottomStart_ + other.bottomStart(), bottomEnd_ + other.bottomEnd());
}

std::shared_ptr<BorderRadiusGeometry> BorderRadiusDirectional::operator-() const {
    return std::make_shared<BorderRadiusDirectional>(-topStart_, -topEnd_, -bottomStart_, -bottomEnd_);
}

std::shared_ptr<BorderRadiusGeometry> BorderRadiusDirectional::operator*(double factor) const {
    return std::make_shared<BorderRadiusDirectional>(topStart_ * factor, topEnd_ * factor, bottomStart_ * factor, bottomEnd_ * factor);
}

std::shared_ptr<BorderRadiusGeometry> BorderRadiusDirectional::operator/(double factor) const {
    return std::make_shared<BorderRadiusDirectional>(topStart_ / factor, topEnd_ / factor, bottomStart_ / factor, bottomEnd_ / factor);
}

std::shared_ptr<BorderRadiusGeometry> BorderRadiusDirectional::floorDiv(double factor) const {
    return std::make_shared<BorderRadiusDirectional>(Radius(std::floor(topStart_.x / factor), std::floor(topStart_.y / factor)),
                                      Radius(std::floor(topEnd_.x / factor), std::floor(topEnd_.y / factor)),
                                      Radius(std::floor(bottomStart_.x / factor), std::floor(bottomStart_.y / factor)),
                                      Radius(std::floor(bottomEnd_.x / factor), std::floor(bottomEnd_.y / factor)));
}

std::shared_ptr<BorderRadiusGeometry> BorderRadiusDirectional::operator%(double factor) const {
    return std::make_shared<BorderRadiusDirectional>(topStart_ % factor, topEnd_ % factor, bottomStart_ % factor, bottomEnd_ % factor);
}

std::string BorderRadiusDirectional::toString() const {
    return "BorderRadiusDirectional(" + topStart_.toString() + ", " + topEnd_.toString() +
           ", " + bottomStart_.toString() + ", " + bottomEnd_.toString() + ")";
}

bool BorderRadiusDirectional::operator==(const BorderRadiusGeometry& other) const {
    return topStart_ == other.topStart() && topEnd_ == other.topEnd() &&
           bottomStart_ == other.bottomStart() && bottomEnd_ == other.bottomEnd() && getType() == other.getType();
}

bool BorderRadiusDirectional::operator!=(const BorderRadiusGeometry& other) const {
    return !(*this == other);
}

int BorderRadiusDirectional::hashCode() const {
    return std::hash<Radius>()(topStart_) ^ std::hash<Radius>()(topEnd_) ^
           std::hash<Radius>()(bottomStart_) ^ std::hash<Radius>()(bottomEnd_);
}

std::shared_ptr<BorderRadius> BorderRadiusDirectional::resolve(TextDirection direction) const {
    if (direction == TextDirection::RTL) {
        return std::make_shared<BorderRadius>(topEnd_, topStart_, bottomEnd_, bottomStart_);
    } else {
        return std::make_shared<BorderRadius>(topStart_, topEnd_, bottomStart_, bottomEnd_);
    }
}

std::shared_ptr<BorderRadiusGeometry> BorderRadiusGeometry::lerp(std::shared_ptr<BorderRadiusGeometry> a,
                                                                 std::shared_ptr<BorderRadiusGeometry> b,
                                                                 double t) {
    if (!a && !b) {
        return nullptr;
    }
    if (!a) {
        return b->operator*(t);
    }
    if (!b) {
        return a->operator*(1.0 - t);
    }
    if (a == b) {
        return a;
    }
    return a->add(*b->subtract(*a)->operator*(t));
}


_MixedBorderRadius::_MixedBorderRadius(
    const Radius& topLeft,
    const Radius& topRight,
    const Radius& bottomLeft,
    const Radius& bottomRight,
    const Radius& topStart,
    const Radius& topEnd,
    const Radius& bottomStart,
    const Radius& bottomEnd
) : topLeft_(topLeft), topRight_(topRight), bottomLeft_(bottomLeft), bottomRight_(bottomRight),
    topStart_(topStart), topEnd_(topEnd), bottomStart_(bottomStart), bottomEnd_(bottomEnd) {}

Radius _MixedBorderRadius::topLeft() const { return topLeft_; }
Radius _MixedBorderRadius::topRight() const { return topRight_; }
Radius _MixedBorderRadius::bottomLeft() const { return bottomLeft_; }
Radius _MixedBorderRadius::bottomRight() const { return bottomRight_; }
Radius _MixedBorderRadius::topStart() const { return topStart_; }
Radius _MixedBorderRadius::topEnd() const { return topEnd_; }
Radius _MixedBorderRadius::bottomStart() const { return bottomStart_; }
Radius _MixedBorderRadius::bottomEnd() const { return bottomEnd_; }

std::shared_ptr<BorderRadiusGeometry> _MixedBorderRadius::subtract(const BorderRadiusGeometry& other) const {
    return std::make_shared<_MixedBorderRadius>(
        topLeft_ - other.topLeft(),
        topRight_ - other.topRight(),
        bottomLeft_ - other.bottomLeft(),
        bottomRight_ - other.bottomRight(),
        topStart_ - other.topStart(),
        topEnd_ - other.topEnd(),
        bottomStart_ - other.bottomStart(),
        bottomEnd_ - other.bottomEnd()
    );
}

std::shared_ptr<BorderRadiusGeometry> _MixedBorderRadius::add(const BorderRadiusGeometry& other) const {
    return std::make_shared<_MixedBorderRadius>(
        topLeft_ + other.topLeft(),
        topRight_ + other.topRight(),
        bottomLeft_ + other.bottomLeft(),
        bottomRight_ + other.bottomRight(),
        topStart_ + other.topStart(),
        topEnd_ + other.topEnd(),
        bottomStart_ + other.bottomStart(),
        bottomEnd_ + other.bottomEnd()
    );
}

std::shared_ptr<BorderRadiusGeometry> _MixedBorderRadius::operator-() const {
    return std::make_shared<_MixedBorderRadius>(
        -topLeft_,
        -topRight_,
        -bottomLeft_,
        -bottomRight_,
        -topStart_,
        -topEnd_,
        -bottomStart_,
        -bottomEnd_
    );
}

std::shared_ptr<BorderRadiusGeometry> _MixedBorderRadius::operator*(double factor) const {
    return std::make_shared<_MixedBorderRadius>(
        topLeft_ * factor,
        topRight_ * factor,
        bottomLeft_ * factor,
        bottomRight_ * factor,
        topStart_ * factor,
        topEnd_ * factor,
        bottomStart_ * factor,
        bottomEnd_ * factor
    );
}

std::shared_ptr<BorderRadiusGeometry> _MixedBorderRadius::operator/(double factor) const {
    return std::make_shared<_MixedBorderRadius>(
        topLeft_ / factor,
        topRight_ / factor,
        bottomLeft_ / factor,
        bottomRight_ / factor,
        topStart_ / factor,
        topEnd_ / factor,
        bottomStart_ / factor,
        bottomEnd_ / factor
    );
}

std::shared_ptr<BorderRadiusGeometry> _MixedBorderRadius::floorDiv(double factor) const {
    return std::make_shared<_MixedBorderRadius>(
        Radius(std::floor(topLeft_.x / factor), std::floor(topLeft_.y / factor)),
        Radius(std::floor(topRight_.x / factor), std::floor(topRight_.y / factor)),
        Radius(std::floor(bottomLeft_.x / factor), std::floor(bottomLeft_.y / factor)),
        Radius(std::floor(bottomRight_.x / factor), std::floor(bottomRight_.y / factor)),
        Radius(std::floor(topStart_.x / factor), std::floor(topStart_.y / factor)),
        Radius(std::floor(topEnd_.x / factor), std::floor(topEnd_.y / factor)),
        Radius(std::floor(bottomStart_.x / factor), std::floor(bottomStart_.y / factor)),
        Radius(std::floor(bottomEnd_.x / factor), std::floor(bottomEnd_.y / factor))
    );
}

std::shared_ptr<BorderRadiusGeometry> _MixedBorderRadius::operator%(double factor) const {
    return std::make_shared<_MixedBorderRadius>(
        topLeft_ % factor,
        topRight_ % factor,
        bottomLeft_ % factor,
        bottomRight_ % factor,
        topStart_ % factor,
        topEnd_ % factor,
        bottomStart_ % factor,
        bottomEnd_ % factor
    );
}

std::string _MixedBorderRadius::toString() const {
    return "_MixedBorderRadius(" + topLeft_.toString() + ", " + topRight_.toString() + ", " +
           bottomLeft_.toString() + ", " + bottomRight_.toString() + ", " +
           topStart_.toString() + ", " + topEnd_.toString() + ", " +
           bottomStart_.toString() + ", " + bottomEnd_.toString() + ")";
}

bool _MixedBorderRadius::operator==(const BorderRadiusGeometry& other) const {
    return topLeft_ == other.topLeft() && topRight_ == other.topRight() &&
           bottomLeft_ == other.bottomLeft() && bottomRight_ == other.bottomRight() &&
           topStart_ == other.topStart() && topEnd_ == other.topEnd() &&
           bottomStart_ == other.bottomStart() && bottomEnd_ == other.bottomEnd() && getType() == other.getType();
}

bool _MixedBorderRadius::operator!=(const BorderRadiusGeometry& other) const {
    return !(*this == other);
}

int _MixedBorderRadius::hashCode() const {
    return std::hash<Radius>()(topLeft_) ^ std::hash<Radius>()(topRight_) ^
           std::hash<Radius>()(bottomLeft_) ^ std::hash<Radius>()(bottomRight_) ^
           std::hash<Radius>()(topStart_) ^ std::hash<Radius>()(topEnd_) ^
           std::hash<Radius>()(bottomStart_) ^ std::hash<Radius>()(bottomEnd_);
}

std::shared_ptr<BorderRadius> _MixedBorderRadius::resolve(TextDirection direction) const {
    switch (direction) {
        case TextDirection::UNSET:
            // [TODO] unreachable
        case TextDirection::RTL:
            return std::make_shared<BorderRadius>(
                topLeft_ + topEnd_,
                topRight_ + topStart_,
                bottomLeft_ + bottomEnd_,
                bottomRight_ + bottomStart_
            );
        case TextDirection::LTR:
            return std::make_shared<BorderRadius>(
                topLeft_ + topStart_,
                topRight_ + topEnd_,
                bottomLeft_ + bottomStart_,
                bottomRight_ + bottomEnd_
            );
    }
}

BorderRadiusType BorderRadius::getType() const {
    return BorderRadiusType::BorderRadius;
}

BorderRadiusType BorderRadiusDirectional::getType() const {
    return BorderRadiusType::BorderRadiusDirectional;
}

BorderRadiusType _MixedBorderRadius::getType() const {
    return BorderRadiusType::MixedBorderRadius;
}

}  // namespace keels