#ifndef BOX_BORDER_H
#define BOX_BORDER_H

#include "borders.h"
#include <string>
#include <cmath>
#include <iostream>
#include <typeinfo>
#include "edge_insets.h"
#include <memory>
#include <set>
#include <algorithm>
#include <sstream>
#include "border_radius.h"

namespace keels {

enum class BoxShape {
    rectangle,
    circle
};

class BoxBorder : public ShapeBorder {
public:
    BoxBorder() = default;
    virtual ~BoxBorder() = default;

    virtual BorderSide getTop() const = 0;
    virtual BorderSide getBottom() const = 0;
    virtual bool isUniform() const = 0;
    virtual BorderType getBorderType() const override { return BorderType::BoxBorder; } // Added getBorderType

    std::shared_ptr<ShapeBorder> add(std::shared_ptr<ShapeBorder> other, bool reversed = false) override;

    std::shared_ptr<ShapeBorder> scale(double t) override = 0;

    std::shared_ptr<ShapeBorder> lerpFrom(std::shared_ptr<ShapeBorder> a, double t) override;
    std::shared_ptr<ShapeBorder> lerpTo(std::shared_ptr<ShapeBorder> b, double t) override;
    static std::shared_ptr<BoxBorder> lerp(std::shared_ptr<BoxBorder> a, std::shared_ptr<BoxBorder> b, double t);

    fml::RefPtr<Path> getOuterPath(const Rect& rect,
                                           const std::optional<TextDirection>& textDirection = std::nullopt) const override;
    fml::RefPtr<Path> getInnerPath(const Rect& rect,
                                           const std::optional<TextDirection>& textDirection = std::nullopt) const override;

    virtual void paintInterior(flutter::Canvas& canvas, const Rect& rect, const Paint& paint,
                               const std::optional<TextDirection>& textDirection = std::nullopt) const override;
    virtual bool preferPaintInterior() const override;

    virtual void paint(flutter::Canvas& canvas, const Rect& rect,
               const std::optional<TextDirection>& textDirection = std::nullopt) const override;

    // Additional method for BoxBorder-specific painting (not overriding ShapeBorder)
    virtual void paintBox(flutter::Canvas& canvas, const Rect& rect,
                          const std::optional<TextDirection>& textDirection = std::nullopt,
                          BoxShape shape = BoxShape::rectangle,
                          std::shared_ptr<BorderRadius> borderRadius = nullptr) const = 0;

    virtual bool operator==(const ShapeBorder& other) const override;
    virtual bool operator!=(const ShapeBorder& other) const override;

    virtual size_t getHashCode() const override = 0;
    std::string toString() const override = 0;

protected:
    static void _paintUniformBorderWithRadius(flutter::Canvas& canvas, const Rect& rect, const BorderSide& side, const BorderRadius& borderRadius);
    static void paintNonUniformBorder(
        flutter::Canvas& canvas,
        const Rect& rect,
        std::shared_ptr<BorderRadius> borderRadius,
        const std::optional<TextDirection>& textDirection,
        BoxShape shape,
        BorderSide top,
        BorderSide right,
        BorderSide bottom,
        BorderSide left,
        const Color& color
    );
    static RRect _inflateRRect(const RRect& rect, const EdgeInsets& insets);
    static RRect _deflateRRect(const RRect& rect, const EdgeInsets& insets);
    static void _paintUniformBorderWithCircle(flutter::Canvas& canvas, const Rect& rect, const BorderSide& side);
    static void _paintUniformBorderWithRectangle(flutter::Canvas& canvas, const Rect& rect, const BorderSide& side);
    static void paintBorder(flutter::Canvas& canvas, const Rect& rect,
                            const BorderSide& top = BorderSide::none,
                            const BorderSide& right = BorderSide::none,
                            const BorderSide& bottom = BorderSide::none,
                            const BorderSide& left = BorderSide::none);
};

class Border : public BoxBorder {
public:
    Border(BorderSide top = BorderSide::none, BorderSide right = BorderSide::none, BorderSide bottom = BorderSide::none, BorderSide left = BorderSide::none);
    Border(const Border& other);
    Border& operator=(const Border& other);
    static Border fromBorderSide(const BorderSide& side);
    static Border symmetric(BorderSide vertical = BorderSide::none, BorderSide horizontal = BorderSide::none);
    static Border merge(const Border& a, const Border& b);
    std::shared_ptr<ShapeBorder> add(std::shared_ptr<ShapeBorder> other, bool reversed = false) override;
    BorderSide getTop() const override { return top_; }
    BorderSide getBottom() const override { return bottom_; }
    BorderSide getRight() const { return right_; }
    BorderSide getLeft() const { return left_; }
    std::shared_ptr<EdgeInsetsGeometry> getDimensions() const override;
    bool isUniform() const override;
    BorderType getBorderType() const override { return BorderType::Border; } // Override getBorderType

    std::shared_ptr<ShapeBorder> scale(double t) override;

    std::shared_ptr<ShapeBorder> lerpFrom(std::shared_ptr<ShapeBorder> a, double t) override;
    std::shared_ptr<ShapeBorder> lerpTo(std::shared_ptr<ShapeBorder> b, double t) override;
    static std::shared_ptr<Border> lerp(std::shared_ptr<Border> a, std::shared_ptr<Border> b, double t);

    fml::RefPtr<Path> getOuterPath(const Rect& rect,
                                           const std::optional<TextDirection>& textDirection = std::nullopt) const override;
    fml::RefPtr<Path> getInnerPath(const Rect& rect,
                                           const std::optional<TextDirection>& textDirection = std::nullopt) const override;

    void paintInterior(flutter::Canvas& canvas, const Rect& rect, const Paint& paint,
                       const std::optional<TextDirection>& textDirection = std::nullopt) const override;
    bool preferPaintInterior() const override;
    void paint(flutter::Canvas& canvas, const Rect& rect,
               const std::optional<TextDirection>& textDirection = std::nullopt) const override;
    void paintBox(flutter::Canvas& canvas, const Rect& rect,
                  const std::optional<TextDirection>& textDirection = std::nullopt,
                  BoxShape shape = BoxShape::rectangle,
                  std::shared_ptr<BorderRadius> borderRadius = nullptr) const override;

    bool operator==(const ShapeBorder& other) const override;
    bool operator!=(const ShapeBorder& other) const override;

    size_t getHashCode() const override;
    std::string toString() const override;


    static Border all(const Color& color = Color(0xFF000000), double width = 1.0, BorderStyle style = BorderStyle::solid, double strokeAlign = BorderSide::strokeAlignInside);

    BorderSide top_;
    BorderSide right_;
    BorderSide bottom_;
    BorderSide left_;
private:
    bool _colorIsUniform() const;
    bool _widthIsUniform() const;
    bool _styleIsUniform() const;
    bool _strokeAlignIsUniform() const;
    std::set<Color> _distinctVisibleColors() const;
    bool _hasHairlineBorder() const;
};

class BorderDirectional : public BoxBorder {
public:
    BorderDirectional(BorderSide top = BorderSide::none, BorderSide start = BorderSide::none, BorderSide end = BorderSide::none, BorderSide bottom = BorderSide::none);
    BorderDirectional(const BorderDirectional& other);
    BorderDirectional& operator=(const BorderDirectional& other);
    BorderSide getTop() const override { return top_; }
    BorderSide getBottom() const override { return bottom_; }
    BorderSide getStart() const { return start_; }
    BorderSide getEnd() const { return end_; }
    std::shared_ptr<EdgeInsetsGeometry> getDimensions() const override;
    bool isUniform() const override;
    BorderType getBorderType() const override { return BorderType::BorderDirectional; } // Override getBorderType
    static BorderDirectional merge(const BorderDirectional& a, const BorderDirectional& b);

    std::shared_ptr<ShapeBorder> add(std::shared_ptr<ShapeBorder> other, bool reversed = false) override;

    std::shared_ptr<ShapeBorder> scale(double t) override;

    std::shared_ptr<ShapeBorder> lerpFrom(std::shared_ptr<ShapeBorder> a, double t) override;
    std::shared_ptr<ShapeBorder> lerpTo(std::shared_ptr<ShapeBorder> b, double t) override;
    static std::shared_ptr<BorderDirectional> lerp(std::shared_ptr<BorderDirectional> a, std::shared_ptr<BorderDirectional> b, double t);

    fml::RefPtr<Path> getOuterPath(const Rect& rect,
                                           const std::optional<TextDirection>& textDirection = std::nullopt) const override;
    fml::RefPtr<Path> getInnerPath(const Rect& rect,
                                           const std::optional<TextDirection>& textDirection = std::nullopt) const override;

    void paintInterior(flutter::Canvas& canvas, const Rect& rect, const Paint& paint,
                       const std::optional<TextDirection>& textDirection = std::nullopt) const override;
    bool preferPaintInterior() const override;

    void paint(flutter::Canvas& canvas, const Rect& rect,
               const std::optional<TextDirection>& textDirection = std::nullopt) const override;
    void paintBox(flutter::Canvas& canvas, const Rect& rect,
                  const std::optional<TextDirection>& textDirection = std::nullopt,
                  BoxShape shape = BoxShape::rectangle,
                  std::shared_ptr<BorderRadius> borderRadius = nullptr) const override;

    bool operator==(const ShapeBorder& other) const override;
    bool operator!=(const ShapeBorder& other) const override;

    size_t getHashCode() const override;
    std::string toString() const override;

    BorderSide top_;
    BorderSide start_;
    BorderSide end_;
    BorderSide bottom_;
private:
    bool _colorIsUniform() const;
    bool _widthIsUniform() const;
    bool _styleIsUniform() const;
    bool _strokeAlignIsUniform() const;
    std::set<Color> _distinctVisibleColors() const;
    bool _hasHairlineBorder() const;
};

} // namespace keels

#endif // BOX_BORDER_H