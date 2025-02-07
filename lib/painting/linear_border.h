#ifndef LINEAR_BORDER_H
#define LINEAR_BORDER_H

#include "borders.h"
#include <string>
#include <cmath>
#include <iostream>
#include <memory>

namespace keels {

class LinearBorderEdge {
public:
    LinearBorderEdge(double size = 1.0, double alignment = 0.0);

    double getSize() const { return size_; }
    double getAlignment() const { return alignment_; }

    static std::shared_ptr<LinearBorderEdge> lerp(std::shared_ptr<LinearBorderEdge> a, std::shared_ptr<LinearBorderEdge> b, double t);

    bool operator==(const LinearBorderEdge& other) const;
    bool operator!=(const LinearBorderEdge& other) const;

    int getHashCode() const;
    std::string toString() const;

private:
    double size_;
    double alignment_;
};

class LinearBorder : public OutlinedBorder {
public:
    LinearBorder(const BorderSide& side = BorderSide::none, std::shared_ptr<LinearBorderEdge> start = nullptr, std::shared_ptr<LinearBorderEdge> end = nullptr, std::shared_ptr<LinearBorderEdge> top = nullptr, std::shared_ptr<LinearBorderEdge> bottom = nullptr);

    static LinearBorder start(const BorderSide& side = BorderSide::none, double alignment = 0.0, double size = 1.0);
    static LinearBorder end(const BorderSide& side = BorderSide::none, double alignment = 0.0, double size = 1.0);
    static LinearBorder top(const BorderSide& side = BorderSide::none, double alignment = 0.0, double size = 1.0);
    static LinearBorder bottom(const BorderSide& side = BorderSide::none, double alignment = 0.0, double size = 1.0);

    static const LinearBorder none;

    std::shared_ptr<LinearBorderEdge> getStart() const { return start_; }
    std::shared_ptr<LinearBorderEdge> getEnd() const { return end_; }
    std::shared_ptr<LinearBorderEdge> getTop() const { return top_; }
    std::shared_ptr<LinearBorderEdge> getBottom() const { return bottom_; }

    std::shared_ptr<ShapeBorder> scale(double t) override;

    std::shared_ptr<EdgeInsetsGeometry> getDimensions() const override;

    std::shared_ptr<ShapeBorder> lerpFrom(std::shared_ptr<ShapeBorder> a, double t) override;
    std::shared_ptr<ShapeBorder> lerpTo(std::shared_ptr<ShapeBorder> b, double t) override;

    LinearBorder copyWith(const BorderSide& side, std::shared_ptr<LinearBorderEdge> start, std::shared_ptr<LinearBorderEdge> end, std::shared_ptr<LinearBorderEdge> top, std::shared_ptr<LinearBorderEdge> bottom);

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
    std::shared_ptr<LinearBorderEdge> start_;
    std::shared_ptr<LinearBorderEdge> end_;
    std::shared_ptr<LinearBorderEdge> top_;
    std::shared_ptr<LinearBorderEdge> bottom_;
};

} // namespace keels

#endif // LINEAR_BORDER_H