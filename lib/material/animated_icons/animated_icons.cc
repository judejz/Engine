#include "animated_icons.h"

namespace flutter {
// PathMoveTo 实现
PathMoveTo::PathMoveTo(Point point) : point_(point) {}

void PathMoveTo::execute() const {
    std::cout << "Move to (" << point_.x() << ", " << point_.y() << ")" << std::endl;
}

// PathCubicTo 实现
PathCubicTo::PathCubicTo(Point control1, Point control2, Point endPoint)
    : control1_(control1), control2_(control2), endPoint_(endPoint) {}

void PathCubicTo::execute() const {
    std::cout << "Cubic to (" << endPoint_.x() << ", " << endPoint_.y() << ") "
              << "with controls (" << control1_.x() << ", " << control1_.y() << ") "
              << "and (" << control2_.x() << ", " << control2_.y() << ")" << std::endl;
}

// PathClose 实现
void PathClose::execute() const {
    std::cout << "Close path" << std::endl;
}

// PathFrames 实现
void PathFrames::addCommand(std::shared_ptr<PathCommand> command) {
    commands_.push_back(command);
}

void PathFrames::execute() const {
    for (const auto& command : commands_) {
        command->execute();
    }
}
} // namespace flutter