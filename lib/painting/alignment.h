#ifndef ALIGNMENT_H
#define ALIGNMENT_H

#include <string>
#include <cmath>
#include <cassert>
#include <memory>
#include "flutter/lib/base/geometry.h"
#include "flutter/lib/ui/semantics.h"

namespace keels {

enum class AlignmentType {
    Alignment,
    AlignmentDirectional,
    MixedAlignment,
    Fractional
};

class Alignment;

class AlignmentGeometry {
public:
    virtual ~AlignmentGeometry() = default;

    virtual std::shared_ptr<AlignmentGeometry> add(const AlignmentGeometry& other) const = 0;
    virtual std::shared_ptr<AlignmentGeometry> operator-(const AlignmentGeometry& other) const = 0;
    virtual std::shared_ptr<AlignmentGeometry> operator+(const AlignmentGeometry& other) const = 0;
    virtual std::shared_ptr<AlignmentGeometry> operator-() const = 0;
    virtual std::shared_ptr<AlignmentGeometry> operator*(double other) const = 0;
    virtual std::shared_ptr<AlignmentGeometry> operator/(double other) const = 0;
    virtual std::shared_ptr<AlignmentGeometry> operator/(int other) const = 0;
    virtual std::shared_ptr<AlignmentGeometry> operator%(double other) const = 0;

    static std::shared_ptr<AlignmentGeometry> lerp(const std::shared_ptr<AlignmentGeometry>& a, const std::shared_ptr<AlignmentGeometry>& b, double t);

    virtual Alignment resolve(TextDirection direction) const = 0;

    virtual std::string toString() const = 0;

    virtual bool operator==(const AlignmentGeometry& other) const = 0;
    virtual int hashCode() const = 0;

    virtual AlignmentType getType() const = 0;

    virtual double getX() const = 0;
    virtual double getStart() const = 0;
    virtual double getY() const = 0;
};

class Alignment : public AlignmentGeometry {
public:
    Alignment(double x, double y) : x_(x), y_(y) {}

    static const Alignment topLeft;
    static const Alignment topCenter;
    static const Alignment topRight;
    static const Alignment centerLeft;
    static const Alignment center;
    static const Alignment centerRight;
    static const Alignment bottomLeft;
    static const Alignment bottomCenter;
    static const Alignment bottomRight;

    std::shared_ptr<AlignmentGeometry> add(const AlignmentGeometry& other) const override;
    std::shared_ptr<AlignmentGeometry> operator-(const AlignmentGeometry& other) const override;
    std::shared_ptr<AlignmentGeometry> operator+(const AlignmentGeometry& other) const override;
    std::shared_ptr<AlignmentGeometry> operator-() const override;
    std::shared_ptr<AlignmentGeometry> operator*(double other) const override;
    std::shared_ptr<AlignmentGeometry> operator/(double other) const override;
    std::shared_ptr<AlignmentGeometry> operator/(int other) const override;
    std::shared_ptr<AlignmentGeometry> operator%(double other) const override;

    static std::shared_ptr<Alignment> lerp(const std::shared_ptr<Alignment>& a, const std::shared_ptr<Alignment>& b, double t);

    Alignment resolve(TextDirection direction) const override;

    std::string toString() const override;

    bool operator==(const AlignmentGeometry& other) const override;
    int hashCode() const override;

    virtual AlignmentType getType() const override { return AlignmentType::Alignment; }

    double getX() const override { return x_; }
    double getStart() const override { return 0.0; }
    double getY() const override { return y_; }

    /// Returns the offset that is this fraction in the direction of the given offset.
    Offset alongOffset(const Offset& other) const;

    /// Returns the offset that is this fraction within the given size.
    Offset alongSize(const Size& other) const;

    Offset withinRect(const Rect& rect) const {
        double halfWidth = rect.width() / 2.0;
        double halfHeight = rect.height() / 2.0;
        return Offset(
            rect.left + halfWidth + x_ * halfWidth,
            rect.top + halfHeight + y_ * halfHeight
        );
    }

    Rect inscribe(Size size, Rect rect) const {
        double halfWidthDelta = (rect.width() - size.width()) / 2.0;
        double halfHeightDelta = (rect.height() - size.height()) / 2.0;
        return Rect::fromLTWH(
            rect.left + halfWidthDelta + x_ * halfWidthDelta,
            rect.top + halfHeightDelta + y_ * halfHeightDelta,
            size.width(),
            size.height()
        );
    }

private:
    double x_;
    double y_;
};

class AlignmentDirectional : public AlignmentGeometry {
public:
    AlignmentDirectional(double start, double y) : start_(start), y_(y) {}

    static const AlignmentDirectional topStart;
    static const AlignmentDirectional topCenter;
    static const AlignmentDirectional topEnd;
    static const AlignmentDirectional centerStart;
    static const AlignmentDirectional center;
    static const AlignmentDirectional centerEnd;
    static const AlignmentDirectional bottomStart;
    static const AlignmentDirectional bottomCenter;
    static const AlignmentDirectional bottomEnd;

    std::shared_ptr<AlignmentGeometry> add(const AlignmentGeometry& other) const override;
    std::shared_ptr<AlignmentGeometry> operator-(const AlignmentGeometry& other) const override;
    std::shared_ptr<AlignmentGeometry> operator+(const AlignmentGeometry& other) const override;
    std::shared_ptr<AlignmentGeometry> operator-() const override;
    std::shared_ptr<AlignmentGeometry> operator*(double other) const override;
    std::shared_ptr<AlignmentGeometry> operator/(double other) const override;
    std::shared_ptr<AlignmentGeometry> operator/(int other) const override;
    std::shared_ptr<AlignmentGeometry> operator%(double other) const override;

    static std::shared_ptr<AlignmentDirectional> lerp(const std::shared_ptr<AlignmentDirectional>& a, const std::shared_ptr<AlignmentDirectional>& b, double t);

    Alignment resolve(TextDirection direction) const override;

    std::string toString() const override;

    bool operator==(const AlignmentGeometry& other) const override;
    int hashCode() const override;

    AlignmentType getType() const override { return AlignmentType::AlignmentDirectional; }

    double getX() const override { return 0.0; }
    double getStart() const override { return start_; }
    double getY() const override { return y_; }

private:
    double start_;
    double y_;
};

class _MixedAlignment : public AlignmentGeometry {
public:
    _MixedAlignment(double x, double start, double y) : x_(x), start_(start), y_(y) {}

    std::shared_ptr<AlignmentGeometry> add(const AlignmentGeometry& other) const override;
    std::shared_ptr<AlignmentGeometry> operator-(const AlignmentGeometry& other) const override;
    std::shared_ptr<AlignmentGeometry> operator+(const AlignmentGeometry& other) const override;
    std::shared_ptr<AlignmentGeometry> operator-() const override;
    std::shared_ptr<AlignmentGeometry> operator*(double other) const override;
    std::shared_ptr<AlignmentGeometry> operator/(double other) const override;
    std::shared_ptr<AlignmentGeometry> operator/(int other) const override;
    std::shared_ptr<AlignmentGeometry> operator%(double other) const override;

    Alignment resolve(TextDirection direction) const override;

    std::string toString() const override;

    bool operator==(const AlignmentGeometry& other) const override;
    int hashCode() const override;

    AlignmentType getType() const override { return AlignmentType::MixedAlignment; }

    double getX() const override { return x_; }
    double getStart() const override { return start_; }
    double getY() const override { return y_; }

private:
    double x_;
    double start_;
    double y_;
};
} // namespace keels
#endif // ALIGNMENT_H
