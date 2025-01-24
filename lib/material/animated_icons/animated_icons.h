#ifndef ANIMATED_ICONS_H
#define ANIMATED_ICONS_H

#include <vector>
#include <memory>
#include <iostream>
#include "flutter/shell/platform/common/geometry.h"

namespace keels {
class PathCommand {
public:
    virtual ~PathCommand() = default;
    virtual void execute() const = 0;
};

class PathMoveTo : public PathCommand {
public:
    PathMoveTo(flutter::Point point);
    void execute() const override;

private:
    flutter::Point point_;
};

class PathCubicTo : public PathCommand {
public:
    PathCubicTo(flutter::Point control1, flutter::Point control2, flutter::Point endPoint);
    void execute() const override;

private:
    flutter::Point control1_;
    flutter::Point control2_;
    flutter::Point endPoint_;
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
} // namespace keels
#endif // ANIMATED_ICONS_H