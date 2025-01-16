#include "decoration_image.h"
namespace flutter {
DecorationImage::DecorationImage(
    std::shared_ptr<ImageProvider> image,
    std::optional<ColorFilter> colorFilter,
    std::optional<BoxFit> fit,
    AlignmentGeometry alignment,
    std::optional<Rect> centerSlice,
    ImageRepeat repeat,
    bool matchTextDirection,
    double scale,
    double opacity,
    FilterQuality filterQuality,
    bool invertColors,
    bool isAntiAlias
) : image(image),
    colorFilter(colorFilter),
    fit(fit),
    alignment(alignment),
    centerSlice(centerSlice),
    repeat(repeat),
    matchTextDirection(matchTextDirection),
    scale(scale),
    opacity(opacity),
    filterQuality(filterQuality),
    invertColors(invertColors),
    isAntiAlias(isAntiAlias) {}

// Getters
std::shared_ptr<ImageProvider> DecorationImage::getImage() const {
    return image;
}

std::optional<ColorFilter> DecorationImage::getColorFilter() const {
    return colorFilter;
}

std::optional<BoxFit> DecorationImage::getFit() const {
    return fit;
}

AlignmentGeometry DecorationImage::getAlignment() const {
    return alignment;
}

std::optional<Rect> DecorationImage::getCenterSlice() const {
    return centerSlice;
}

ImageRepeat DecorationImage::getRepeat() const {
    return repeat;
}

bool DecorationImage::getMatchTextDirection() const {
    return matchTextDirection;
}

double DecorationImage::getScale() const {
    return scale;
}

double DecorationImage::getOpacity() const {
    return opacity;
}

FilterQuality DecorationImage::getFilterQuality() const {
    return filterQuality;
}

bool DecorationImage::getInvertColors() const {
    return invertColors;
}

bool DecorationImage::getIsAntiAlias() const {
    return isAntiAlias;
}

// Setters
void DecorationImage::setImage(std::shared_ptr<ImageProvider> image) {
    this->image = image;
}

void DecorationImage::setColorFilter(std::optional<ColorFilter> colorFilter) {
    this->colorFilter = colorFilter;
}

void DecorationImage::setFit(std::optional<BoxFit> fit) {
    this->fit = fit;
}

void DecorationImage::setAlignment(AlignmentGeometry alignment) {
    this->alignment = alignment;
}

void DecorationImage::setCenterSlice(std::optional<Rect> centerSlice) {
    this->centerSlice = centerSlice;
}

void DecorationImage::setRepeat(ImageRepeat repeat) {
    this->repeat = repeat;
}

void DecorationImage::setMatchTextDirection(bool matchTextDirection) {
    this->matchTextDirection = matchTextDirection;
}

void DecorationImage::setScale(double scale) {
    this->scale = scale;
}

void DecorationImage::setOpacity(double opacity) {
    this->opacity = opacity;
}

void DecorationImage::setFilterQuality(FilterQuality filterQuality) {
    this->filterQuality = filterQuality;
}

void DecorationImage::setInvertColors(bool invertColors) {
    this->invertColors = invertColors;
}

void DecorationImage::setIsAntiAlias(bool isAntiAlias) {
    this->isAntiAlias = isAntiAlias;
}

// Equality operators
bool DecorationImage::operator==(const DecorationImage& other) const {
    return image == other.image &&
           colorFilter == other.colorFilter &&
           fit == other.fit &&
           alignment == other.alignment &&
           centerSlice == other.centerSlice &&
           repeat == other.repeat &&
           matchTextDirection == other.matchTextDirection &&
           scale == other.scale &&
           opacity == other.opacity &&
           filterQuality == other.filterQuality &&
           invertColors == other.invertColors &&
           isAntiAlias == other.isAntiAlias;
}

bool DecorationImage::operator!=(const DecorationImage& other) const {
    return !(*this == other);
}

// Lerp method
std::optional<DecorationImage> DecorationImage::lerp(const std::optional<DecorationImage>& a, const std::optional<DecorationImage>& b, double t) {
    if (t == 0.0) {
        return a;
    }
    if (t == 1.0) {
        return b;
    }
    if (!a.has_value() || !b.has_value()) {
        return std::nullopt;
    }
    return DecorationImage(
        b->image,
        ColorFilter::lerp(a->colorFilter, b->colorFilter, t),
        b->fit,
        AlignmentGeometry::lerp(a->alignment, b->alignment, t),
        b->centerSlice,
        b->repeat,
        b->matchTextDirection,
        b->scale,
        b->opacity,
        b->filterQuality,
        b->invertColors,
        b->isAntiAlias
    );
}
} // namespace flutter