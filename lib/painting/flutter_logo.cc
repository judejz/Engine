#include "flutter_logo.h"
#include "colors.h"
#include "flutter/lib/base/clamp.h"
#include "flutter/lib/base/geometry.h"
#include "flutter/lib/painting/text_span.h"
#include "flutter/lib/painting/text_style.h"
#include "flutter/lib/ui/text.h"
#include "gradient.h"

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

void FlutterLogoDecoration::debugFillProperties(
    DiagnosticPropertiesBuilder& properties) {
  // TODO FIXME  暂无方法
  // Decoration::debugFillProperties(properties);
  // properties.add(ColorProperty("textColor", textColor));
  // properties.add(EnumProperty<FlutterLogoStyle>("style", style));
  // if (_inTransition()) {
  //     properties.add(DiagnosticsNode::message("transition " +
  //     to_string(_position) + ":" + to_string(_opacity)));
  // }
}

// An object that paints a BoxDecoration into a canvas.
_FlutterLogoPainter::_FlutterLogoPainter(const FlutterLogoDecoration& config)
    : _config(config) {
  assert(_config.debugAssertIsValid());
  _prepareText();
}

_FlutterLogoPainter::~_FlutterLogoPainter() {
  dispose();
}

void _FlutterLogoPainter::dispose() {
  _textPainter.dispose();
  BoxPainter::dispose();
}

void _FlutterLogoPainter::_prepareText() {
  const std::string kLabel = "Flutter";
  _textPainter = TextPainter(
      std::make_shared<TextSpan>(
          std::optional<std::string>(kLabel), std::nullopt,
          std::optional<std::shared_ptr<TextStyle>>(std::make_shared<TextStyle>(
              true, std::optional<Color>(_config.textColor), std::nullopt,
              std::optional<double>(100.0 * 350.0 / 247.0), FontWeight::w300,
              std::nullopt, std::nullopt, std::nullopt,
              std::optional<TextBaseline>(TextBaseline::ALPHABETIC),
              std::nullopt, std::nullopt, std::nullopt, std::nullopt,
              std::nullopt, std::nullopt, std::nullopt, std::nullopt,
              std::nullopt, std::nullopt, std::nullopt, std::nullopt,
              std::nullopt, "Roboto"))),
      TextAlign::START, TextDirection::LTR);
  _textPainter.layout();
  const auto boxList = _textPainter.getBoxesForSelection(
      TextSelection(0, static_cast<int>(kLabel.length())));
  const auto& textSize = !boxList.empty()
                             ? boxList.front()
                             : TextBox(0, 0, 0, 0, TextDirection::LTR);
  _textBoundingRect = Rect::fromLTRB(textSize.left, textSize.top,
                                     textSize.right, textSize.bottom);
}

void _FlutterLogoPainter::_paintLogo(Canvas& canvas, const Rect& rect) {}

void _FlutterLogoPainter::paint(Canvas& canvas,
                                const Offset& offset,
                                const ImageConfiguration& configuration) {}
// void _FlutterLogoPainter::_paintLogo(Canvas& canvas, const Rect& rect) {
//   // Our points are in a coordinate space that's 166 pixels wide and 202
//   pixels
//   // high. First, transform the rectangle so that our coordinate space is a
//   // square 202 pixels to a side, with the top left at the origin.
//   canvas.save();
//   canvas.translate(rect.fLeft, rect.fTop);
//   canvas.scale(rect.width() / 202.0f, rect.height() / 202.0f);
//   // Next, offset it some more so that the 166 horizontal pixels are centered
//   // in that square (as opposed to being on the left side of it). This means
//   // that if we draw in the rectangle from 0,0 to 166,202, we are drawing in
//   // the center of the given rect.
//   canvas.translate((202.0f - 166.0f) / 2.0f, 0.0f);

//   // Set up the styles.
//   SkPaint lightPaint;
//   lightPaint.setColor(0xFF54C5F8);
//   SkPaint mediumPaint;
//   mediumPaint.setColor(0xFF29B6F6);
//   SkPaint darkPaint;
//   darkPaint.setColor(0xFF01579B);
//   const SkPoint startPoint = {87.2623f + 37.9092f, 28.8384f + 123.4389f};
//   const SkPoint endPoint = {42.9205f + 37.9092f, 35.0952f + 123.4389f};
//   SkPaint trianglePaint;
//   trianglePaint.setShader(SkShader::MakeLinearGradient(
//       startPoint, endPoint, {0x001A237E, 0x661A237E}, nullptr, 2,
//       SkTileMode::kClamp));
//   // Draw the basic shape.
//   SkPath topBeam;
//   topBeam.moveTo(37.7f, 128.9f);
//   topBeam.lineTo(9.8f, 101.0f);
//   topBeam.lineTo(100.4f, 10.4f);
//   topBeam.lineTo(156.2f, 10.4f);
//   canvas.drawPath(topBeam, lightPaint);
//   SkPath middleBeam;
//   middleBeam.moveTo(156.2f, 94.0f);
//   middleBeam.lineTo(100.4f, 94.0f);
//   middleBeam.lineTo(78.5f, 115.9f);
//   middleBeam.lineTo(106.4f, 143.8f);
//   canvas.drawPath(middleBeam, lightPaint);
//   SkPath bottomBeam;
//   bottomBeam.moveTo(79.5f, 170.7f);
//   bottomBeam.lineTo(100.4f, 191.6f);
//   bottomBeam.lineTo(156.2f, 191.6f);
//   bottomBeam.lineTo(107.4f, 142.8f);
//   canvas.drawPath(bottomBeam, darkPaint);
//   // The overlap between middle and bottom beam.
//   canvas.save();
//   const SkMatrix matrix = SkMatrix::Concat(
//       SkMatrix::RotateDeg(45), SkMatrix::Translate(-77.697f, 98.057f));
//   canvas.concat(matrix);
//   canvas.drawRect(SkRect::MakeLTRB(59.8f, 123.1f, 39.4f, 39.4f),
//   mediumPaint); canvas.restore();
//   // The gradients below the middle beam on top of the bottom beam.
//   SkPath triangle;
//   triangle.moveTo(79.5f, 170.7f);
//   triangle.lineTo(120.9f, 156.4f);
//   triangle.lineTo(107.4f, 142.8f);
//   canvas.drawPath(triangle, trianglePaint);
//   canvas.restore();
// }

// void _FlutterLogoPainter::paint(SkCanvas& canvas, const SkPoint& offset,
// const ImageConfiguration& configuration) {
//     SkPoint newOffset = offset;
//     newOffset.fX += _config.margin().topLeft().x();
//     newOffset.fY += _config.margin().topLeft().y();
//     const auto canvasSize =
//     _config.margin().deflateSize(configuration.size()); if
//     (canvasSize.isEmpty())
//         return;
//     SkSize logoSize;
//     if (_config._position() > 0.0f) {
//         // horizontal style
//         logoSize = SkSize::Make(820.0f, 232.0f);
//     } else if (_config._position() < 0.0f) {
//         // stacked style
//         logoSize = SkSize::Make(252.0f, 306.0f);
//     } else {
//         // only the mark
//         logoSize = SkSize::Make(202.0f, 202.0f);
//     }
//     // This function is assumed to exist
//     auto fittedSize = applyBoxFit(BoxFit::kContain, logoSize, canvasSize);
//     assert(fittedSize.source == logoSize);
//     const auto rect = SkRect::MakeLTRB(newOffset.fX, newOffset.fY,
//     newOffset.fX + canvasSize.width(), newOffset.fY +
//     canvasSize.height()).makeInset(_config.margin().left(),
//     _config.margin().top()).makeInset(_config.margin().right(),
//     _config.margin().bottom()); const auto centerSquareHeight =
//     std::min(canvasSize.width(), canvasSize.height()); const auto
//     centerSquare = SkRect::MakeLTRB(newOffset.fX + (canvasSize.width() -
//     centerSquareHeight) / 2.0f, newOffset.fY + (canvasSize.height() -
//     centerSquareHeight) / 2.0f, centerSquareHeight, centerSquareHeight);
//     SkRect logoTargetSquare;
//     if (_config._position() > 0.0f) {
//         // horizontal style
//         logoTargetSquare = SkRect::MakeLTRB(rect.fLeft, rect.fTop,
//         rect.fHeight, rect.fHeight);
//     } else if (_config._position() < 0.0f) {
//         // stacked style
//         const auto logoHeight = rect.height() * 191.0f / 306.0f;
//         logoTargetSquare = SkRect::MakeLTRB(rect.fLeft + (rect.width() -
//         logoHeight) / 2.0f, rect.fTop, logoHeight, logoHeight);
//     } else {
//         // only the mark
//         logoTargetSquare = centerSquare;
//     }
//     const auto logoSquare = SkRect::Lerp(centerSquare, logoTargetSquare,
//     std::abs(_config._position())); if (_config._opacity() < 1.0f) {
//         SkPaint paint;
//         paint.setColorFilter(SkColorFilters::Modulate(SkColors::kWhite,
//         _config._opacity())); canvas.saveLayer(rect, &paint);
//     }
//     if (_config._position() != 0.0f) {
//         if (_config._position() > 0.0f) {
//             // horizontal style
//             const auto fontSize = (2.0f / 3.0f) * logoSquare.height() * (1 -
//             (10.4f * 2.0f) / 202.0f); const auto scale = fontSize / 100.0f;
//             const auto finalLeftTextPosition = (256.4f / 820.0f) *
//             rect.width() - (32.0f / 350.0f) * fontSize; const auto
//             initialLeftTextPosition = rect.width() / 2.0f -
//             _textBoundingRect.width() * scale; const SkPoint textOffset =
//             {rect.fLeft + lerp(initialLeftTextPosition,
//             finalLeftTextPosition, _config._position()), rect.fTop +
//             (rect.height() - _textBoundingRect.height() * scale) / 2.0f};
//             canvas.save();
//             if (_config._position() < 1.0f) {
//                 const auto center = logoSquare.center();
//                 SkPath path;
//                 path.moveTo(center.fX, center.fY);
//                 path.lineTo(center.fX + rect.width(), center.fY -
//                 rect.width()); path.lineTo(center.fX + rect.width(),
//                 center.fY + rect.width()); path.close();
//                 canvas.clipPath(path);
//             }
//             canvas.translate(textOffset.fX, textOffset.fY);
//             canvas.scale(scale, scale);
//             _textPainter->paint(canvas, SkPoint::Make(0, 0));
//             canvas.restore();
//         } else if (_config._position() < 0.0f) {
//             // stacked style
//             const auto fontSize = 0.35f * logoTargetSquare.height() * (1 -
//             (10.4f * 2.0f) / 202.0f); const auto scale = fontSize / 100.0f;
//             if (_config._position() > -1.0f) {
//                 canvas.saveLayer(_textBoundingRect, nullptr);
//             } else {
//                 canvas.save();
//             }
//             canvas.translate(logoTargetSquare.centerX() -
//             _textBoundingRect.width() * scale / 2.0f,
//             logoTargetSquare.fBottom); canvas.scale(scale, scale);
//             _textPainter->paint(canvas, SkPoint::Make(0, 0));
//             if (_config._position() > -1.0f) {
//                 SkPaint paint;
//                 paint.setBlendMode(SkBlendMode::kModulate);
//                 paint.setShader(SkShader::MakeLinearGradient(
//                     SkPoint::Make(_textBoundingRect.width() * -0.5f, 0.0f),
//                     SkPoint::Make(_textBoundingRect.width() * 1.5f, 0.0f),
//                     {SkColors::kWhite, SkColors::kWhite,
//                     SkColors::kTransparent, SkColors::kTransparent},
//                     std::vector<float>{0.0f, std::max(0.0f,
//                     std::abs(_config._position()) - 0.1f),
//                     std::min(std::abs(_config._position()) +
//                     0.1f, 1.0f), 1.0f}.data(), 4, SkTileMode::kClamp
//                 ));
//                 canvas.drawRect(_textBoundingRect.makeOutset(_textBoundingRect.width()
//                 * 0.5f, _textBoundingRect.height() * 0.5f), paint);
//             }
//             canvas.restore();
//         }
//     }
//     _paintLogo(canvas, logoSquare);
//     if (_config._opacity() < 1.0f) {
//         canvas.restore();
//     }
// }

// // Homemade lerp function for demonstration purposes
// float lerp(float v0, float v1, float t) {
//     return v0 * (1 - t) + v1 * t;
// }

}  // namespace keels