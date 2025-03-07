#include "flutter_logo.h"
#include "flutter/lib/base/clamp.h"
#include "gradient.h"
#include "colors.h"


namespace keels {

bool FlutterLogoDecoration::debugAssertIsValid() const {
  assert(isfinite(_position) && _opacity >= 0.0 && _opacity <= 1.0);
  return true;
}

FlutterLogoDecoration::FlutterLogoDecoration(const Color& textColor,
                                             FlutterLogoStyle style,
                                             const EdgeInsets& margin)
    : textColor(textColor),
      style(style),
      margin(margin),
      _position((style == FlutterLogoStyle::MARKONLY)     ? 0.0
                : (style == FlutterLogoStyle::HORIZONTAL) ? 1.0
                                                          : -1.0),
      _opacity(1.0) {
  assert(debugAssertIsValid());
}

FlutterLogoDecoration::FlutterLogoDecoration(const Color& textColor,
                                             FlutterLogoStyle style,
                                             const EdgeInsets& margin,
                                             double position,
                                             double opacity)
    : textColor(textColor),
      style(style),
      margin(margin),
      _position(position),
      _opacity(opacity) {
  assert(debugAssertIsValid());
}

bool FlutterLogoDecoration::_inTransition() const {
  return _opacity != 1.0 ||
         (_position != -1.0 && _position != 0.0 && _position != 1.0);
}

bool FlutterLogoDecoration::isComplex() const {
  return !_inTransition();
}

DecorationType FlutterLogoDecoration::getType() const {
  return DecorationType::FLUTTER_LOGO_DECORATION;
}

std::shared_ptr<FlutterLogoDecoration> FlutterLogoDecoration::lerp(
    std::shared_ptr<FlutterLogoDecoration> a,
    std::shared_ptr<FlutterLogoDecoration> b,
    double t) {
  assert((a == nullptr || a->debugAssertIsValid()));
  assert((b == nullptr || b->debugAssertIsValid()));
  if (a == b) {
    return a;
  }
  if (a == nullptr) {
    return std::make_shared<FlutterLogoDecoration>(
        b->textColor, b->style,
        *static_cast<EdgeInsets*>((b->margin * t).get()), b->_position,
        b->_opacity * clampDouble(t, 0.0, 1.0));
  }
  if (b == nullptr) {
    return std::make_shared<FlutterLogoDecoration>(
        a->textColor, a->style,
        *static_cast<EdgeInsets*>((b->margin * t).get()), a->_position,
        a->_opacity * clampDouble(1.0 - t, 0.0, 1.0));
  }
  if (t == 0.0) {
    return std::make_shared<FlutterLogoDecoration>(*a);
  }
  if (t == 1.0) {
    return std::make_shared<FlutterLogoDecoration>(*b);
  }
  return std::make_shared<FlutterLogoDecoration>(
      *Color::lerp(&(a->textColor), &(b->textColor), t),
      (t < 0.5) ? a->style : b->style,
      *EdgeInsets::lerp(std::make_shared<EdgeInsets>(a->margin),
                        std::make_shared<EdgeInsets>(b->margin), t),
      a->_position + (b->_position - a->_position) * t,
      clampDouble(a->_opacity + (b->_opacity - a->_opacity) * t, 0.0, 1.0));
}

std::shared_ptr<Decoration> FlutterLogoDecoration::lerpFrom(
    const std::shared_ptr<Decoration>& a,
    double t) {
  assert(debugAssertIsValid());
  if (a == nullptr) {
    assert(a == nullptr);
    return lerp(nullptr, shared_from_this(), t);
  }
  if (a->getType() == DecorationType::FLUTTER_LOGO_DECORATION) {
    FlutterLogoDecoration a_flutter_logo =
        *static_cast<FlutterLogoDecoration*>(a.get());
    assert(a_flutter_logo.debugAssertIsValid());
    return lerp(std::make_shared<FlutterLogoDecoration>(a_flutter_logo),
                shared_from_this(), t);
  }
  return Decoration::lerpFrom(a, t);
}

std::shared_ptr<Decoration> FlutterLogoDecoration::lerpTo(
    const std::shared_ptr<Decoration>& b,
    double t) {
  assert(debugAssertIsValid());
  if (b == nullptr) {
    assert(b == nullptr);
    return lerp(shared_from_this(), nullptr, t);
  }
  if (b->getType() == DecorationType::FLUTTER_LOGO_DECORATION) {
    FlutterLogoDecoration b_flutter_logo =
        *static_cast<FlutterLogoDecoration*>(b.get());
    assert(b_flutter_logo.debugAssertIsValid());
    return lerp(shared_from_this(),
                std::make_shared<FlutterLogoDecoration>(b_flutter_logo), t);
  }
  return Decoration::lerpTo(b, t);
}

std::shared_ptr<BoxPainter> FlutterLogoDecoration::createBoxPainter(
    std::function<void()> onChanged) {
  assert(debugAssertIsValid());
  return nullptr;
  //   return make_shared<_FlutterLogoPainter>(*shared_from_this());
}

fml::RefPtr<Path> FlutterLogoDecoration::getClipPath(
    const Rect& rect,
    TextDirection textDirection) const {
  auto path = Path::Create2();
  path->addRect2(rect);
  return path;
}

bool FlutterLogoDecoration::hitTest(const Size& size,
                                    const Offset& position,
                                    TextDirection textDirection) const {
  // TODO(ianh): better hit testing
  return true;
}

bool FlutterLogoDecoration::operator==(const Decoration& other) const {
  assert(debugAssertIsValid());
  if (*shared_from_this() == other) {
    return true;
  }
  if (other.getType() != DecorationType::FLUTTER_LOGO_DECORATION) {
    return false;
  }
  const auto otherFlutterLogo =
      static_cast<const FlutterLogoDecoration*>(&other);

  if (otherFlutterLogo) {
    return otherFlutterLogo->textColor == textColor &&
           otherFlutterLogo->_position == _position &&
           otherFlutterLogo->_opacity == _opacity;
  }
  return false;
}

size_t FlutterLogoDecoration::getHashCode() const {
    size_t seed = 0;
    hash_combine(seed, textColor.hashCode());
    hash_combine(seed, _position);
    hash_combine(seed, _opacity);
    return seed;
}

void FlutterLogoDecoration::debugFillProperties(DiagnosticPropertiesBuilder&
properties) {
    // TODO FIXME  暂无方法
    // Decoration::debugFillProperties(properties);
    // properties.add(ColorProperty("textColor", textColor));
    // properties.add(EnumProperty<FlutterLogoStyle>("style", style));
    // if (_inTransition()) {
    //     properties.add(DiagnosticsNode::message("transition " +
    //     to_string(_position) + ":" + to_string(_opacity)));
    // }
}



}  // namespace keels