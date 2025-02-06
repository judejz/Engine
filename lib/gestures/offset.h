#pragma once

#include <cmath>      // For sqrt
#include <iomanip>    // For std::setprecision
#include <sstream>    // For std::stringstream
#include <string>     // For std::string

namespace keels {

class Offset {
public:
    // Default constructor, initializes to (0, 0)
    Offset() : x_(0.0), y_(0.0) {}

    // Parameterized constructor, initializes x and y
    Offset(double x, double y) : x_(x), y_(y) {}

    // Resets to (0, 0)
    void Reset() {
        x_ = 0.0;
        y_ = 0.0;
    }

    // Gets the x coordinate
    double dx() const { return x_; }

    // Gets the y coordinate
    double dy() const { return y_; }

    // Sets the x coordinate
    void SetX(double x) { x_ = x; }

    // Sets the y coordinate
    void SetY(double y) { y_ = y; }

    // Adds to the x coordinate
    void AddX(double x) { x_ += x; }

    // Adds to the y coordinate
    void AddY(double y) { y_ += y; }

    // Calculates the distance to another point
    double distance(const Offset& other) const {
        double dx = x_ - other.x_;
        double dy = y_ - other.y_;
        return std::sqrt(dx * dx + dy * dy);
    }

    double distance() const {
        return std::sqrt(x_ * x_ + y_ * y_);
    }

    // Overloads the addition operator
    Offset operator+(const Offset& other) const {
        return Offset(x_ + other.x_, y_ + other.y_);
    }

    // Overloads the negation operator
    Offset operator-() const {
        return Offset(-x_, -y_);
    }

    // Overloads the subtraction operator
    Offset operator-(const Offset& other) const {
        return Offset(x_ - other.x_, y_ - other.y_);
    }

    // Overloads the multiplication operator (scalar multiplication)
    Offset operator*(double value) const {
        return Offset(x_ * value, y_ * value);
    }

    // Overloads the division operator (scalar division)
    Offset operator/(double value) const {
        if (NearZero(value)) {
            return Offset();
        }
        return Offset(x_ / value, y_ / value);
    }

    // Overloads the += operator
    Offset& operator+=(const Offset& other) {
        x_ += other.x_;
        y_ += other.y_;
        return *this;
    }

    // Overloads the -= operator
    Offset& operator-=(const Offset& other) {
        x_ -= other.x_;
        y_ -= other.y_;
        return *this;
    }

    // Overloads the equality operator
    bool operator==(const Offset& other) const {
        return NearEqual(x_, other.x_) && NearEqual(y_, other.y_);
    }

    // Overloads the inequality operator
    bool operator!=(const Offset& other) const {
        return !(*this == other);
    }

    // Checks if the coordinates are non-negative
    bool NonNegative() const {
        return x_ >= 0.0 && y_ >= 0.0;
    }

    // Checks if the coordinates are negative
    bool IsNegative() const {
        return x_ < 0.0 && y_ < 0.0;
    }

    // Checks if the coordinates are (0, 0)
    bool NonOffset() const {
        return NearZero(x_) && NearZero(y_);
    }

    // Converts to a string
    std::string toString() const {
        static const int32_t precision = 2;
        std::stringstream ss;
        ss << "Offset (" << std::fixed << std::setprecision(precision) << x_ << ", " << y_ << ")";
        return ss.str();
    }

    double distanceSquared() const {
        return x_ * x_ + y_ * y_;
    }

    static Offset lerp(const Offset& a, const Offset& b, double t) {
        double dx = a.x_ + t * (b.x_ - a.x_);
        double dy = a.y_ + t * (b.y_ - a.y_);
        return Offset(dx, dy);
    }

    int hashCode() const {
        return std::hash<double>{}(x_) ^ std::hash<double>{}(y_);
    }

    static Offset Zero() {
        return Offset(0, 0);
    }

private:
    // Checks if two floating-point numbers are approximately equal
    static bool NearEqual(double a, double b, double epsilon = 1e-6) {
        return std::fabs(a - b) < epsilon;
    }

    // Checks if a floating-point number is approximately zero
    static bool NearZero(double value, double epsilon = 1e-6) {
        return std::fabs(value) < epsilon;
    }

    double x_;  // x coordinate
    double y_;  // y coordinate
};

} // namespace keels