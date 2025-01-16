#ifndef LINEAR_BORDER_H
#define LINEAR_BORDER_H

#include "borders.h"
#include <string>
#include <cmath>
#include <iostream>
namespace keels {
class LinearBorderEdge {
public:
    LinearBorderEdge(double size = 1.0, double alignment = 0.0);

    double getSize() const { return size_; }
    double getAlignment() const { return alignment_; }

    static LinearBorderEdge* lerp(LinearBorderEdge* a, LinearBorderEdge* b, double t);

    bool operator==(const LinearBorderEdge& other) const;
    bool operator!=(const LinearBorderEdge& other) const;

    int getHashCode() const;
    std::string toString() const;

private:
    double size_;
    double alignment_;
};

class EdgeInsetsGeometry {
public:
    EdgeInsetsGeometry(double left = 0.0, double top = 0.0, double right = 0.0, double bottom = 0.0)
        : left_(left), top_(top), right_(right), bottom_(bottom) {}

    static EdgeInsetsGeometry fromSTEB(double start, double top, double end, double bottom) {
        return EdgeInsetsGeometry(start, top, end, bottom);
    }

    double left_;
    double top_;
    double right_;
    double bottom_;
};

class LinearBorder : public OutlinedBorder {
public:
    LinearBorder(const BorderSide& side = BorderSide::none, LinearBorderEdge* start = nullptr, LinearBorderEdge* end = nullptr, LinearBorderEdge* top = nullptr, LinearBorderEdge* bottom = nullptr);

    static LinearBorder start(const BorderSide& side = BorderSide::none, double alignment = 0.0, double size = 1.0);
    static LinearBorder end(const BorderSide& side = BorderSide::none, double alignment = 0.0, double size = 1.0);
    static LinearBorder top(const BorderSide& side = BorderSide::none, double alignment = 0.0, double size = 1.0);
    static LinearBorder bottom(const BorderSide& side = BorderSide::none, double alignment = 0.0, double size = 1.0);

    static const LinearBorder none;

    LinearBorderEdge* getStart() const { return start_; }
    LinearBorderEdge* getEnd() const { return end_; }
    LinearBorderEdge* getTop() const { return top_; }
    LinearBorderEdge* getBottom() const { return bottom_; }

    ShapeBorder* scale(double t) override;

    std::string getDimensions() const override;

    ShapeBorder* lerpFrom(ShapeBorder* a, double t) override;
    ShapeBorder* lerpTo(ShapeBorder* b, double t) override;

    LinearBorder copyWith(const BorderSide& side, LinearBorderEdge* start, LinearBorderEdge* end, LinearBorderEdge* top, LinearBorderEdge* bottom);

    std::string getInnerPath(const std::string& rect, const std::string& textDirection) const override;
    std::string getOuterPath(const std::string& rect, const std::string& textDirection) const override;

    void paint(const std::string& canvas, const std::string& rect, const std::string& textDirection) const override;

    bool operator==(const LinearBorder& other) const;
    bool operator!=(const LinearBorder& other) const;

    int getHashCode() const;
    std::string toString() const override;

    virtual BorderType getBorderType() const override {
        return BorderType::LinearBorder;
    }

private:
    LinearBorderEdge* start_;
    LinearBorderEdge* end_;
    LinearBorderEdge* top_;
    LinearBorderEdge* bottom_;
};
} // namespace keels
#endif // LINEAR_BORDER_H