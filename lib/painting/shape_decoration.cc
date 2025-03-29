#include "shape_decoration.h"
#include "circle_border.h"
#include "rounded_rectangle_border.h"

namespace keels {

ShapeDecoration::ShapeDecoration(
    const std::optional<Color>& color,
    const std::optional<DecorationImage>& image,
    const std::shared_ptr<Gradient>& gradient,
    const std::optional<std::vector<BoxShadow>>& shadows,
    const std::shared_ptr<ShapeBorder>& shape)
    : color(color),
      image(image),
      gradient(gradient),
      shadows(shadows),
      shape(shape) {
  assert(!(color.has_value() && gradient != nullptr));
}

std::shared_ptr<ShapeDecoration> ShapeDecoration::fromBoxDecoration(
    const BoxDecoration& source) {
  std::shared_ptr<ShapeBorder> shape;
  switch (source.shape()) {
    case BoxShape::circle:
      if (source.border()) {
        assert(source.border()->isUniform());
        shape = std::make_shared<CircleBorder>(source.border()->getTop());
      } else {
        shape = std::make_shared<CircleBorder>();
      }
      break;
    case BoxShape::rectangle:
      if (source.borderRadius()) {
        assert(source.border() == nullptr || source.border()->isUniform());
        shape = std::make_shared<RoundedRectangleBorder>(
            source.border() ? source.border()->getTop() : BorderSide::none,
            *(std::static_pointer_cast<BorderRadius>(source.borderRadius())));
      } else {
        shape = source.border() ? source.border() : std::make_shared<Border>();
      }
      break;
  }
  return std::make_shared<ShapeDecoration>(
      source.color() ? std::optional<Color>(*source.color()) : std::nullopt,
      source.image() ? std::optional<DecorationImage>(*source.image())
                     : std::nullopt,
      source.gradient(), source.boxShadow(), shape);
}

fml::RefPtr<Path> ShapeDecoration::getClipPath(
    const Rect& rect,
    TextDirection textDirection) const {
  return shape->getOuterPath(rect, textDirection);
}

std::shared_ptr<EdgeInsetsGeometry> ShapeDecoration::getPadding() const {
  return nullptr;
  // TODO fix EdgeInsetsGeometry is abstract class
  // return std::make_shared<EdgeInsetsGeometry>(shape->getDimensions());
}

bool ShapeDecoration::isComplex() const {
  return shadows.has_value() && !shadows->empty();
}

std::shared_ptr<ShapeDecoration> ShapeDecoration::lerp(
    const std::shared_ptr<ShapeDecoration>& a,
    const std::shared_ptr<ShapeDecoration>& b,
    double t) {
  if (a == b) {
    return a;
  }
  if (a && b) {
    if (t == 0.0) {
      return a;
    }
    if (t == 1.0) {
      return b;
    }
  }
  std::optional<Color> lerpColor;
  std::shared_ptr<DecorationImage> lerpImage;
  std::optional<DecorationImage> lerpImageOpt;
  std::shared_ptr<Gradient> lerpGradient;
  std::optional<std::vector<BoxShadow>> lerpShadows;
  std::shared_ptr<ShapeBorder> lerpShape;

  if (a) {
    lerpColor = Color::lerp(
        a->color.has_value() ? &(a->color.value()) : nullptr,
        b ? (b->color.has_value() ? &(b->color.value()) : nullptr) : nullptr,
        t);

    lerpGradient =
        Gradient::lerp(a->gradient.get(), b ? b->gradient.get() : nullptr, t);

    lerpImage = DecorationImage::lerp(
        a->image.has_value()
            ? std::make_shared<DecorationImage>(a->image.value())
            : nullptr,
        b ? (b->image.has_value()
                 ? std::make_shared<DecorationImage>(b->image.value())
                 : nullptr)
          : nullptr,
        t);

    if ((a->shadows != std::nullopt) || (b && (b->shadows != std::nullopt))) {
      lerpShadows = BoxShadow::lerpList(
          a->shadows.has_value() ? a->shadows.value()
                                 : std::vector<BoxShadow>(),
          b ? (b->shadows.has_value() ? b->shadows.value()
                                      : std::vector<BoxShadow>())
            : std::vector<BoxShadow>(),
          t);
    }
    lerpShape = ShapeBorder::lerp(a->shape, b ? b->shape : nullptr, t);

  } else if (b) {
    lerpColor = Color::lerp(
        nullptr, b->color.has_value() ? &(b->color.value()) : nullptr, t);

    lerpGradient = Gradient::lerp(nullptr, b->gradient.get(), t);

    lerpImage = DecorationImage::lerp(
        nullptr,
        b->image.has_value()
            ? std::make_shared<DecorationImage>(b->image.value())
            : nullptr,
        t);

    if (b && (b->shadows != std::nullopt)) {
      lerpShadows =
          BoxShadow::lerpList(std::vector<BoxShadow>(),
                              b ? b->shadows.value_or(std::vector<BoxShadow>())
                                : std::vector<BoxShadow>(),
                              t);
    }
    lerpShape = ShapeBorder::lerp(nullptr, b->shape, t);
  }

  lerpImageOpt = lerpImage ? std::make_optional<DecorationImage>(*lerpImage)
                           : std::nullopt;

  auto res = std::make_shared<ShapeDecoration>(
      lerpColor, lerpImageOpt, lerpGradient, lerpShadows, lerpShape);
  return res;
}

std::shared_ptr<Decoration> ShapeDecoration::lerpFrom(
    const std::shared_ptr<Decoration>& a,
    double t) {
  if (a == nullptr) {
    return lerp(nullptr,
                std::static_pointer_cast<ShapeDecoration>(shared_from_this()),
                t);
  }
  if (a->getType() == DecorationType::BOX_DECORATION) {
    BoxDecoration* boxDeco = static_cast<BoxDecoration*>(a.get());
    return lerp(ShapeDecoration::fromBoxDecoration(*boxDeco),
                std::static_pointer_cast<ShapeDecoration>(shared_from_this()),
                t);
  } else if (a->getType() == DecorationType::SHAPE_DECORATION) {
    ShapeDecoration* shapeDeco = static_cast<ShapeDecoration*>(a.get());
    std::shared_ptr<ShapeDecoration> sharedShapeDeco(shapeDeco);
    return lerp(sharedShapeDeco,
                std::static_pointer_cast<ShapeDecoration>(shared_from_this()),
                t);
  }
  return Decoration::lerpFrom(a, t);
}

DecorationType ShapeDecoration::getType() const {
  return DecorationType::SHAPE_DECORATION;
}

std::shared_ptr<Decoration> ShapeDecoration::lerpTo(
    const std::shared_ptr<Decoration>& b,
    double t) {
  if (b == nullptr) {
    return lerp(std::static_pointer_cast<ShapeDecoration>(shared_from_this()),
                nullptr, t);
  }
  if (b->getType() == DecorationType::BOX_DECORATION) {
    BoxDecoration* boxDeco = static_cast<BoxDecoration*>(b.get());
    return lerp(std::static_pointer_cast<ShapeDecoration>(shared_from_this()),
                ShapeDecoration::fromBoxDecoration(*boxDeco), t);
  } else if (b->getType() == DecorationType::SHAPE_DECORATION) {
    ShapeDecoration* shapeDeco = static_cast<ShapeDecoration*>(b.get());
    std::shared_ptr<ShapeDecoration> sharedShapeDeco(shapeDeco);
    return lerp(std::static_pointer_cast<ShapeDecoration>(shared_from_this()),
                sharedShapeDeco, t);
  }
  return Decoration::lerpTo(b, t);
}

bool ShapeDecoration::operator==(const Decoration& other) const {
  if (this == &other) {
    return true;
  }
  if (other.getType() != DecorationType::SHAPE_DECORATION) {
    return false;
  }
  const auto* otherDeco = static_cast<const ShapeDecoration*>(&other);
  if (!otherDeco) {
    return false;
  }

  return (otherDeco->color == color) && (otherDeco->image == image) &&
         (otherDeco->gradient && gradient ? *otherDeco->gradient == *gradient
                                          : otherDeco->gradient == gradient) &&
         (otherDeco->shadows == shadows) &&
         (otherDeco->shape && shape ? *otherDeco->shape == *shape
                                    : otherDeco->shape == shape);
}

size_t ShapeDecoration::getHashCode() const {
  size_t seed = 0;
  if (color) {
    hash_combine(seed, color->hashCode());
  }

  if (image) {
    hash_combine(seed, image->hashCode());
  }

  if (gradient) {
    hash_combine(seed, gradient->hashCode());
  }

  if (shadows) {
    for (const auto& shadow : shadows.value()) {
      hash_combine(seed, shadow.hashCode());
    }
  }

  if (shape) {
    hash_combine(seed, shape->getHashCode());
  }
  return seed;
}

void ShapeDecoration::debugFillProperties(
    DiagnosticPropertiesBuilder& properties) const {
  // TODO wait Decoration extends Diagnosticable
  // Decoration::debugFillProperties(properties);
  properties.defaultDiagnosticsTreeStyle = DiagnosticsTreeStyle::WHITESPACE;
  if (color.has_value()) {
    properties.add(std::make_shared<DiagnosticsNode>(
        ColorProperty("color", color.value())));
  }
  properties.add(std::make_shared<DiagnosticsNode>(
      DiagnosticsProperty<std::shared_ptr<Gradient>>("gradient", gradient,
                                                     nullptr)));
  properties.add(std::make_shared<DiagnosticsNode>(
      DiagnosticsProperty<DecorationImage>("image", image, nullptr)));
  // TODO 待rebase重新编译
  // properties.add(std::make_shared<DiagnosticsNode>(
  //   IterableProperty<BoxShadow>(
  //     "shadows", shadows ? *shadows : std::vector<BoxShadow>(), nullptr,
  //     std::nullopt, "[]",
  //     DiagnosticsTreeStyle::WHITESPACE))
  //   );

  properties.add(std::make_shared<DiagnosticsNode>(
      DiagnosticsProperty<std::shared_ptr<ShapeBorder>>("shape", shape)));
}

bool ShapeDecoration::hitTest(const Size& size,
                              const Offset& position,
                              TextDirection textDirection) const {
  return shape->getOuterPath(Offset(0, 0) & size, textDirection)
      ->contains(position);
}

std::shared_ptr<BoxPainter> ShapeDecoration::createBoxPainter(
    std::function<void()> onChanged) {
  assert(onChanged || !image.has_value());
  return std::make_shared<_ShapeDecorationPainter>(*this, onChanged);
}

_ShapeDecorationPainter::_ShapeDecorationPainter(
    const ShapeDecoration& decoration,
    std::function<void()> onChanged)
    : BoxPainter(std::move(onChanged)),
      _decoration(decoration),
      _outerPath(Path::Create()),
      _innerPath(Path::Create()) {}

std::function<void()> _ShapeDecorationPainter::getOnChanged() const {
  return onChanged_;
}

void _ShapeDecorationPainter::_precache(const Rect& rect,
                                        TextDirection textDirection) {
  if (rect == _lastRect && textDirection == _lastTextDirection) {
    return;
  }

  // We reach here in two cases:
  //  - the very first time we paint, in which case everything except
  //  _decoration is null
  //  - subsequent times, if the rect has changed, in which case we only need to
  //  update
  //    the features that depend on the actual rect.
  if (!_interiorPaint && (_decoration.color || _decoration.gradient)) {
    _interiorPaint.emplace();
    if (_decoration.color) {
      _interiorPaint->setColor(
          std::make_shared<Color>(_decoration.color.value()));
    }
  }
  if (_decoration.gradient) {
    _interiorPaint->setShader(
        _decoration.gradient->createShader(rect, textDirection));
  }
  if (_decoration.shadows) {
    if (!_shadowCount) {
      _shadowCount = _decoration.shadows->size();
      for (const auto& shadow : *_decoration.shadows) {
        _shadowPaints.push_back(shadow.toPaint());
      }
    }
    if (_decoration.shape->preferPaintInterior()) {
      for (const auto& shadow : *_decoration.shadows) {
        Rect shiftedRect = rect.shift(shadow.offset);
        Rect inflatedRect = shiftedRect.inflate(shadow.spreadRadius);
        _shadowBounds.push_back(inflatedRect);
      }
    } else {
      for (const auto& shadow : *_decoration.shadows) {
        Rect shiftedRect = rect.shift(shadow.offset);
        Rect inflatedRect = shiftedRect.inflate(shadow.spreadRadius);
        _shadowPaths.push_back(_decoration.shape->getOuterPath(inflatedRect));
      }
    }
  }
  if (!_decoration.shape->preferPaintInterior() &&
      (_interiorPaint || _shadowCount)) {
    _outerPath = _decoration.shape->getOuterPath(rect, textDirection);
  }
  if (_decoration.image) {
    _innerPath = _decoration.shape->getInnerPath(rect, textDirection);
  }
  _lastRect = rect;
  _lastTextDirection = textDirection;
}

void _ShapeDecorationPainter::_paintShadows(
    Canvas& canvas,
    const Rect& rect,
    TextDirection textDirection = TextDirection::UNSET) {
  if (_shadowCount) {
    if (_decoration.shape->preferPaintInterior()) {
      for (int64_t index = 0; index < _shadowCount; ++index) {
        _decoration.shape->paintInterior(canvas, _shadowBounds[index],
                                         _shadowPaints[index], textDirection);
      }
    } else {
      for (int64_t index = 0; index < _shadowCount; ++index) {
        canvas.drawPath(_shadowPaths[index].get(), _shadowPaints[index]);
      }
    }
  }
}

void _ShapeDecorationPainter::_paintInterior(Canvas& canvas,
                                             const Rect& rect,
                                             TextDirection textDirection) {
  if (_interiorPaint) {
    if (_decoration.shape->preferPaintInterior()) {
      _decoration.shape->paintInterior(canvas, rect, *_interiorPaint,
                                       textDirection);
    } else {
      canvas.drawPath(_outerPath.get(), *_interiorPaint);
    }
  }
}

void _ShapeDecorationPainter::_paintImage(
    Canvas& canvas,
    const ImageConfiguration& configuration) {
  if (!_decoration.image) {
    return;
  }
  if (!_imagePainter) {
    _imagePainter = _decoration.image->createPainter(onChanged_);
  }
  _imagePainter->paint(canvas, *_lastRect, _innerPath, configuration);
}

void _ShapeDecorationPainter::dispose() {
  if (_imagePainter) {
    _imagePainter->dispose();
  }
  BoxPainter::dispose();
}

void _ShapeDecorationPainter::paint(Canvas& canvas,
                                    const Offset& offset,
                                    const ImageConfiguration& configuration) {
  assert(configuration.size().has_value());
  Rect rect = Rect::fromLTWH(offset.dx(), offset.dy(), configuration.size()->width(),
                             configuration.size()->height());
  TextDirection textDirection = configuration.textDirection();
  _precache(rect, textDirection);
  _paintShadows(canvas, rect, textDirection);
  _paintInterior(canvas, rect, textDirection);
  _paintImage(canvas, configuration);
  _decoration.shape->paint(canvas, rect, textDirection);
}

}  // namespace keels