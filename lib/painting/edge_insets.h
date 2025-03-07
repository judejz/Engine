#ifndef EDGE_INSETS_H
#define EDGE_INSETS_H

#include "include/core/SkRect.h"
#include "include/core/SkPoint.h"
#include <string>
#include <algorithm>
#include <cmath>
#include "alignment.h"
#include "basic_types.h"
#include "flutter/lib/base/geometry.h"

namespace keels {

enum class EdgeType {
    Insets,
    InsetsDirectional,
    _MixedInsets
};

class EdgeInsets; // Forward declaration
class EdgeInsetsGeometry {
public:
    virtual ~EdgeInsetsGeometry() = default;

    virtual double left() const = 0;
    virtual double top() const = 0;
    virtual double right() const = 0;
    virtual double bottom() const = 0;
    virtual double start() const = 0;
    virtual double end() const = 0;

    virtual bool isNonNegative() const = 0;
    virtual double horizontal() const = 0;
    virtual double vertical() const = 0;
    virtual double along(Axis axis) const = 0;
    virtual SkSize collapsedSize() const = 0;
    virtual std::shared_ptr<EdgeInsetsGeometry> flipped() const = 0;
    virtual SkSize inflateSize(const SkSize& size) const = 0;
    virtual SkSize deflateSize(const SkSize& size) const = 0;
    virtual std::shared_ptr<EdgeInsetsGeometry> subtract(const EdgeInsetsGeometry& other) const = 0;
    virtual std::shared_ptr<EdgeInsetsGeometry> add(const EdgeInsetsGeometry& other) const = 0;
    virtual std::shared_ptr<EdgeInsetsGeometry> clamp(const EdgeInsetsGeometry& min, const EdgeInsetsGeometry& max) const = 0;
    virtual std::shared_ptr<EdgeInsetsGeometry> operator+(const EdgeInsetsGeometry& other) const = 0;
    virtual std::shared_ptr<EdgeInsetsGeometry> operator-(const EdgeInsetsGeometry& other) const = 0;
    virtual std::shared_ptr<EdgeInsetsGeometry> operator-() const = 0;
    virtual std::shared_ptr<EdgeInsetsGeometry> operator*(double other) const = 0;
    virtual std::shared_ptr<EdgeInsetsGeometry> operator/(double other) const = 0;
    virtual std::shared_ptr<EdgeInsetsGeometry> operator/(int other) const = 0;
    virtual std::shared_ptr<EdgeInsetsGeometry> operator%(double other) const = 0;
    virtual std::string toString() const = 0;
    virtual bool operator==(const EdgeInsetsGeometry& other) const = 0;
    virtual bool operator!=(const EdgeInsetsGeometry& other) const = 0;
    virtual EdgeType getType() const = 0;
    virtual int hashCode() const = 0;

    virtual EdgeInsets resolve(TextDirection direction) const = 0;

    static std::shared_ptr<EdgeInsetsGeometry> lerp(const std::shared_ptr<EdgeInsetsGeometry>& a, const std::shared_ptr<EdgeInsetsGeometry>& b, double t);
    virtual std::shared_ptr<EdgeInsetsGeometry> clone() const = 0;
};

class EdgeInsets : public EdgeInsetsGeometry {
public:
    EdgeInsets(double left, double top, double right, double bottom);
    EdgeInsets(double value);
    static EdgeInsets fromLTRB(double left, double top, double right, double bottom);
    static EdgeInsets symmetric(double vertical, double horizontal);
    static EdgeInsets all(double value);
    static const EdgeInsets zero;
    // static EdgeInsets fromWindowPadding(WindowPadding padding, double devicePixelRatio);
    // static EdgeInsets fromViewPadding(ViewPadding padding, double devicePixelRatio);
    double left() const override;
    double top() const override;
    double right() const override;
    double bottom() const override;
    double start() const override;
    double end() const override;
    Offset topLeft() const;
    Offset topRight() const;
    Offset bottomLeft() const;
    Offset bottomRight() const;

    bool isNonNegative() const override;
    double horizontal() const override;
    double vertical() const override;
    double along(Axis axis) const override;
    SkSize collapsedSize() const override;
    std::shared_ptr<EdgeInsetsGeometry> flipped() const override;
    SkSize inflateSize(const SkSize& size) const override;
    SkSize deflateSize(const SkSize& size) const override;
    std::shared_ptr<EdgeInsetsGeometry> subtract(const EdgeInsetsGeometry& other) const override;
    std::shared_ptr<EdgeInsetsGeometry> add(const EdgeInsetsGeometry& other) const override;
    std::shared_ptr<EdgeInsetsGeometry> clamp(const EdgeInsetsGeometry& min, const EdgeInsetsGeometry& max) const override;
    std::shared_ptr<EdgeInsetsGeometry> operator+(const EdgeInsetsGeometry& other) const override;
    std::shared_ptr<EdgeInsetsGeometry> operator-(const EdgeInsetsGeometry& other) const override;
    std::shared_ptr<EdgeInsetsGeometry> operator-() const override;
    std::shared_ptr<EdgeInsetsGeometry> operator*(double other) const override;
    std::shared_ptr<EdgeInsetsGeometry> operator/(double other) const override;
    std::shared_ptr<EdgeInsetsGeometry> operator/(int other) const override;
    std::shared_ptr<EdgeInsetsGeometry> operator%(double other) const override;
    std::string toString() const override;
    bool operator==(const EdgeInsetsGeometry& other) const override;
    bool operator!=(const EdgeInsetsGeometry& other) const override;
    EdgeType getType() const override;
    int hashCode() const override;
    static std::shared_ptr<EdgeInsets> lerp(std::shared_ptr<EdgeInsets> a, std::shared_ptr<EdgeInsets> b, double t);

    EdgeInsets resolve(TextDirection direction) const override;
    std::shared_ptr<EdgeInsetsGeometry> clone() const override;
    Rect inflateRect(const Rect& rect) const;
    Rect deflateRect(const Rect& rect) const;
    EdgeInsets copyWith(double left, double top, double right, double bottom) const;

private:
    double left_;
    double top_;
    double right_;
    double bottom_;
};

class EdgeInsetsDirectional : public EdgeInsetsGeometry {
public:
    EdgeInsetsDirectional(double start, double top, double end, double bottom);
    EdgeInsetsDirectional(double val);

    double left() const override;
    double top() const override;
    double right() const override;
    double bottom() const override;
    double start() const override;
    double end() const override;

    bool isNonNegative() const override;
    double horizontal() const override;
    double vertical() const override;
    double along(Axis axis) const override;
    SkSize collapsedSize() const override;
    std::shared_ptr<EdgeInsetsGeometry> flipped() const override;
    SkSize inflateSize(const SkSize& size) const override;
    SkSize deflateSize(const SkSize& size) const override;
    std::shared_ptr<EdgeInsetsGeometry> subtract(const EdgeInsetsGeometry& other) const override;
    std::shared_ptr<EdgeInsetsGeometry> add(const EdgeInsetsGeometry& other) const override;
    std::shared_ptr<EdgeInsetsGeometry> clamp(const EdgeInsetsGeometry& min, const EdgeInsetsGeometry& max) const override;
    std::shared_ptr<EdgeInsetsGeometry> operator+(const EdgeInsetsGeometry& other) const override;
    std::shared_ptr<EdgeInsetsGeometry> operator-(const EdgeInsetsGeometry& other) const override;
    std::shared_ptr<EdgeInsetsGeometry> operator-() const override;
    std::shared_ptr<EdgeInsetsGeometry> operator*(double other) const override;
    std::shared_ptr<EdgeInsetsGeometry> operator/(double other) const override;
    std::shared_ptr<EdgeInsetsGeometry> operator/(int other) const override;
    std::shared_ptr<EdgeInsetsGeometry> operator%(double other) const override;
    std::string toString() const override;
    bool operator==(const EdgeInsetsGeometry& other) const override;
    bool operator!=(const EdgeInsetsGeometry& other) const override;
    EdgeType getType() const override;
    int hashCode() const override;

    EdgeInsets resolve(TextDirection direction) const override;
    std::shared_ptr<EdgeInsetsGeometry> clone() const override;
    EdgeInsetsDirectional copyWith(double start, double top, double end, double bottom) const;

private:
    double start_;
    double top_;
    double end_;
    double bottom_;
};

class _MixedEdgeInsets : public EdgeInsetsGeometry {
public:
    _MixedEdgeInsets(double left, double right, double start, double end, double top, double bottom);

    double left() const override;
    double top() const override;
    double right() const override;
    double bottom() const override;
    double start() const override;
    double end() const override;

    bool isNonNegative() const override;
    double horizontal() const override;
    double vertical() const override;
    double along(Axis axis) const override;
    SkSize collapsedSize() const override;
    std::shared_ptr<EdgeInsetsGeometry> flipped() const override;
    SkSize inflateSize(const SkSize& size) const override;
    SkSize deflateSize(const SkSize& size) const override;
    std::shared_ptr<EdgeInsetsGeometry> subtract(const EdgeInsetsGeometry& other) const override;
    std::shared_ptr<EdgeInsetsGeometry> add(const EdgeInsetsGeometry& other) const override;
    std::shared_ptr<EdgeInsetsGeometry> clamp(const EdgeInsetsGeometry& min, const EdgeInsetsGeometry& max) const override;
    std::shared_ptr<EdgeInsetsGeometry> operator+(const EdgeInsetsGeometry& other) const override;
    std::shared_ptr<EdgeInsetsGeometry> operator-(const EdgeInsetsGeometry& other) const override;
    std::shared_ptr<EdgeInsetsGeometry> operator-() const override;
    std::shared_ptr<EdgeInsetsGeometry> operator*(double other) const override;
    std::shared_ptr<EdgeInsetsGeometry> operator/(double other) const override;
    std::shared_ptr<EdgeInsetsGeometry> operator/(int other) const override;
    std::shared_ptr<EdgeInsetsGeometry> operator%(double other) const override;
    std::string toString() const override;
    bool operator==(const EdgeInsetsGeometry& other) const override;
    bool operator!=(const EdgeInsetsGeometry& other) const override;
    EdgeType getType() const override;
    int hashCode() const override;

    EdgeInsets resolve(TextDirection direction) const override;
    std::shared_ptr<EdgeInsetsGeometry> clone() const override;

private:
    double left_;
    double right_;
    double start_;
    double end_;
    double top_;
    double bottom_;
};
} // namespace keels
#endif // EDGE_INSETS_H