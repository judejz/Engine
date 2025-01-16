#ifndef DECORATION_IMAGE_H
#define DECORATION_IMAGE_H

#include <string>
#include <optional>
#include <memory>
#include <vector>
#include "flutter/lib/ui/painting/color_filter.h"
#include "flutter/shell/platform/common/geometry.h"

namespace keels {
enum class BoxFit {
    fill,
    contain,
    cover,
    fitWidth,
    fitHeight,
    none,
    scaleDown
};

class ImageProvider {
public:
    virtual ~ImageProvider() = default;
    virtual std::string toString() const {return "ImageProvider";};
};

class AlignmentGeometry {
    public:
        virtual ~AlignmentGeometry() = default;
        virtual std::string toString() const {return "AlignmentGeometry";};
};

enum class ImageRepeat {
    noRepeat,
    repeat,
    repeatX,
    repeatY
};

enum class FilterQuality {
    none,
    low,
    medium,
    high
};

class Alignment {
public:
    Alignment(double x, double y) : x(x), y(y) {}

    static Alignment topLeft() { return Alignment(-1.0, -1.0); }
    static Alignment topCenter() { return Alignment(0.0, -1.0); }
    static Alignment topRight() { return Alignment(1.0, -1.0); }
    static Alignment centerLeft() { return Alignment(-1.0, 0.0); }
    static Alignment center() { return Alignment(0.0, 0.0); }
    static Alignment centerRight() { return Alignment(1.0, 0.0); }
    static Alignment bottomLeft() { return Alignment(-1.0, 1.0); }
    static Alignment bottomCenter() { return Alignment(0.0, 1.0); }
    static Alignment bottomRight() { return Alignment(1.0, 1.0); }

    double getX() const { return x; }
    double getY() const { return y; }

    bool operator==(const Alignment& other) const {
        return x == other.x && y == other.y;
    }

    bool operator!=(const Alignment& other) const {
        return !(*this == other);
    }

private:
    double x;
    double y;
};

class DecorationImage {
public:
    DecorationImage(
        std::shared_ptr<ImageProvider> image,
        std::optional<ColorFilter> colorFilter = std::nullopt,
        std::optional<BoxFit> fit = std::nullopt,
        AlignmentGeometry alignment = Alignment::center(),
        std::optional<Rect> centerSlice = std::nullopt,
        ImageRepeat repeat = ImageRepeat::noRepeat,
        bool matchTextDirection = false,
        double scale = 1.0,
        double opacity = 1.0,
        FilterQuality filterQuality = FilterQuality::low,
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
    AlignmentGeometry alignment;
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