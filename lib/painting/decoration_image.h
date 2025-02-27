#ifndef DECORATION_IMAGE_H
#define DECORATION_IMAGE_H

#include <string>
#include <optional>
#include <memory>
#include <vector>
#include "flutter/lib/painting/alignment.h"
#include "flutter/lib/painting/box_fit.h"
#include "flutter/lib/painting/imageProvider.h"
#include "flutter/lib/ui/painting.h"
#include "flutter/lib/ui/painting/color_filter.h"
#include "flutter/shell/platform/common/geometry.h"

namespace keels {
enum class ImageRepeat {
    noRepeat,
    repeat,
    repeatX,
    repeatY
};

class DecorationImage {
public:
    DecorationImage(
        std::shared_ptr<ImageProvider> image,
        std::optional<ColorFilter> colorFilter = std::nullopt,
        std::optional<BoxFit> fit = std::nullopt,
        std::unique_ptr<AlignmentGeometry> alignment = std::make_unique<Alignment>(Alignment::center),
        std::optional<Rect> centerSlice = std::nullopt,
        ImageRepeat repeat = ImageRepeat::noRepeat,
        bool matchTextDirection = false,
        double scale = 1.0,
        double opacity = 1.0,
        FilterQuality filterQuality = FilterQuality::LOW,
        bool invertColors = false,
        bool isAntiAlias = false
    );

    // Getters
    std::shared_ptr<ImageProvider> getImage() const;
    std::optional<ColorFilter> getColorFilter() const;
    std::optional<BoxFit> getFit() const;
    AlignmentGeometry getAlignment() const;
    std::optional<Rect> getCenterSlice() const;
    ImageRepeat getRepeat() const;
    bool getMatchTextDirection() const;
    double getScale() const;
    double getOpacity() const;
    FilterQuality getFilterQuality() const;
    bool getInvertColors() const;
    bool getIsAntiAlias() const;

    // Setters
    void setImage(std::shared_ptr<ImageProvider> image);
    void setColorFilter(std::optional<ColorFilter> colorFilter);
    void setFit(std::optional<BoxFit> fit);
    void setAlignment(AlignmentGeometry alignment);
    void setCenterSlice(std::optional<Rect> centerSlice);
    void setRepeat(ImageRepeat repeat);
    void setMatchTextDirection(bool matchTextDirection);
    void setScale(double scale);
    void setOpacity(double opacity);
    void setFilterQuality(FilterQuality filterQuality);
    void setInvertColors(bool invertColors);
    void setIsAntiAlias(bool isAntiAlias);

    // Equality operators
    bool operator==(const DecorationImage& other) const;
    bool operator!=(const DecorationImage& other) const;

    // Lerp method
    static std::optional<DecorationImage> lerp(const std::optional<DecorationImage>& a, const std::optional<DecorationImage>& b, double t);

private:
    std::shared_ptr<ImageProvider> image;
    std::optional<ColorFilter> colorFilter;
    std::optional<BoxFit> fit;
    std::unique_ptr<AlignmentGeometry> alignment;
    std::optional<Rect> centerSlice;
    ImageRepeat repeat;
    bool matchTextDirection;
    double scale;
    double opacity;
    FilterQuality filterQuality;
    bool invertColors;
    bool isAntiAlias;
};
} // namespace keels
#endif // DECORATION_IMAGE_H