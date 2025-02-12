#ifndef BOX_BORDER_H
#define BOX_BORDER_H

#include "borders.h"
#include <string>
#include <cmath>
#include <iostream>
#include <typeinfo>
#include "edge_insets.h"
#include <memory>

namespace keels {

enum class BoxShape {
    rectangle,
    circle
};

class BoxBorder : public ShapeBorder {
public:
    BoxBorder(const BorderSide& side = BorderSide::none);

    virtual BorderSide getTop() const = 0;
    virtual BorderSide getBottom() const = 0;
    virtual bool isUniform() const = 0;

    std::shared_ptr<ShapeBorder> add(std::shared_ptr<ShapeBorder> other, bool reversed = false) override = 0;

    std::shared_ptr<ShapeBorder> scale(double t) override = 0;

    std::shared_ptr<ShapeBorder> lerpFrom(std::shared_ptr<ShapeBorder> a, double t) override;
    std::shared_ptr<ShapeBorder> lerpTo(std::shared_ptr<ShapeBorder> b, double t) override;

    std::string getInnerPath(const std::string& rect, const std::string& textDirection) const override = 0;
    std::string getOuterPath(const std::string& rect, const std::string& textDirection) const override = 0;

    void paintInterior(const std::string& canvas, const std::string& rect, const std::string& paint, const std::string& textDirection) const override = 0;
    bool preferPaintInterior() const override = 0;

    void paint(const std::string& canvas, const std::string& rect, const std::string& textDirection) const override {
        paint(canvas, rect, textDirection, BoxShape::rectangle, "0");
    }

    virtual void paint(const std::string& canvas, const std::string& rect, const std::string& textDirection, BoxShape shape = BoxShape::rectangle, const std::string& borderRadius = "0") const = 0;

    virtual bool operator==(const BoxBorder& other) const = 0;
    virtual bool operator!=(const BoxBorder& other) const = 0;

    virtual int getHashCode() const = 0;
    std::string toString() const override = 0;

protected:
    static void _paintUniformBorderWithRadius(const std::string& canvas, const std::string& rect, const BorderSide& side, const std::string& borderRadius);
    static void _paintUniformBorderWithCircle(const std::string& canvas, const std::string& rect, const BorderSide& side);
    static void _paintUniformBorderWithRectangle(const std::string& canvas, const std::string& rect, const BorderSide& side);
};

class Border : public BoxBorder {
public:
    Border(const BorderSide& top = BorderSide::none, const BorderSide& right = BorderSide::none, const BorderSide& bottom = BorderSide::none, const BorderSide& left = BorderSide::none);
    static Border fromBorderSide(const BorderSide& side);
    static Border symmetric(const BorderSide& side1, const BorderSide& side2);
    static Border merge(const Border& a, const Border& b);
    Border operator+(const Border& other) const;
    BorderSide getTop() const override { return top_; }
    BorderSide getBottom() const override { return bottom_; }
    BorderSide getRight() const { return right_; }
    BorderSide getLeft() const { return left_; }
    bool isUniform() const override;

    std::shared_ptr<ShapeBorder> add(std::shared_ptr<ShapeBorder> other, bool reversed = false) override;

    std::shared_ptr<ShapeBorder> scale(double t) override;

    std::shared_ptr<ShapeBorder> lerpFrom(std::shared_ptr<ShapeBorder> a, double t) override;
    std::shared_ptr<ShapeBorder> lerpTo(std::shared_ptr<ShapeBorder> b, double t) override;

    std::string getInnerPath(const std::string& rect, const std::string& textDirection) const override;
    std::string getOuterPath(const std::string& rect, const std::string& textDirection) const override;

    void paintInterior(const std::string& canvas, const std::string& rect, const std::string& paint, const std::string& textDirection) const override;
    bool preferPaintInterior() const override;

    void paint(const std::string& canvas, const std::string& rect, const std::string& textDirection, BoxShape shape = BoxShape::rectangle, const std::string& borderRadius = "0") const override;

    bool operator==(const BoxBorder& other) const override;
    bool operator!=(const BoxBorder& other) const override;

    int getHashCode() const override;
    std::string toString() const override;

    virtual BorderType getBorderType() const override {
        return BorderType::Border;
    }

    static Border all(double width, BorderStyle style = BorderStyle::solid, double strokeAlign = -1.0) {
        BorderSide side(Color(0xFF000000), width, style, strokeAlign);
        return Border(side, side, side, side);
    }

    EdgeInsets dimensions() const;

private:
    BorderSide top_;
    BorderSide right_;
    BorderSide bottom_;
    BorderSide left_;

    bool _colorIsUniform() const;
    bool _widthIsUniform() const;
    bool _styleIsUniform() const;
    bool _strokeAlignIsUniform() const;
};

class BorderDirectional : public BoxBorder {
public:
    BorderDirectional(const BorderSide& top = BorderSide::none, const BorderSide& start = BorderSide::none, const BorderSide& end = BorderSide::none, const BorderSide& bottom = BorderSide::none);

    BorderSide getTop() const override { return top_; }
    BorderSide getBottom() const override { return bottom_; }
    bool isUniform() const override;

    std::shared_ptr<ShapeBorder> add(std::shared_ptr<ShapeBorder> other, bool reversed = false) override;

    std::shared_ptr<ShapeBorder> scale(double t) override;

    std::shared_ptr<ShapeBorder> lerpFrom(std::shared_ptr<ShapeBorder> a, double t) override;
    std::shared_ptr<ShapeBorder> lerpTo(std::shared_ptr<ShapeBorder> b, double t) override;

    std::string getInnerPath(const std::string& rect, const std::string& textDirection) const override;
    std::string getOuterPath(const std::string& rect, const std::string& textDirection) const override;

    void paintInterior(const std::string& canvas, const std::string& rect, const std::string& paint, const std::string& textDirection) const override;
    bool preferPaintInterior() const override;

    void paint(const std::string& canvas, const std::string& rect, const std::string& textDirection, BoxShape shape = BoxShape::rectangle, const std::string& borderRadius = "0") const override;

    bool operator==(const BoxBorder& other) const override;
    bool operator!=(const BoxBorder& other) const override;

    int getHashCode() const override;
    std::string toString() const override;

    virtual BorderType getBorderType() const override {
        return BorderType::BorderDirectional;
    }

    EdgeInsetsDirectional dimensions() const;

private:
    BorderSide top_;
    BorderSide start_;
    BorderSide end_;
    BorderSide bottom_;

    bool _colorIsUniform() const;
    bool _widthIsUniform() const;
    bool _styleIsUniform() const;
    bool _strokeAlignIsUniform() const;
};

} // namespace keels

#endif // BOX_BORDER_H