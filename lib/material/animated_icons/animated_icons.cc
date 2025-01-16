#include "animated_icons.h"

namespace keels {
PathMoveTo::PathMoveTo(Point point) : point_(point) {}

void PathMoveTo::execute() const {
    //TODO: Implement move to logic
}

PathCubicTo::PathCubicTo(Point control1, Point control2, Point endPoint)
    : control1_(control1), control2_(control2), endPoint_(endPoint) {}

void PathCubicTo::execute() const {
    // TODO: Implement cubic to logic
}

void PathClose::execute() const {
    // TODO: Implement close logic
}

void PathFrames::addCommand(std::shared_ptr<PathCommand> command) {
    commands_.push_back(command);
}

void PathFrames::execute() const {
    for (const auto& command : commands_) {
        command->execute();
    }
}
} // namespace keels