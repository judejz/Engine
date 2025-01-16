#ifndef ANIMATED_ICONS_DATA_H
#define ANIMATED_ICONS_DATA_H

#include "animated_icons.h"

namespace flutter {
// 定义AnimatedIconData基类
class AnimatedIconData {
public:
    // 常量构造函数
    constexpr AnimatedIconData() = default;

    // 纯虚函数，子类必须实现
    virtual bool matchTextDirection() const = 0;

    // 虚析构函数
    virtual ~AnimatedIconData() = default;
};

// 定义_AnimatedIconData派生类
class _AnimatedIconData : public AnimatedIconData {
public:
    // 构造函数
    _AnimatedIconData(Size size, const std::vector<PathFrames>& paths, bool matchTextDirection = false);

    // 实现matchTextDirection函数
    bool matchTextDirection() const override;

private:
    Size size;  // 图标的大小
    std::vector<PathFrames> paths;  // 路径帧列表
    bool matchTextDirection_;  // 是否在文本方向为从右到左时水平镜像图标
};
} // namespace flutter
#endif // ANIMATED_ICONS_DATA_H