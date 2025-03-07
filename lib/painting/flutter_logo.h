#ifndef FLUTTER_LIB_PAINTING_FLUTTER_LOGO_H
#define FLUTTER_LIB_PAINTING_FLUTTER_LOGO_H

#include "flutter/lib/foundation/diagnostics.h"
#include "flutter/lib/painting/decoration.h"
#include "flutter/lib/painting/edge_insets.h"
#include "flutter/lib/painting/text_painter.h"

namespace keels {

/// Possible ways to draw Flutter's logo.
enum class FlutterLogoStyle {
  /// Show only Flutter's logo, not the "Flutter" label.
  ///
  /// This is the default behavior for [FlutterLogoDecoration] objects.
  MARKONLY,

  /// Show Flutter's logo on the left, and the "Flutter" label to its right.
  HORIZONTAL,

  /// Show Flutter's logo above the "Flutter" label.
  STACKED,
};

/// An immutable description of how to paint Flutter's logo.
class FlutterLogoDecoration
    : std::enable_shared_from_this<FlutterLogoDecoration>,
      public Decoration {
 public:
  /// Creates a decoration that knows how to paint Flutter's logo.
  ///
  /// The [style] controls whether and where to draw the "Flutter" label. If one
  /// is shown, the [textColor] controls the color of the label.
  FlutterLogoDecoration(const Color& textColor = Color(0xFF757575),
                        FlutterLogoStyle style = FlutterLogoStyle::MARKONLY,
                        const EdgeInsets& margin = EdgeInsets::zero);

  FlutterLogoDecoration(const Color& textColor,
                        FlutterLogoStyle style,
                        const EdgeInsets& margin,
                        double position,
                        double opacity);

  FlutterLogoDecoration(const FlutterLogoDecoration&) = default;
  FlutterLogoDecoration& operator=(const FlutterLogoDecoration&) = default;

  /// Linearly interpolate between two Flutter logo descriptions.
  ///
  /// Interpolates both the color and the style in a continuous fashion.
  ///
  /// If both values are null, this returns null. Otherwise, it returns a
  /// non-null value. If one of the values is null, then the result is obtained
  /// by scaling the other value's opacity and [margin].
  ///
  /// {@macro dart.ui.shadow.lerp}
  ///
  /// See also:
  ///
  ///  * [Decoration.lerp], which interpolates between arbitrary decorations.
  static std::shared_ptr<FlutterLogoDecoration> lerp(
      const std::shared_ptr<FlutterLogoDecoration> a,
      const std::shared_ptr<FlutterLogoDecoration> b,
      double t);

  std::shared_ptr<BoxPainter> createBoxPainter(
      std::function<void()> onChanged = nullptr) override;

  fml::RefPtr<Path> getClipPath(const Rect& rect,
                                TextDirection textDirection) const override;

  bool hitTest(const Size& size,
               const Offset& position,
               TextDirection textDirection) const override;

  std::shared_ptr<Decoration> lerpFrom(const std::shared_ptr<Decoration>& a,
                                       double t) override;

  std::shared_ptr<Decoration> lerpTo(const std::shared_ptr<Decoration>& a,
                                     double t) override;

  bool operator==(const Decoration& other) const;

  size_t getHashCode() const;

  void debugFillProperties(DiagnosticPropertiesBuilder& properties);

  DecorationType getType() const override;

  bool debugAssertIsValid() const;

  Color textColor;
  FlutterLogoStyle style;
  EdgeInsets margin;
  bool isComplex() const override;

 private:
  // The following are set when lerping, to represent states that can't be
  // represented by the constructor.
  double _position;  // -1.0 for stacked, 1.0 for horizontal, 0.0 for no logo
  double _opacity;   // 0.0 .. 1.0

  bool _inTransition() const;
};

// An object that paints a BoxDecoration into a canvas.
class _FlutterLogoPainter : public BoxPainter {
 public:
  // Constructor
  _FlutterLogoPainter(const FlutterLogoDecoration& config);

  // Destructor
  ~_FlutterLogoPainter() override;

  // Dispose method
  void dispose() override;

 private:
  // Prepare text method
  void _prepareText();

  // Paint logo method
  void _paintLogo(Canvas& canvas, const Rect& rect);

  // Paint method
  void paint(Canvas& canvas,
             const Offset& offset,
             const ImageConfiguration& configuration) override;

 private:
  FlutterLogoDecoration _config;
  TextPainter _textPainter;
  Rect _textBoundingRect;
};

}  // namespace keels
#endif  // FLUTTER_LIB_PAINTING_FLUTTER_LOGO_H