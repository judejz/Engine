#ifndef BORDERS_H
#define BORDERS_H

#include <iostream>
#include <string>
#include <vector>
#include <cassert>
#include <cmath>
#include <memory>
#include "alignment.h"
#include "edge_insets.h"
#include "flutter/lib/base/geometry.h"
#include "flutter/lib/ui/painting/paint.h"
#include "flutter/lib/ui/painting/canvas.h"
#include "flutter/lib/ui/painting/path.h"
#include "flutter/lib/ui/painting.h"

namespace keels {

enum class BorderStyle {
    none,
    solid
};

class BorderSide {
public:
    BorderSide(const Color& color = Color(0xFF000000), double width = 1.0, BorderStyle style = BorderStyle::solid, double strokeAlign = -1.0);

    static BorderSide merge(const BorderSide& a, const BorderSide& b);
    static BorderSide lerp(const BorderSide& a, const BorderSide& b, double t);

    Color color_;
    double width_;
    BorderStyle style_;
    double strokeAlign_;

    static const BorderSide none;
    static double strokeAlignInside;
    static double strokeAlignCenter;
    static double strokeAlignOutside;

    static bool canMerge(const BorderSide& a, const BorderSide& b);

    double getStrokeInset() const;
    double getStrokeOutset() const;
    double getStrokeOffset() const;

    bool operator==(const BorderSide& other) const;
    bool operator!=(const BorderSide& other) const;
    BorderSide operator+(const BorderSide& other) const;

    friend std::ostream& operator<<(std::ostream& os, const BorderSide& side);

    std::string toString() const;
    BorderSide scale(double t) const;
    BorderSide copyWith(const Color& color = Color(0xFF000000), double width = 1.0,
                        BorderStyle style = BorderStyle::solid, double strokeAlign = -1.0) const;
    // Paint toPaint() const;

private:
    static Color lerpColor(const Color& a, const Color& b, double t);
};

enum class BorderType {
    Stadium,
    StadiumToCircle,
    StadiumToRoundedRectangle,
    Outlined,
    RoundedRectangle,
    RoundedRectangleToCircle,
    Shape,
    Border,
    BorderDirectional,
    LinearBorder,
    Circle,
    None,
};

class ShapeBorder {
public:
    virtual ~ShapeBorder() = default;

    virtual std::shared_ptr<EdgeInsetsGeometry> getDimensions() const;
    virtual std::shared_ptr<ShapeBorder> add(std::shared_ptr<ShapeBorder> other, bool reversed = false);
    std::shared_ptr<ShapeBorder> operator+(std::shared_ptr<ShapeBorder> other);

    virtual std::shared_ptr<ShapeBorder> scale(double t) = 0;

    virtual std::shared_ptr<ShapeBorder> lerpFrom(std::shared_ptr<ShapeBorder> a, double t);
    virtual std::shared_ptr<ShapeBorder> lerpTo(std::shared_ptr<ShapeBorder> b, double t);

    static std::shared_ptr<ShapeBorder> lerp(std::shared_ptr<ShapeBorder> a, std::shared_ptr<ShapeBorder> b, double t);

    virtual std::string getOuterPath(const std::string& rect, const std::string& textDirection) const = 0;
    virtual std::string getInnerPath(const std::string& rect, const std::string& textDirection) const = 0;

    virtual void paintInterior(const std::string& canvas, const std::string& rect, const std::string& paint, const std::string& textDirection) const;
    virtual bool preferPaintInterior() const;

    virtual void paint(const std::string& canvas, const std::string& rect, const std::string& textDirection) const = 0;
    virtual BorderType getBorderType() const {
        return BorderType::None;
    }

    virtual std::string toString() const;

    bool operator==(const ShapeBorder& other) const;
    bool operator!=(const ShapeBorder& other) const;
};

class OutlinedBorder : public ShapeBorder {
public:
    OutlinedBorder(const BorderSide& side = BorderSide::none);

    std::shared_ptr<EdgeInsetsGeometry> getDimensions() const override;

    BorderSide side_;

    std::shared_ptr<OutlinedBorder> copyWith(const BorderSide& side);

    std::shared_ptr<ShapeBorder> scale(double t) override;

    std::shared_ptr<ShapeBorder> lerpFrom(std::shared_ptr<ShapeBorder> a, double t) override;
    std::shared_ptr<ShapeBorder> lerpTo(std::shared_ptr<ShapeBorder> b, double t) override;

    static std::shared_ptr<OutlinedBorder> lerp(std::shared_ptr<OutlinedBorder> a, std::shared_ptr<OutlinedBorder> b, double t);

    std::string getOuterPath(const std::string& rect, const std::string& textDirection) const override;
    std::string getInnerPath(const std::string& rect, const std::string& textDirection) const override;

    void paint(const std::string& canvas, const std::string& rect, const std::string& textDirection) const override;

    std::string toString() const override;
    virtual BorderType getBorderType() const override {
        return BorderType::Outlined;
    }
};

class _CompoundBorder : public ShapeBorder {
public:
    _CompoundBorder(const std::vector<std::shared_ptr<ShapeBorder>>& borders);

    std::vector<std::shared_ptr<ShapeBorder>> borders_;

    std::shared_ptr<EdgeInsetsGeometry> getDimensions() const override;

    std::shared_ptr<ShapeBorder> add(std::shared_ptr<ShapeBorder> other, bool reversed = false) override;

    std::shared_ptr<ShapeBorder> scale(double t) override;

    std::shared_ptr<ShapeBorder> lerpFrom(std::shared_ptr<ShapeBorder> a, double t) override;
    std::shared_ptr<ShapeBorder> lerpTo(std::shared_ptr<ShapeBorder> b, double t) override;

    static std::shared_ptr<_CompoundBorder> lerp(std::shared_ptr<ShapeBorder> a, std::shared_ptr<ShapeBorder> b, double t);

    std::string getInnerPath(const std::string& rect, const std::string& textDirection) const override;
    std::string getOuterPath(const std::string& rect, const std::string& textDirection) const override;

    void paintInterior(const std::string& canvas, const std::string& rect, const std::string& paint, const std::string& textDirection) const override;
    bool preferPaintInterior() const override;

    void paint(const std::string& canvas, const std::string& rect, const std::string& textDirection) const override;

    bool operator==(const _CompoundBorder& other) const;
    bool operator!=(const _CompoundBorder& other) const;

    std::string toString() const override;
};

} // namespace keels

// Custom hash specialization for BorderSide
namespace std {
    template <>
    struct hash<keels::BorderSide> {
        size_t operator()(const keels::BorderSide& side) const {
            return hash<keels::Color>()(side.color_) ^ hash<double>()(side.width_) ^ hash<int>()(static_cast<int>(side.style_)) ^ hash<double>()(side.strokeAlign_);
        }
    };
}

#endif // BORDERS_H