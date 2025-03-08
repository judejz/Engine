#ifndef FLUTTER_LIB_PAINTING_DECORATION_IMAGE_H_
#define FLUTTER_LIB_PAINTING_DECORATION_IMAGE_H_

#include "alignment.h"
#include "box_fit.h"
#include "imageProvider.h"
#include "flutter/lib/ui/painting/canvas.h"
#include "flutter/lib/ui/painting/image.h"
#include "flutter/lib/ui/painting.h"
#include <memory>
#include <optional>
#include <vector>
#include <functional>
#include <unordered_set>

namespace keels {

enum class ImageRepeat {
    Repeat,
    RepeatX,
    RepeatY,
    NoRepeat
};

class DecorationImagePainter;

// using Image = flutter::CanvasImage;
// using Canvas = flutter::Canvas;
// using Path = flutter::CanvasPath;
// using ColorFilter = AColorFilter;

class ImageInfo {
public:
    ImageInfo(std::shared_ptr<Image> image, double scale = 1.0, const std::string& debugLabel = "")
        : image_(image), scale_(scale), debugLabel_(debugLabel) {}

    std::shared_ptr<ImageInfo> clone() const {
        return std::make_shared<ImageInfo>(image_, scale_, debugLabel_);
    }

    bool isCloneOf(const ImageInfo& other) const {
        return other.image_ == image_ && scale_ == other.scale_ && other.debugLabel_ == debugLabel_;
    }

    int64_t sizeBytes() const {
        return image_->getHeight() * image_->getWidth() * 4; // Assuming RGBA
    }

    double scale() const { return scale_; }
    const std::string& debugLabel() const { return debugLabel_; }
    std::shared_ptr<Image> image() const { return image_; }

    void dispose() {
        image_->dispose();
    }

    std::string toString() const {
        std::ostringstream oss;
        oss << (debugLabel_.empty() ? "" : debugLabel_ + " ") << "Image @ " << scale_ << "x";
        return oss.str();
    }

    bool operator==(const ImageInfo& other) const {
        return image_ == other.image_ && scale_ == other.scale_ && debugLabel_ == other.debugLabel_;
    }

private:
    std::shared_ptr<Image> image_;
    double scale_;
    std::string debugLabel_;
};

class DecorationImage {
public:
    DecorationImage(std::shared_ptr<ImageProviderBase> image,
                    std::optional<std::function<void(const std::exception&, const std::string&)>> onError = std::nullopt,
                    std::shared_ptr<ColorFilter> colorFilter = nullptr,
                    std::optional<BoxFit> fit = std::nullopt,
                    std::shared_ptr<AlignmentGeometry> alignment = std::make_shared<Alignment>(Alignment::center),
                    std::optional<Rect> centerSlice = std::nullopt,
                    ImageRepeat repeat = ImageRepeat::NoRepeat,
                    bool matchTextDirection = false,
                    double scale = 1.0,
                    double opacity = 1.0,
                    FilterQuality filterQuality = FilterQuality::LOW,
                    bool invertColors = false,
                    bool isAntiAlias = false);

    std::shared_ptr<DecorationImagePainter> createPainter(std::function<void()> onChanged) const;

    bool operator==(const DecorationImage& other) const;
    bool operator!=(const DecorationImage& other) const { return !(*this == other); }
    std::size_t hashCode() const;
    std::string toString() const;

    static std::shared_ptr<DecorationImage> lerp(const std::shared_ptr<DecorationImage>& a,
                                                 const std::shared_ptr<DecorationImage>& b,
                                                 double t);

    std::shared_ptr<ImageProviderBase> image() const { return image_; }
    std::optional<std::function<void(const std::exception&, const std::string&)>> onError() const { return onError_; }
    std::shared_ptr<ColorFilter> colorFilter() const { return colorFilter_; }
    std::optional<BoxFit> fit() const { return fit_; }
    std::shared_ptr<AlignmentGeometry> alignment() const { return alignment_; }
    std::optional<Rect> centerSlice() const { return centerSlice_; }
    ImageRepeat repeat() const { return repeat_; }
    bool matchTextDirection() const { return matchTextDirection_; }
    double scale() const { return scale_; }
    double opacity() const { return opacity_; }
    FilterQuality filterQuality() const { return filterQuality_; }
    bool invertColors() const { return invertColors_; }
    bool isAntiAlias() const { return isAntiAlias_; }

private:
    std::shared_ptr<ImageProviderBase> image_;
    std::optional<std::function<void(const std::exception&, const std::string&)>> onError_;
    std::shared_ptr<ColorFilter> colorFilter_;
    std::optional<BoxFit> fit_;
    std::shared_ptr<AlignmentGeometry> alignment_;
    std::optional<Rect> centerSlice_;
    ImageRepeat repeat_;
    bool matchTextDirection_;
    double scale_;
    double opacity_;
    FilterQuality filterQuality_;
    bool invertColors_;
    bool isAntiAlias_;
};

class DecorationImagePainter {
public:
    virtual ~DecorationImagePainter() = default;
    virtual void paint(flutter::Canvas& canvas,
                       const Rect& rect,
                       fml::RefPtr<Path> clipPath,
                       const ImageConfiguration& configuration,
                       double blend = 1.0,
                       BlendMode blendMode = BlendMode::SRC_OVER) = 0;
    virtual void dispose() = 0;
    virtual std::string toString() const = 0;
};

class _DecorationImagePainter : public DecorationImagePainter {
public:
    _DecorationImagePainter(const DecorationImage& details, std::function<void()> onChanged);

    void paint(flutter::Canvas& canvas,
               const Rect& rect,
               fml::RefPtr<Path> clipPath,
               const ImageConfiguration& configuration,
               double blend = 1.0,
               BlendMode blendMode = BlendMode::SRC_OVER) override;
    void dispose() override;
    std::string toString() const override;

private:
    DecorationImage details_;
    std::function<void()> onChanged_;
    std::shared_ptr<ImageStream> imageStream_;
    std::shared_ptr<ImageInfo> image_;

    void handleImage(const ImageInfo& value, bool synchronousCall);
};

class _BlendedDecorationImage : public DecorationImage {
public:
    _BlendedDecorationImage(const std::shared_ptr<DecorationImage>& a,
                            const std::shared_ptr<DecorationImage>& b,
                            double t);

    std::shared_ptr<DecorationImagePainter> createPainter(std::function<void()> onChanged) const;

    bool operator==(const _BlendedDecorationImage& other) const;
    std::size_t hashCode() const;
    std::string toString() const;

private:
    std::shared_ptr<DecorationImage> a_;
    std::shared_ptr<DecorationImage> b_;
    double t_;
};

class _BlendedDecorationImagePainter : public DecorationImagePainter {
public:
    _BlendedDecorationImagePainter(const std::shared_ptr<DecorationImagePainter>& a,
                                   const std::shared_ptr<DecorationImagePainter>& b,
                                   double t);

    void paint(flutter::Canvas& canvas,
               const Rect& rect,
               fml::RefPtr<Path> clipPath,
               const ImageConfiguration& configuration,
               double blend = 1.0,
               BlendMode blendMode = BlendMode::SRC_OVER) override;
    void dispose() override;
    std::string toString() const override;

private:
    std::shared_ptr<DecorationImagePainter> a_;
    std::shared_ptr<DecorationImagePainter> b_;
    double t_;
};

void paintImage(
    flutter::Canvas& canvas,
    const Rect& rect,
    Image& image,
    const std::string& debugImageLabel,
    double scale = 1.0,
    double opacity = 1.0,
    const std::shared_ptr<ColorFilter>& colorFilter = nullptr,
    const std::optional<BoxFit>& fit = std::nullopt,
    const Alignment& alignment = Alignment::center,
    const std::optional<Rect>& centerSlice = std::nullopt,
    ImageRepeat repeat = ImageRepeat::NoRepeat,
    bool flipHorizontally = false,
    bool invertColors = false,
    FilterQuality filterQuality = FilterQuality::LOW,
    bool isAntiAlias = false,
    BlendMode blendMode = BlendMode::SRC_OVER);

std::vector<Rect> generateImageTileRects(const Rect& outputRect, const Rect& fundamentalRect, ImageRepeat repeat);
Rect scaleRect(const Rect& rect, double scale);

std::string toString(ImageRepeat repeat);
std::string toString(FilterQuality quality);
std::string toString(BoxFit fit);
std::string join_image(const std::vector<std::string>& strings, const std::string& delimiter);

} // namespace keels

#endif // DECORATION_IMAGE_H