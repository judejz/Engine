#ifndef DECORATION_IMAGE_H
#define DECORATION_IMAGE_H

#include <string>
#include <optional>
#include <memory>
#include <vector>
#include "flutter/lib/ui/painting/color_filter.h"
#include "flutter/shell/platform/common/geometry.h"

namespace flutter {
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
    noRepeat,  // 不重复图像
    repeat,    // 在水平和垂直方向上重复图像
    repeatX,   // 仅在水平方向上重复图像
    repeatY    // 仅在垂直方向上重复图像
};

enum class FilterQuality {
    none,    // 不使用任何过滤，图像可能会显得像素化
    low,     // 使用低质量的过滤，图像可能会显得稍微平滑
    medium,  // 使用中等质量的过滤，图像会显得较为平滑
    high     // 使用高质量的过滤，图像会显得非常平滑
};

class Alignment {
public:
    // 构造函数
    Alignment(double x, double y) : x(x), y(y) {}

    // 预定义的对齐方式
    static Alignment topLeft() { return Alignment(-1.0, -1.0); }
    static Alignment topCenter() { return Alignment(0.0, -1.0); }
    static Alignment topRight() { return Alignment(1.0, -1.0); }
    static Alignment centerLeft() { return Alignment(-1.0, 0.0); }
    static Alignment center() { return Alignment(0.0, 0.0); }
    static Alignment centerRight() { return Alignment(1.0, 0.0); }
    static Alignment bottomLeft() { return Alignment(-1.0, 1.0); }
    static Alignment bottomCenter() { return Alignment(0.0, 1.0); }
    static Alignment bottomRight() { return Alignment(1.0, 1.0); }

    // 获取水平和垂直偏移量
    double getX() const { return x; }
    double getY() const { return y; }

    // 比较两个 Alignment 是否相等
    bool operator==(const Alignment& other) const {
        return x == other.x && y == other.y;
    }

    // 比较两个 Alignment 是否不相等
    bool operator!=(const Alignment& other) const {
        return !(*this == other);
    }

private:
    double x;  // 水平偏移量
    double y;  // 垂直偏移量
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
} // namespace flutter
#endif // DECORATION_IMAGE_H