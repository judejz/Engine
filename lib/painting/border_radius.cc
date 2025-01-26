#include "border_radius.h"

namespace keels {
Radius Radius::operator+(const Radius& other) const {
    return Radius(x_ + other.x_, y_ + other.y_);
}

Radius Radius::operator-(const Radius& other) const {
    return Radius(x_ - other.x_, y_ - other.y_);
}

Radius Radius::operator-() const {
    return Radius(-x_, -y_);
}

Radius Radius::operator*(double factor) const {
    return Radius(x_ * factor, y_ * factor);
}

Radius Radius::operator/(double factor) const {
    return Radius(x_ / factor, y_ / factor);
}

Radius Radius::operator%(double factor) const {
    return Radius(std::fmod(x_, factor), std::fmod(y_, factor));
}

bool Radius::operator==(const Radius& other) const {
    return x_ == other.x_ && y_ == other.y_;
}

bool Radius::operator!=(const Radius& other) const {
    return !(*this == other);
}

std::string Radius::toString() const {
    return "Radius(" + std::to_string(x_) + ", " + std::to_string(y_) + ")";
}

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

BorderRadiusGeometry* BorderRadius::subtract(const BorderRadiusGeometry& other) const {
    if (other.getType() == BorderRadiusType::BorderRadius) {
        return new BorderRadius(topLeft_ - other.topLeft(), topRight_ - other.topRight(),
                                bottomLeft_ - other.bottomLeft(), bottomRight_ - other.bottomRight());
    }
    return new _MixedBorderRadius(topLeft_ - other.topLeft(), topRight_ - other.topRight(),
                                  bottomLeft_ - other.bottomLeft(), bottomRight_ - other.bottomRight(),
                                  Radius() - other.topStart(), Radius() - other.topEnd(),
                                  Radius() - other.bottomStart(), Radius() - other.bottomEnd());
}

BorderRadiusGeometry* BorderRadius::add(const BorderRadiusGeometry& other) const {
    if (other.getType() == BorderRadiusType::BorderRadius) {
        return new BorderRadius(topLeft_ + other.topLeft(), topRight_ + other.topRight(),
                                bottomLeft_ + other.bottomLeft(), bottomRight_ + other.bottomRight());
        }
    return new _MixedBorderRadius(topLeft_ + other.topLeft(), topRight_ + other.topRight(),
                                  bottomLeft_ + other.bottomLeft(), bottomRight_ + other.bottomRight(),
                                  Radius() + other.topStart(), Radius() + other.topEnd(),
                                  Radius() + other.bottomStart(), Radius() + other.bottomEnd());
}

BorderRadiusGeometry* BorderRadius::negate() const {
    return new BorderRadius(-topLeft_, -topRight_, -bottomLeft_, -bottomRight_);
}

BorderRadiusGeometry* BorderRadius::scale(double factor) const {
    return new BorderRadius(topLeft_ * factor, topRight_ * factor, bottomLeft_ * factor, bottomRight_ * factor);
}

BorderRadiusGeometry* BorderRadius::divide(double factor) const {
    return new BorderRadius(topLeft_ / factor, topRight_ / factor, bottomLeft_ / factor, bottomRight_ / factor);
}

BorderRadiusGeometry* BorderRadius::integerDivide(double factor) const {
    return new BorderRadius(Radius(std::floor(topLeft_.x() / factor), std::floor(topLeft_.y() / factor)),
                           Radius(std::floor(topRight_.x() / factor), std::floor(topRight_.y() / factor)),
                           Radius(std::floor(bottomLeft_.x() / factor), std::floor(bottomLeft_.y() / factor)),
                           Radius(std::floor(bottomRight_.x() / factor), std::floor(bottomRight_.y() / factor)));
}

BorderRadiusGeometry* BorderRadius::modulus(double factor) const {
    return new BorderRadius(topLeft_ % factor, topRight_ % factor, bottomLeft_ % factor, bottomRight_ % factor);
}

std::string BorderRadius::toString() const {
    return "BorderRadius(" + topLeft_.toString() + ", " + topRight_.toString() +
           ", " + bottomLeft_.toString() + ", " + bottomRight_.toString() + ")";
}

bool BorderRadius::operator==(const BorderRadiusGeometry& other) const {
    return topLeft_ == other.topLeft() && topRight_ == other.topRight() &&
           bottomLeft_ == other.bottomLeft() && bottomRight_ == other.bottomRight() && getType() == other.getType();
}

int BorderRadius::hashCode() const {
    return std::hash<Radius>()(topLeft_) ^ std::hash<Radius>()(topRight_) ^
           std::hash<Radius>()(bottomLeft_) ^ std::hash<Radius>()(bottomRight_);
}

BorderRadius* BorderRadius::resolve(TextDirection direction) const {
    return new BorderRadius(*this);
}

BorderRadius BorderRadius::copyWith(const Radius& topLeft, const Radius& topRight, const Radius& bottomLeft, const Radius& bottomRight) const {
    return BorderRadius(topLeft, topRight, bottomLeft, bottomRight);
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

BorderRadiusGeometry* BorderRadiusDirectional::subtract(const BorderRadiusGeometry& other) const {
    if (BorderRadiusType::BorderRadiusDirectional == other.getType()) {
        return new BorderRadiusDirectional(topStart_ - other.topStart(), topEnd_ - other.topEnd(),
                                          bottomStart_ - other.bottomStart(), bottomEnd_ - other.bottomEnd());
    }
    return new _MixedBorderRadius(Radius() - other.topLeft(), Radius() - other.topRight(),
                                  Radius() - other.bottomLeft(), Radius() - other.bottomRight(),
                                  topStart_ - other.topStart(), topEnd_ - other.topEnd(),
                                  bottomStart_ - other.bottomStart(), bottomEnd_ - other.bottomEnd());
}

BorderRadiusGeometry* BorderRadiusDirectional::add(const BorderRadiusGeometry& other) const {
    if (BorderRadiusType::BorderRadiusDirectional == other.getType()) {
        return new BorderRadiusDirectional(topStart_ + other.topStart(), topEnd_ + other.topEnd(),
                                          bottomStart_ + other.bottomStart(), bottomEnd_ + other.bottomEnd());
    }
    return new _MixedBorderRadius(Radius() + other.topLeft(), Radius() + other.topRight(),
                                  Radius() + other.bottomLeft(), Radius() + other.bottomRight(),
                                  topStart_ + other.topStart(), topEnd_ + other.topEnd(),
                                  bottomStart_ + other.bottomStart(), bottomEnd_ + other.bottomEnd());
}

BorderRadiusGeometry* BorderRadiusDirectional::negate() const {
    return new BorderRadiusDirectional(-topStart_, -topEnd_, -bottomStart_, -bottomEnd_);
}

BorderRadiusGeometry* BorderRadiusDirectional::scale(double factor) const {
    return new BorderRadiusDirectional(topStart_ * factor, topEnd_ * factor, bottomStart_ * factor, bottomEnd_ * factor);
}

BorderRadiusGeometry* BorderRadiusDirectional::divide(double factor) const {
    return new BorderRadiusDirectional(topStart_ / factor, topEnd_ / factor, bottomStart_ / factor, bottomEnd_ / factor);
}

BorderRadiusGeometry* BorderRadiusDirectional::integerDivide(double factor) const {
    return new BorderRadiusDirectional(Radius(std::floor(topStart_.x() / factor), std::floor(topStart_.y() / factor)),
                                      Radius(std::floor(topEnd_.x() / factor), std::floor(topEnd_.y() / factor)),
                                      Radius(std::floor(bottomStart_.x() / factor), std::floor(bottomStart_.y() / factor)),
                                      Radius(std::floor(bottomEnd_.x() / factor), std::floor(bottomEnd_.y() / factor)));
}

BorderRadiusGeometry* BorderRadiusDirectional::modulus(double factor) const {
    return new BorderRadiusDirectional(topStart_ % factor, topEnd_ % factor, bottomStart_ % factor, bottomEnd_ % factor);
}

std::string BorderRadiusDirectional::toString() const {
    return "BorderRadiusDirectional(" + topStart_.toString() + ", " + topEnd_.toString() +
           ", " + bottomStart_.toString() + ", " + bottomEnd_.toString() + ")";
}

bool BorderRadiusDirectional::operator==(const BorderRadiusGeometry& other) const {
    return topStart_ == other.topStart() && topEnd_ == other.topEnd() &&
           bottomStart_ == other.bottomStart() && bottomEnd_ == other.bottomEnd() && getType() == other.getType();
}

int BorderRadiusDirectional::hashCode() const {
    return std::hash<Radius>()(topStart_) ^ std::hash<Radius>()(topEnd_) ^
           std::hash<Radius>()(bottomStart_) ^ std::hash<Radius>()(bottomEnd_);
}

BorderRadius* BorderRadiusDirectional::resolve(TextDirection direction) const {
    if (direction == TextDirection::rtl) {
        return new BorderRadius(topEnd_, topStart_, bottomEnd_, bottomStart_);
    } else {
        return new BorderRadius(topStart_, topEnd_, bottomStart_, bottomEnd_);
    }
}

BorderRadiusGeometry* BorderRadiusGeometry::lerp(const BorderRadiusGeometry* a, const BorderRadiusGeometry* b, double t) {
    if (a == nullptr && b == nullptr) {
        return nullptr;
    }
    if (a == nullptr) {
        return b->scale(t);
    }
    if (b == nullptr) {
        return a->scale(1.0 - t);
    }
    if (a == b) {
        return new BorderRadius(a->topLeft(), a->topRight(), a->bottomLeft(), a->bottomRight());
    }
    return a->add(*b->subtract(*a)->scale(t));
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

BorderRadiusGeometry* _MixedBorderRadius::subtract(const BorderRadiusGeometry& other) const {
    return new _MixedBorderRadius(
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

BorderRadiusGeometry* _MixedBorderRadius::add(const BorderRadiusGeometry& other) const {
    return new _MixedBorderRadius(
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

BorderRadiusGeometry* _MixedBorderRadius::negate() const {
    return new _MixedBorderRadius(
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

BorderRadiusGeometry* _MixedBorderRadius::scale(double factor) const {
    return new _MixedBorderRadius(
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

BorderRadiusGeometry* _MixedBorderRadius::divide(double factor) const {
    return new _MixedBorderRadius(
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

BorderRadiusGeometry* _MixedBorderRadius::integerDivide(double factor) const {
    return new _MixedBorderRadius(
        Radius(std::floor(topLeft_.x() / factor), std::floor(topLeft_.y() / factor)),
        Radius(std::floor(topRight_.x() / factor), std::floor(topRight_.y() / factor)),
        Radius(std::floor(bottomLeft_.x() / factor), std::floor(bottomLeft_.y() / factor)),
        Radius(std::floor(bottomRight_.x() / factor), std::floor(bottomRight_.y() / factor)),
        Radius(std::floor(topStart_.x() / factor), std::floor(topStart_.y() / factor)),
        Radius(std::floor(topEnd_.x() / factor), std::floor(topEnd_.y() / factor)),
        Radius(std::floor(bottomStart_.x() / factor), std::floor(bottomStart_.y() / factor)),
        Radius(std::floor(bottomEnd_.x() / factor), std::floor(bottomEnd_.y() / factor))
    );
}

BorderRadiusGeometry* _MixedBorderRadius::modulus(double factor) const {
    return new _MixedBorderRadius(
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

int _MixedBorderRadius::hashCode() const {
    return std::hash<Radius>()(topLeft_) ^ std::hash<Radius>()(topRight_) ^
           std::hash<Radius>()(bottomLeft_) ^ std::hash<Radius>()(bottomRight_) ^
           std::hash<Radius>()(topStart_) ^ std::hash<Radius>()(topEnd_) ^
           std::hash<Radius>()(bottomStart_) ^ std::hash<Radius>()(bottomEnd_);
}

BorderRadius* _MixedBorderRadius::resolve(TextDirection direction) const {
    switch (direction) {
        case TextDirection::rtl:
            return new BorderRadius(
                topLeft_ + topEnd_,
                topRight_ + topStart_,
                bottomLeft_ + bottomEnd_,
                bottomRight_ + bottomStart_
            );
        case TextDirection::ltr:
            return new BorderRadius(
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