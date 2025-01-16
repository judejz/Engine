#ifndef ANIMATED_ICONS_H
#define ANIMATED_ICONS_H

#include <vector>
#include <memory>
#include <iostream>
#include "flutter/shell/platform/common/geometry.h"

namespace flutter {
class PathCommand {
public:
    virtual ~PathCommand() = default;
    virtual void execute() const = 0;
};

class PathMoveTo : public PathCommand {
public:
    PathMoveTo(Point point);
    void execute() const override;

private:
    Point point_;
};

class PathCubicTo : public PathCommand {
public:
    PathCubicTo(Point control1, Point control2, Point endPoint);
    void execute() const override;

private:
    Point control1_;
    Point control2_;
    Point endPoint_;
};

class PathClose : public PathCommand {
public:
    void execute() const override;
};

class PathFrames {
public:
    void addCommand(std::shared_ptr<PathCommand> command);
    void execute() const;

private:
    std::vector<std::shared_ptr<PathCommand>> commands_;
};
} // namespace flutter
#endif // ANIMATED_ICONS_H