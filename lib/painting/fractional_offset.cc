#include "fractional_offset.h"
#include "flutter/lib/base/geometry.h"

namespace keels {
FractionalOffset::FractionalOffset(double dx, double dy) : Alignment(dx * 2.0 - 1.0, dy * 2.0 - 1.0) {}

FractionalOffset FractionalOffset::fromOffsetAndSize(double offsetX, double offsetY, double sizeWidth, double sizeHeight) {
    return FractionalOffset(offsetX / sizeWidth, offsetY / sizeHeight);
}

FractionalOffset FractionalOffset::fromOffsetAndRect(double offsetX, double offsetY, double rectX, double rectY, double rectWidth, double rectHeight) {
    return fromOffsetAndSize(offsetX - rectX, offsetY - rectY, rectWidth, rectHeight);
}

double FractionalOffset::getDx() const {
    return (getX() + 1.0) / 2.0;
}

double FractionalOffset::getDy() const {
    return (getY() + 1.0) / 2.0;
}

const FractionalOffset FractionalOffset::topLeft = FractionalOffset(0.0, 0.0);
const FractionalOffset FractionalOffset::topCenter = FractionalOffset(0.5, 0.0);
const FractionalOffset FractionalOffset::topRight = FractionalOffset(1.0, 0.0);
const FractionalOffset FractionalOffset::centerLeft = FractionalOffset(0.0, 0.5);
const FractionalOffset FractionalOffset::center = FractionalOffset(0.5, 0.5);
const FractionalOffset FractionalOffset::centerRight = FractionalOffset(1.0, 0.5);
const FractionalOffset FractionalOffset::bottomLeft = FractionalOffset(0.0, 1.0);
const FractionalOffset FractionalOffset::bottomCenter = FractionalOffset(0.5, 1.0);
const FractionalOffset FractionalOffset::bottomRight = FractionalOffset(1.0, 1.0);

std::shared_ptr<AlignmentGeometry> FractionalOffset::operator-(const AlignmentGeometry& other) const {
    if (other.getType() == AlignmentType::Fractional) {
        const FractionalOffset* fo = static_cast<const FractionalOffset*>(&other);
        return std::make_shared<FractionalOffset>(getDx() - fo->getDx(), getDy() - fo->getDy());
    }
    return Alignment::operator-(other);
}

std::shared_ptr<AlignmentGeometry> FractionalOffset::operator+(const AlignmentGeometry& other) const {
    if (other.getType() == AlignmentType::Fractional) {
        const FractionalOffset* fo = static_cast<const FractionalOffset*>(&other);
        return std::make_shared<FractionalOffset>(getDx() + fo->getDx(), getDy() + fo->getDy());
    }
    return Alignment::operator+(other);
}

std::shared_ptr<AlignmentGeometry> FractionalOffset::operator-() const {
    return std::make_shared<FractionalOffset>(-getDx(), -getDy());
}

std::shared_ptr<AlignmentGeometry> FractionalOffset::operator*(double other) const {
    return std::make_shared<FractionalOffset>(getDx() * other, getDy() * other);
}

std::shared_ptr<AlignmentGeometry> FractionalOffset::operator/(double other) const {
    return std::make_shared<FractionalOffset>(getDx() / other, getDy() / other);
}

std::shared_ptr<AlignmentGeometry> FractionalOffset::operator/(int other) const {
    return std::make_shared<FractionalOffset>(static_cast<int>(getDx() / other), static_cast<int>(getDy() / other));
}

std::shared_ptr<AlignmentGeometry> FractionalOffset::operator%(double other) const {
    return std::make_shared<FractionalOffset>(std::fmod(getDx(), other), std::fmod(getDy(), other));
}

std::shared_ptr<FractionalOffset> FractionalOffset::lerp(
    const std::shared_ptr<const FractionalOffset>& a,
    const std::shared_ptr<const FractionalOffset>& b,
    double t
) {
    if (!a && !b) {
        return nullptr;
    }
    if (a && b && a->operator==(*b)) {
        return std::make_shared<FractionalOffset>(*a);
    }
    if (!a) {
        return std::make_shared<FractionalOffset>(lerpDouble(0.5, b->getDx(), t), lerpDouble(0.5, b->getDy(), t));
    }
    if (!b) {
        return std::make_shared<FractionalOffset>(lerpDouble(a->getDx(), 0.5, t), lerpDouble(a->getDy(), 0.5, t));
    }
    return std::make_shared<FractionalOffset>(lerpDouble(a->getDx(), b->getDx(), t), lerpDouble(a->getDy(), b->getDy(), t));
}

std::string FractionalOffset::toString() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(1) << "FractionalOffset(" << getDx() << ", " << getDy() << ")";
    return oss.str();
}

bool FractionalOffset::operator==(const FractionalOffset& other) const {
    return getDx() == other.getDx() && getDy() == other.getDy();
}
} // namespace keels