#ifndef BOX_DECORATION_H
#define BOX_DECORATION_H

#include "decoration.h"
#include "border_radius.h"
#include "box_border.h"
#include "box_shadow.h"
#include "colors.h"
#include "decoration_image.h"
#include "gradient.h"
#include <memory>
#include <vector>
#include <optional>

namespace keels {

class BoxDecoration : public Decoration {
public:
    BoxDecoration(const std::optional<Color>& color = std::nullopt,
                  const std::optional<std::shared_ptr<DecorationImage>>& image = std::nullopt,
                  const std::optional<std::shared_ptr<BoxBorder>>& border = std::nullopt,
                  const std::optional<std::shared_ptr<BorderRadiusGeometry>>& borderRadius = std::nullopt,
                  const std::optional<std::vector<BoxShadow>>& boxShadow = std::nullopt,
                  const std::optional<std::shared_ptr<Gradient>>& gradient = std::nullopt,
                  const std::optional<BlendMode>& backgroundBlendMode = std::nullopt,
                  BoxShape shape = BoxShape::rectangle);

    std::shared_ptr<BoxDecoration> copyWith(
        const std::optional<Color>& color = std::nullopt,
        const std::optional<std::shared_ptr<DecorationImage>>& image = std::nullopt,
        const std::optional<std::shared_ptr<BoxBorder>>& border = std::nullopt,
        const std::optional<std::shared_ptr<BorderRadiusGeometry>>& borderRadius = std::nullopt,
        const std::optional<std::vector<BoxShadow>>& boxShadow = std::nullopt,
        const std::optional<std::shared_ptr<Gradient>>& gradient = std::nullopt,
        const std::optional<BlendMode>& backgroundBlendMode = std::nullopt,
        const std::optional<BoxShape>& shape = std::nullopt) const;

    bool debugAssertIsValid() const /*override*/;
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
    void debugFillProperties() const /*override*/;
    bool hitTest(const Size& size, const Offset& position, const std::optional<TextDirection>& textDirection = std::nullopt) const override;
    std::shared_ptr<BoxPainter> createBoxPainter(std::function<void()> onChanged = nullptr) override;

    std::optional<Color> color() const { return color_; }
    std::optional<std::shared_ptr<DecorationImage>> image() const { return image_; }
    std::optional<std::shared_ptr<BoxBorder>> border() const { return border_; }
    std::optional<std::shared_ptr<BorderRadiusGeometry>> borderRadius() const { return borderRadius_; }
    std::optional<std::vector<BoxShadow>> boxShadow() const { return boxShadow_; }
    std::optional<std::shared_ptr<Gradient>> gradient() const { return gradient_; }
    std::optional<BlendMode> backgroundBlendMode() const { return backgroundBlendMode_; }
    BoxShape shape() const { return shape_; }

private:
    std::optional<Color> color_;
    std::optional<std::shared_ptr<DecorationImage>> image_;
    std::optional<std::shared_ptr<BoxBorder>> border_;
    std::optional<std::shared_ptr<BorderRadiusGeometry>> borderRadius_;
    std::optional<std::vector<BoxShadow>> boxShadow_;
    std::optional<std::shared_ptr<Gradient>> gradient_;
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
    BoxDecoration decoration_;
    std::shared_ptr<flutter::Paint> cachedBackgroundPaint_;
    std::optional<Rect> rectForCachedBackgroundPaint_;
    std::shared_ptr<DecorationImagePainter> imagePainter_;

    std::shared_ptr<flutter::Paint> getBackgroundPaint(const Rect& rect, const std::optional<TextDirection>& textDirection);
    void paintBox(flutter::Canvas& canvas, const Rect& rect, const flutter::Paint& paint, const std::optional<TextDirection>& textDirection);
    void paintShadows(flutter::Canvas& canvas, const Rect& rect, const std::optional<TextDirection>& textDirection);
    void paintBackgroundColor(flutter::Canvas& canvas, const Rect& rect, const std::optional<TextDirection>& textDirection);
    void paintBackgroundImage(flutter::Canvas& canvas, const Rect& rect, const ImageConfiguration& configuration);
};

} // namespace keels

#endif // BOX_DECORATION_H