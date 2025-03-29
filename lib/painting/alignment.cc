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

std::shared_ptr<AlignmentGeometry> AlignmentGeometry::lerp(const std::shared_ptr<AlignmentGeometry>& a, const std::shared_ptr<AlignmentGeometry>& b, double t) {
    if (!a && !b) {
        return nullptr;
    }

    if (!a) {
        return b->operator*(t);
    }

    if (!b) {
        return a->operator*(1.0 - t);
    }

    if (a->getType() == AlignmentType::Alignment && b->getType() == AlignmentType::Alignment) {
        return Alignment::lerp(std::static_pointer_cast<Alignment>(a), std::static_pointer_cast<Alignment>(b), t);
    }
    if (a->getType() == AlignmentType::AlignmentDirectional && b->getType() == AlignmentType::AlignmentDirectional) {
        return AlignmentDirectional::lerp(std::static_pointer_cast<AlignmentDirectional>(a), std::static_pointer_cast<AlignmentDirectional>(b), t);
    }
    return std::make_shared<_MixedAlignment>(
        lerpDouble(a->getX(), b->getX(), t),
        lerpDouble(a->getStart(), b->getStart(), t),
        lerpDouble(a->getY(), b->getY(), t)
    );
}

std::shared_ptr<AlignmentGeometry> Alignment::add(const AlignmentGeometry& other) const {
    if (other.getType() == AlignmentType::Alignment) {
        return std::make_shared<Alignment>(x_ + other.getX(), y_ + other.getY());
    }
    return std::make_shared<_MixedAlignment>(
        x_ + other.getX(),
        0.0 + other.getStart(),
        y_ + other.getY()
    );
}

std::shared_ptr<AlignmentGeometry> Alignment::operator-(const AlignmentGeometry& other) const {
    if (other.getType() == AlignmentType::Alignment) {
        return std::make_shared<Alignment>(x_ - other.getX(), y_ - other.getY());
    }
    return std::make_shared<_MixedAlignment>(
        x_ - other.getX(),
        0.0 - other.getStart(),
        y_ - other.getY()
    );
}

std::shared_ptr<AlignmentGeometry> Alignment::operator+(const AlignmentGeometry& other) const {
    return add(other);
}

std::shared_ptr<AlignmentGeometry> Alignment::operator-() const {
    return std::make_shared<Alignment>(-x_, -y_);
}

std::shared_ptr<AlignmentGeometry> Alignment::operator*(double other) const {
    return std::make_shared<Alignment>(x_ * other, y_ * other);
}

std::shared_ptr<AlignmentGeometry> Alignment::operator/(double other) const {
    return std::make_shared<Alignment>(x_ / other, y_ / other);
}

std::shared_ptr<AlignmentGeometry> Alignment::operator/(int other) const {
    return std::make_shared<Alignment>(static_cast<int>(x_) / other, static_cast<int>(y_) / other);
}

std::shared_ptr<AlignmentGeometry> Alignment::operator%(double other) const {
    return std::make_shared<Alignment>(std::fmod(x_, other), std::fmod(y_, other));
}

std::shared_ptr<Alignment> Alignment::lerp(const std::shared_ptr<Alignment>& a, const std::shared_ptr<Alignment>& b, double t) {
    if (!a && !b) {
        return nullptr;
    }

    if (!a) {
        return std::make_shared<Alignment>(lerpDouble(0.0, b->getX(), t), lerpDouble(0.0, b->getY(), t));
    }

    if (!b) {
        return std::make_shared<Alignment>(lerpDouble(a->getX(), 0.0, t), lerpDouble(a->getY(), 0.0, t));
    }

    if (a == b) {
        return std::make_shared<Alignment>(*a);
    }

    return std::make_shared<Alignment>(lerpDouble(a->getX(), b->getX(), t), lerpDouble(a->getY(), b->getY(), t));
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

Offset Alignment::alongOffset(const Offset& other) const {
    double centerX = other.dx() / 2.0;
    double centerY = other.dy() / 2.0;
    return Offset(centerX + x_ * centerX, centerY + y_ * centerY);
}

Offset Alignment::alongSize(const Size& other) const {
    double centerX = other.width() / 2.0;
    double centerY = other.height() / 2.0;
    return Offset(centerX + x_ * centerX, centerY + y_ * centerY);
}

std::shared_ptr<AlignmentGeometry> AlignmentDirectional::add(const AlignmentGeometry& other) const {
    if (other.getType() == AlignmentType::AlignmentDirectional) {
        return std::make_shared<AlignmentDirectional>(start_ + other.getStart(), y_ + other.getY());
    }
    return std::make_shared<_MixedAlignment>(
        0.0 + other.getX(),
        start_ + other.getStart(),
        y_ + other.getY()
    );
}

std::shared_ptr<AlignmentGeometry> AlignmentDirectional::operator-(const AlignmentGeometry& other) const {
    if (other.getType() == AlignmentType::AlignmentDirectional) {
        return std::make_shared<AlignmentDirectional>(start_ - other.getStart(), y_ - other.getY());
    }
    return std::make_shared<_MixedAlignment>(
        0.0 - other.getX(),
        start_ - other.getStart(),
        y_ - other.getY()
    );
}

std::shared_ptr<AlignmentGeometry> AlignmentDirectional::operator+(const AlignmentGeometry& other) const {
    return add(other);
}

std::shared_ptr<AlignmentGeometry> AlignmentDirectional::operator-() const {
    return std::make_shared<AlignmentDirectional>(-start_, -y_);
}

std::shared_ptr<AlignmentGeometry> AlignmentDirectional::operator*(double other) const {
    return std::make_shared<AlignmentDirectional>(start_ * other, y_ * other);
}

std::shared_ptr<AlignmentGeometry> AlignmentDirectional::operator/(double other) const {
    return std::make_shared<AlignmentDirectional>(start_ / other, y_ / other);
}

std::shared_ptr<AlignmentGeometry> AlignmentDirectional::operator/(int other) const {
    return std::make_shared<AlignmentDirectional>(static_cast<int>(start_) / other, static_cast<int>(y_) / other);
}

std::shared_ptr<AlignmentGeometry> AlignmentDirectional::operator%(double other) const {
    return std::make_shared<AlignmentDirectional>(std::fmod(start_, other), std::fmod(y_, other));
}

std::shared_ptr<AlignmentDirectional> AlignmentDirectional::lerp(const std::shared_ptr<AlignmentDirectional>& a, const std::shared_ptr<AlignmentDirectional>& b, double t) {
    if (!a && !b) {
        return nullptr;
    }

    if (!a) {
        return std::make_shared<AlignmentDirectional>(lerpDouble(0.0, b->getStart(), t), lerpDouble(0.0, b->getY(), t));
    }
    if (!b) {
        return std::make_shared<AlignmentDirectional>(lerpDouble(a->getStart(), 0.0, t), lerpDouble(a->getY(), 0.0, t));
    }

    if (a == b) {
        return std::make_shared<AlignmentDirectional>(*a);
    }

    return std::make_shared<AlignmentDirectional>(lerpDouble(a->getStart(), b->getStart(), t), lerpDouble(a->getY(), b->getY(), t));
}

Alignment AlignmentDirectional::resolve(TextDirection direction) const {
    assert(direction == TextDirection::LTR || direction == TextDirection::RTL);
    if (direction == TextDirection::RTL) {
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

std::shared_ptr<AlignmentGeometry> _MixedAlignment::add(const AlignmentGeometry& other) const {
    return std::make_shared<_MixedAlignment>(
        x_ + other.getX(),
        start_ + other.getStart(),
        y_ + other.getY()
    );
}

std::shared_ptr<AlignmentGeometry> _MixedAlignment::operator-(const AlignmentGeometry& other) const {
    return std::make_shared<_MixedAlignment>(
        x_ - other.getX(),
        start_ - other.getStart(),
        y_ - other.getY()
    );
}

std::shared_ptr<AlignmentGeometry> _MixedAlignment::operator+(const AlignmentGeometry& other) const {
    return std::make_shared<_MixedAlignment>(
        x_ + other.getX(),
        start_ + other.getStart(),
        y_ + other.getY()
    );
}

std::shared_ptr<AlignmentGeometry> _MixedAlignment::operator-() const {
    return std::make_shared<_MixedAlignment>(-x_, -start_, -y_);
}

std::shared_ptr<AlignmentGeometry> _MixedAlignment::operator*(double other) const {
    return std::make_shared<_MixedAlignment>(x_ * other, start_ * other, y_ * other);
}

std::shared_ptr<AlignmentGeometry> _MixedAlignment::operator/(double other) const {
    return std::make_shared<_MixedAlignment>(x_ / other, start_ / other, y_ / other);
}

std::shared_ptr<AlignmentGeometry> _MixedAlignment::operator/(int other) const {
    return std::make_shared<_MixedAlignment>(static_cast<int>(x_) / other, static_cast<int>(start_) / other, static_cast<int>(y_) / other);
}

std::shared_ptr<AlignmentGeometry> _MixedAlignment::operator%(double other) const {
    return std::make_shared<_MixedAlignment>(std::fmod(x_, other), std::fmod(start_, other), std::fmod(y_, other));
}

Alignment _MixedAlignment::resolve(TextDirection direction) const {
    assert(direction == TextDirection::LTR || direction == TextDirection::RTL);
    if (direction == TextDirection::RTL) {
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