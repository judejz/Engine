#ifndef FLUTTER_LIB_PAINTING_PAINTING_H_
#define FLUTTER_LIB_PAINTING_PAINTING_H_
#include <cstdint>
#include <vector>
#include <memory>  // For unique_ptr
#include <array>
#include "flutter/lib/painting/color.h"
namespace keels {

class MaskFilter;

/// Styles to use for blurs in [MaskFilter] objects.
// These enum values must be kept in sync with DlBlurStyle.
enum class BlurStyle {
    // These mirror DlBlurStyle and must be kept in sync.
    
    /// Fuzzy inside and outside. This is useful for painting shadows that are
    /// offset from the shape that ostensibly is casting the shadow.
    kNormal,
    
    /// Solid inside, fuzzy outside. This corresponds to drawing the shape, and
    /// additionally drawing the blur. This can make objects appear brighter,
    /// maybe even as if they were fluorescent.
    kSolid,
    
    /// Nothing inside, fuzzy outside. This is useful for painting shadows for
    /// partially transparent shapes, when they are painted separately but without
    /// an offset, so that the shadow doesn't paint below the shape.
    kOuter,
    
    /// Fuzzy inside, nothing outside. This can make shapes appear to be lit from
    /// within.
    kInner,
};

// RefCnt is used to be compatible with sk_sp smart pointer;
class RefCnt {
public:
    // Default constructor
    RefCnt() = default;

    // Default destructor
    virtual ~RefCnt() = default;

    // Prevent copy constructor
    RefCnt(const RefCnt&) = delete;

    // Prevent assignment operator
    RefCnt& operator=(const RefCnt&) = delete;

    virtual void ref() const {} ;
    virtual void unref() const {};
    virtual bool unique() const {return true;}
    virtual int getRefCnt() const {return  -1;};
};

/// The algorithm to use when compositing a shape or image onto a canvas.
///
/// When drawing a shape or image onto a canvas, different algorithms can be
/// used to blend the pixels. The different values of [BlendMode] specify
/// different such algorithms.
///
/// Each algorithm has two inputs, the _source_, which is the image being drawn,
/// Algorithms to use when painting on the canvas.
///
/// When drawing a shape or image onto a canvas, different algorithms can be
/// used to blend the pixels. The different values of [BlendMode] specify
/// different such algorithms.
///
/// Each algorithm has two inputs, the _source_, which is the image being drawn,
/// and the _destination_, which is the image into which the source image is
/// being composited. The destination is often thought of as the _background_.
/// The source and destination both have four color channels, the red, green,
/// blue, and alpha channels. These are typically represented as numbers in the
/// range 0.0 to 1.0. The output of the algorithm also has these same four
/// channels, with values computed from the source and destination.
///
/// The documentation of each value below describes how the algorithm works. In
/// each case, an image shows the output of blending a source image with a
/// destination image. In the images below, the destination is represented by an
/// image with horizontal lines and an opaque landscape photograph, and the
/// source is represented by an image with vertical lines (the same lines but
/// rotated) and a bird clip-art image. The [src] mode shows only the source
/// image, and the [dst] mode shows only the destination image. In the
/// documentation below, the transparency is illustrated by a checkerboard
/// pattern. The [clear] mode drops both the source and destination, resulting
/// in an output that is entirely transparent (illustrated by a solid
/// checkerboard pattern).
///
/// The horizontal and vertical bars in these images show the red, green, and
/// blue channels with varying opacity levels, then all three color channels
/// together with those same varying opacity levels, then all three color
/// channels set to zero with those varying opacity levels, then two bars showing
/// a red/green/blue repeating gradient, the first with full opacity and the
/// second with partial opacity, and finally a bar with the three color channels
/// set to zero but the opacity varying in a repeating gradient.
///
/// ## Application to the [Canvas] API
///
/// When using [Canvas.saveLayer] and [Canvas.restore], the blend mode of the
/// [Paint] given to the [Canvas.saveLayer] will be applied when
/// [Canvas.restore] is called. Each call to [Canvas.saveLayer] introduces a new
/// layer onto which shapes and images are painted; when [Canvas.restore] is
/// called, that layer is then composited onto the parent layer, with the source
/// being the most-recently-drawn shapes and images, and the destination being
/// the parent layer. (For the first [Canvas.saveLayer] call, the parent layer
/// is the canvas itself.)
///
/// See also:
///
///  * [Paint.blendMode], which uses [BlendMode] to define the compositing
///    strategy.
enum class BlendMode {
    // This list comes from Skia's SkXfermode.h and the values (order) should be
    // kept in sync.
    // See: https://skia.org/docs/user/api/skpaint_overview/#SkXfermode
  
    /// Drop both the source and destination images, leaving nothing.
    ///
    /// This corresponds to the "clear" Porter-Duff operator.
    ///
    /// ![](https://flutter.github.io/assets-for-api-docs/assets/dart-ui/blend_mode_clear.png)
    kClear,
  
    /// Drop the destination image, only paint the source image.
    ///
    /// Conceptually, the destination is first cleared, then the source image is
    /// painted.
    ///
    /// This corresponds to the "Copy" Porter-Duff operator.
    ///
    /// ![](https://flutter.github.io/assets-for-api-docs/assets/dart-ui/blend_mode_src.png)
    kSrc,
  
    /// Drop the source image, only paint the destination image.
    ///
    /// Conceptually, the source image is discarded, leaving the destination
    /// untouched.
    ///
    /// This corresponds to the "Destination" Porter-Duff operator.
    ///
    /// ![](https://flutter.github.io/assets-for-api-docs/assets/dart-ui/blend_mode_dst.png)
    kDst,
  
    /// Composite the source image over the destination image.
    ///
    /// This is the default value. It represents the most intuitive case, where
    /// shapes are painted on top of what is below, with transparent areas showing
    /// the destination layer.
    ///
    /// This corresponds to the "Source over Destination" Porter-Duff operator,
    /// also known as the Painter's Algorithm.
    ///
    /// ![](https://flutter.github.io/assets-for-api-docs/assets/dart-ui/blend_mode_srcOver.png)
    kSrcOver,
  
    /// Composite the source image under the destination image.
    ///
    /// This is the opposite of [srcOver].
    ///
    /// This corresponds to the "Destination over Source" Porter-Duff operator.
    ///
    /// ![](https://flutter.github.io/assets-for-api-docs/assets/dart-ui/blend_mode_dstOver.png)
    ///
    /// This is useful when the source image should have been painted before the
    /// destination image, but could not be.
    kDstOver,
  
    /// Show the source image, but only where the two images overlap. The
    /// destination image is not rendered, it is treated merely as a mask. The
    /// color channels of the destination are ignored, only the opacity has an
    /// effect.
    ///
    /// To show the destination image instead, consider [dstIn].
    ///
    /// To reverse the semantic of the mask (only showing the source where the
    /// destination is absent, rather than where it is present), consider
    /// [srcOut].
    ///
    /// This corresponds to the "Source in Destination" Porter-Duff operator.
    ///
    /// ![](https://flutter.github.io/assets-for-api-docs/assets/dart-ui/blend_mode_srcIn.png)
    kSrcIn,
  
    /// Show the destination image, but only where the two images overlap. The
    /// source image is not rendered, it is treated merely as a mask. The color
    /// channels of the source are ignored, only the opacity has an effect.
    ///
    /// To show the source image instead, consider [srcIn].
    ///
    /// To reverse the semantic of the mask (only showing the source where the
    /// destination is present, rather than where it is absent), consider [dstOut].
    ///
    /// This corresponds to the "Destination in Source" Porter-Duff operator.
    ///
    /// ![](https://flutter.github.io/assets-for-api-docs/assets/dart-ui/blend_mode_dstIn.png)
    kDstIn,
  
    /// Show the source image, but only where the two images do not overlap. The
    /// destination image is not rendered, it is treated merely as a mask. The color
    /// channels of the destination are ignored, only the opacity has an effect.
    ///
    /// To show the destination image instead, consider [dstOut].
    ///
    /// To reverse the semantic of the mask (only showing the source where the
    /// destination is present, rather than where it is absent), consider [srcIn].
    ///
    /// This corresponds to the "Source out Destination" Porter-Duff operator.
    ///
    /// ![](https://flutter.github.io/assets-for-api-docs/assets/dart-ui/blend_mode_srcOut.png)
    kSrcOut,
  
    /// Show the destination image, but only where the two images do not overlap. The
    /// source image is not rendered, it is treated merely as a mask. The color
    /// channels of the source are ignored, only the opacity has an effect.
    ///
    /// To show the source image instead, consider [srcOut].
    ///
    /// To reverse the semantic of the mask (only showing the destination where the
    /// source is present, rather than where it is absent), consider [dstIn].
    ///
    /// This corresponds to the "Destination out Source" Porter-Duff operator.
    ///
    /// ![](https://flutter.github.io/assets-for-api-docs/assets/dart-ui/blend_mode_dstOut.png)
    kDstOut,
  
    /// Composite the source image over the destination image, but only where it
    /// overlaps the destination.
    ///
    /// This corresponds to the "Source atop Destination" Porter-Duff operator.
    ///
    /// This is essentially the [srcOver] operator, but with the output's opacity
    /// channel being set to that of the destination image instead of being a
    /// combination of both image's opacity channels.
    ///
    /// For a variant with the destination on top instead of the source, see
    /// [dstATop].
    ///
    /// ![](https://flutter.github.io/assets-for-api-docs/assets/dart-ui/blend_mode_srcATop.png)
    kSrcATop,
  
    /// Composite the destination image over the source image, but only where it
    /// overlaps the source.
    ///
    /// This corresponds to the "Destination atop Source" Porter-Duff operator.
    ///
    /// This is essentially the [dstOver] operator, but with the output's opacity
    /// channel being set to that of the source image instead of being a
    /// combination of both image's opacity channels.
    ///
    /// For a variant with the source on top instead of the destination, see
    /// [srcATop].
    ///
    /// ![](https://flutter.github.io/assets-for-api-docs/assets/dart-ui/blend_mode_dstATop.png)
    kDstATop,
  
    /// Apply a bitwise `xor` operator to the source and destination images. This
    /// leaves transparency where they would overlap.
    ///
    /// This corresponds to the "Source xor Destination" Porter-Duff operator.
    ///
    /// ![](https://flutter.github.io/assets-for-api-docs/assets/dart-ui/blend_mode_xor.png)
    kXor,
  
    /// Sum the components of the source and destination images.
    ///
    /// Transparency in a pixel of one of the images reduces the contribution of
    /// that image to the corresponding output pixel, as if the color of that
    /// pixel in that image was darker.
    ///
    /// This corresponds to the "Source plus Destination" Porter-Duff operator.
    ///
    /// This is the right blend mode for cross-fading between two images. Consider
    /// two images A and B, and an interpolation time variable _t_ (from 0.0 to
    /// 1.0). To cross fade between them, A should be drawn with opacity 1.0 - _t_
    /// into a new layer using [BlendMode.srcOver], and B should be drawn on top
    /// of it, at opacity _t_, into the same layer, using [BlendMode.plus].
    ///
    /// ![](https://flutter.github.io/assets-for-api-docs/assets/dart-ui/blend_mode_plus.png)
    kPlus,
  
    /// Multiply the color components of the source and destination images.
    ///
    /// This can only result in the same or darker colors (multiplying by white,
    /// 1.0, results in no change; multiplying by black, 0.0, results in black).
    ///
    /// When compositing two opaque images, this has similar effect to overlapping
    /// two transparencies on a projector.
    ///
    /// For a variant that also multiplies the alpha channel, consider [multiply].
    ///
    /// ![](https://flutter.github.io/assets-for-api-docs/assets/dart-ui/blend_mode_modulate.png)
    ///
    /// See also:
    ///
    ///  * [screen], which does a similar computation but inverted.
    ///  * [overlay], which combines [modulate] and [screen] to favor the
    ///    destination image.
    ///  * [hardLight], which combines [modulate] and [screen] to favor the
    ///    source image.
    kModulate,
  
    // Following blend modes are defined in the CSS Compositing standard.
  
    /// Multiply the inverse of the components of the source and destination
    /// images, and inverse the result.
    ///
    /// Inverting the components means that a fully saturated channel (opaque
    /// white) is treated as the value 0.0, and values normally treated as 0.0
    /// (black, transparent) are treated as 1.0.
    ///
    /// This is essentially the same as [modulate] blend mode, but with the values
    /// of the colors inverted before the multiplication and the result being
    /// inverted back before rendering.
    ///
    /// This can only result in the same or lighter colors (multiplying by black,
    /// 1.0, results in no change; multiplying by white, 0.0, results in white).
    /// Similarly, in the alpha channel, it can only result in more opaque colors.
    ///
    /// This has similar effect to two projectors displaying their images on the
    /// same screen simultaneously.
    ///
    /// ![](https://flutter.github.io/assets-for-api-docs/assets/dart-ui/blend_mode_screen.png)
    ///
    /// See also:
    ///
    ///  * [modulate], which does a similar computation but without inverting the
    ///    values.
    ///  * [overlay], which combines [modulate] and [screen] to favor the
    ///    destination image.
    ///  * [hardLight], which combines [modulate] and [screen] to favor the
    ///    source image.
    kScreen,  // The last coeff mode.
  
    /// Multiply the components of the source and destination images after
    /// adjusting them to favor the destination.
    ///
    /// Specifically, if the destination value is smaller, this multiplies it with
    /// the source value, whereas is the source value is smaller, it multiplies
    /// the inverse of the source value with the inverse of the destination value,
    /// then inverts the result.
    ///
    /// Inverting the components means that a fully saturated channel (opaque
    /// white) is treated as the value 0.0, and values normally treated as 0.0
    /// (black, transparent) are treated as 1.0.
    ///
    /// ![](https://flutter.github.io/assets-for-api-docs/assets/dart-ui/blend_mode_overlay.png)
    ///
    /// See also:
    ///
    ///  * [modulate], which always multiplies the values.
    ///  * [screen], which always multiplies the inverses of the values.
    ///  * [hardLight], which is similar to [overlay] but favors the source image
    ///    instead of the destination image.
    kOverlay,
  
    /// Composite the source and destination image by choosing the lowest value
    /// from each color channel.
    ///
    /// The opacity of the output image is computed in the same way as for
    /// [srcOver].
    ///
    /// ![](https://flutter.github.io/assets-for-api-docs/assets/dart-ui/blend_mode_darken.png)
    kDarken,
  
    /// Composite the source and destination image by choosing the highest value
    /// from each color channel.
    ///
    /// The opacity of the output image is computed in the same way as for
    /// [srcOver].
    ///
    /// ![](https://flutter.github.io/assets-for-api-docs/assets/dart-ui/blend_mode_lighten.png)
    kLighten,
  
    /// Divide the destination by the inverse of the source.
    ///
    /// Inverting the components means that a fully saturated channel (opaque
    /// white) is treated as the value 0.0, and values normally treated as 0.0
    /// (black, transparent) are treated as 1.0.
    ///
    /// ![](https://flutter.github.io/assets-for-api-docs/assets/dart-ui/blend_mode_colorDodge.png)
    kColorDodge,
  
    /// Divide the inverse of the destination by the source, and inverse the result.
    ///
    /// Inverting the components means that a fully saturated channel (opaque
    /// white) is treated as the value 0.0, and values normally treated as 0.0
    /// (black, transparent) are treated as 1.0.
    ///
    /// ![](https://flutter.github.io/assets-for-api-docs/assets/dart-ui/blend_mode_colorBurn.png)
    kColorBurn,
  
    /// Multiply the components of the source and destination images after
    /// adjusting them to favor the source.
    ///
    /// Specifically, if the source value is smaller, this multiplies it with the
    /// destination value, whereas is the destination value is smaller, it
    /// multiplies the inverse of the destination value with the inverse of the
    /// source value, then inverts the result.
    ///
    /// Inverting the components means that a fully saturated channel (opaque
    /// white) is treated as the value 0.0, and values normally treated as 0.0
    /// (black, transparent) are treated as 1.0.
    ///
    /// ![](https://flutter.github.io/assets-for-api-docs/assets/dart-ui/blend_mode_hardLight.png)
    ///
    /// See also:
    ///
    ///  * [modulate], which always multiplies the values.
    ///  * [screen], which always multiplies the inverses of the values.
    ///  * [overlay], which is similar to [hardLight] but favors the destination
    ///    image instead of the source image.
    kHardLight,
  
    /// Use [colorDodge] for source values below 0.5 and [colorBurn] for source
    /// values above 0.5.
    ///
    /// This results in a similar but softer effect than [overlay].
    ///
    /// ![](https://flutter.github.io/assets-for-api-docs/assets/dart-ui/blend_mode_softLight.png)
    ///
    /// See also:
    ///
    ///  * [color], which is a more subtle tinting effect.
    kSoftLight,
  
    /// Subtract the smaller value from the bigger value for each channel.
    ///
    /// Compositing black has no effect; compositing white inverts the colors of
    /// the other image.
    ///
    /// The opacity of the output image is computed in the same way as for
    /// [srcOver].
    ///
    /// The effect is similar to [exclusion] but harsher.
    ///
    /// ![](https://flutter.github.io/assets-for-api-docs/assets/dart-ui/blend_mode_difference.png)
    kDifference,
  
    /// Subtract double the product of the two images from the sum of the two
    /// images.
    ///
    /// Compositing black has no effect; compositing white inverts the colors of
    /// the other image.
    ///
    /// The opacity of the output image is computed in the same way as for
    /// [srcOver].
    ///
    /// The effect is similar to [difference] but softer.
    ///
    /// ![](https://flutter.github.io/assets-for-api-docs/assets/dart-ui/blend_mode_exclusion.png)
    kExclusion,
  
    /// Multiply the components of the source and destination images, including
    /// the alpha channel.
    ///
    /// This can only result in the same or darker colors (multiplying by white,
    /// 1.0, results in no change; multiplying by black, 0.0, results in black).
    ///
    /// Since the alpha channel is also multiplied, a fully-transparent pixel
    /// (opacity 0.0) in one image results in a fully transparent pixel in the
    /// output. This is similar to [dstIn], but with the colors combined.
    ///
    /// For a variant that multiplies the colors but does not multiply the alpha
    /// channel, consider [modulate].
    ///
    /// ![](https://flutter.github.io/assets-for-api-docs/assets/dart-ui/blend_mode_multiply.png)
    kMultiply,  // The last separable mode.
  
    /// Take the hue of the source image, and the saturation and luminosity of the
    /// destination image.
    ///
    /// The effect is to tint the destination image with the source image.
    ///
    /// The opacity of the output image is computed in the same way as for
    /// [srcOver]. Regions that are entirely transparent in the source image take
    /// their hue from the destination.
    ///
    /// ![](https://flutter.github.io/assets-for-api-docs/assets/dart-ui/blend_mode_hue.png)
    ///
    /// See also:
    ///
    ///  * [color], which is a similar but stronger effect as it also applies the
    ///    saturation of the source image.
    ///  * [HSVColor], which allows colors to be expressed using Hue rather than
    ///    the red/green/blue channels of [Color].
    kHue,
  
    /// Take the saturation of the source image, and the hue and luminosity of the
    /// destination image.
    ///
    /// The opacity of the output image is computed in the same way as for
    /// [srcOver]. Regions that are entirely transparent in the source image take
    /// their saturation from the destination.
    ///
    /// ![](https://flutter.github.io/assets-for-api-docs/assets/dart-ui/blend_mode_hue.png)
    ///
    /// See also:
    ///
    ///  * [color], which also applies the hue of the source image.
    ///  * [luminosity], which applies the luminosity of the source image to the
    ///    destination.
    kSaturation,
  
    /// Take the hue and saturation of the source image, and the luminosity of the
    /// destination image.
    ///
    /// The effect is to tint the destination image with the source image.
    ///
    /// The opacity of the output image is computed in the same way as for
    /// [srcOver]. Regions that are entirely transparent in the source image take
    /// their hue and saturation from the destination.
    ///
    /// ![](https://flutter.github.io/assets-for-api-docs/assets/dart-ui/blend_mode_color.png)
    ///
    /// See also:
    ///
    ///  * [hue], which is a similar but weaker effect.
    ///  * [softLight], which is a similar tinting effect but also tints white.
    ///  * [saturation], which only applies the saturation of the source image.
    kColor,
  
    /// Take the luminosity of the source image, and the hue and saturation of the
    /// destination image.
    ///
    /// The opacity of the output image is computed in the same way as for
    /// [srcOver]. Regions that are entirely transparent in the source image take
    /// their luminosity from the destination.
    ///
    /// ![](https://flutter.github.io/assets-for-api-docs/assets/dart-ui/blend_mode_luminosity.png)
    ///
    /// See also:
    ///
    ///  * [saturation], which applies the saturation of the source image to the
    ///    destination.
    ///  * [ImageFilter.blur], which can be used with [BackdropFilter] for a
    ///    related effect.
    kLuminosity,
};

/// Quality levels for image sampling in [ImageFilter] and [Shader] objects that sample
/// images and for [Canvas] operations that render images.
///
/// When scaling up typically the quality is lowest at [none], higher at [low] and [medium],
/// and for very large scale factors (over 10x) the highest at [high].
///
/// When scaling down, [medium] provides the best quality especially when scaling an
/// image to less than half its size or for animating the scale factor between such
/// reductions. Otherwise, [low] and [high] provide similar effects for reductions of
/// between 50% and 100% but the image may lose detail and have dropouts below 50%.
///
/// To get high quality when scaling images up and down, or when the scale is
/// unknown, [medium] is typically a good balanced choice.
///
/// ![](https://flutter.github.io/assets-for-api-docs/assets/dart-ui/filter_quality.png)
///
/// When building for the web using the `--web-renderer=html` option, filter
/// quality has no effect. All images are rendered using the respective
/// browser's default setting.
///
/// See also:
///
///  * [Paint.filterQuality], which is used to pass [FilterQuality] to the
///    engine while using drawImage calls on a [Canvas].
///  * [ImageShader].
///  * [ImageFilter.matrix].
///  * [Canvas.drawImage].
///  * [Canvas.drawImageRect].
///  * [Canvas.drawImageNine].
///  * [Canvas.drawAtlas].
enum class FilterQuality {
    // This list and the values (order) should be kept in sync with the equivalent list
    // in lib/ui/painting/image_filter.cc
  
    /// The fastest filtering method, albeit also the lowest quality.
    ///
    /// This value results in a "Nearest Neighbor" algorithm which just
    /// repeats or eliminates pixels as an image is scaled up or down.
    kNone,
  
    /// Better quality than [none], faster than [medium].
    ///
    /// This value results in a "Bilinear" algorithm which smoothly
    /// interpolates between pixels in an image.
    kLow,
  
    /// The best all around filtering method that is only worse than [high]
    /// at extremely large scale factors.
    ///
    /// This value improves upon the "Bilinear" algorithm specified by [low]
    /// by utilizing a Mipmap that pre-computes high quality lower resolutions
    /// of the image at half (and quarter and eighth, etc.) sizes and then
    /// blends between those to prevent loss of detail at small scale sizes.
    ///
    /// {@template dart.ui.filterQuality.seeAlso}
    /// See also:
    ///
    ///  * [FilterQuality] class-level documentation that goes into detail about
    ///    relative qualities of the constant values.
    /// {@endtemplate}
    kMedium,
  
    /// Best possible quality when scaling up images by scale factors larger than
    /// 5-10x.
    ///
    /// When images are scaled down, this can be worse than [medium] for scales
    /// smaller than 0.5x, or when animating the scale factor.
    ///
    /// This option is also the slowest.
    ///
    /// This value results in a standard "Bicubic" algorithm which uses a 3rd order
    /// equation to smooth the abrupt transitions between pixels while preserving
    /// some of the sense of an edge and avoiding sharp peaks in the result.
    ///
    /// {@macro dart.ui.filterQuality.seeAlso}
    kHigh,
};

/// Styles to use for line endings.
///
/// See also:
///
///  * [Paint.strokeCap] for how this value is used.
///  * [StrokeJoin] for the different kinds of line segment joins.
// These enum values must be kept in sync with DlStrokeCap.
enum class StrokeCap {
    /// Begin and end contours with a flat edge and no extension.
    ///
    /// ![A butt cap ends line segments with a square end that stops at the end of
    /// the line segment.](https://flutter.github.io/assets-for-api-docs/assets/dart-ui/butt_cap.png)
    ///
    /// Compare to the [square] cap, which has the same shape, but extends past
    /// the end of the line by half a stroke width.
    kButt,
  
    /// Begin and end contours with a semi-circle extension.
    ///
    /// ![A round cap adds a rounded end to the line segment that protrudes
    /// by one half of the thickness of the line (which is the radius of the cap)
    /// past the end of the segment.](https://flutter.github.io/assets-for-api-docs/assets/dart-ui/round_cap.png)
    ///
    /// The cap is colored in the diagram above to highlight it: in normal use it
    /// is the same color as the line.
    kRound,
  
    /// Begin and end contours with a half square extension. This is
    /// similar to extending each contour by half the stroke width (as
    /// given by [Paint.strokeWidth]).
    ///
    /// ![A square cap has a square end that effectively extends the line length
    /// by half of the stroke width.](https://flutter.github.io/assets-for-api-docs/assets/dart-ui/square_cap.png)
    ///
    /// The cap is colored in the diagram above to highlight it: in normal use it
    /// is the same color as the line.
    ///
    /// Compare to the [butt] cap, which has the same shape, but doesn't extend
    /// past the end of the line.
    kSquare,
};

/// Styles to use for line segment joins.
///
/// This only affects line joins for polygons drawn by [Canvas.drawPath] and
/// rectangles, not points drawn as lines with [Canvas.drawPoints].
///
/// See also:
///
/// * [Paint.strokeJoin] and [Paint.strokeMiterLimit] for how this value is
///   used.
/// * [StrokeCap] for the different kinds of line endings.
// These enum values must be kept in sync with DlStrokeJoin.
enum class StrokeJoin {
    /// Joins between line segments form sharp corners.
    ///
    /// {@animation 300 300 https://flutter.github.io/assets-for-api-docs/assets/dart-ui/miter_4_join.mp4}
    ///
    /// The center of the line segment is colored in the diagram above to
    /// highlight the join, but in normal usage the join is the same color as the
    /// line.
    ///
    /// See also:
    ///
    ///   * [Paint.strokeJoin], used to set the line segment join style to this
    ///     value.
    ///   * [Paint.strokeMiterLimit], used to define when a miter is drawn instead
    ///     of a bevel when the join is set to this value.
    kMiter,
  
    /// Joins between line segments are semi-circular.
    ///
    /// {@animation 300 300 https://flutter.github.io/assets-for-api-docs/assets/dart-ui/round_join.mp4}
    ///
    /// The center of the line segment is colored in the diagram above to
    /// highlight the join, but in normal usage the join is the same color as the
    /// line.
    ///
    /// See also:
    ///
    ///   * [Paint.strokeJoin], used to set the line segment join style to this
    ///     value.
    kRound,
  
    /// Joins between line segments connect the corners of the butt ends of the
    /// line segments to give a beveled appearance.
    ///
    /// {@animation 300 300 https://flutter.github.io/assets-for-api-docs/assets/dart-ui/bevel_join.mp4}
    ///
    /// The center of the line segment is colored in the diagram above to
    /// highlight the join, but in normal usage the join is the same color as the
    /// line.
    ///
    /// See also:
    ///
    ///   * [Paint.strokeJoin], used to set the line segment join style to this
    ///     value.
    kBevel,
};

/// Strategies for painting shapes and paths on a canvas.
///
/// See [Paint.style].
// These enum values must be kept in sync with DlDrawStyle.
enum class PaintingStyle {
    // This list comes from dl_paint.h and the values (order) should be kept
    // in sync.
  
    /// Apply the [Paint] to the inside of the shape. For example, when
    /// applied to the [Canvas.drawCircle] call, this results in a disc
    /// of the given size being painted.
    kFill,
  
    /// Apply the [Paint] to the edge of the shape. For example, when
    /// applied to the [Canvas.drawCircle] call, this results is a hoop
    /// of the given size being painted. The line drawn on the edge will
    /// be the width given by the [Paint.strokeWidth] property.
    kStroke,
};

/// Different ways to clip a widget's content.
enum class Clip {
    /// No clip at all.
    ///
    /// This is the default option for most widgets: if the content does not
    /// overflow the widget boundary, don't pay any performance cost for clipping.
    ///
    /// If the content does overflow, please explicitly specify the following
    /// [Clip] options:
    ///  * [hardEdge], which is the fastest clipping, but with lower fidelity.
    ///  * [antiAlias], which is a little slower than [hardEdge], but with smoothed edges.
    ///  * [antiAliasWithSaveLayer], which is much slower than [antiAlias], and should
    ///    rarely be used.
    kNone,
  
    /// Clip, but do not apply anti-aliasing.
    ///
    /// This mode enables clipping, but curves and non-axis-aligned straight lines will be
    /// jagged as no effort is made to anti-alias.
    ///
    /// Faster than other clipping modes, but slower than [none].
    ///
    /// This is a reasonable choice when clipping is needed, if the container is an axis-
    /// aligned rectangle or an axis-aligned rounded rectangle with very small corner radii.
    ///
    /// See also:
    ///
    ///  * [antiAlias], which is more reasonable when clipping is needed and the shape is not
    ///    an axis-aligned rectangle.
    kHardEdge,
  
    /// Clip with anti-aliasing.
    ///
    /// This mode has anti-aliased clipping edges to achieve a smoother look.
    ///
    /// It' s much faster than [antiAliasWithSaveLayer], but slower than [hardEdge].
    ///
    /// This will be the common case when dealing with circles and arcs.
    ///
    /// Different from [hardEdge] and [antiAliasWithSaveLayer], this clipping may have
    /// bleeding edge artifacts.
    /// (See https://fiddle.skia.org/c/21cb4c2b2515996b537f36e7819288ae for an example.)
    ///
    /// See also:
    ///
    ///  * [hardEdge], which is a little faster, but with lower fidelity.
    ///  * [antiAliasWithSaveLayer], which is much slower, but can avoid the
    ///    bleeding edges if there's no other way.
    ///  * [Paint.isAntiAlias], which is the anti-aliasing switch for general draw operations.
    kAntiAlias,
  
    /// Clip with anti-aliasing and saveLayer immediately following the clip.
    ///
    /// This mode not only clips with anti-aliasing, but also allocates an offscreen
    /// buffer. All subsequent paints are carried out on that buffer before finally
    /// being clipped and composited back.
    ///
    /// This is very slow. It has no bleeding edge artifacts (that [antiAlias] has)
    /// but it changes the semantics as an offscreen buffer is now introduced.
    /// (See https://github.com/flutter/flutter/issues/18057#issuecomment-394197336
    /// for a difference between paint without saveLayer and paint with saveLayer.)
    ///
    /// This will be only rarely needed. One case where you might need this is if
    /// you have an image overlaid on a very different background color. In these
    /// cases, consider whether you can avoid overlaying multiple colors in one
    /// spot (e.g. by having the background color only present where the image is
    /// absent). If you can, [antiAlias] would be fine and much faster.
    kAntiAliasWithSaveLayer,
};

class ColorFilter;
class _ColorFilter;
class ImageFilter;
class _ImageFilter;
class Shader;
class FragmentShader;
//Avoid keyword conflict
#define  Paint  DlPaint
class Paint final {
public:
  Paint();
  ~Paint() = default; // Important for managing _objects

    /// Whether to apply anti-aliasing to lines and images drawn on the
    /// canvas.
    ///
    /// Defaults to true.
    bool isAntiAlias() const;
    void setIsAntiAlias(bool value);

    /// The color to use when stroking or filling a shape.
    ///
    /// Defaults to opaque black.
    ///
    /// See also:
    ///
    ///  * [style], which controls whether to stroke or fill (or both).
    ///  * [colorFilter], which overrides [color].
    ///  * [shader], which overrides [color] with more elaborate effects.
    ///
    /// This color is not used when compositing. To colorize a layer, use
    /// [colorFilter].
    Color color() const;
    void setColor(Color value);

    /// A blend mode to apply when a shape is drawn or a layer is composited.
    ///
    /// The source colors are from the shape being drawn (e.g. from
    /// [Canvas.drawPath]) or layer being composited (the graphics that were drawn
    /// between the [Canvas.saveLayer] and [Canvas.restore] calls), after applying
    /// the [colorFilter], if any.
    ///
    /// The destination colors are from the background onto which the shape or
    /// layer is being composited.
    ///
    /// Defaults to [BlendMode.srcOver].
    ///
    /// See also:
    ///
    ///  * [Canvas.saveLayer], which uses its [Paint]'s [blendMode] to composite
    ///    the layer when [Canvas.restore] is called.
    ///  * [BlendMode], which discusses the user of [Canvas.saveLayer] with
    ///    [blendMode].
    BlendMode blendMode() const;
    void setBlendMode(BlendMode value);

    /// Whether to paint inside shapes, the edges of shapes, or both.
    ///
    /// Defaults to [PaintingStyle.fill].
    PaintingStyle style() const;
    void setStyle(PaintingStyle value);


    /// How wide to make edges drawn when [style] is set to
    /// [PaintingStyle.stroke]. The width is given in logical pixels measured in
    /// the direction orthogonal to the direction of the path.
    ///
    /// Defaults to 0.0, which correspond to a hairline width.
    double strokeWidth() const;
    void setStrokeWidth(double value);

    /// The kind of finish to place on the end of lines drawn when
    /// [style] is set to [PaintingStyle.stroke].
    ///
    /// Defaults to [StrokeCap.butt], i.e. no caps.
    StrokeCap strokeCap() const;
    void setStrokeCap(StrokeCap value);

    /// The kind of finish to place on the joins between segments.
    ///
    /// This applies to paths drawn when [style] is set to [PaintingStyle.stroke],
    /// It does not apply to points drawn as lines with [Canvas.drawPoints].
    ///
    /// Defaults to [StrokeJoin.miter], i.e. sharp corners.
    ///
    /// Some examples of joins:
    ///
    /// {@animation 300 300 https://flutter.github.io/assets-for-api-docs/assets/dart-ui/miter_4_join.mp4}
    ///
    /// {@animation 300 300 https://flutter.github.io/assets-for-api-docs/assets/dart-ui/round_join.mp4}
    ///
    /// {@animation 300 300 https://flutter.github.io/assets-for-api-docs/assets/dart-ui/bevel_join.mp4}
    ///
    /// The centers of the line segments are colored in the diagrams above to
    /// highlight the joins, but in normal usage the join is the same color as the
    /// line.
    ///
    /// See also:
    ///
    ///  * [strokeMiterLimit] to control when miters are replaced by bevels when
    ///    this is set to [StrokeJoin.miter].
    ///  * [strokeCap] to control what is drawn at the ends of the stroke.
    ///  * [StrokeJoin] for the definitive list of stroke joins.
    StrokeJoin strokeJoin() const;
    void setStrokeJoin(StrokeJoin value);


    /// The limit for miters to be drawn on segments when the join is set to
    /// [StrokeJoin.miter] and the [style] is set to [PaintingStyle.stroke]. If
    /// this limit is exceeded, then a [StrokeJoin.bevel] join will be drawn
    /// instead. This may cause some 'popping' of the corners of a path if the
    /// angle between line segments is animated, as seen in the diagrams below.
    ///
    /// This limit is expressed as a limit on the length of the miter.
    ///
    /// Defaults to 4.0.  Using zero as a limit will cause a [StrokeJoin.bevel]
    /// join to be used all the time.
    ///
    /// {@animation 300 300 https://flutter.github.io/assets-for-api-docs/assets/dart-ui/miter_0_join.mp4}
    ///
    /// {@animation 300 300 https://flutter.github.io/assets-for-api-docs/assets/dart-ui/miter_4_join.mp4}
    ///
    /// {@animation 300 300 https://flutter.github.io/assets-for-api-docs/assets/dart-ui/miter_6_join.mp4}
    ///
    /// The centers of the line segments are colored in the diagrams above to
    /// highlight the joins, but in normal usage the join is the same color as the
    /// line.
    ///
    /// See also:
    ///
    ///  * [strokeJoin] to control the kind of finish to place on the joins
    ///    between segments.
    ///  * [strokeCap] to control what is drawn at the ends of the stroke.
    double strokeMiterLimit() const;
    void setStrokeMiterLimit(double value);

    /// A mask filter (for example, a blur) to apply to a shape after it has been
    /// drawn but before it has been composited into the image.
    ///
    /// See [MaskFilter] for details.
    std::optional<MaskFilter> maskFilter() const;
    void setMaskFilter(const std::optional<MaskFilter>& value);

    /// Controls the performance vs quality trade-off to use when sampling bitmaps,
    /// as with an [ImageShader], or when drawing images, as with [Canvas.drawImage],
    /// [Canvas.drawImageRect], [Canvas.drawImageNine] or [Canvas.drawAtlas].
    ///
    /// Defaults to [FilterQuality.none].
    // TODO(ianh): verify that the image drawing methods actually respect this
    FilterQuality filterQuality() const;
    void setFilterQuality(FilterQuality value);

    /// The shader to use when stroking or filling a shape.
    ///
    /// When this is null, the [color] is used instead.
    ///
    /// See also:
    ///
    ///  * [Gradient], a shader that paints a color gradient.
    ///  * [ImageShader], a shader that tiles an [Image].
    ///  * [colorFilter], which overrides [shader].
    ///  * [color], which is used if [shader] and [colorFilter] are null.
    std::shared_ptr<Shader> shader() const;
    void setShader(const std::shared_ptr<Shader>& value);

    /// A color filter to apply when a shape is drawn or when a layer is
    /// composited.
    ///
    /// See [ColorFilter] for details.
    ///
    /// When a shape is being drawn, [colorFilter] overrides [color] and [shader].
    std::shared_ptr<ColorFilter> colorFilter() const;
    void setColorFilter(const std::shared_ptr<ColorFilter>& value);

    /// The [ImageFilter] to use when drawing raster images.
    ///
    /// For example, to blur an image using [Canvas.drawImage], apply an
    /// [ImageFilter.blur]:
    ///
    /// ```dart
    /// void paint(Canvas canvas, Size size) {
    ///   canvas.drawImage(
    ///     _image,
    ///     ui.Offset.zero,
    ///     Paint()..imageFilter = ui.ImageFilter.blur(sigmaX: 0.5, sigmaY: 0.5),
    ///   );
    /// }
    /// ```
    ///
    /// See also:
    ///
    ///  * [MaskFilter], which is used for drawing geometry.
    std::shared_ptr<ImageFilter> imageFilter() const;
    void setImageFilter(const std::shared_ptr<ImageFilter>& value);

    /// Whether the colors of the image are inverted when drawn.
    ///
    /// Inverting the colors of an image applies a new color filter that will
    /// be composed with any user provided color filters. This is primarily
    /// used for implementing smart invert on iOS.
    bool invertColors() const;
    void setInvertColors(bool value);


    std::string toString() const;

    // Data and object storage
    //  * _data is binary data in four-byte fields, each of which is either a
    //   uint32_t or a float. The default value for each field is encoded as
    //   zero to make initialization trivial. Most values already have a default
    //   value of zero, but some, such as color, have a non-zero default value.
    //   To encode or decode these values, XOR the value with the default value.

    //  * _objects is a list of unencodable objects, typically wrappers for native
    //   objects. The objects are simply stored in the list without any additional
    //   encoding.
    //
    // The binary format must match the deserialization code in paint.cc.

    //  static const int _kIsAntiAliasIndex = 0;
    static constexpr size_t kIsAntiAliasIndex = 0;
    //  static const int _kColorIndex = 1;
    static constexpr size_t kColorIndex = 1;
    //  static const int _kBlendModeIndex = 2;
    static constexpr size_t kBlendModeIndex = 2;
    //  static const int _kStyleIndex = 3;
    static constexpr size_t kStyleIndex = 3;
    //  static const int _kStrokeWidthIndex = 4;
    static constexpr size_t kStrokeWidthIndex = 4;
    //  static const int _kStrokeCapIndex = 5;
    static constexpr size_t kStrokeCapIndex = 5;
    //  static const int _kStrokeJoinIndex = 6;
    static constexpr size_t kStrokeJoinIndex = 6;
    //  static const int _kStrokeMiterLimitIndex = 7;
    static constexpr size_t kStrokeMiterLimitIndex = 7;
    //  static const int _kFilterQualityIndex = 8;
    static constexpr size_t kFilterQualityIndex = 8;
    //  static const int _kMaskFilterIndex = 9;
    static constexpr size_t kMaskFilterIndex = 9;
    //  static const int _kMaskFilterBlurStyleIndex = 10;
    static constexpr size_t kMaskFilterBlurStyleIndex = 10;
    //  static const int _kMaskFilterSigmaIndex = 11;
    static constexpr size_t kMaskFilterSigmaIndex = 11;
    //  static const int _kInvertColorIndex = 12;
    static constexpr size_t kInvertColorIndex = 12;
    //  static const int _kDataByteCount = 52; // 4 * (last index + 1).
    static constexpr size_t kDataByteCount = 52;

    //  static const int _kShaderIndex = 0;
    static constexpr size_t kShaderIndex = 0;
    //  static const int _kColorFilterIndex = 1;
    static constexpr size_t kColorFilterIndex = 1;
    //  static const int _kImageFilterIndex = 2;
    static constexpr size_t kImageFilterIndex = 2;
    //  static const int _kObjectCount = 3; // Must be one larger than the largest index.
    static constexpr size_t kObjectCount = 3; // Must be one larger than the largest index.

    // Must be kept in sync with the default in paint.cc.
    // static const int _kColorDefault = 0xFF000000;
    static constexpr uint32_t kColorDefault = 0xFF000000;

    // Must be kept in sync with the default in paint.cc.
    //static final int _kBlendModeDefault = BlendMode.srcOver.index;
    static constexpr int kBlendModeDefault = static_cast<int>(BlendMode::kSrcOver);
    // Must be kept in sync with the default in paint.cc.
    // static const double _kStrokeMiterLimitDefault = 4.0;
    static constexpr double kStrokeMiterLimitDefault = 4.0;

    // The storage for "plain data" in the paint. Ints and doubles
    // are stored as MemBuffer objects. Enums are converted to ints and stored
    // in the buffer.
     std::array<uint8_t, kDataByteCount> data_ = {};  // Use std::array for storage
    // Objects that have their own lifetime to manage
    std::array<std::shared_ptr<RefCnt>,kObjectCount> objects_ = {};

private:
  // The binary format must match the deserialization code in paint.cc.
  // C++ unit tests access this.
  //std::vector<uint8_t> data_ = std::vector<uint8_t>(kDataByteCount, 0);
  std::array<std::shared_ptr<RefCnt>,kObjectCount> EnsureObjectsInitialized();

};

/// A mask filter to apply to shapes as they are painted. A mask filter is a
/// function that takes a bitmap of color pixels, and returns another bitmap of
/// color pixels.
///
/// Instances of this class are used with [Paint.maskFilter] on [Paint] objects.
class MaskFilter final {
public:
    /// Creates a mask filter that takes the shape being drawn and blurs it.
    ///
    /// This is commonly used to approximate shadows.
    ///
    /// The `style` argument controls the kind of effect to draw; see [BlurStyle].
    ///
    /// The `sigma` argument controls the size of the effect. It is the standard
    /// deviation of the Gaussian blur to apply. The value must be greater than
    /// zero. The sigma corresponds to very roughly half the radius of the effect
    /// in pixels.
    ///
    /// A blur is an expensive operation and should therefore be used sparingly.
    ///
    /// The arguments must not be null.
    ///
    /// See also:
    ///
    ///  * [Canvas.drawShadow], which is a more efficient way to draw shadows.
    MaskFilter(BlurStyle style, double sigma) : style_(style), sigma_(sigma) {
        // No need to check for sigma > 0.0 here as it is already validated
    }

    // The type of MaskFilter class to create for flutter::DisplayList.
    // These constants must be kept in sync with MaskFilterType in paint.cc.
    static constexpr int _TypeNone = 0; // null
    static constexpr int _TypeBlur = 1; // DlBlurMaskFilter

    [[nodiscard]] BlurStyle style() const { return style_; }
    [[nodiscard]] double sigma() const { return sigma_; }

    // No need for a custom destructor; we don't own any resources.
    // Default copy constructor and assignment operators are fine (and constexpr).

    bool operator==(const MaskFilter& other) const {
    return other.style_ == style_
        && other.sigma_ == sigma_;
    }
    // Make the class not-comparable with "!=" to prevent mistakes.
    bool operator!=(const MaskFilter& other) const = delete;

    // A factory method
    static MaskFilter MakeBlur(BlurStyle style, double sigma)
    {
        return MaskFilter(style, sigma);
    }

    [[nodiscard]] std::string toString() const;

private:

    BlurStyle style_;
    double sigma_;
};

class ImageFilter; //forward declaration

/// A description of a color filter to apply when drawing a shape or compositing
/// a layer with a particular [Paint]. A color filter is a function that takes
/// two colors, and outputs one color. When applied during compositing, it is
/// independently applied to each pixel of the layer being drawn before the
/// entire layer is merged with the destination.
///
/// Instances of this class are used with [Paint.colorFilter] on [Paint]
/// objects.
class ColorFilter {
public:
  // Prevent public construction.  Use factory methods.
  // ColorFilter() = delete;
  // ColorFilter(const ColorFilter&) = delete;
  // ColorFilter& operator=(const ColorFilter&) = delete;
  virtual ~ColorFilter() = default;

  /// Creates a color filter that applies the blend mode given as the second
  /// argument. The source color is the one given as the first argument, and the
  /// destination color is the one from the layer being composited.
  ///
  /// The output of this filter is then composited into the background according
  /// to the [Paint.blendMode], using the output of this filter as the source
  /// and the background as the destination.
  static std::shared_ptr<ColorFilter> MakeMode(Color color, BlendMode blend_mode);


  /// Construct a color filter from a 4x5 row-major matrix. The matrix is
  /// interpreted as a 5x5 matrix, where the fifth row is the identity
  /// configuration.
  ///
  /// Every pixel's color value, represented as an `[R, G, B, A]`, is matrix
  /// multiplied to create a new color:
  ///
  ///     | R' |   | a00 a01 a02 a03 a04 |   | R |
  ///     | G' |   | a10 a11 a12 a13 a14 |   | G |
  ///     | B' | = | a20 a21 a22 a23 a24 | * | B |
  ///     | A' |   | a30 a31 a32 a33 a34 |   | A |
  ///     | 1  |   |  0   0   0   0   1  |   | 1 |
  ///
  /// The matrix is in row-major order and the translation column is specified
  /// in unnormalized, 0...255, space. For example, the identity matrix is:
  ///
  /// ```dart
  /// const ColorFilter identity = ColorFilter.matrix(<double>[
  ///   1, 0, 0, 0, 0,
  ///   0, 1, 0, 0, 0,
  ///   0, 0, 1, 0, 0,
  ///   0, 0, 0, 1, 0,
  /// ]);
  /// ```
  ///
  /// ## Examples
  ///
  /// An inversion color matrix:
  ///
  /// ```dart
  /// const ColorFilter invert = ColorFilter.matrix(<double>[
  ///   -1,  0,  0, 0, 255,
  ///    0, -1,  0, 0, 255,
  ///    0,  0, -1, 0, 255,
  ///    0,  0,  0, 1,   0,
  /// ]);
  /// ```
  ///
  /// A sepia-toned color matrix (values based on the [Filter Effects Spec](https://www.w3.org/TR/filter-effects-1/#sepiaEquivalent)):
  ///
  /// ```dart
  /// const ColorFilter sepia = ColorFilter.matrix(<double>[
  ///   0.393, 0.769, 0.189, 0, 0,
  ///   0.349, 0.686, 0.168, 0, 0,
  ///   0.272, 0.534, 0.131, 0, 0,
  ///   0,     0,     0,     1, 0,
  /// ]);
  /// ```
  ///
  /// A greyscale color filter (values based on the [Filter Effects Spec](https://www.w3.org/TR/filter-effects-1/#grayscaleEquivalent)):
  ///
  /// ```dart
  /// const ColorFilter greyscale = ColorFilter.matrix(<double>[
  ///   0.2126, 0.7152, 0.0722, 0, 0,
  ///   0.2126, 0.7152, 0.0722, 0, 0,
  ///   0.2126, 0.7152, 0.0722, 0, 0,
  ///   0,      0,      0,      1, 0,
  /// ]);
  /// ```
  static std::shared_ptr<ColorFilter> MakeMatrix(const std::vector<float>& matrix);

    /// Construct a color filter that applies the sRGB gamma curve to the RGB
    /// channels.
    static std::shared_ptr<ColorFilter> MakeLinearToSrgbGamma();

    /// Creates a color filter that applies the inverse of the sRGB gamma curve
    /// to the RGB channels.
    static std::shared_ptr<ColorFilter> MakeSrgbToLinearGamma();

    bool operator==(const ColorFilter& other) const;
    bool operator!=(const ColorFilter& other) const = delete;
protected:
    ColorFilter(std::shared_ptr<_ColorFilter> native_filter)
        : _native_filter(native_filter)
    {
    }
    std::shared_ptr<_ColorFilter> _native_filter;
private:

  // Prevent accidental usage as a base class.  Make it abstract.
   virtual std::string _shortDescription() const = 0;


  friend class _ColorFilter; // Give _ColorFilter access to the protected constructor
  friend class Paint; // Give Paint access to create a _ColorFilter

};

// The type of DlColorFilter class to create.
// static const int _kTypeMode = 1; // MakeModeFilter
// static const int _kTypeMatrix = 2; // MakeMatrixFilterRowMajor255
// static const int _kTypeLinearToSrgbGamma = 3; // MakeLinearToSRGBGamma
// static const int _kTypeSrgbToLinearGamma = 4; // MakeSRGBToLinearGamma
enum ColorFilterType
{
    kTypeMode = 1,
    kTypeMatrix = 2,
    kTypeLinearToSrgbGamma = 3,
    kTypeSrgbToLinearGamma = 4
};

/// A [ColorFilter] that is backed by a native DlColorFilter.
///
/// This is a private class, rather than being the implementation of the public
/// ColorFilter, because we want ColorFilter to be const constructible and
/// efficiently comparable, so that widgets can check for ColorFilter equality to
/// avoid repainting.
class _ColorFilter : public RefCnt {
public:
    // Constructors for the different types of color filters.
    _ColorFilter(Color color, BlendMode blend_mode);     // Mode
    _ColorFilter(const std::vector<float>& matrix);     // Matrix
    _ColorFilter(bool linear_to_srgb_gamma);          // LinearToSrgbGamma or SrgbToLinearGamma

    ~_ColorFilter() override = default;

    // Prevent copy and assignment.
    _ColorFilter(const _ColorFilter&) = delete;
    _ColorFilter& operator=(_ColorFilter&) = delete;

    // Accessors to get the original values.
    [[nodiscard]] Color color() const { return color_; }
    [[nodiscard]] BlendMode blend_mode() const { return blend_mode_; }
    [[nodiscard]] const std::vector<float>& matrix() const { return matrix_; }

    // Accessor for the creator_type, which is used to check equality without
    // exposing it publicly.
    [[nodiscard]] ColorFilterType creator_type() const { return creator_type_; }

    std::string _shortDescription() const;

    void ref() const override {}; // Need to override it.
    void unref() const override {};// Need to override it.

private:
    Color color_ = 0;  // Default initialization
    BlendMode blend_mode_ = BlendMode::kSrcOver; // Default
    std::vector<float> matrix_;
    ColorFilterType creator_type_;
    bool linear_to_srgb_gamma_ = false; // Used for both linearToSrgb and SrgbToLinear

    // Native handle - In a real implementation, this would likely be a pointer
    // to a Skia object (e.g., sk_sp<SkColorFilter>).  For this example, we
    // just use a placeholder.  The key is that it's *opaque* to the outside
    // world.
    //std::unique_ptr<void, Deleter> native_handle_;

    // Helper function to initialize the native handle.  In a real implementation,
    // this would create the appropriate Skia color filter.
    // void InitNativeHandle();
};

} // namespace keels

#endif // PAINTING_H_
