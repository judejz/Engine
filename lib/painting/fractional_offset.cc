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

AlignmentGeometry* FractionalOffset::operator-(const AlignmentGeometry& other) const {
    if (other.getType() == AlignmentType::Fractional) {
        const FractionalOffset* fo = static_cast<const FractionalOffset*>(&other);
        return new FractionalOffset(getDx() - fo->getDx(), getDy() - fo->getDy());
    }
    return Alignment::operator-(other);
}

AlignmentGeometry* FractionalOffset::operator+(const AlignmentGeometry& other) const {
    if (other.getType() == AlignmentType::Fractional) {
        const FractionalOffset* fo = static_cast<const FractionalOffset*>(&other);
        return new FractionalOffset(getDx() + fo->getDx(), getDy() + fo->getDy());
    }
    return Alignment::operator+(other);
}

AlignmentGeometry* FractionalOffset::operator-() const {
    return new FractionalOffset(-getDx(), -getDy());
}

AlignmentGeometry* FractionalOffset::operator*(double other) const {
    return new FractionalOffset(getDx() * other, getDy() * other);
}

AlignmentGeometry* FractionalOffset::operator/(double other) const {
    return new FractionalOffset(getDx() / other, getDy() / other);
}

AlignmentGeometry* FractionalOffset::operator/(int other) const {
    return new FractionalOffset((static_cast<int>(getDx() / other)), static_cast<int>(getDy() / other));
}

AlignmentGeometry* FractionalOffset::operator%(double other) const {
    return new FractionalOffset(std::fmod(getDx(), other), std::fmod(getDy(), other));
}

FractionalOffset* FractionalOffset::lerp(const FractionalOffset* a, const FractionalOffset* b, double t) {
    if (a == nullptr && b == nullptr) {
        return nullptr;
    }
    if (a == b) {
        return new FractionalOffset(*a);
    }
    if (a == nullptr) {
        return new FractionalOffset(lerpDouble(0.5, b->getDx(), t), lerpDouble(0.5, b->getDy(), t));
    }
    if (b == nullptr) {
        return new FractionalOffset(lerpDouble(a->getDx(), 0.5, t), lerpDouble(a->getDy(), 0.5, t));
    }
    return new FractionalOffset(lerpDouble(a->getDx(), b->getDx(), t), lerpDouble(a->getDy(), b->getDy(), t));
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