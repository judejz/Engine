#include <cmath>
#include <string>
#include <cassert>
#include <sstream>
#include <iomanip>
#include "alignment.h"
// #include "painting_utils.h"
#include "flutter/lib/base/geometry.h"

namespace keels {
const Alignment Alignment::topLeft = Alignment(-1.0, -1.0);
const Alignment Alignment::topCenter = Alignment(0.0, -1.0);
const Alignment Alignment::topRight = Alignment(1.0, -1.0);
const Alignment Alignment::centerLeft = Alignment(-1.0, 0.0);
const Alignment Alignment::center = Alignment(0.0, 0.0);
const Alignment Alignment::centerRight = Alignment(1.0, 0.0);
const Alignment Alignment::bottomLeft = Alignment(-1.0, 1.0);
const Alignment Alignment::bottomCenter = Alignment(0.0, 1.0);
const Alignment Alignment::bottomRight = Alignment(1.0, 1.0);

const AlignmentDirectional AlignmentDirectional::topStart = AlignmentDirectional(-1.0, -1.0);
const AlignmentDirectional AlignmentDirectional::topCenter = AlignmentDirectional(0.0, -1.0);
const AlignmentDirectional AlignmentDirectional::topEnd = AlignmentDirectional(1.0, -1.0);
const AlignmentDirectional AlignmentDirectional::centerStart = AlignmentDirectional(-1.0, 0.0);
const AlignmentDirectional AlignmentDirectional::center = AlignmentDirectional(0.0, 0.0);
const AlignmentDirectional AlignmentDirectional::centerEnd = AlignmentDirectional(1.0, 0.0);
const AlignmentDirectional AlignmentDirectional::bottomStart = AlignmentDirectional(-1.0, 1.0);
const AlignmentDirectional AlignmentDirectional::bottomCenter = AlignmentDirectional(0.0, 1.0);
const AlignmentDirectional AlignmentDirectional::bottomEnd = AlignmentDirectional(1.0, 1.0);

std::string toStringWithPrecision(double value, int precision) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(precision) << value;
    return oss.str();
}

AlignmentGeometry* AlignmentGeometry::lerp(const AlignmentGeometry* a, const AlignmentGeometry* b, double t) {
    if (a == b) {
        return const_cast<AlignmentGeometry*>(a);
    }
    if (a == nullptr) {
        return b->operator*(t);
    }
    if (b == nullptr) {
        return a->operator*(1.0 - t);
    }
    if (a->getType() == AlignmentType::Alignment && b->getType() == AlignmentType::Alignment) {
        return Alignment::lerp(static_cast<const Alignment*>(a), static_cast<const Alignment*>(b), t);
    }
    if (a->getType() == AlignmentType::AlignmentDirectional && b->getType() == AlignmentType::AlignmentDirectional) {
        return AlignmentDirectional::lerp(static_cast<const AlignmentDirectional*>(a), static_cast<const AlignmentDirectional*>(b), t);
    }
    return new _MixedAlignment(
        lerpDouble(a->getX(), b->getX(), t),
        lerpDouble(a->getStart(), b->getStart(), t),
        lerpDouble(a->getY(), b->getY(), t)
    );
}

AlignmentGeometry* Alignment::add(const AlignmentGeometry& other) const {
    if (other.getType() == AlignmentType::Alignment) {
        return new Alignment(x_ + other.getX(), y_ + other.getY());
    }
    return new _MixedAlignment(
        x_ + other.getX(),
        0.0 + other.getStart(),
        y_ + other.getY()
    );
}

AlignmentGeometry* Alignment::operator-(const AlignmentGeometry& other) const {
    if (other.getType() == AlignmentType::Alignment) {
        return new Alignment(x_ - other.getX(), y_ - other.getY());
    }
    return new _MixedAlignment(
        x_ - other.getX(),
        0.0 - other.getStart(),
        y_ - other.getY()
    );
}

AlignmentGeometry* Alignment::operator+(const AlignmentGeometry& other) const {
    return add(other);
}

AlignmentGeometry* Alignment::operator-() const {
    return new Alignment(-x_, -y_);
}

AlignmentGeometry* Alignment::operator*(double other) const {
    return new Alignment(x_ * other, y_ * other);
}

AlignmentGeometry* Alignment::operator/(double other) const {
    return new Alignment(x_ / other, y_ / other);
}

AlignmentGeometry* Alignment::operator/(int other) const {
    return new Alignment(static_cast<int>(x_) / other, static_cast<int>(y_) / other);
}

AlignmentGeometry* Alignment::operator%(double other) const {
    return new Alignment(std::fmod(x_, other), std::fmod(y_, other));
}

Alignment* Alignment::lerp(const Alignment* a, const Alignment* b, double t) {
    if (a == nullptr && b == nullptr) {
        return nullptr;
    }
    if (a == b) {
        return const_cast<Alignment*>(a);
    }
    if (a == nullptr) {
        return new Alignment(lerpDouble(0.0, b->getX(), t), lerpDouble(0.0, b->getY(), t));
    }
    if (b == nullptr) {
        return new Alignment(lerpDouble(a->getX(), 0.0, t), lerpDouble(a->getY(), 0.0, t));
    }
    return new Alignment(lerpDouble(a->getX(), b->getX(), t), lerpDouble(a->getY(), b->getY(), t));
}

Alignment Alignment::resolve(TextDirection direction) const {
    return *this;
}

std::string Alignment::toString() const {
    if (x_ == -1.0 && y_ == -1.0) {
        return "Alignment.topLeft";
    }
    if (x_ == 0.0 && y_ == -1.0) {
        return "Alignment.topCenter";
    }
    if (x_ == 1.0 && y_ == -1.0) {
        return "Alignment.topRight";
    }
    if (x_ == -1.0 && y_ == 0.0) {
        return "Alignment.centerLeft";
    }
    if (x_ == 0.0 && y_ == 0.0) {
        return "Alignment.center";
    }
    if (x_ == 1.0 && y_ == 0.0) {
        return "Alignment.centerRight";
    }
    if (x_ == -1.0 && y_ == 1.0) {
        return "Alignment.bottomLeft";
    }
    if (x_ == 0.0 && y_ == 1.0) {
        return "Alignment.bottomCenter";
    }
    if (x_ == 1.0 && y_ == 1.0) {
        return "Alignment.bottomRight";
    }
    return "Alignment(" + toStringWithPrecision(x_, 1) + ", " + toStringWithPrecision(y_, 1) + ")";
}

bool Alignment::operator==(const AlignmentGeometry& other) const {
    return other.getType() == AlignmentType::Alignment && other.getX() == x_ && other.getY() == y_;
}

int Alignment::hashCode() const {
    return std::hash<double>()(x_) ^ std::hash<double>()(y_);
}

AlignmentGeometry* AlignmentDirectional::add(const AlignmentGeometry& other) const {
    if (other.getType() == AlignmentType::AlignmentDirectional) {
        return new AlignmentDirectional(start_ + other.getStart(), y_ + other.getY());
    }
    return new _MixedAlignment(
        0.0 + other.getX(),
        start_ + other.getStart(),
        y_ + other.getY()
    );
}

AlignmentGeometry* AlignmentDirectional::operator-(const AlignmentGeometry& other) const {
    if (other.getType() == AlignmentType::AlignmentDirectional) {
        return new AlignmentDirectional(start_ - other.getStart(), y_ - other.getY());
    }
    return new _MixedAlignment(
        0.0 - other.getX(),
        start_ - other.getStart(),
        y_ - other.getY()
    );
}

AlignmentGeometry* AlignmentDirectional::operator+(const AlignmentGeometry& other) const {
    return add(other);
}

AlignmentGeometry* AlignmentDirectional::operator-() const {
    return new AlignmentDirectional(-start_, -y_);
}

AlignmentGeometry* AlignmentDirectional::operator*(double other) const {
    return new AlignmentDirectional(start_ * other, y_ * other);
}

AlignmentGeometry* AlignmentDirectional::operator/(double other) const {
    return new AlignmentDirectional(start_ / other, y_ / other);
}

AlignmentGeometry* AlignmentDirectional::operator/(int other) const {
    return new AlignmentDirectional(static_cast<int>(start_) / other, static_cast<int>(y_) / other);
}

AlignmentGeometry* AlignmentDirectional::operator%(double other) const {
    return new AlignmentDirectional(std::fmod(start_, other), std::fmod(y_, other));
}

AlignmentDirectional* AlignmentDirectional::lerp(const AlignmentDirectional* a, const AlignmentDirectional* b, double t) {
    if (a == b) {
        return const_cast<AlignmentDirectional*>(a);
    }
    if (a == nullptr) {
        return new AlignmentDirectional(lerpDouble(0.0, b->getStart(), t), lerpDouble(0.0, b->getY(), t));
    }
    if (b == nullptr) {
        return new AlignmentDirectional(lerpDouble(a->getStart(), 0.0, t), lerpDouble(a->getY(), 0.0, t));
    }
    return new AlignmentDirectional(lerpDouble(a->getStart(), b->getStart(), t), lerpDouble(a->getY(), b->getY(), t));
}

Alignment AlignmentDirectional::resolve(TextDirection direction) const {
    assert(direction == TextDirection::ltr || direction == TextDirection::rtl);
    if (direction == TextDirection::rtl) {
        return Alignment(-start_, y_);
    } else {
        return Alignment(start_, y_);
    }
}

std::string AlignmentDirectional::toString() const {
    if (start_ == -1.0 && y_ == -1.0) {
        return "AlignmentDirectional.topStart";
    }
    if (start_ == 0.0 && y_ == -1.0) {
        return "AlignmentDirectional.topCenter";
    }
    if (start_ == 1.0 && y_ == -1.0) {
        return "AlignmentDirectional.topEnd";
    }
    if (start_ == -1.0 && y_ == 0.0) {
        return "AlignmentDirectional.centerStart";
    }
    if (start_ == 0.0 && y_ == 0.0) {
        return "AlignmentDirectional.center";
    }
    if (start_ == 1.0 && y_ == 0.0) {
        return "AlignmentDirectional.centerEnd";
    }
    if (start_ == -1.0 && y_ == 1.0) {
        return "AlignmentDirectional.bottomStart";
    }
    if (start_ == 0.0 && y_ == 1.0) {
        return "AlignmentDirectional.bottomCenter";
    }
    if (start_ == 1.0 && y_ == 1.0) {
        return "AlignmentDirectional.bottomEnd";
    }
    return "AlignmentDirectional(" + toStringWithPrecision(start_, 1) + ", " + toStringWithPrecision(y_, 1) + ")";
}

bool AlignmentDirectional::operator==(const AlignmentGeometry& other) const {
    return other.getType() == AlignmentType::AlignmentDirectional && other.getStart() == start_ && other.getY() == y_;
}

int AlignmentDirectional::hashCode() const {
    return std::hash<double>()(start_) ^ std::hash<double>()(y_);
}

AlignmentGeometry* _MixedAlignment::add(const AlignmentGeometry& other) const {
    return new _MixedAlignment(
        x_ + other.getX(),
        start_ + other.getStart(),
        y_ + other.getY()
    );
}

AlignmentGeometry* _MixedAlignment::operator-(const AlignmentGeometry& other) const {
    return new _MixedAlignment(
        x_ - other.getX(),
        start_ - other.getStart(),
        y_ - other.getY()
    );
}

AlignmentGeometry* _MixedAlignment::operator+(const AlignmentGeometry& other) const {
    return new _MixedAlignment(
        x_ + other.getX(),
        start_ + other.getStart(),
        y_ + other.getY()
    );
}

AlignmentGeometry* _MixedAlignment::operator-() const {
    return new _MixedAlignment(-x_, -start_, -y_);
}

AlignmentGeometry* _MixedAlignment::operator*(double other) const {
    return new _MixedAlignment(x_ * other, start_ * other, y_ * other);
}

AlignmentGeometry* _MixedAlignment::operator/(double other) const {
    return new _MixedAlignment(x_ / other, start_ / other, y_ / other);
}

AlignmentGeometry* _MixedAlignment::operator/(int other) const {
    return new _MixedAlignment(static_cast<int>(x_) / other, static_cast<int>(start_) / other, static_cast<int>(y_) / other);
}

AlignmentGeometry* _MixedAlignment::operator%(double other) const {
    return new _MixedAlignment(std::fmod(x_, other), std::fmod(start_, other), std::fmod(y_, other));
}

Alignment _MixedAlignment::resolve(TextDirection direction) const {
    assert(direction == TextDirection::ltr || direction == TextDirection::rtl);
    if (direction == TextDirection::rtl) {
        return Alignment(x_ - start_, y_);
    } else {
        return Alignment(x_ + start_, y_);
    }
}

std::string _MixedAlignment::toString() const {
    Alignment alignmentPart(x_, y_);
    AlignmentDirectional directionalPart(start_, y_);
    if (start_ == 0.0) {
        return alignmentPart.toString();
    }
    if (x_ == 0.0) {
        return directionalPart.toString();
    }
    return alignmentPart.toString() + " + " + AlignmentDirectional(start_, 0.0).toString();
}

bool _MixedAlignment::operator==(const AlignmentGeometry& other) const {
    return other.getType() == AlignmentType::MixedAlignment && other.getX() == x_ && other.getStart() == start_
        && other.getY() == y_;
}

int _MixedAlignment::hashCode() const {
    return std::hash<double>()(x_) ^ std::hash<double>()(start_) ^ std::hash<double>()(y_);
}
} // namespace keels