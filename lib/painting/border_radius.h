#ifndef BORDER_RADIUS_H
#define BORDER_RADIUS_H

#include <string>
#include <cmath>
#include <functional>
#include <iostream>

namespace keels {
enum class TextDirection {
    ltr,
    rtl
};

enum class BorderRadiusType {
    BorderRadius,
    BorderRadiusDirectional,
    MixedBorderRadius
};

class Radius {
public:
    Radius(double x, double y) : x_(x), y_(y) {}
    Radius() : x_(0.0), y_(0.0) {}

    double x() const { return x_; }
    double y() const { return y_; }

    Radius operator+(const Radius& other) const;
    Radius operator-(const Radius& other) const;
    Radius operator-() const;
    Radius operator*(double factor) const;
    Radius operator/(double factor) const;
    Radius operator%(double factor) const;

    bool operator==(const Radius& other) const;
    bool operator!=(const Radius& other) const;

    std::string toString() const;

private:
    double x_;
    double y_;
};

class BorderRadius; // Forward declaration

class BorderRadiusGeometry {
public:
    virtual ~BorderRadiusGeometry() = default;

    virtual Radius topLeft() const = 0;
    virtual Radius topRight() const = 0;
    virtual Radius bottomLeft() const = 0;
    virtual Radius bottomRight() const = 0;
    virtual Radius topStart() const = 0;
    virtual Radius topEnd() const = 0;
    virtual Radius bottomStart() const = 0;
    virtual Radius bottomEnd() const = 0;

    virtual BorderRadiusGeometry* subtract(const BorderRadiusGeometry& other) const = 0;
    virtual BorderRadiusGeometry* add(const BorderRadiusGeometry& other) const = 0;
    virtual BorderRadiusGeometry* negate() const = 0;
    virtual BorderRadiusGeometry* scale(double factor) const = 0;
    virtual BorderRadiusGeometry* divide(double factor) const = 0;
    virtual BorderRadiusGeometry* integerDivide(double factor) const = 0;
    virtual BorderRadiusGeometry* modulus(double factor) const = 0;

    virtual std::string toString() const = 0;
    virtual bool operator==(const BorderRadiusGeometry& other) const = 0;
    virtual int hashCode() const = 0;

    static BorderRadiusGeometry* lerp(const BorderRadiusGeometry* a, const BorderRadiusGeometry* b, double t);
    virtual BorderRadius* resolve(TextDirection direction) const = 0;
    virtual BorderRadiusType getType() const = 0;
};

class BorderRadius : public BorderRadiusGeometry {
public:
    BorderRadius(const Radius& radius);
    BorderRadius(const Radius& topLeft, const Radius& topRight, const Radius& bottomLeft, const Radius& bottomRight);

    Radius topLeft() const override;
    Radius topRight() const override;
    Radius bottomLeft() const override;
    Radius bottomRight() const override;
    Radius topStart() const override;
    Radius topEnd() const override;
    Radius bottomStart() const override;
    Radius bottomEnd() const override;

    BorderRadiusGeometry* subtract(const BorderRadiusGeometry& other) const override;
    BorderRadiusGeometry* add(const BorderRadiusGeometry& other) const override;
    BorderRadiusGeometry* negate() const override;
    BorderRadiusGeometry* scale(double factor) const override;
    BorderRadiusGeometry* divide(double factor) const override;
    BorderRadiusGeometry* integerDivide(double factor) const override;
    BorderRadiusGeometry* modulus(double factor) const override;

    std::string toString() const override;
    bool operator==(const BorderRadiusGeometry& other) const override;
    int hashCode() const override;

    BorderRadius* resolve(TextDirection direction) const override;

    BorderRadius copyWith(const Radius& topLeft, const Radius& topRight, const Radius& bottomLeft, const Radius& bottomRight) const;
    BorderRadiusType getType() const override;
private:
    Radius topLeft_;
    Radius topRight_;
    Radius bottomLeft_;
    Radius bottomRight_;
};

class BorderRadiusDirectional : public BorderRadiusGeometry {
public:
    BorderRadiusDirectional(const Radius& radius);
    BorderRadiusDirectional(const Radius& topStart, const Radius& topEnd, const Radius& bottomStart, const Radius& bottomEnd);

    Radius topLeft() const override;
    Radius topRight() const override;
    Radius bottomLeft() const override;
    Radius bottomRight() const override;
    Radius topStart() const override;
    Radius topEnd() const override;
    Radius bottomStart() const override;
    Radius bottomEnd() const override;

    BorderRadiusGeometry* subtract(const BorderRadiusGeometry& other) const override;
    BorderRadiusGeometry* add(const BorderRadiusGeometry& other) const override;
    BorderRadiusGeometry* negate() const override;
    BorderRadiusGeometry* scale(double factor) const override;
    BorderRadiusGeometry* divide(double factor) const override;
    BorderRadiusGeometry* integerDivide(double factor) const override;
    BorderRadiusGeometry* modulus(double factor) const override;

    std::string toString() const override;
    bool operator==(const BorderRadiusGeometry& other) const override;
    int hashCode() const override;

    BorderRadius* resolve(TextDirection direction) const override;
    BorderRadiusType getType() const override;

private:
    Radius topStart_;
    Radius topEnd_;
    Radius bottomStart_;
    Radius bottomEnd_;
};

class _MixedBorderRadius : public BorderRadiusGeometry {
public:
    _MixedBorderRadius(
        const Radius& topLeft,
        const Radius& topRight,
        const Radius& bottomLeft,
        const Radius& bottomRight,
        const Radius& topStart,
        const Radius& topEnd,
        const Radius& bottomStart,
        const Radius& bottomEnd
    );

    Radius topLeft() const override;
    Radius topRight() const override;
    Radius bottomLeft() const override;
    Radius bottomRight() const override;
    Radius topStart() const override;
    Radius topEnd() const override;
    Radius bottomStart() const override;
    Radius bottomEnd() const override;

    BorderRadiusGeometry* subtract(const BorderRadiusGeometry& other) const override;
    BorderRadiusGeometry* add(const BorderRadiusGeometry& other) const override;
    BorderRadiusGeometry* negate() const override;
    BorderRadiusGeometry* scale(double factor) const override;
    BorderRadiusGeometry* divide(double factor) const override;
    BorderRadiusGeometry* integerDivide(double factor) const override;
    BorderRadiusGeometry* modulus(double factor) const override;

    std::string toString() const override;
    bool operator==(const BorderRadiusGeometry& other) const override;
    int hashCode() const override;

    BorderRadius* resolve(TextDirection direction) const override;
    BorderRadiusType getType() const override;

private:
    Radius topLeft_;
    Radius topRight_;
    Radius bottomLeft_;
    Radius bottomRight_;
    Radius topStart_;
    Radius topEnd_;
    Radius bottomStart_;
    Radius bottomEnd_;
};

} // namespace keels

// Custom hash function for Radius
namespace std {
template <>
struct hash<keels::Radius> {
    std::size_t operator()(const keels::Radius& radius) const {
        return std::hash<double>()(radius.x()) ^ std::hash<double>()(radius.y());
    }
};
} // namespace std

#endif // BORDER_RADIUS_H
