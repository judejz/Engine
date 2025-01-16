#ifndef TEXT_PAINTER_H
#define TEXT_PAINTER_H

#include <string>
#include <cstdint>
#include <cmath>
#include "flutter/shell/platform/common/geometry.h"

namespace flutter {
// 定义PlaceholderAlignment枚举，表示占位符的对齐方式
enum class PlaceholderAlignment {
    baseline,
    aboveBaseline,
    belowBaseline,
    top,
    bottom,
    middle,
};

// 定义TextBaseline枚举，表示文本的基线类型
enum class TextBaseline {
    alphabetic,
    ideographic,
};

// 定义PlaceholderDimensions类，表示占位符的尺寸和对齐方式
class PlaceholderDimensions {
public:
    // 构造函数
    PlaceholderDimensions(
        Size size,
        PlaceholderAlignment alignment,
        double baselineOffset = 0.0,
        TextBaseline baseline = TextBaseline::alphabetic
    );

    // 默认构造函数，创建一个空的占位符
    static const PlaceholderDimensions empty;

    // 占位符的尺寸
    Size size;

    // 占位符的对齐方式
    PlaceholderAlignment alignment;

    // 基线偏移量，仅在alignment为baseline时使用
    double baselineOffset;

    // 基线类型，用于对齐
    TextBaseline baseline;

    // 重载==运算符，用于比较两个PlaceholderDimensions对象是否相等
    bool operator==(const PlaceholderDimensions& other) const;

    // 重载!=运算符，用于比较两个PlaceholderDimensions对象是否不相等
    bool operator!=(const PlaceholderDimensions& other) const;

    // 计算哈希值
    size_t hash() const;

    // 转换为字符串表示
    std::string toString() const;
};
} // namespace flutter
#endif // TEXT_PAINTER_H