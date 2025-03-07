#ifndef BORDERS_H
#define BORDERS_H

#include <iostream>
#include <string>
#include <vector>
#include <list> // Changed from <vector> for _CompoundBorder
#include <cassert>
#include <cmath>
#include <memory>
#include <optional> // Added for std::optional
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
    BorderSide operator+(const BorderSide& other) const;  // Keep this!

    friend std::ostream& operator<<(std::ostream& os, const BorderSide& side);

    std::string toString() const;
    BorderSide scale(double t) const;
    BorderSide copyWith(const Color& color = Color(0xFF000000), double width = 1.0,
                        BorderStyle style = BorderStyle::solid, double strokeAlign = -1.0) const;
    Paint toPaint() const;

    size_t getHashCode() const;

private:
    static Color lerpColor(const Color& a, const Color& b, double t);
};

enum class BorderType {  //keep this
    Stadium,
    StadiumToCircle,
    StadiumToRoundedRectangle,
    Outlined,
    RoundedRectangle,
    RoundedRectangleToCircle,
    Shape,
    BoxBorder,
    Border,
    BorderDirectional,
    LinearBorder,
    Circle,
    BeveledRectangleBorder,
    ContinuousRectangleBorder,
    Oval,
    Star,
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

    virtual fml::RefPtr<Path> getOuterPath(const Rect& rect, const std::optional<TextDirection>& textDirection = std::nullopt) const = 0; // Corrected parameter types
    virtual fml::RefPtr<Path> getInnerPath(const Rect& rect, const std::optional<TextDirection>& textDirection = std::nullopt) const = 0; // Corrected parameter types

    virtual void paintInterior(flutter::Canvas& canvas, const Rect& rect, const Paint& paint, const std::optional<TextDirection>& textDirection = std::nullopt) const; // Corrected parameter types
    virtual bool preferPaintInterior() const;

    virtual void paint(flutter::Canvas& canvas, const Rect& rect, const std::optional<TextDirection>& textDirection = std::nullopt) const = 0;// Corrected parameter types
    virtual BorderType getBorderType() const { //keep this
        return BorderType::None;
    }


    virtual std::string toString() const;
    virtual size_t getHashCode() const{
        return  0;
    };

    // These *should* be virtual, even if the base class doesn't define them.
    // Derived classes will want to override them.
    virtual bool operator==(const ShapeBorder& other) const = 0; // Make pure virtual
    virtual bool operator!=(const ShapeBorder& other) const = 0; // Make pure virtual
};

class OutlinedBorder : public ShapeBorder {
public:
    OutlinedBorder(const BorderSide& side = BorderSide::none);

    std::shared_ptr<EdgeInsetsGeometry> getDimensions() const override;

    BorderSide side_;

    virtual std::shared_ptr<OutlinedBorder> copyWith(const BorderSide& side); // Changed return type

    std::shared_ptr<ShapeBorder> scale(double t) override;

    std::shared_ptr<ShapeBorder> lerpFrom(std::shared_ptr<ShapeBorder> a, double t) override;
    std::shared_ptr<ShapeBorder> lerpTo(std::shared_ptr<ShapeBorder> b, double t) override;

    static std::shared_ptr<OutlinedBorder> lerp(std::shared_ptr<OutlinedBorder> a, std::shared_ptr<OutlinedBorder> b, double t); // Changed return type
    std::string toString() const override;

     virtual BorderType getBorderType() const override { //keep this
        return BorderType::Outlined;
    }
    bool operator==(const ShapeBorder& other) const override; // Keep these, implementation exists
    bool operator!=(const ShapeBorder& other) const override;
    //Add virtual overrides, since the cpp implements them.
    virtual fml::RefPtr<Path> getOuterPath(const Rect& rect, const std::optional<TextDirection>& textDirection = std::nullopt) const override;
    virtual fml::RefPtr<Path> getInnerPath(const Rect& rect, const std::optional<TextDirection>& textDirection = std::nullopt) const override;
    void paint(flutter::Canvas& canvas, const Rect& rect, const std::optional<TextDirection>& textDirection = std::nullopt) const override;

};

class _CompoundBorder : public ShapeBorder {
public:
    _CompoundBorder(const std::vector<std::shared_ptr<ShapeBorder>>& borders);

    std::list<std::shared_ptr<ShapeBorder>> borders_; // Changed to std::list

    std::shared_ptr<EdgeInsetsGeometry> getDimensions() const override;

    std::shared_ptr<ShapeBorder> add(std::shared_ptr<ShapeBorder> other, bool reversed = false) override;

    std::shared_ptr<ShapeBorder> scale(double t) override;

    std::shared_ptr<ShapeBorder> lerpFrom(std::shared_ptr<ShapeBorder> a, double t) override;
    std::shared_ptr<ShapeBorder> lerpTo(std::shared_ptr<ShapeBorder> b, double t) override;

    static std::shared_ptr<_CompoundBorder> lerp(std::shared_ptr<ShapeBorder> a, std::shared_ptr<ShapeBorder> b, double t);

    //Corrected overrides.
    fml::RefPtr<Path> getOuterPath(const Rect& rect, const std::optional<TextDirection>& textDirection = std::nullopt) const override;
    fml::RefPtr<Path> getInnerPath(const Rect& rect, const std::optional<TextDirection>& textDirection = std::nullopt) const override;
    void paintInterior(flutter::Canvas& canvas, const Rect& rect, const Paint& paint, const std::optional<TextDirection>& textDirection = std::nullopt) const override;
    void paint(flutter::Canvas& canvas, const Rect& rect, const std::optional<TextDirection>& textDirection = std::nullopt) const override;
    bool preferPaintInterior() const override;


    bool operator==(const ShapeBorder& other) const override; // Keep these, implementation exists
    bool operator!=(const ShapeBorder& other) const override;

    std::string toString() const override;
};

/// Paints a border around the given rectangle on the canvas.
///
/// The four sides can be independently specified. They are painted in the order
/// top, right, bottom, left. This is only notable if the widths of the borders
/// and the size of the given rectangle are such that the border sides will
/// overlap each other. No effort is made to optimize the rendering of uniform
/// borders (where all the borders have the same configuration); to render a
/// uniform border, consider using [Canvas.drawRect] directly.
///
/// See also:
///
///  * [paintImage], which paints an image in a rectangle on a canvas.
///  * [Border], which uses this function to paint its border when the border is
///    not uniform.
///  * [BoxDecoration], which describes its border using the [Border] class.
void paintBorder(
    Canvas& canvas,
    const Rect& rect,
    const BorderSide& top = BorderSide::none,
    const BorderSide& right = BorderSide::none,
    const BorderSide& bottom = BorderSide::none,
    const BorderSide& left = BorderSide::none
);

} // namespace keels

// Custom hash specialization for BorderSide (Keep this)
namespace std {
    template <>
    struct hash<keels::BorderSide> {
        size_t operator()(const keels::BorderSide& side) const {
            return hash<keels::Color>()(side.color_) ^ hash<double>()(side.width_) ^ hash<int>()(static_cast<int>(side.style_)) ^ hash<double>()(side.strokeAlign_);
        }
    };
}

#endif // BORDERS_H