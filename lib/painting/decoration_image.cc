#include "decoration_image.h"
#include <cmath>
#include <cassert>
#include <sstream>

namespace keels {

DecorationImage::DecorationImage(std::shared_ptr<ImageProvider> image,
                                 std::optional<std::function<void(const std::exception&, const std::string&)>> onError,
                                 std::shared_ptr<ColorFilter> colorFilter,
                                 std::optional<BoxFit> fit,
                                 std::shared_ptr<AlignmentGeometry> alignment,
                                 std::optional<Rect> centerSlice,
                                 ImageRepeat repeat,
                                 bool matchTextDirection,
                                 double scale,
                                 double opacity,
                                 FilterQuality filterQuality,
                                 bool invertColors,
                                 bool isAntiAlias)
    : image_(std::move(image)),
      onError_(std::move(onError)),
      colorFilter_(std::move(colorFilter)),
      fit_(fit),
      alignment_(alignment ? alignment : std::make_shared<Alignment>(Alignment::center)),
      centerSlice_(centerSlice),
      repeat_(repeat),
      matchTextDirection_(matchTextDirection),
      scale_(scale),
      opacity_(opacity),
      filterQuality_(filterQuality),
      invertColors_(invertColors),
      isAntiAlias_(isAntiAlias) {}

std::shared_ptr<DecorationImagePainter> DecorationImage::createPainter(std::function<void()> onChanged) const {
    return std::make_shared<_DecorationImagePainter>(*this, onChanged);
}

bool DecorationImage::operator==(const DecorationImage& other) const {
    if (this == &other) return true;
    auto onErrorEqual = (!onError_.has_value() && !other.onError_.has_value()) ||
                        (onError_.has_value() && other.onError_.has_value()); // Simplified; see note
    auto colorFilterEqual = (colorFilter_ == other.colorFilter_) ||
                            (colorFilter_ && other.colorFilter_ /*&& colorFilter_->equals(*other.colorFilter_)*/);
    return image_ == other.image_ &&
           onErrorEqual &&
           colorFilterEqual &&
           fit_ == other.fit_ &&
           *alignment_ == *other.alignment_ &&
           centerSlice_ == other.centerSlice_ &&
           repeat_ == other.repeat_ &&
           matchTextDirection_ == other.matchTextDirection_ &&
           scale_ == other.scale_ &&
           opacity_ == other.opacity_ &&
           filterQuality_ == other.filterQuality_ &&
           invertColors_ == other.invertColors_ &&
           isAntiAlias_ == other.isAntiAlias_;
}

std::size_t DecorationImage::hashCode() const {
    std::size_t hash = std::hash<std::shared_ptr<ImageProvider>>{}(image_);
    // hash ^= colorFilter_ ? colorFilter_->hash() : 0;
    hash ^= fit_.has_value() ? static_cast<std::size_t>(fit_.value()) : 0;
    hash ^= alignment_->hashCode();
    hash ^= centerSlice_.has_value() ? centerSlice_.value().hashCode() : 0;
    hash ^= static_cast<std::size_t>(repeat_);
    hash ^= std::hash<bool>{}(matchTextDirection_);
    hash ^= std::hash<double>{}(scale_);
    hash ^= std::hash<double>{}(opacity_);
    hash ^= static_cast<std::size_t>(filterQuality_);
    hash ^= std::hash<bool>{}(invertColors_);
    hash ^= std::hash<bool>{}(isAntiAlias_);
    return hash;
}

std::string DecorationImage::toString() const {
    std::ostringstream oss;
    oss << "DecorationImage(";
    std::vector<std::string> properties;
    // properties.push_back(image_->toStringShort());
    // if (colorFilter_) properties.push_back(colorFilter_->toString());
    if (fit_.has_value() && 
        !(fit_.value() == BoxFit::fill && centerSlice_.has_value()) &&
        !(fit_.value() == BoxFit::scaleDown && !centerSlice_.has_value())) {
        // properties.push_back(std::to_string(fit_.value()));
    }
    properties.push_back(alignment_->toString());
    if (centerSlice_.has_value()) properties.push_back("centerSlice: " + centerSlice_.value().toString());
    // if (repeat_ != ImageRepeat::NoRepeat) properties.push_back(toString(repeat_));
    if (matchTextDirection_) properties.push_back("match text direction");
    properties.push_back("scale " + std::to_string(scale_));
    properties.push_back("opacity " + std::to_string(opacity_));
    // properties.push_back(toString(filterQuality_));
    if (invertColors_) properties.push_back("invert colors");
    if (isAntiAlias_) properties.push_back("use anti-aliasing");
    oss << join_image(properties, ", ") << ")";
    return oss.str();
}

std::shared_ptr<DecorationImage> DecorationImage::lerp(const std::shared_ptr<DecorationImage>& a,
                                                       const std::shared_ptr<DecorationImage>& b,
                                                       double t) {
    if (a.get() == b.get() || t == 0.0) return a;
    if (t == 1.0) return b;
    return std::make_shared<_BlendedDecorationImage>(a, b, t);
}

_DecorationImagePainter::_DecorationImagePainter(const DecorationImage& details, std::function<void()> onChanged)
    : details_(details), onChanged_(onChanged) {}

void _DecorationImagePainter::paint(flutter::Canvas& canvas,
                                    const Rect& rect,
                                    fml::RefPtr<Path> clipPath,
                                    const ImageConfiguration& configuration,
                                    double blend,
                                    BlendMode blendMode) {
    bool flipHorizontally = false;
    if (details_.matchTextDirection()) {
        assert(configuration.textDirection.has_value() && "DecorationImage.matchTextDirection requires TextDirection");
        // if (configuration.textDirection.value() == TextDirection::rtl) {
        //     flipHorizontally = true;
        // }
    }
    // auto newImageStream = details_.image()->resolve(configuration);
    // if (!imageStream_ || imageStream_->key() != newImageStream->key()) {
    //     if (imageStream_) {
    //         imageStream_->removeListener([this](const ImageInfo& info, bool sync) { handleImage(info, sync); },
    //                                      details_.onError());
    //     }
    //     imageStream_ = newImageStream;
    //     imageStream_->addListener([this](const ImageInfo& info, bool sync) { handleImage(info, sync); },
    //                               details_.onError());
    // }
    if (!image_) return;
    if (clipPath) {
        canvas.save();
        canvas.clipPath(clipPath.get());
    }
    paintImage(canvas, rect, *image_->image(), image_->debugLabel(), details_.scale() * image_->scale(),
               details_.opacity() * blend, details_.colorFilter(), details_.fit(), 
               /*details_.alignment()->resolve(configuration.textDirection.value_or(TextDirection::ltr)),*/
               Alignment::center,
               details_.centerSlice(), details_.repeat(), flipHorizontally, details_.invertColors(), 
               details_.filterQuality(), details_.isAntiAlias(), blendMode);
    if (clipPath) {
        canvas.restore();
    }
}

void _DecorationImagePainter::handleImage(const ImageInfo& value, bool synchronousCall) {
    if (image_ && *image_ == value) return;
    if (image_ && image_->isCloneOf(value)) {
        return;
    }
    if (image_) image_.reset();
    image_ = std::make_shared<ImageInfo>(value);
    if (!synchronousCall && onChanged_) {
        onChanged_();
    }
}

void _DecorationImagePainter::dispose() {
    // if (imageStream_) {
    //     imageStream_->removeListener([this](const ImageInfo& info, bool sync) { handleImage(info, sync); },
    //                                  details_.onError());
    // }
    image_.reset();
}

std::string _DecorationImagePainter::toString() const {
    std::ostringstream oss;
    // oss << "_DecorationImagePainter(stream: " << (imageStream_ ? imageStream_->toString() : "null")
    //     << ", image: " << (image_ ? image_->toString() : "null") << ") for " << details_.toString();
    return oss.str();
}

_BlendedDecorationImage::_BlendedDecorationImage(const std::shared_ptr<DecorationImage>& a,
                                                 const std::shared_ptr<DecorationImage>& b,
                                                 double t)
    : DecorationImage(a && !b ? a->image() : b->image(),
                      b ? b->onError() : a->onError(),
                      b ? b->colorFilter() : a->colorFilter(),
                      b ? b->fit() : a->fit(),
                      b ? b->alignment() : a->alignment(),
                      b ? b->centerSlice() : a->centerSlice(),
                      b ? b->repeat() : a->repeat(),
                      b ? b->matchTextDirection() : a->matchTextDirection(),
                      b ? b->scale() : a->scale(),
                      b ? b->opacity() : a->opacity(),
                      b ? b->filterQuality() : a->filterQuality(),
                      b ? b->invertColors() : a->invertColors(),
                      b ? b->isAntiAlias() : a->isAntiAlias()),
      a_(a), b_(b), t_(t) {
    assert(a_ || b_);
}

std::shared_ptr<DecorationImagePainter> _BlendedDecorationImage::createPainter(std::function<void()> onChanged) const {
    return std::make_shared<_BlendedDecorationImagePainter>(
        a_ ? a_->createPainter(onChanged) : nullptr,
        b_ ? b_->createPainter(onChanged) : nullptr,
        t_);
}

bool _BlendedDecorationImage::operator==(const _BlendedDecorationImage& other) const {
    if (this == &other) return true;
    return a_ == other.a_ && b_ == other.b_ && t_ == other.t_;
}

std::size_t _BlendedDecorationImage::hashCode() const {
    std::size_t hash = a_ ? a_->hashCode() : 0;
    hash ^= b_ ? b_->hashCode() : 0;
    hash ^= std::hash<double>{}(t_);
    return hash;
}

std::string _BlendedDecorationImage::toString() const {
    std::ostringstream oss;
    oss << "_BlendedDecorationImage(" << (a_ ? a_->toString() : "null") << ", "
        << (b_ ? b_->toString() : "null") << ", " << t_ << ")";
    return oss.str();
}

_BlendedDecorationImagePainter::_BlendedDecorationImagePainter(const std::shared_ptr<DecorationImagePainter>& a,
                                                               const std::shared_ptr<DecorationImagePainter>& b,
                                                               double t)
    : a_(a), b_(b), t_(t) {}

void _BlendedDecorationImagePainter::paint(flutter::Canvas& canvas,
                                           const Rect& rect,
                                           fml::RefPtr<Path> clipPath,
                                           const ImageConfiguration& configuration,
                                           double blend,
                                           BlendMode blendMode) {
    // canvas.saveLayer(rect, Paint());
    if (a_) a_->paint(canvas, rect, clipPath, configuration, blend * (1.0 - t_), blendMode);
    if (b_)
      b_->paint(canvas, rect, clipPath, configuration, blend * t_,
                a_ ? BlendMode::PLUS : blendMode);
    canvas.restore();
}

void _BlendedDecorationImagePainter::dispose() {
    if (a_) a_->dispose();
    if (b_) b_->dispose();
}

std::string _BlendedDecorationImagePainter::toString() const {
    std::ostringstream oss;
    oss << "_BlendedDecorationImagePainter(" << (a_ ? a_->toString() : "null") << ", "
        << (b_ ? b_->toString() : "null") << ", " << t_ << ")";
    return oss.str();
}

void paintImage(flutter::Canvas& canvas,
                const Rect& rect,
                Image& image,
                const std::string& debugImageLabel,
                double scale,
                double opacity,
                const std::shared_ptr<ColorFilter>& colorFilter,
                const std::optional<BoxFit>& fit,
                const Alignment& alignment,
                const std::optional<Rect>& centerSlice,
                ImageRepeat repeat,
                bool flipHorizontally,
                bool invertColors,
                FilterQuality filterQuality,
                bool isAntiAlias,
                BlendMode blendMode) {
    if (rect.isEmpty()) return;
    Size outputSize = rect.size();
    Size inputSize(image.getWidth(), image.getHeight());
    Offset sliceBorder;
    if (centerSlice.has_value()) {
        // sliceBorder = (inputSize / scale - centerSlice.value().size());
        // outputSize = outputSize - sliceBorder;
        // inputSize = inputSize - sliceBorder * scale;
    }
    BoxFit effectiveFit = fit.value_or(centerSlice.has_value() ? BoxFit::fill : BoxFit::scaleDown);
    auto fittedSizes = applyBoxFit(effectiveFit, inputSize / scale, outputSize);
    Size sourceSize = fittedSizes.source * scale;
    Size destinationSize = fittedSizes.destination;
    if (centerSlice.has_value()) {
        outputSize = outputSize + sliceBorder;
        destinationSize = destinationSize + sliceBorder;
        assert(sourceSize == inputSize);
    }
    if (repeat != ImageRepeat::NoRepeat && destinationSize == outputSize) {
        repeat = ImageRepeat::NoRepeat;
    }
    auto paint = std::make_shared<Paint>();
    paint->setIsAntiAlias(isAntiAlias);
    if (colorFilter)
      // TODO: implement to convert flutter::colorFilter to coloFilter
      //   paint->setColorFilter(colorFilter);
      paint->setColor(std::make_shared<Color>(
          Color::fromRGBO(0, 0, 0, clampDouble(opacity, 0.0, 1.0))));
    paint->setFilterQuality(static_cast<FilterQuality>(filterQuality));
    paint->setInvertColors(invertColors);
    paint->setBlendMode(static_cast<BlendMode>(blendMode));
    double halfWidthDelta = (outputSize.width() - destinationSize.width()) / 2.0;
    double halfHeightDelta = (outputSize.height() - destinationSize.height()) / 2.0;
    double dx = halfWidthDelta + (flipHorizontally ? -alignment.getX() : alignment.getX()) * halfWidthDelta;
    double dy = halfHeightDelta + alignment.getY() * halfHeightDelta;
    Offset destinationPosition = rect.topLeft() + Offset(dx, dy);
    Rect destinationRect = Rect::fromLTWH(destinationPosition.dx(), destinationPosition.dy(),  destinationSize.width(), destinationSize.height());
    bool needSave = centerSlice.has_value() || repeat != ImageRepeat::NoRepeat || flipHorizontally;
    if (needSave) canvas.save();
    if (repeat != ImageRepeat::NoRepeat) {
        // canvas.clipRect(rect);
    }
    if (flipHorizontally) {
        double dxFlip = -(rect.left + rect.width() / 2.0);
        canvas.translate(-dxFlip, 0.0);
        canvas.scale(-1.0, 1.0);
        canvas.translate(dxFlip, 0.0);
    }
    if (!centerSlice.has_value()) {
        Rect sourceRect = alignment.inscribe(sourceSize, Rect(Offset(0, 0) & inputSize));
        // if (repeat == ImageRepeat::NoRepeat) {
        //     canvas.drawImageRect(image, sourceRect, destinationRect, *paint);
        // } else {
        //     for (const auto& tileRect : generateImageTileRects(rect, destinationRect, repeat)) {
        //         canvas.drawImageRect(image, sourceRect, tileRect, *paint);
        //     }
        // }
    } else {
        canvas.scale(1.0 / scale, 1.0 / scale);
        // if (repeat == ImageRepeat::NoRepeat) {
        //     canvas.drawImageNine(image, scaleRect(centerSlice.value(), scale), scaleRect(destinationRect, scale), *paint);
        // } else {
        //     for (const auto& tileRect : generateImageTileRects(rect, destinationRect, repeat)) {
        //         canvas.drawImageNine(image, scaleRect(centerSlice.value(), scale), scaleRect(tileRect, scale), *paint);
        //     }
        // }
    }
    if (needSave) canvas.restore();
}

std::vector<Rect> generateImageTileRects(const Rect& outputRect, const Rect& fundamentalRect, ImageRepeat repeat) {
    int startX = 0, startY = 0, stopX = 0, stopY = 0;
    double strideX = fundamentalRect.width();
    double strideY = fundamentalRect.height();
    if (repeat == ImageRepeat::Repeat || repeat == ImageRepeat::RepeatX) {
        startX = static_cast<int>(std::floor((outputRect.left - fundamentalRect.left) / strideX));
        stopX = static_cast<int>(std::ceil((outputRect.right - fundamentalRect.right) / strideX));
    }
    if (repeat == ImageRepeat::Repeat || repeat == ImageRepeat::RepeatY) {
        startY = static_cast<int>(std::floor((outputRect.top - fundamentalRect.top) / strideY));
        stopY = static_cast<int>(std::ceil((outputRect.bottom - fundamentalRect.bottom) / strideY));
    }
    std::vector<Rect> rects;
    for (int i = startX; i <= stopX; ++i) {
        for (int j = startY; j <= stopY; ++j) {
            rects.push_back(fundamentalRect.shift(Offset(i * strideX, j * strideY)));
        }
    }
    return rects;
}

Rect scaleRect(const Rect& rect, double scale) {
    return Rect(rect.left * scale, rect.top * scale, rect.right * scale, rect.bottom * scale);
}

std::string toString(ImageRepeat repeat) {
    switch (repeat) {
        case ImageRepeat::Repeat: return "repeat";
        case ImageRepeat::RepeatX: return "repeatX";
        case ImageRepeat::RepeatY: return "repeatY";
        case ImageRepeat::NoRepeat: return "noRepeat";
    }
    return "unknown";
}

std::string toString(FilterQuality quality) {
    switch (quality) {
        case FilterQuality::NONE: return "none";
        case FilterQuality::LOW: return "low";
        case FilterQuality::MEDIUM: return "medium";
        case FilterQuality::HIGH: return "high";
    }
    return "unknown";
}

std::string toString(BoxFit fit) {
    switch (fit) {
        case BoxFit::fill: return "fill";
        case BoxFit::contain: return "contain";
        case BoxFit::cover: return "cover";
        case BoxFit::fitWidth: return "fitWidth";
        case BoxFit::fitHeight: return "fitHeight";
        case BoxFit::none: return "none";
        case BoxFit::scaleDown: return "scaleDown";
    }
    return "unknown";
}

std::string join_image(const std::vector<std::string>& strings, const std::string& delimiter) {
    std::ostringstream oss;
    for (size_t i = 0; i < strings.size(); ++i) {
        oss << strings[i];
        if (i < strings.size() - 1) oss << delimiter;
    }
    return oss.str();
}

} // namespace keels