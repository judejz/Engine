#ifndef BOX_DECORATION_H
#define BOX_DECORATION_H

#include "decoration.h"
#include "border_radius.h"
#include "box_border.h"
#include "box_shadow.h"
#include "colors.h"
#include "decoration_image.h"
#include "gradient.h"
#include "flutter/lib/ui/painting.h"
#include <memory>
#include <vector>
#include <optional>

namespace keels {

class BoxDecoration : public Decoration {
public:
    // 构造函数
    BoxDecoration(
        std::shared_ptr<Color> color = nullptr,
        std::shared_ptr<DecorationImage> image = nullptr,
        std::shared_ptr<BoxBorder> border = nullptr,
        std::shared_ptr<BorderRadiusGeometry> borderRadius = nullptr,
        std::optional<std::vector<BoxShadow>> boxShadow = std::nullopt,
        std::shared_ptr<Gradient> gradient = nullptr,
        std::optional<BlendMode> backgroundBlendMode = std::nullopt,
        BoxShape shape = BoxShape::rectangle);

    // copyWith 方法
    std::shared_ptr<BoxDecoration> copyWith(
        std::shared_ptr<Color> color = nullptr,
        std::shared_ptr<DecorationImage> image = nullptr,
        std::shared_ptr<BoxBorder> border = nullptr,
        std::shared_ptr<BorderRadiusGeometry> borderRadius = nullptr,
        std::optional<std::vector<BoxShadow>> boxShadow = std::nullopt,
        std::shared_ptr<Gradient> gradient = nullptr,
        std::optional<BlendMode> backgroundBlendMode = std::nullopt,
        std::optional<BoxShape> shape = std::nullopt) const;

    bool debugAssertIsValid() const;
    std::shared_ptr<EdgeInsetsGeometry> padding() const override;
    fml::RefPtr<Path> getClipPath(const Rect& rect, TextDirection textDirection) const override;
    std::shared_ptr<BoxDecoration> scale(double factor) const;
    bool isComplex() const override;
    std::shared_ptr<Decoration> lerpFrom(const std::shared_ptr<Decoration>& a, double t) const override;
    std::shared_ptr<Decoration> lerpTo(const std::shared_ptr<Decoration>& b, double t) const override;
    static std::shared_ptr<BoxDecoration> lerp(const std::shared_ptr<BoxDecoration>& a,
                                              const std::shared_ptr<BoxDecoration>& b,
                                              double t);
    bool operator==(const BoxDecoration& other) const;
    std::size_t hashCode() const;
    void debugFillProperties() const;
    bool hitTest(const Size& size, const Offset& position, const std::optional<TextDirection>& textDirection = std::nullopt) const override;
    std::shared_ptr<BoxPainter> createBoxPainter(std::function<void()> onChanged = nullptr) override;

    // 访问器方法
    std::shared_ptr<Color> color() const { return color_; }
    std::shared_ptr<DecorationImage> image() const { return image_; }
    std::shared_ptr<BoxBorder> border() const { return border_; }
    std::shared_ptr<BorderRadiusGeometry> borderRadius() const { return borderRadius_; }
    std::optional<std::vector<BoxShadow>> boxShadow() const { return boxShadow_; }
    std::shared_ptr<Gradient> gradient() const { return gradient_; }
    std::optional<BlendMode> backgroundBlendMode() const { return backgroundBlendMode_; }
    BoxShape shape() const { return shape_; }

private:
    // 成员变量
    std::shared_ptr<Color> color_;
    std::shared_ptr<DecorationImage> image_;
    std::shared_ptr<BoxBorder> border_;
    std::shared_ptr<BorderRadiusGeometry> borderRadius_;
    std::optional<std::vector<BoxShadow>> boxShadow_;
    std::shared_ptr<Gradient> gradient_;
    std::optional<BlendMode> backgroundBlendMode_;
    BoxShape shape_;
};

class _BoxDecorationPainter : public BoxPainter {
public:
    _BoxDecorationPainter(const BoxDecoration& decoration, std::function<void()> onChanged);

    void paint(flutter::Canvas& canvas, const Offset& offset, const ImageConfiguration& configuration) override;
    void dispose() override;
    std::string toString() const;

private:
    const BoxDecoration& decoration_;
    std::shared_ptr<Paint> cachedBackgroundPaint_;
    std::optional<Rect> rectForCachedBackgroundPaint_;
    std::shared_ptr<DecorationImagePainter> imagePainter_;

    std::shared_ptr<Paint> getBackgroundPaint(const Rect& rect, const std::optional<TextDirection>& textDirection);
    void paintBox(flutter::Canvas& canvas, const Rect& rect, const Paint& paint, const std::optional<TextDirection>& textDirection);
    void paintShadows(flutter::Canvas& canvas, const Rect& rect, const std::optional<TextDirection>& textDirection);
    void paintBackgroundColor(flutter::Canvas& canvas, const Rect& rect, const std::optional<TextDirection>& textDirection);
    void paintBackgroundImage(flutter::Canvas& canvas, const Rect& rect, const ImageConfiguration& configuration);
};

} // namespace keels

#endif // BOX_DECORATION_Hß