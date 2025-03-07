#ifndef FLUTTER_LIB_PAINTING_SHAPE_DECORATION_H
#define FLUTTER_LIB_PAINTING_SHAPE_DECORATION_H

#include <memory>
#include <optional>
#include <vector>
#include "borders.h"
#include "box_decoration.h"
#include "box_shadow.h"
#include "decoration.h"
#include "decoration_image.h"
#include "flutter/lib/foundation/diagnostics.h"
#include "flutter/lib/ui/painting.h"
#include "gradient.h"

namespace keels {

// The ShapeDecoration class provides a way to draw a ShapeBorder,
// optionally filling it with a color or a gradient, optionally painting an
// image into it, and optionally casting a shadow.
class ShapeDecoration : std::enable_shared_from_this<ShapeDecoration>,
                        public Decoration {
 public:
  /// Creates a shape decoration.
  ///
  /// * If [color] is null, this decoration does not paint a background color.
  /// * If [gradient] is null, this decoration does not paint gradients.
  /// * If [image] is null, this decoration does not paint a background image.
  /// * If [shadows] is null, this decoration does not paint a shadow.
  ///
  /// The [color] and [gradient] properties are mutually exclusive, one (or
  /// both) of them must be null.
  ShapeDecoration(const std::optional<Color>& color,
                  const std::optional<DecorationImage>& image,
                  const std::shared_ptr<Gradient>& gradient,
                  const std::optional<std::vector<BoxShadow>>& shadows,
                  const std::shared_ptr<ShapeBorder>& shape);

  /// Creates a shape decoration configured to match a [BoxDecoration].
  static std::shared_ptr<ShapeDecoration> fromBoxDecoration(
      const BoxDecoration& source);

  fml::RefPtr<Path> getClipPath(const Rect& rect,
                                TextDirection textDirection) const override;

  /// The inset space occupied by the [shape]'s border.
  ///
  /// This value may be misleading. See the discussion at
  /// [ShapeBorder.dimensions].
  std::shared_ptr<EdgeInsetsGeometry> getPadding() const;

  bool isComplex() const override;

  /// Linearly interpolate between two shapes.
  ///
  /// Interpolates each parameter of the decoration separately.
  ///
  /// If both values are null, this returns null. Otherwise, it returns a
  /// non-null value, with null arguments treated like a [ShapeDecoration] whose
  /// fields are all null (including the [shape], which cannot normally be
  /// null).
  static std::shared_ptr<ShapeDecoration> lerp(
      const std::shared_ptr<ShapeDecoration>& a,
      const std::shared_ptr<ShapeDecoration>& b,
      double t);

  /// Creates a ShapeDecoration that interpolates between the provided
  /// [Decoration] and this object.
  std::shared_ptr<Decoration> lerpFrom(const std::shared_ptr<Decoration>& a,
                                       double t) override;

  /// Creates a ShapeDecoration that interpolates between this object and the
  /// provided [Decoration].
  std::shared_ptr<Decoration> lerpTo(const std::shared_ptr<Decoration>& b,
                                     double t) override;

  bool operator==(const Decoration& other) const;

  size_t getHashCode() const;

  void debugFillProperties(DiagnosticPropertiesBuilder& properties) const;

  bool hitTest(const Size& size,
               const Offset& position,
               TextDirection textDirection) const override;

  /// Creates a [BoxPainter] that will paint this decoration.
  std::shared_ptr<BoxPainter> createBoxPainter(
      std::function<void()> onChanged = nullptr) override;

  std::optional<Color> color;
  std::optional<DecorationImage> image;
  std::shared_ptr<Gradient> gradient;  // Gradient is virtual class
  std::optional<std::vector<BoxShadow>> shadows;
  std::shared_ptr<ShapeBorder> shape;

  DecorationType getType() const override;
};

class _ShapeDecorationPainter : public BoxPainter {
 public:
  _ShapeDecorationPainter(const ShapeDecoration& decoration,
                          std::function<void()> onChanged);

  std::function<void()> getOnChanged() const;
  void dispose() override;
  void paint(Canvas& canvas,
             const Offset& offset,
             const ImageConfiguration& configuration) override;

 private:
  void _precache(const Rect& rect, TextDirection textDirection);
  void _paintShadows(Canvas& canvas,
                     const Rect& rect,
                     TextDirection textDirection);
  void _paintInterior(Canvas& canvas,
                      const Rect& rect,
                      TextDirection textDirection);
  void _paintImage(Canvas& canvas, const ImageConfiguration& configuration);

  const ShapeDecoration& _decoration;
  std::optional<Rect> _lastRect;
  TextDirection _lastTextDirection;
  fml::RefPtr<Path> _outerPath;
  fml::RefPtr<Path> _innerPath;
  std::optional<Paint> _interiorPaint;
  int64_t _shadowCount;
  std::vector<Rect> _shadowBounds;
  std::vector<fml::RefPtr<Path>> _shadowPaths;
  std::vector<Paint> _shadowPaints;
  std::shared_ptr<DecorationImagePainter> _imagePainter;
};

}  // namespace keels
#endif  // FLUTTER_LIB_PAINTING_SHAPE_DECORATION_H