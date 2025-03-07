#ifndef FLUTTER_LIB_RENDERING_IMAGE_H_
#define FLUTTER_LIB_RENDERING_IMAGE_H_

#include "box.h"
#include "flutter/lib/ui/painting.h"
#include "flutter/lib/painting/decoration_image.h"
#include "flutter/lib/animation/animation.h"

namespace keels {
/// An image in the render tree.
///
/// The render image attempts to find a size for itself that fits in the given
/// constraints and preserves the image's intrinsic aspect ratio.
///
/// The image is painted using [paintImage], which describes the meanings of the
/// various fields on this class in more detail.
class RenderImage : public RenderBox {
public:
    /// Creates a render box that displays an image.
    ///
    /// The [textDirection] argument must not be null if [alignment] will need
    /// resolving or if [matchTextDirection] is true.
    RenderImage(
        std::shared_ptr<Image> image = nullptr,
        std::optional<std::string> debugImageLabel = std::nullopt,
        std::optional<double> width = std::nullopt,
        std::optional<double> height = std::nullopt,
        double scale = 1.0,
        std::optional<Color> color = std::nullopt,
        std::shared_ptr<Animation<double>> opacity = nullptr,
        std::optional<BlendMode> colorBlendMode = std::nullopt,
        std::optional<BoxFit> fit = std::nullopt,
        std::shared_ptr<AlignmentGeometry> alignment 
            = std::static_pointer_cast<AlignmentGeometry>(std::make_shared<Alignment>(Alignment::center)),
        ImageRepeat repeat = ImageRepeat::NoRepeat,
        std::optional<Rect> centerSlice = std::nullopt,
        bool matchTextDirection = false,
        std::optional<TextDirection> textDirection = std::nullopt,
        bool invertColors = false,
        bool isAntiAlias = false,
        FilterQuality filterQuality = FilterQuality::LOW
    );

    /// The image to display.
    std::shared_ptr<Image> getImage() const;
    void setImage(std::shared_ptr<Image> value);

    /// A string used to identify the source of the image.
    std::optional<std::string> debugImageLabel;

    /// If non-null, requires the image to have this width.
    ///
    /// If null, the image will pick a size that best preserves its intrinsic
    /// aspect ratio.
    std::optional<double> getWidth() const;
    void setWidth(std::optional<double> value);

    /// If non-null, requires the image to have this height.
    std::optional<double> getHeight() const;
    void setHeight(std::optional<double> value);

    /// Specifies the image's scale.
    double getScale() const;
    void setScale(double value);

    /// If non-null, this color is blended with each image pixel using [colorBlendMode].
    std::optional<Color> getColor() const;
    void setColor(std::optional<Color> value);

    /// If non-null, the value from the [Animation] is multiplied with the opacity
    /// of each image pixel before painting onto the canvas.
    std::shared_ptr<Animation<double>> getOpacity() const;
    void setOpacity(std::shared_ptr<Animation<double>> value);

    /// Used to set the filterQuality of the image.
    FilterQuality getFilterQuality() const;
    void setFilterQuality(FilterQuality value);

    /// Used to combine [color] with this image.
    std::optional<BlendMode> getColorBlendMode() const;
    void setColorBlendMode(std::optional<BlendMode> value);

    /// How to inscribe the image into the space allocated during layout.
    std::optional<BoxFit> getFit() const;
    void setFit(std::optional<BoxFit> value);

    /// How to align the image within its bounds.
    std::shared_ptr<AlignmentGeometry> getAlignment() const;
    void setAlignment(std::shared_ptr<AlignmentGeometry> value);

    /// How to repeat this image if it doesn't fill its layout bounds.
    ImageRepeat getRepeat() const;
    void setRepeat(ImageRepeat value);

    /// The center slice for a nine-patch image.
    std::optional<Rect> getCenterSlice() const;
    void setCenterSlice(std::optional<Rect> value);

    /// Whether to invert the colors of the image.
    bool getInvertColors() const;
    void setInvertColors(bool value);

    /// Whether to paint the image in the direction of the [TextDirection].
    bool getMatchTextDirection() const;
    void setMatchTextDirection(bool value);

    /// The text direction with which to resolve [alignment].
    std::optional<TextDirection> getTextDirection() const;
    void setTextDirection(std::optional<TextDirection> value);

    /// Whether to paint the image with anti-aliasing.
    bool getIsAntiAlias() const;
    void setIsAntiAlias(bool value);

    // Overrides from RenderBox
    double computeMinIntrinsicWidth(double height) override;
    double computeMaxIntrinsicWidth(double height) override;
    double computeMinIntrinsicHeight(double width) override;
    double computeMaxIntrinsicHeight(double width) override;
    bool hitTestSelf(const Offset& position) override;
    Size computeDryLayout(const Constraints& constraints) override;
    void performLayout() override;
    void attach(PipelineOwner* owner) override;
    void detach() override;
    void paint(PaintingContext& context, const Offset& offset) override;
    void dispose() override;

    // [TODO] : depend on DiagnosticPropertiesBuilder
    // void debugFillProperties(DiagnosticPropertiesBuilder& properties) override;

    // [TODO] : 抽象类
    std::optional<double> computeDistanceToActualBaseline(TextBaseline baseline) override;

private:
    void _resolve();
    void _markNeedResolution();
    void _updateColorFilter();

    /// Find a size for the render image within the given constraints.
    ///
    ///  - The dimensions of the RenderImage must fit within the constraints.
    ///  - The aspect ratio of the RenderImage matches the intrinsic aspect
    ///    ratio of the image.
    ///  - The RenderImage's dimension are maximal subject to being smaller than
    ///    the intrinsic size of the image.
    Size _sizeForConstraints(BoxConstraints constraints) const;

    std::shared_ptr<Image> _image;
    std::optional<std::string> _debugImageLabel;
    std::optional<double> _width;
    std::optional<double> _height;
    double _scale;
    std::optional<Color> _color;
    std::shared_ptr<Animation<double>> _opacity;
    std::optional<BlendMode> _colorBlendMode;
    std::optional<BoxFit> _fit;
    std::shared_ptr<AlignmentGeometry> _alignment;
    ImageRepeat _repeat;
    std::optional<Rect> _centerSlice;
    bool _matchTextDirection;
    std::optional<TextDirection> _textDirection;
    bool _invertColors;
    bool _isAntiAlias;
    FilterQuality _filterQuality;

    std::optional<Alignment> _resolvedAlignment;
    std::optional<bool> _flipHorizontally;
    std::shared_ptr<ColorFilter> _colorFilter;
};
} // namespace keels
#endif // FLUTTER_LIB_RENDERING_IMAGE_H_