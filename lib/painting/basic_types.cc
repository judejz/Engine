#include "basic_types.h"

namespace keels {

    Axis flipAxis(Axis direction) {
        switch (direction) {
            case Axis::HORIZONTAL:
                return Axis::VERTICAL;
            case Axis::VERTICAL:
                return Axis::HORIZONTAL;
            default:
                // This should never happen as Axis only has two values
                // Adding a default case for completeness and safety
                return Axis::HORIZONTAL;
        }
    }

    Axis axisDirectionToAxis(AxisDirection axisDirection) {
        switch (axisDirection) {
            case AxisDirection::UP:
            case AxisDirection::DOWN:
                return Axis::VERTICAL;
            case AxisDirection::LEFT:
            case AxisDirection::RIGHT:
                return Axis::HORIZONTAL;
            default:
                // This should never happen as AxisDirection only has four values
                // Adding a default case for completeness and safety
                return Axis::HORIZONTAL;
        }
    }

    AxisDirection textDirectionToAxisDirection(TextDirection textDirection) {
        switch (textDirection) {
            case TextDirection::RTL:
                return AxisDirection::LEFT;
            case TextDirection::LTR:
                return AxisDirection::RIGHT;
            default:
                // This should never happen as TextDirection only has two values
                // Adding a default case for completeness and safety
                return AxisDirection::RIGHT;
        }
    }

    AxisDirection flipAxisDirection(AxisDirection axisDirection) {
        switch (axisDirection) {
            case AxisDirection::UP:
                return AxisDirection::DOWN;
            case AxisDirection::RIGHT:
                return AxisDirection::LEFT;
            case AxisDirection::DOWN:
                return AxisDirection::UP;
            case AxisDirection::LEFT:
                return AxisDirection::RIGHT;
            default:
                // This should never happen as AxisDirection only has four values
                // Adding a default case for completeness and safety
                return AxisDirection::DOWN;
        }
    }

    bool axisDirectionIsReversed(AxisDirection axisDirection) {
        switch (axisDirection) {
            case AxisDirection::UP:
            case AxisDirection::LEFT:
                return true;
            case AxisDirection::DOWN:
            case AxisDirection::RIGHT:
                return false;
            default:
                // This should never happen as AxisDirection only has four values
                // Adding a default case for completeness and safety
                return false;
        }
    }

} // namespace keels