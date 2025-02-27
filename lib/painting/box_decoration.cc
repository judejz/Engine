#include "box_decoration.h"
#include <cmath>
#include <cassert>

namespace keels {

BoxDecoration::BoxDecoration(const std::optional<Color>& color,
                             const std::optional<std::shared_ptr<DecorationImage>>& image,
                             const std::optional<std::shared_ptr<BoxBorder>>& border,
                             const std::optional<std::shared_ptr<BorderRadiusGeometry>>& borderRadius,
                             const std::optional<std::vector<BoxShadow>>& boxShadow,
                             const std::optional<std::shared_ptr<Gradient>>& gradient,
                             const std::optional<BlendMode>& backgroundBlendMode,
                             BoxShape shape)
    : color_(color),
      image_(image),
      border_(border),
      borderRadius_(borderRadius),
      boxShadow_(boxShadow),
      gradient_(gradient),
      backgroundBlendMode_(backgroundBlendMode),
      shape_(shape) {
    assert(!backgroundBlendMode_.has_value() || color_.has_value() || gradient_.has_value());
}

std::shared_ptr<BoxDecoration> BoxDecoration::copyWith(
    const std::optional<Color>& color,
    const std::optional<std::shared_ptr<DecorationImage>>& image,
    const std::optional<std::shared_ptr<BoxBorder>>& border,
    const std::optional<std::shared_ptr<BorderRadiusGeometry>>& borderRadius,
    const std::optional<std::vector<BoxShadow>>& boxShadow,
    const std::optional<std::shared_ptr<Gradient>>& gradient,
    const std::optional<BlendMode>& backgroundBlendMode,
    const std::optional<BoxShape>& shape) const {
    return std::make_shared<BoxDecoration>(
        color.value_or(color_),
        image.value_or(image_),
        border.value_or(border_),
        borderRadius.value_or(borderRadius_),
        boxShadow.value_or(boxShadow_),
        gradient.value_or(gradient_),
        backgroundBlendMode.value_or(backgroundBlendMode_),
        shape.value_or(shape_)
    );
}

bool BoxDecoration::debugAssertIsValid() const {
    assert(shape_ != BoxShape::circle || !borderRadius_.has_value());
    return Decoration::debugAssertIsValid();
}

std::shared_ptr<EdgeInsetsGeometry> BoxDecoration::padding() const {
    // return border_.has_value() ? border_.value()->dimensions() : std::make_shared<EdgeInsets>(0.0);
    return nullptr;
}

fml::RefPtr<Path> BoxDecoration::getClipPath(const Rect& rect, TextDirection textDirection) const {
    auto path = fml::MakeRefCounted<Path>();
    switch (shape_) {
        case BoxShape::circle: {
            Offset center = rect.center();
            double radius = rect.shortestSide() / 2.0;
            Rect square = Rect::fromCircle(center, radius);
            path->addOval(square.left, square.top, square.right, square.bottom);
            break;
        }
        case BoxShape::rectangle:
            if (borderRadius_.has_value()) {
                // path->addRRect(borderRadius_.value()->resolve(textDirection)->toRRect(rect));
            } else {
                path->addRect(rect.left, rect.top, rect.right, rect.bottom);
            }
            break;
    }
    return path;
}

std::shared_ptr<BoxDecoration> BoxDecoration::scale(double factor) const {
    // return std::make_shared<BoxDecoration>(
    //     Color::lerp(nullptr, color_, factor),
    //     DecorationImage::lerp(nullptr, image_, factor),
    //     BoxBorder::lerp(nullptr, border_, factor),
    //     BorderRadiusGeometry::lerp(nullptr, borderRadius_, factor),
    //     BoxShadow::lerpList(nullptr, boxShadow_, factor),
    //     gradient_.has_value() ? gradient_.value()->scale(factor) : std::nullopt,
    //     backgroundBlendMode_,
    //     shape_
    // );
    return nullptr;
}

bool BoxDecoration::isComplex() const {
    return boxShadow_.has_value();
}

std::shared_ptr<Decoration> BoxDecoration::lerpFrom(const std::shared_ptr<Decoration>& a, double t) const {
    if (!a) {
        return scale(t);
    }
    if (auto boxA = std::dynamic_pointer_cast<BoxDecoration>(a)) {
        return BoxDecoration::lerp(boxA, std::dynamic_pointer_cast<BoxDecoration>(std::make_shared<BoxDecoration>(*this)), t);
    }
    return Decoration::lerpFrom(a, t);
}

std::shared_ptr<Decoration> BoxDecoration::lerpTo(const std::shared_ptr<Decoration>& b, double t) const {
    if (!b) {
        return scale(1.0 - t);
    }
    if (auto boxB = std::dynamic_pointer_cast<BoxDecoration>(b)) {
        return BoxDecoration::lerp(std::dynamic_pointer_cast<BoxDecoration>(std::make_shared<BoxDecoration>(*this)), boxB, t);
    }
    return Decoration::lerpTo(b, t);
}

std::shared_ptr<BoxDecoration> BoxDecoration::lerp(const std::shared_ptr<BoxDecoration>& a,
                                                    const std::shared_ptr<BoxDecoration>& b,
                                                    double t) {
    if (a.get() == b.get()) {
        return a;
    }
    if (!a) {
        return b->scale(t);
    }
    if (!b) {
        return a->scale(1.0 - t);
    }
    if (t == 0.0) {
        return a;
    }
    if (t == 1.0) {
        return b;
    }
    // TOOD 适配成指针之后可以不用转换
    const Color* aColor = a->color_.has_value()?&a->color_.value():nullptr;
    const Color* bColor = b->color_.has_value()?&b->color_.value():nullptr;

    return std::make_shared<BoxDecoration>(
        Color::lerp(aColor, bColor, t),
        DecorationImage::lerp(a->image_, b->image_, t),
        BoxBorder::lerp(a->border_, b->border_, t),
        BorderRadiusGeometry::lerp(a->borderRadius_, b->borderRadius_, t),
        BoxShadow::lerpList(a->boxShadow_.value(), b->boxShadow_.value(), t),
        Gradient::lerp(a->gradient_.value().get(), b->gradient_.value().get(), t),
        t < 0.5 ? a->shape_ : b->shape_
    );
}

bool BoxDecoration::operator==(const BoxDecoration& other) const {
    if (this == &other) return true;
    bool boxShadowEqual = (!boxShadow_.has_value() && !other.boxShadow_.has_value()) ||
                          (boxShadow_.has_value() && other.boxShadow_.has_value() &&
                           boxShadow_->size() == other.boxShadow_->size() &&
                           std::equal(boxShadow_->begin(), boxShadow_->end(), other.boxShadow_->begin()));
    return color_ == other.color_ &&
           image_ == other.image_ &&
           border_ == other.border_ &&
           borderRadius_ == other.borderRadius_ &&
           boxShadowEqual &&
           gradient_ == other.gradient_ &&
           backgroundBlendMode_ == other.backgroundBlendMode_ &&
           shape_ == other.shape_;
}

std::size_t BoxDecoration::hashCode() const {
    // std::size_t hash = 0;
    // hash ^= color_.has_value() ? color_.value().hashCode() : 0;
    // hash ^= image_.has_value() ? image_.value()->hashCode() : 0;
    // hash ^= border_.has_value() ? border_.value()->hashCode() : 0;
    // hash ^= borderRadius_.has_value() ? borderRadius_.value()->hashCode() : 0;
    // if (boxShadow_.has_value()) {
    //     for (const auto& shadow : *boxShadow_) {
    //         hash ^= shadow.hashCode();
    //     }
    // }
    // hash ^= gradient_.has_value() ? gradient_.value()->hashCode() : 0;
    // hash ^= backgroundBlendMode_.has_value() ? static_cast<std::size_t>(backgroundBlendMode_.value()) : 0;
    // hash ^= static_cast<std::size_t>(shape_);
    // return hash;
    return 0;
}

void BoxDecoration::debugFillProperties() const {
    // Decoration::debugFillProperties();
    // Placeholder; implement diagnostics when needed
}

bool BoxDecoration::hitTest(const Size& size, const Offset& position, const std::optional<TextDirection>& textDirection) const {
    assert((Offset(0, 0) & size).contains(position));
    switch (shape_) {
        case BoxShape::rectangle:
            if (borderRadius_.has_value()) {
                // auto bounds = borderRadius_.value()->resolve(textDirection.value_or(TextDirection::LTR))->toRRect(Rect(Offset(0, 0) & size));
                // return bounds->contains(position);
            }
            return true;
        case BoxShape::circle:
            Offset center = size.center(Offset(0, 0));
            double distance = (position - center).distance();
            return distance <= std::min(size.width(), size.height()) / 2.0;
    }
    return false; // Unreachable due to enum coverage
}

std::shared_ptr<BoxPainter> BoxDecoration::createBoxPainter(std::function<void()> onChanged) {
    assert(onChanged || !image_.has_value());
    return std::make_shared<_BoxDecorationPainter>(*this, onChanged);
}

_BoxDecorationPainter::_BoxDecorationPainter(const BoxDecoration& decoration, std::function<void()> onChanged)
    : BoxPainter(onChanged), decoration_(decoration) {}

void _BoxDecorationPainter::paint(flutter::Canvas& canvas, const Offset& offset, const ImageConfiguration& configuration) {
    assert(configuration.size.has_value());
    Rect rect = Rect(offset, offset + configuration.size.value());
    auto textDirection = configuration.textDirection;
    paintShadows(canvas, rect, textDirection);
    paintBackgroundColor(canvas, rect, textDirection);
    paintBackgroundImage(canvas, rect, configuration);
    if (decoration_.border_.has_value()) {
        decoration_.border_.value()->paint(canvas, rect, decoration_.shape_,
                                           decoration_.borderRadius_.has_value() ? decoration_.borderRadius_.value()->resolve(textDirection) : nullptr,
                                           textDirection);
    }
}

void _BoxDecorationPainter::dispose() {
    if (imagePainter_) {
        imagePainter_->dispose();
    }
    BoxPainter::dispose();
}

std::string _BoxDecorationPainter::toString() const {
    std::ostringstream oss;
    oss << "BoxPainter for " << decoration_.toStringShort();
    return oss.str();
}

std::shared_ptr<flutter::Paint> _BoxDecorationPainter::getBackgroundPaint(const Rect& rect, const std::optional<TextDirection>& textDirection) {
    assert(!decoration_.gradient_.has_value() || !rectForCachedBackgroundPaint_.has_value());
    if (!cachedBackgroundPaint_ ||
        (decoration_.gradient_.has_value() && rectForCachedBackgroundPaint_ != rect)) {
        auto paint = std::make_shared<flutter::Paint>();
        if (decoration_.backgroundBlendMode_.has_value()) {
            paint->setBlendMode(static_cast<flutter::BlendMode>(decoration_.backgroundBlendMode_.value())); // Adjust BlendMode mapping
        }
        if (decoration_.color_.has_value()) {
            paint->setColor(decoration_.color_.value());
        }
        if (decoration_.gradient_.has_value()) {
            paint->setShader(decoration_.gradient_.value()->createShader(rect, textDirection));
            rectForCachedBackgroundPaint_ = rect;
        }
        cachedBackgroundPaint_ = paint;
    }
    return cachedBackgroundPaint_;
}

void _BoxDecorationPainter::paintBox(flutter::Canvas& canvas, const Rect& rect, const flutter::Paint& paint, const std::optional<TextDirection>& textDirection) {
    switch (decoration_.shape_) {
        case BoxShape::circle:
            assert(!decoration_.borderRadius_.has_value());
            Offset center = rect.center();
            double radius = rect.shortestSide() / 2.0;
            canvas.drawCircle(center, radius, paint);
            break;
        case BoxShape::rectangle:
            if (!decoration_.borderRadius_.has_value() || decoration_.borderRadius_.value()->isZero()) {
                canvas.drawRect(rect, paint);
            } else {
                canvas.drawRRect(decoration_.borderRadius_.value()->resolve(textDirection.value_or(TextDirection::LTR))->toRRect(rect), paint);
            }
            break;
    }
}

void _BoxDecorationPainter::paintShadows(flutter::Canvas& canvas, const Rect& rect, const std::optional<TextDirection>& textDirection) {
    if (!decoration_.boxShadow_.has_value()) return;
    for (const auto& boxShadow : *decoration_.boxShadow_) {
        auto paint = boxShadow.toPaint();
        Rect bounds = rect.shift(boxShadow.offset()).inflate(boxShadow.spreadRadius());
        paintBox(canvas, bounds, *paint, textDirection);
    }
}

void _BoxDecorationPainter::paintBackgroundColor(flutter::Canvas& canvas, const Rect& rect, const std::optional<TextDirection>& textDirection) {
    if (decoration_.color_.has_value() || decoration_.gradient_.has_value()) {
        paintBox(canvas, rect, *getBackgroundPaint(rect, textDirection), textDirection);
    }
}

void _BoxDecorationPainter::paintBackgroundImage(flutter::Canvas& canvas, const Rect& rect, const ImageConfiguration& configuration) {
    if (!decoration_.image_.has_value()) return;
    if (!imagePainter_) {
        imagePainter_ = decoration_.image_.value()->createPainter(onChanged_);
    }
    fml::RefPtr<Path> clipPath;
    switch (decoration_.shape_) {
        case BoxShape::circle:
            assert(!decoration_.borderRadius_.has_value());
            Offset center = rect.center();
            double radius = rect.shortestSide() / 2.0;
            Rect square = Rect::fromCircle(center, radius);
            clipPath = fml::MakeRefCounted<Path>();
            clipPath->addOval(square);
            break;
        case BoxShape::rectangle:
            if (decoration_.borderRadius_.has_value()) {
                clipPath = fml::MakeRefCounted<Path>();
                clipPath->addRRect(decoration_.borderRadius_.value()->resolve(configuration.textDirection.value_or(TextDirection::LTR))->toRRect(rect));
            }
            break;
    }
    imagePainter_->paint(canvas, rect, clipPath, configuration);
}

} // namespace keels