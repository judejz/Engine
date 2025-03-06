#include "box_decoration.h"
#include "lib/ui/tools.h"
#include <cmath>
#include <cassert>

namespace keels {

BoxDecoration::BoxDecoration(std::shared_ptr<Color> color,
                             std::shared_ptr<DecorationImage> image,
                             std::shared_ptr<BoxBorder> border,
                             std::shared_ptr<BorderRadiusGeometry> borderRadius,
                             std::optional<std::vector<BoxShadow>> boxShadow,
                             std::shared_ptr<Gradient> gradient,
                             std::optional<BlendMode> backgroundBlendMode,
                             BoxShape shape)
    : color_(color),
      image_(image),
      border_(border),
      borderRadius_(borderRadius),
      boxShadow_(boxShadow),
      gradient_(gradient),
      backgroundBlendMode_(backgroundBlendMode),
      shape_(shape) {
  assert(!backgroundBlendMode_.has_value() || color_ != nullptr ||
         gradient_ != nullptr);
}

std::shared_ptr<BoxDecoration> BoxDecoration::copyWith(
    std::shared_ptr<Color> color,
    std::shared_ptr<DecorationImage> image,
    std::shared_ptr<BoxBorder> border,
    std::shared_ptr<BorderRadiusGeometry> borderRadius,
    std::optional<std::vector<BoxShadow>> boxShadow,
    std::shared_ptr<Gradient> gradient,
    std::optional<BlendMode> backgroundBlendMode,
    std::optional<BoxShape> shape) const {
  return std::make_shared<BoxDecoration>(
      color != nullptr ? color : color_, image != nullptr ? image : image_,
      border != nullptr ? border : border_,
      borderRadius != nullptr ? borderRadius : borderRadius_,
      boxShadow.has_value() ? boxShadow : boxShadow_,
      gradient != nullptr ? gradient : gradient_,
      backgroundBlendMode.has_value() ? backgroundBlendMode
                                      : backgroundBlendMode_,
      shape.has_value() ? shape.value() : shape_);
}

bool BoxDecoration::debugAssertIsValid() const {
  assert(shape_ != BoxShape::circle || !borderRadius_);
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
          if (borderRadius_) {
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
    if (auto boxA = std::static_pointer_cast<BoxDecoration>(a)) {
        return BoxDecoration::lerp(boxA, std::static_pointer_cast<BoxDecoration>(std::make_shared<BoxDecoration>(*this)), t);
    }
    return Decoration::lerpFrom(a, t);
}

std::shared_ptr<Decoration> BoxDecoration::lerpTo(const std::shared_ptr<Decoration>& b, double t) const {
    if (!b) {
        return scale(1.0 - t);
    }
    if (auto boxB = std::static_pointer_cast<BoxDecoration>(b)) {
        return BoxDecoration::lerp(std::static_pointer_cast<BoxDecoration>(std::make_shared<BoxDecoration>(*this)), boxB, t);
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
    const Color* aColor = a->color_ ? a->color_.get() : nullptr;
    const Color* bColor = b->color_ ? b->color_.get() : nullptr;

    return std::make_shared<BoxDecoration>(
        Color::lerp(aColor, bColor, t).has_value() ? std::make_shared<Color>(Color::lerp(aColor, bColor, t).value()): nullptr,
        DecorationImage::lerp(a->image_, b->image_, t),
        BoxBorder::lerp(a->border_, b->border_, t),
        BorderRadiusGeometry::lerp(a->borderRadius_, b->borderRadius_, t),
        BoxShadow::lerpList(a->boxShadow_.value(), b->boxShadow_.value(), t),
        Gradient::lerp(a->gradient_.get(), b->gradient_.get(), t),
        std::nullopt,
        t < 0.5 ? a->shape_ : b->shape_);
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
  std::size_t hash = 0;
  hash ^= color_ ? color_->hashCode() : 0;
  hash ^= image_ ? image_->hashCode() : 0;
  hash ^= border_ ? border_->getHashCode() : 0;
  hash ^= borderRadius_ ? borderRadius_->hashCode() : 0;
  if (boxShadow_.has_value()) {
    for (const auto& shadow : boxShadow_.value()) {
      hash ^= shadow.hashCode();
    }
  }
  hash ^= gradient_ ? gradient_->hashCode() : 0;
  hash ^= backgroundBlendMode_.has_value()
              ? static_cast<std::size_t>(backgroundBlendMode_.value())
              : 0;
  hash ^= static_cast<std::size_t>(shape_);
  return hash;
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
          if (borderRadius_) {
            // auto bounds =
            // borderRadius_.value()->resolve(textDirection.value_or(TextDirection::LTR))->toRRect(Rect(Offset(0,
            // 0) & size)); return bounds->contains(position);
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
  assert(onChanged || image_ != nullptr);
  return std::make_shared<_BoxDecorationPainter>(*this, onChanged);
}

_BoxDecorationPainter::_BoxDecorationPainter(const BoxDecoration& decoration, std::function<void()> onChanged)
    : BoxPainter(onChanged), decoration_(decoration) {}

void _BoxDecorationPainter::paint(flutter::Canvas& canvas, const Offset& offset, const ImageConfiguration& configuration) {
    assert(configuration.size.has_value());
    Rect rect = offset & configuration.size.value();
    const std::optional<TextDirection> textDirection = configuration.textDirection;
    paintShadows(canvas, rect, textDirection);
    paintBackgroundColor(canvas, rect, textDirection);
    paintBackgroundImage(canvas, rect, configuration);
    if (decoration_.border()) {
        decoration_.border()->paint(canvas, rect, textDirection);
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

std::shared_ptr<Paint> _BoxDecorationPainter::getBackgroundPaint(const Rect& rect, const std::optional<TextDirection>& textDirection) {
    assert(!decoration_.gradient() || !rectForCachedBackgroundPaint_.has_value());
    if (!cachedBackgroundPaint_ ||
        (decoration_.gradient() && !(rectForCachedBackgroundPaint_.value() == rect))) {
        auto paint = std::make_shared<Paint>();
        if (decoration_.backgroundBlendMode().has_value()) {
            paint->setBlendMode(static_cast<BlendMode>(decoration_.backgroundBlendMode().value())); // Adjust BlendMode mapping
        }
        if (decoration_.color()) {
          paint->setColor(decoration_.color());
        }
        if (decoration_.gradient()) {
            paint->setShader(decoration_.gradient()->createShader(rect, textDirection));
            rectForCachedBackgroundPaint_ = rect;
        }
        cachedBackgroundPaint_ = paint;
    }
    return cachedBackgroundPaint_;
}

void _BoxDecorationPainter::paintBox(flutter::Canvas& canvas, const Rect& rect, const Paint& paint, const std::optional<TextDirection>& textDirection) {
    switch (decoration_.shape()) {
        case BoxShape::circle: {
            assert(!decoration_.borderRadius());
            Offset center = rect.center();
            double radius = rect.shortestSide() / 2.0;
            canvas.drawCircle2(center, radius, paint);
            break;
        }
        case BoxShape::rectangle: {
            if (!decoration_.borderRadius()) {
            canvas.drawRect2(rect, paint);
            } else {
            canvas.drawRRect2(decoration_.borderRadius()->resolve(textDirection.value_or(TextDirection::LTR))->toRRect(rect),
            paint);
            }
            break;
        }
    }
}

void _BoxDecorationPainter::paintShadows(flutter::Canvas& canvas, const Rect& rect, const std::optional<TextDirection>& textDirection) {
    std::optional<std::vector<BoxShadow>> boxShadowOptional = decoration_.boxShadow();
    if (!boxShadowOptional.has_value()) {
        return;
    }
    const auto& boxShadows = boxShadowOptional.value();
    for (const BoxShadow& boxShadow : boxShadows) {
        auto paint = boxShadow.toPaint();
        Rect bounds = rect.shift(boxShadow.offset).inflate(boxShadow.spreadRadius);
        paintBox(canvas, bounds, paint, textDirection);
    }
}

void _BoxDecorationPainter::paintBackgroundColor(flutter::Canvas& canvas, const Rect& rect, const std::optional<TextDirection>& textDirection) {
  if (decoration_.color() || decoration_.gradient()) {
    paintBox(canvas, rect, *getBackgroundPaint(rect, textDirection),
             textDirection);
  }
}

void _BoxDecorationPainter::paintBackgroundImage(flutter::Canvas& canvas, const Rect& rect, const ImageConfiguration& configuration) {
    if (!decoration_.image()) return;
    if (!imagePainter_) {
        imagePainter_ = decoration_.image()->createPainter(onChanged_);
    }
    fml::RefPtr<Path> clipPath;
    switch (decoration_.shape()) {
        case BoxShape::circle: {
            assert(!decoration_.borderRadius());
            Offset center = rect.center();
            double radius = rect.shortestSide() / 2.0;
            Rect square = Rect::fromCircle(center, radius);
            clipPath = fml::MakeRefCounted<Path>();
            clipPath->addOval(square.left, square.top, square.right, square.bottom);
            break;
        }
        case BoxShape::rectangle: {
            if (decoration_.borderRadius()) {
            clipPath = fml::MakeRefCounted<Path>();
            auto flutterRrect = convertToFlutterRRect(decoration_.borderRadius()->resolve(configuration.textDirection.value_or(TextDirection::LTR))->toRRect(rect));
            clipPath->addRRect(flutterRrect);
            }
            break;
      }
    }
    imagePainter_->paint(canvas, rect, clipPath, configuration);
}

} // namespace keels