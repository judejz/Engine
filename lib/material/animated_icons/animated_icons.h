#ifndef ANIMATED_ICONS_H
#define ANIMATED_ICONS_H

#include <vector>
#include <memory>
#include <iostream>
#include "flutter/shell/platform/common/geometry.h"

namespace flutter {
// 表示一个路径命令的基类
class PathCommand {
public:
    virtual ~PathCommand() = default;
    virtual void execute() const = 0;
};

// 表示移动到某个点的命令
class PathMoveTo : public PathCommand {
public:
    PathMoveTo(Point point);
    void execute() const override;

private:
    Point point_;
};

// 表示三次贝塞尔曲线的命令
class PathCubicTo : public PathCommand {
public:
    PathCubicTo(Point control1, Point control2, Point endPoint);
    void execute() const override;

private:
    Point control1_;
    Point control2_;
    Point endPoint_;
};

// 表示关闭路径的命令
class PathClose : public PathCommand {
public:
    void execute() const override;
};

// 表示路径帧，包含一系列路径命令
class PathFrames {
public:
    void addCommand(std::shared_ptr<PathCommand> command);
    void execute() const;

private:
    std::vector<std::shared_ptr<PathCommand>> commands_;
};
} // namespace flutter
#endif // ANIMATED_ICONS_H