#ifndef EDGE_INSETS_H
#define EDGE_INSETS_H

#include "include/core/SkRect.h"
#include "include/core/SkPoint.h"
#include "border_radius.h"
#include <string>
#include <algorithm>
#include <cmath>
namespace keels {
enum class Axis {
    horizontal,
    vertical
};

//enum class TextDirection {
//    ltr,
//    rtl
//};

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
    virtual EdgeInsetsGeometry* flipped() const = 0;
    virtual SkSize inflateSize(const SkSize& size) const = 0;
    virtual SkSize deflateSize(const SkSize& size) const = 0;
    virtual EdgeInsetsGeometry* subtract(const EdgeInsetsGeometry& other) const = 0;
    virtual EdgeInsetsGeometry* add(const EdgeInsetsGeometry& other) const = 0;
    virtual EdgeInsetsGeometry* clamp(const EdgeInsetsGeometry& min, const EdgeInsetsGeometry& max) const = 0;
    virtual EdgeInsetsGeometry* operator-() const = 0;
    virtual EdgeInsetsGeometry* operator*(double other) const = 0;
    virtual EdgeInsetsGeometry* operator/(double other) const = 0;
    virtual EdgeInsetsGeometry* operator/(int other) const = 0;
    virtual EdgeInsetsGeometry* operator%(double other) const = 0;
    virtual std::string toString() const = 0;
    virtual bool operator==(const EdgeInsetsGeometry& other) const = 0;
    virtual int hashCode() const = 0;

    virtual EdgeInsets resolve(TextDirection direction) const = 0;

    static EdgeInsetsGeometry* lerp(const EdgeInsetsGeometry* a, const EdgeInsetsGeometry* b, double t);
    virtual EdgeInsetsGeometry* clone() const = 0;
};

//class EdgeInsets : public EdgeInsetsGeometry {
//public:
//    EdgeInsets(double left, double top, double right, double bottom)
//        : left_(left), top_(top), right_(right), bottom_(bottom) {}
//
//    double left() const override { return left_; }
//    double top() const override { return top_; }
//    double right() const override { return right_; }
//    double bottom() const override { return bottom_; }
//    double start() const override { return 0.0; }
//    double end() const override { return 0.0; }
//
//    bool isNonNegative() const override {
//        return left_ >= 0.0 && right_ >= 0.0 && top_ >= 0.0 && bottom_ >= 0.0;
//    }
//
//    double horizontal() const override { return left_ + right_; }
//    double vertical() const override { return top_ + bottom_; }
//    double along(Axis axis) const override {
//        return axis == Axis::horizontal ? horizontal() : vertical();
//    }
//
//    SkSize collapsedSize() const override {
//        return SkSize::Make(horizontal(), vertical());
//    }
//
//    EdgeInsetsGeometry* flipped() const override {
//        return new EdgeInsets(right_, bottom_, left_, top_);
//    }
//
//    SkSize inflateSize(const SkSize& size) const override {
//        return SkSize::Make(size.width() + horizontal(), size.height() + vertical());
//    }
//
//    SkSize deflateSize(const SkSize& size) const override {
//        return SkSize::Make(size.width() - horizontal(), size.height() - vertical());
//    }
//
//    EdgeInsetsGeometry* subtract(const EdgeInsetsGeometry& other) const override {
//        return new EdgeInsets(left_ - other.left(), top_ - other.top(), right_ - other.right(), bottom_ - other.bottom());
//    }
//
//    EdgeInsetsGeometry* add(const EdgeInsetsGeometry& other) const override {
//        return new EdgeInsets(left_ + other.left(), top_ + other.top(), right_ + other.right(), bottom_ + other.bottom());
//    }
//
//    EdgeInsetsGeometry* clamp(const EdgeInsetsGeometry& min, const EdgeInsetsGeometry& max) const override {
//        return new EdgeInsets(
//            std::clamp(left_, min.left(), max.left()),
//            std::clamp(top_, min.top(), max.top()),
//            std::clamp(right_, min.right(), max.right()),
//            std::clamp(bottom_, min.bottom(), max.bottom())
//        );
//    }
//
//    EdgeInsetsGeometry* operator-() const override {
//        return new EdgeInsets(-left_, -top_, -right_, -bottom_);
//    }
//
//    EdgeInsetsGeometry* operator*(double other) const override {
//        return new EdgeInsets(left_ * other, top_ * other, right_ * other, bottom_ * other);
//    }
//
//    EdgeInsetsGeometry* operator/(double other) const override {
//        return new EdgeInsets(left_ / other, top_ / other, right_ / other, bottom_ / other);
//    }
//
//    EdgeInsetsGeometry* operator/(int other) const override {
//        return new EdgeInsets(
//            static_cast<int>(left_ / other),
//            static_cast<int>(top_ / other),
//            static_cast<int>(right_ / other),
//            static_cast<int>(bottom_ / other)
//        );
//    }
//
//    EdgeInsetsGeometry* operator%(double other) const override {
//        return new EdgeInsets(
//            std::fmod(left_, other),
//            std::fmod(top_, other),
//            std::fmod(right_, other),
//            std::fmod(bottom_, other)
//        );
//    }
//
//    std::string toString() const override {
//        return "EdgeInsets(" + std::to_string(left_) + ", " + std::to_string(top_) + ", " + std::to_string(right_) + ", " + std::to_string(bottom_) + ")";
//    }
//
//    bool operator==(const EdgeInsetsGeometry& other) const override {
//        return left_ == other.left() && top_ == other.top() && right_ == other.right() && bottom_ == other.bottom();
//    }
//
//    int hashCode() const override {
//        return std::hash<double>()(left_) ^ std::hash<double>()(top_) ^ std::hash<double>()(right_) ^ std::hash<double>()(bottom_);
//    }
//
//    EdgeInsets resolve(TextDirection direction) const override {
//        return *this;
//    }
//
//    EdgeInsetsGeometry* clone() const override {
//        return new EdgeInsets(left_, top_, right_, bottom_);
//    }
//
//private:
//    double left_;
//    double top_;
//    double right_;
//    double bottom_;
//};

//class EdgeInsetsDirectional : public EdgeInsetsGeometry {
//public:
//    EdgeInsetsDirectional(double start, double top, double end, double bottom)
//        : start_(start), top_(top), end_(end), bottom_(bottom) {}
//
//    double left() const override { return 0.0; }
//    double top() const override { return top_; }
//    double right() const override { return 0.0; }
//    double bottom() const override { return bottom_; }
//    double start() const override { return start_; }
//    double end() const override { return end_; }
//
//    bool isNonNegative() const override {
//        return start_ >= 0.0 && top_ >= 0.0 && end_ >= 0.0 && bottom_ >= 0.0;
//    }
//
//    double horizontal() const override { return start_ + end_; }
//    double vertical() const override { return top_ + bottom_; }
//    double along(Axis axis) const override {
//        return axis == Axis::horizontal ? horizontal() : vertical();
//    }
//
//    SkSize collapsedSize() const override {
//        return SkSize::Make(horizontal(), vertical());
//    }
//
//    EdgeInsetsGeometry* flipped() const override {
//        return new EdgeInsetsDirectional(end_, bottom_, start_, top_);
//    }
//
//    SkSize inflateSize(const SkSize& size) const override {
//        return SkSize::Make(size.width() + horizontal(), size.height() + vertical());
//    }
//
//    SkSize deflateSize(const SkSize& size) const override {
//        return SkSize::Make(size.width() - horizontal(), size.height() - vertical());
//    }
//
//    EdgeInsetsGeometry* subtract(const EdgeInsetsGeometry& other) const override {
//        return new EdgeInsetsDirectional(start_ - other.start(), top_ - other.top(), end_ - other.end(), bottom_ - other.bottom());
//    }
//
//    EdgeInsetsGeometry* add(const EdgeInsetsGeometry& other) const override {
//        return new EdgeInsetsDirectional(start_ + other.start(), top_ + other.top(), end_ + other.end(), bottom_ + other.bottom());
//    }
//
//    EdgeInsetsGeometry* clamp(const EdgeInsetsGeometry& min, const EdgeInsetsGeometry& max) const override {
//        return new EdgeInsetsDirectional(
//            std::clamp(start_, min.start(), max.start()),
//            std::clamp(top_, min.top(), max.top()),
//            std::clamp(end_, min.end(), max.end()),
//            std::clamp(bottom_, min.bottom(), max.bottom())
//        );
//    }
//
//    EdgeInsetsGeometry* operator-() const override {
//        return new EdgeInsetsDirectional(-start_, -top_, -end_, -bottom_);
//    }
//
//    EdgeInsetsGeometry* operator*(double other) const override {
//        return new EdgeInsetsDirectional(start_ * other, top_ * other, end_ * other, bottom_ * other);
//    }
//
//    EdgeInsetsGeometry* operator/(double other) const override {
//        return new EdgeInsetsDirectional(start_ / other, top_ / other, end_ / other, bottom_ / other);
//    }
//
//    EdgeInsetsGeometry* operator/(int other) const override {
//        return new EdgeInsetsDirectional(
//            static_cast<int>(start_ / other),
//            static_cast<int>(top_ / other),
//            static_cast<int>(end_ / other),
//            static_cast<int>(bottom_ / other)
//        );
//    }
//
//    EdgeInsetsGeometry* operator%(double other) const override {
//        return new EdgeInsetsDirectional(
//            std::fmod(start_, other),
//            std::fmod(top_, other),
//            std::fmod(end_, other),
//            std::fmod(bottom_, other)
//        );
//    }
//
//    std::string toString() const override {
//        return "EdgeInsetsDirectional(" + std::to_string(start_) + ", " + std::to_string(top_) + ", " + std::to_string(end_) + ", " + std::to_string(bottom_) + ")";
//    }
//
//    bool operator==(const EdgeInsetsGeometry& other) const override {
//        return start_ == other.start() && top_ == other.top() && end_ == other.end() && bottom_ == other.bottom();
//    }
//
//    int hashCode() const override {
//        return std::hash<double>()(start_) ^ std::hash<double>()(top_) ^ std::hash<double>()(end_) ^ std::hash<double>()(bottom_);
//    }
//
//    EdgeInsets resolve(TextDirection direction) const override {
//        if (direction == TextDirection::rtl) {
//            return EdgeInsets(end_, top_, start_, bottom_);
//        } else {
//            return EdgeInsets(start_, top_, end_, bottom_);
//        }
//    }
//
//    EdgeInsetsGeometry* clone() const override {
//        return new EdgeInsetsDirectional(start_, top_, end_, bottom_);
//    }
//
//private:
//    double start_;
//    double top_;
//    double end_;
//    double bottom_;
//};
//} // namespace keels
#endif // EDGE_INSETS_H