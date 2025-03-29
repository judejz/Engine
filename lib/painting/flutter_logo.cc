#include "flutter_logo.h"
#include "colors.h"
#include "flutter/lib/base/clamp.h"
#include "flutter/lib/base/geometry.h"
#include "flutter/lib/base/lerp.h"
#include "flutter/lib/painting/box_fit.h"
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
    const std::shared_ptr<FlutterLogoDecoration>& a,
    const std::shared_ptr<FlutterLogoDecoration>& b,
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
        *static_cast<EdgeInsets*>((a->margin * t).get()), a->_position,
        a->_opacity * clampDouble(1.0 - t, 0.0, 1.0));
  }
  if (t == 0.0) {
    return a;
  }
  if (t == 1.0) {
    return b;
  }

  std::optional<Color> textColorTmp =
      Color::lerp(&(a->textColor), &(b->textColor), t);
  Color textColorValue = textColorTmp.value_or(a->textColor);
  FlutterLogoStyle styleValue = (t < 0.5) ? a->style : b->style;
  std::shared_ptr<EdgeInsetsGeometry> marginTmp =
      EdgeInsets::lerp(std::make_shared<EdgeInsets>(a->margin),
                       std::make_shared<EdgeInsets>(b->margin), t);

  EdgeInsets marginValue = EdgeInsets::zero;
  if (marginTmp) {
    marginValue = *static_cast<EdgeInsets*>(marginTmp.get());
  }
  double positionValue = a->_position + (b->_position - a->_position) * t;
  double opacityValue =
      clampDouble(a->_opacity + (b->_opacity - a->_opacity) * t, 0.0, 1.0);

  return std::make_shared<FlutterLogoDecoration>(
      textColorValue, styleValue, marginValue, positionValue, opacityValue);
}

std::shared_ptr<Decoration> FlutterLogoDecoration::lerpFrom(
    const std::shared_ptr<Decoration>& a,
    double t) {
  assert(debugAssertIsValid());
  if (a == nullptr) {
    assert(a == nullptr);
    return lerp(
        nullptr,
        std::static_pointer_cast<FlutterLogoDecoration>(shared_from_this()), t);
  }
  if (a->getType() == DecorationType::FLUTTER_LOGO_DECORATION) {
    FlutterLogoDecoration a_flutter_logo =
        *static_cast<FlutterLogoDecoration*>(a.get());
    assert(a_flutter_logo.debugAssertIsValid());
    return lerp(
        std::make_shared<FlutterLogoDecoration>(a_flutter_logo),
        std::static_pointer_cast<FlutterLogoDecoration>(shared_from_this()), t);
  }
  return Decoration::lerpFrom(a, t);
}

std::shared_ptr<Decoration> FlutterLogoDecoration::lerpTo(
    const std::shared_ptr<Decoration>& b,
    double t) {
  assert(debugAssertIsValid());
  if (b == nullptr) {
    assert(b == nullptr);
    return lerp(
        std::static_pointer_cast<FlutterLogoDecoration>(shared_from_this()),
        nullptr, t);
  }
  if (b->getType() == DecorationType::FLUTTER_LOGO_DECORATION) {
    FlutterLogoDecoration b_flutter_logo =
        *static_cast<FlutterLogoDecoration*>(b.get());
    assert(b_flutter_logo.debugAssertIsValid());
    return lerp(
        std::static_pointer_cast<FlutterLogoDecoration>(shared_from_this()),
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
  auto path = Path::Create();
  path->addRect(rect);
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
  if (this == &other) {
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
  // TODO FIXME  暂无方法调用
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

void _FlutterLogoPainter::_paintLogo(Canvas& canvas, const Rect& rect) {
  // Our points are in a coordinate space that's 166 pixels wide and 202 pixels
  // high. First, transform the rectangle so that our coordinate space is a
  // square 202 pixels to a side, with the top left at the origin.
  canvas.save();
  canvas.translate(rect.left, rect.top);
  canvas.scale(rect.width() / 202.0, rect.height() / 202.0);
  // Next, offset it some more so that the 166 horizontal pixels are centered
  // in that square (as opposed to being on the left side of it). This means
  // that if we draw in the rectangle from 0,0 to 166,202, we are drawing in
  // the center of the given rect.
  canvas.translate((202.0 - 166.0) / 2.0, 0.0);
  // Set up the styles.
  Paint lightPaint;
  lightPaint.setColor(std::make_shared<Color>(0xFF54C5F8));
  Paint mediumPaint;
  mediumPaint.setColor(std::make_shared<Color>(0xFF29B6F6));
  Paint darkPaint;
  darkPaint.setColor(std::make_shared<Color>(0xFF01579B));
  const Offset startPoint = {87.2623 + 37.9092, 28.8384 + 123.4389};
  const Offset endPoint = {42.9205 + 37.9092, 35.0952 + 123.4389};
  std::shared_ptr<Gradient> triangleGradient = Gradient::linear(
      startPoint, endPoint, {Color(0x001A237E), Color(0x661A237E)});
  Paint trianglePaint;
  trianglePaint.setShader(triangleGradient);
  // Draw the basic shape.
  fml::RefPtr<Path> topBeam = Path::Create();
  topBeam->moveTo(37.7, 128.9);
  topBeam->lineTo(9.8, 101.0);
  topBeam->lineTo(100.4, 10.4);
  topBeam->lineTo(156.2, 10.4);
  canvas.drawPath(topBeam.get(), lightPaint);
  fml::RefPtr<Path> middleBeam = Path::Create();
  middleBeam->moveTo(156.2, 94.0);
  middleBeam->lineTo(100.4, 94.0);
  middleBeam->lineTo(78.5, 115.9);
  middleBeam->lineTo(106.4, 143.8);
  canvas.drawPath(middleBeam.get(), lightPaint);
  fml::RefPtr<Path> bottomBeam = Path::Create();
  bottomBeam->moveTo(79.5, 170.7);
  bottomBeam->lineTo(100.4, 191.6);
  bottomBeam->lineTo(156.2, 191.6);
  bottomBeam->lineTo(107.4, 142.8);
  canvas.drawPath(bottomBeam.get(), darkPaint);
  // The overlap between middle and bottom beam.
  canvas.save();
  std::vector<double> matrix = {0.7071,  -0.7071, 0.0, 0.0, 0.7071, 0.7071,
                                0.0,     0.0,     0.0, 0.0, 1.0,    0.0,
                                -77.697, 98.057,  0.0, 1.0};
  canvas.transform(matrix);
  canvas.drawRect(Rect::fromLTWH(59.8, 123.1, 39.4, 39.4), mediumPaint);
  canvas.restore();
  // The gradients below the middle beam on top of the bottom beam.
  fml::RefPtr<Path> triangle = Path::Create();
  triangle->moveTo(79.5, 170.7);
  triangle->lineTo(120.9, 156.4);
  triangle->lineTo(107.4, 142.8);
  canvas.drawPath(triangle.get(), trianglePaint);
  canvas.restore();
}

// void _FlutterLogoPainter::paint(Canvas& canvas,
//                                 const Offset& offset,
//                                 const ImageConfiguration& configuration) {
//   return;
// }

void _FlutterLogoPainter::paint(Canvas& canvas,
                                const Offset& offset,
                                const ImageConfiguration& configuration) {
  Offset newOffset = offset + _config.margin.topLeft();
  Size canvasSize =
      _config.margin.deflateSize(configuration.size().value_or(Size()));
  if (canvasSize.isEmpty()) {
    return;
  }
  Size logoSize;
  if (_config._position > 0.0) {
    // horizontal style
    logoSize = Size(820.0, 232.0);
  } else if (_config._position < 0.0) {
    // stacked style
    logoSize = Size(252.0, 306.0);
  } else {
    // only the mark
    logoSize = Size(202.0, 202.0);
  }

  const FittedSizes fittedSize =
      applyBoxFit(BoxFit::CONTAIN, logoSize, canvasSize);
  assert(fittedSize.source == logoSize);
  const Rect rect = Alignment::center.inscribe(fittedSize.destination,
                                               newOffset & canvasSize);
  const double centerSquareHeight = canvasSize.shortestSide();
  const Rect centerSquare = Rect::fromLTWH(
      newOffset.dx() + (canvasSize.width() - centerSquareHeight) / 2.0,
      newOffset.dy() + (canvasSize.height() - centerSquareHeight) / 2.0,
      centerSquareHeight, centerSquareHeight);

  Rect logoTargetSquare;
  if (_config._position > 0.0) {
    // horizontal style
    logoTargetSquare =
        Rect::fromLTWH(rect.left, rect.top, rect.height(), rect.height());
  } else if (_config._position < 0.0) {
    // stacked style
    const double logoHeight = rect.height() * 191.0 / 306.0;
    logoTargetSquare =
        Rect::fromLTWH(rect.left + (rect.width() - logoHeight) / 2.0, rect.top,
                       logoHeight, logoHeight);
  } else {
    // only the mark
    logoTargetSquare = centerSquare;
  }
  const auto logoSquare =
      Rect::lerp(&centerSquare, &logoTargetSquare, std::abs(_config._position));
  if (_config._opacity < 1.0) {
    Paint paint;
    paint.setColorFilter(
        (ColorFilter::mode(Color(0xFFFFFFFF).withOpacity(_config._opacity),
                           BlendMode::MODULATE))
            ._toNativeColorFilter());
    canvas.saveLayer(newOffset & canvasSize, paint);
  }
  if (_config._position != 0.0) {
    if (_config._position > 0.0) {
      // horizontal style
      const double fontSize =
          (2.0 / 3.0) * logoSquare.height() * (1 - (10.4 * 2.0) / 202.0);
      const double scale = fontSize / 100.0;
      const double finalLeftTextPosition =
          (256.4 / 820.0) * rect.width() - (32.0 / 350.0) * fontSize;
      const double initialLeftTextPosition =
          rect.width() / 2.0 - _textBoundingRect.width() * scale;
      const Offset textOffset = {
          rect.left + lerpDouble(initialLeftTextPosition, finalLeftTextPosition,
                                 _config._position),
          rect.top +
              (rect.height() - _textBoundingRect.height() * scale) / 2.0};
      canvas.save();
      if (_config._position < 1.0) {
        const Offset center = logoSquare.center();
        fml::RefPtr<Path> path = Path::Create();
        path->moveTo(center.dx(), center.dy());
        path->lineTo(center.dx() + rect.width(), center.dy() - rect.width());
        path->lineTo(center.dx() + rect.width(), center.dy() + rect.width());
        path->close();
        canvas.clipPath(path.get());
      }
      canvas.translate(textOffset.dx(), textOffset.dy());
      canvas.scale(scale, scale);
      _textPainter.paint(canvas, Offset::zero);
      canvas.restore();
    } else if (_config._position < 0.0) {
      // stacked style
      const double fontSize =
          0.35 * logoTargetSquare.height() * (1 - (10.4 * 2.0) / 202.0);
      const double scale = fontSize / 100.0;
      if (_config._position > -1.0) {
        canvas.saveLayer(_textBoundingRect, Paint());
      } else {
        canvas.save();
      }
      canvas.translate(logoTargetSquare.center().dx() -
                           (_textBoundingRect.width() * scale / 2.0),
                       logoTargetSquare.bottom);
      canvas.scale(scale, scale);
      _textPainter.paint(canvas, Offset::zero);
      if (_config._position > -1.0) {
        Paint paint;
        paint.setBlendMode(BlendMode::MODULATE);
        std::vector<Color> colors = {Color(0xFFFFFFFF), Color(0xFFFFFFFF),
                                     Color(0x00FFFFFF), Color(0x00FFFFFF)};
        std::shared_ptr<Gradient> triangleGradient = Gradient::linear(
            Offset(_textBoundingRect.width() * -0.5, 0.0),
            Offset(_textBoundingRect.width() * 1.5, 0.0), colors,
            {0.0, std::max(0.0, std::abs(_config._position) - 0.1),
             std::min(std::abs(_config._position) + 0.1, 1.0), 1.0});
        paint.setShader(triangleGradient);

        canvas.drawRect(
            _textBoundingRect.inflate(_textBoundingRect.width() * 0.5), paint);
      }
      canvas.restore();
    }
  }
  _paintLogo(canvas, logoSquare);
  if (_config._opacity < 1.0) {
    canvas.restore();
  }
}

}  // namespace keels