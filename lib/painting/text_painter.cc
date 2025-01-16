#include "text_painter.h"
#include <iostream>
#include <functional>

namespace flutter {
// 定义空的PlaceholderDimensions对象
const PlaceholderDimensions PlaceholderDimensions::empty = PlaceholderDimensions({0.0, 0.0}, PlaceholderAlignment::bottom);

// 构造函数实现
PlaceholderDimensions::PlaceholderDimensions(
    Size size,
    PlaceholderAlignment alignment,
    double baselineOffset,
    TextBaseline baseline
) : size(size), alignment(alignment), baselineOffset(baselineOffset), baseline(baseline) {}

// 重载==运算符实现
bool PlaceholderDimensions::operator==(const PlaceholderDimensions& other) const {
    return size.width() == other.size.width() &&
           size.height() == other.size.height() &&
           alignment == other.alignment &&
           baselineOffset == other.baselineOffset &&
           baseline == other.baseline;
}

// 重载!=运算符实现
bool PlaceholderDimensions::operator!=(const PlaceholderDimensions& other) const {
    return !(*this == other);
}

// 计算哈希值实现
size_t PlaceholderDimensions::hash() const {
    size_t result = 17;
    result = 31 * result + std::hash<double>()(size.width());
    result = 31 * result + std::hash<double>()(size.height());
    result = 31 * result + static_cast<int>(alignment);
    result = 31 * result + std::hash<double>()(baselineOffset);
    result = 31 * result + static_cast<int>(baseline);
    return result;
}

// 转换为字符串表示实现
std::string PlaceholderDimensions::toString() const {
    switch (alignment) {
        case PlaceholderAlignment::baseline:
            return "PlaceholderDimensions(" + std::to_string(size.width()) + ", " + std::to_string(size.height()) + ", " + "baseline(" + std::to_string(baselineOffset) + " from top))";
        case PlaceholderAlignment::aboveBaseline:
        case PlaceholderAlignment::belowBaseline:
        case PlaceholderAlignment::top:
        case PlaceholderAlignment::bottom:
        case PlaceholderAlignment::middle:
            return "PlaceholderDimensions(" + std::to_string(size.width()) + ", " + std::to_string(size.height()) + ", " + "alignment)";
        default:
            return "PlaceholderDimensions(unknown)";
    }
}
} // namespace flutter