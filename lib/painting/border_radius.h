#ifndef BORDER_RADIUS_H
#define BORDER_RADIUS_H

#include <string>
#include <cmath>
#include <functional>
#include <iostream>
#include <memory>
#include "flutter/lib/base/geometry.h"
#include "alignment.h"

namespace keels {
enum class BorderRadiusType {
    BorderRadius,
    BorderRadiusDirectional,
    MixedBorderRadius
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

    virtual std::shared_ptr<BorderRadiusGeometry> subtract(const BorderRadiusGeometry& other) const = 0;
    virtual std::shared_ptr<BorderRadiusGeometry> add(const BorderRadiusGeometry& other) const = 0;
    virtual std::shared_ptr<BorderRadiusGeometry> operator-() const = 0;
    virtual std::shared_ptr<BorderRadiusGeometry> operator*(double factor) const = 0;
    virtual std::shared_ptr<BorderRadiusGeometry> operator/(double factor) const = 0;
    virtual std::shared_ptr<BorderRadiusGeometry> floorDiv(double factor) const = 0;
    virtual std::shared_ptr<BorderRadiusGeometry> operator%(double factor) const = 0;

    virtual std::string toString() const = 0;
    virtual bool operator==(const BorderRadiusGeometry& other) const = 0;
    virtual bool operator!=(const BorderRadiusGeometry& other) const = 0;
    virtual int hashCode() const = 0;

    static std::shared_ptr<BorderRadiusGeometry> lerp(std::shared_ptr<BorderRadiusGeometry> a,
                                                      std::shared_ptr<BorderRadiusGeometry> b,
                                                      double t);
    virtual std::shared_ptr<BorderRadius> resolve(TextDirection direction) const = 0;
    virtual BorderRadiusType getType() const = 0;
};

class BorderRadius : public BorderRadiusGeometry {
public:
    BorderRadius(const Radius& radius);
    BorderRadius(const Radius& topLeft, const Radius& topRight, const Radius& bottomLeft, const Radius& bottomRight);
    static BorderRadius zero;
    static BorderRadius circular(double radius);
    Radius topLeft() const override;
    Radius topRight() const override;
    Radius bottomLeft() const override;
    Radius bottomRight() const override;
    Radius topStart() const override;
    Radius topEnd() const override;
    Radius bottomStart() const override;
    Radius bottomEnd() const override;

    std::shared_ptr<BorderRadiusGeometry> subtract(const BorderRadiusGeometry& other) const override;
    std::shared_ptr<BorderRadiusGeometry> add(const BorderRadiusGeometry& other) const override;
    std::shared_ptr<BorderRadiusGeometry> operator-() const override;
    std::shared_ptr<BorderRadiusGeometry> operator*(double factor) const override;
    std::shared_ptr<BorderRadiusGeometry> operator/(double factor) const override;
    std::shared_ptr<BorderRadiusGeometry> floorDiv(double factor) const override;
    std::shared_ptr<BorderRadiusGeometry> operator%(double factor) const override;

    std::string toString() const override;
    bool operator==(const BorderRadiusGeometry& other) const override;
    bool operator!=(const BorderRadiusGeometry& other) const override;
    int hashCode() const override;

    std::shared_ptr<BorderRadius> resolve(TextDirection direction) const override;

    BorderRadius copyWith(const Radius& topLeft, const Radius& topRight, const Radius& bottomLeft, const Radius& bottomRight) const;
    BorderRadiusType getType() const override;
    RRect toRRect(const Rect& rect) const;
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

    std::shared_ptr<BorderRadiusGeometry> subtract(const BorderRadiusGeometry& other) const override;
    std::shared_ptr<BorderRadiusGeometry> add(const BorderRadiusGeometry& other) const override;
    std::shared_ptr<BorderRadiusGeometry> operator-() const override;
    std::shared_ptr<BorderRadiusGeometry> operator*(double factor) const override;
    std::shared_ptr<BorderRadiusGeometry> operator/(double factor) const override;
    std::shared_ptr<BorderRadiusGeometry> floorDiv(double factor) const override;
    std::shared_ptr<BorderRadiusGeometry> operator%(double factor) const override;

    std::string toString() const override;
    bool operator==(const BorderRadiusGeometry& other) const override;
    bool operator!=(const BorderRadiusGeometry& other) const override;
    int hashCode() const override;

    std::shared_ptr<BorderRadius> resolve(TextDirection direction) const override;
    BorderRadiusType getType() const override;

    static BorderRadius circular(double radius);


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

    std::shared_ptr<BorderRadiusGeometry> subtract(const BorderRadiusGeometry& other) const override;
    std::shared_ptr<BorderRadiusGeometry> add(const BorderRadiusGeometry& other) const override;
    std::shared_ptr<BorderRadiusGeometry> operator-() const override;
    std::shared_ptr<BorderRadiusGeometry> operator*(double factor) const override;
    std::shared_ptr<BorderRadiusGeometry> operator/(double factor) const override;
    std::shared_ptr<BorderRadiusGeometry> floorDiv(double factor) const override;
    std::shared_ptr<BorderRadiusGeometry> operator%(double factor) const override;

    std::string toString() const override;
    bool operator==(const BorderRadiusGeometry& other) const override;
    bool operator!=(const BorderRadiusGeometry& other) const override;
    int hashCode() const override;

    std::shared_ptr<BorderRadius> resolve(TextDirection direction) const override;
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
        return std::hash<double>()(radius.x) ^ std::hash<double>()(radius.y);
    }
};
} // namespace std

#endif // BORDER_RADIUS_H