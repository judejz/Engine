#include "alignment.h"
namespace keels {
Alignment::Alignment(double x, double y) : x_(x), y_(y) {}

double Alignment::getX() const { return x_; }
double Alignment::getStart() const { return 0.0; }
double Alignment::getY() const { return y_; }

AlignmentGeometry* Alignment::add(const AlignmentGeometry& other) const {
    if (other.getType() == AlignmentType::Alignment) {
        return new Alignment(x_ + other.getX(), y_ + other.getY());
    }
    return new Alignment(x_ + other.getX(), y_ + other.getY());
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
    return new Alignment(static_cast<int>(x_ / other), static_cast<int>(y_ / other));
}

AlignmentGeometry* Alignment::operator%(double other) const {
    return new Alignment(fmod(x_, other), fmod(y_, other));
}

std::string Alignment::toString() const {
    return "Alignment(" + std::to_string(x_) + ", " + std::to_string(y_) + ")";
}

bool Alignment::operator==(const AlignmentGeometry& other) const {
    return other.getType() == AlignmentType::Alignment && x_ == other.getX() && y_ == other.getY();
}

int Alignment::hashCode() const {
    return static_cast<int>(x_) * 31 + static_cast<int>(y_);
}

Alignment Alignment::resolve(TextDirection direction) const {
    return *this;
}

AlignmentDirectional::AlignmentDirectional(double start, double y) : start_(start), y_(y) {}

double AlignmentDirectional::getX() const { return 0.0; }
double AlignmentDirectional::getStart() const { return start_; }
double AlignmentDirectional::getY() const { return y_; }

AlignmentGeometry* AlignmentDirectional::add(const AlignmentGeometry& other) const {
    if (other.getType() == AlignmentType::AlignmentDirectional) {
        return new AlignmentDirectional(start_ + other.getStart(), y_ + other.getY());
    }
    return new AlignmentDirectional(start_ + other.getStart(), y_ + other.getY());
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
    return new AlignmentDirectional(static_cast<int>(start_ / other), static_cast<int>(y_ / other));
}

AlignmentGeometry* AlignmentDirectional::operator%(double other) const {
    return new AlignmentDirectional(fmod(start_, other), fmod(y_, other));
}

std::string AlignmentDirectional::toString() const {
    return "AlignmentDirectional(" + std::to_string(start_) + ", " + std::to_string(y_) + ")";
}

bool AlignmentDirectional::operator==(const AlignmentGeometry& other) const {
    return other.getType() == AlignmentType::AlignmentDirectional && start_ == other.getStart() && y_ == other.getY();
}

int AlignmentDirectional::hashCode() const {
    return static_cast<int>(start_) * 31 + static_cast<int>(y_);
}

Alignment AlignmentDirectional::resolve(TextDirection direction) const {
    assert(direction != TextDirection::ltr && direction != TextDirection::rtl);
    return direction == TextDirection::rtl ? Alignment(-start_, y_) : Alignment(start_, y_);
}

TextAlignVertical::TextAlignVertical(double y) : y_(y) {
    assert(y >= -1.0 && y <= 1.0);
}

double TextAlignVertical::getY() const { return y_; }

const TextAlignVertical TextAlignVertical::top = TextAlignVertical(-1.0);
const TextAlignVertical TextAlignVertical::center = TextAlignVertical(0.0);
const TextAlignVertical TextAlignVertical::bottom = TextAlignVertical(1.0);

std::string TextAlignVertical::toString() const {
    return "TextAlignVertical(y: " + std::to_string(y_) + ")";
}
} // namespace keels