#ifndef BORDER_RADIUS_H
#define BORDER_RADIUS_H

#include <iostream>
#include <cmath>
#include <cassert>
#include <string>
namespace keels {
class Radius {
public:
    double x;
    double y;

    Radius(double x, double y) : x(x), y(y) {}

    Radius operator+(const Radius& other) const;
    Radius operator-(const Radius& other) const;
    Radius operator*(double factor) const;
    Radius operator/(double factor) const;
    Radius operator%(double factor) const;
    Radius operator/(int factor) const;
    Radius clamp(const Radius& minimum) const;
    static Radius lerp(const Radius& a, const Radius& b, double t);
    bool operator==(const Radius& other) const;
    bool operator!=(const Radius& other) const;
    friend std::ostream& operator<<(std::ostream& os, const Radius& radius);

    static constexpr Radius elliptical(double x, double y);

    static constexpr Radius circular(double radius);

    static const Radius zero;
};

class Rect {
public:
    double left;
    double top;
    double right;
    double bottom;

    Rect(double left, double top, double right, double bottom);

    double getWidth() const;
    double getHeight() const;
    friend std::ostream& operator<<(std::ostream& os, const Rect& rect);
};

class RRect {
public:
    Rect rect;
    Radius topLeft;
    Radius topRight;
    Radius bottomLeft;
    Radius bottomRight;

    RRect(const Rect& rect, const Radius& topLeft, const Radius& topRight, const Radius& bottomLeft, const Radius& bottomRight);

    static RRect fromRectAndCorners(const Rect& rect, const Radius& topLeft, const Radius& topRight, const Radius& bottomLeft, const Radius& bottomRight);
    friend std::ostream& operator<<(std::ostream& os, const RRect& rrect);
};

enum class TextDirection {
    ltr,
    rtl
};

class BorderRadiusGeometry {
public:
    virtual ~BorderRadiusGeometry() = default;

    virtual Radius getTopLeft() const = 0;
    virtual Radius getTopRight() const = 0;
    virtual Radius getBottomLeft() const = 0;
    virtual Radius getBottomRight() const = 0;
    virtual Radius getTopStart() const = 0;
    virtual Radius getTopEnd() const = 0;
    virtual Radius getBottomStart() const = 0;
    virtual Radius getBottomEnd() const = 0;

    virtual BorderRadiusGeometry* subtract(const BorderRadiusGeometry& other) const = 0;
    virtual BorderRadiusGeometry* add(const BorderRadiusGeometry& other) const = 0;
    virtual BorderRadiusGeometry* scale(double factor) const = 0;
    virtual BorderRadiusGeometry* divide(double factor) const = 0;
    virtual BorderRadiusGeometry* integerDivide(double factor) const = 0;
    virtual BorderRadiusGeometry* remainder(double factor) const = 0;

    virtual BorderRadiusGeometry* resolve(TextDirection direction) const = 0;

    virtual bool operator==(const BorderRadiusGeometry& other) const = 0;
    virtual bool operator!=(const BorderRadiusGeometry& other) const = 0;

    virtual std::string getType() const = 0;

    friend std::ostream& operator<<(std::ostream& os, const BorderRadiusGeometry& geometry);
};

class BorderRadius : public BorderRadiusGeometry {
public:
    Radius topLeft;
    Radius topRight;
    Radius bottomLeft;
    Radius bottomRight;

    BorderRadius(const Radius& topLeft, const Radius& topRight, const Radius& bottomLeft, const Radius& bottomRight);

    static BorderRadius all(const Radius& radius);
    static BorderRadius circular(double radius);
    static BorderRadius vertical(const Radius& top, const Radius& bottom);
    static BorderRadius horizontal(const Radius& left, const Radius& right);
    static BorderRadius only(const Radius& topLeft, const Radius& topRight, const Radius& bottomLeft, const Radius& bottomRight);
    static const BorderRadius zero;

    BorderRadius copyWith(const Radius& topLeft, const Radius& topRight, const Radius& bottomLeft, const Radius& bottomRight) const;
    RRect toRRect(const Rect& rect) const;

    BorderRadiusGeometry* subtract(const BorderRadiusGeometry& other) const override;
    BorderRadiusGeometry* add(const BorderRadiusGeometry& other) const override;
    BorderRadiusGeometry* scale(double factor) const override;
    BorderRadiusGeometry* divide(double factor) const override;
    BorderRadiusGeometry* integerDivide(double factor) const override;
    BorderRadiusGeometry* remainder(double factor) const override;

    static BorderRadius lerp(const BorderRadius& a, const BorderRadius& b, double t);
    BorderRadiusGeometry* resolve(TextDirection direction) const override;

    Radius getTopLeft() const override;
    Radius getTopRight() const override;
    Radius getBottomLeft() const override;
    Radius getBottomRight() const override;
    Radius getTopStart() const override;
    Radius getTopEnd() const override;
    Radius getBottomStart() const override;
    Radius getBottomEnd() const override;

    bool operator==(const BorderRadiusGeometry& other) const override;
    bool operator!=(const BorderRadiusGeometry& other) const override;

    std::string getType() const override;

    friend std::ostream& operator<<(std::ostream& os, const BorderRadius& radius);
};

class BorderRadiusDirectional : public BorderRadiusGeometry {
public:
    Radius topStart;
    Radius topEnd;
    Radius bottomStart;
    Radius bottomEnd;

    BorderRadiusDirectional(const Radius& topStart, const Radius& topEnd, const Radius& bottomStart, const Radius& bottomEnd);

    static BorderRadiusDirectional all(const Radius& radius);
    static BorderRadiusDirectional circular(double radius);
    static BorderRadiusDirectional vertical(const Radius& top, const Radius& bottom);
    static BorderRadiusDirectional horizontal(const Radius& start, const Radius& end);
    static BorderRadiusDirectional only(const Radius& topStart, const Radius& topEnd, const Radius& bottomStart, const Radius& bottomEnd);
    static const BorderRadiusDirectional zero;

    BorderRadiusGeometry* subtract(const BorderRadiusGeometry& other) const override;
    BorderRadiusGeometry* add(const BorderRadiusGeometry& other) const override;
    BorderRadiusGeometry* scale(double factor) const override;
    BorderRadiusGeometry* divide(double factor) const override;
    BorderRadiusGeometry* integerDivide(double factor) const override;
    BorderRadiusGeometry* remainder(double factor) const override;

    static BorderRadiusDirectional lerp(const BorderRadiusDirectional& a, const BorderRadiusDirectional& b, double t);
    BorderRadiusGeometry* resolve(TextDirection direction) const override;

    Radius getTopLeft() const override;
    Radius getTopRight() const override;
    Radius getBottomLeft() const override;
    Radius getBottomRight() const override;
    Radius getTopStart() const override;
    Radius getTopEnd() const override;
    Radius getBottomStart() const override;
    Radius getBottomEnd() const override;

    bool operator==(const BorderRadiusGeometry& other) const override;
    bool operator!=(const BorderRadiusGeometry& other) const override;

    std::string getType() const override;

    friend std::ostream& operator<<(std::ostream& os, const BorderRadiusDirectional& radius);
};
} // namespace keels
#endif // BORDER_RADIUS_H