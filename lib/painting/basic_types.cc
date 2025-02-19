#include "basic_types.h"

namespace keels {

    Axis flipAxis(Axis direction) {
        switch (direction) {
            case Axis::horizontal:
                return Axis::vertical;
            case Axis::vertical:
                return Axis::horizontal;
            default:
                // This should never happen as Axis only has two values
                // Adding a default case for completeness and safety
                return Axis::horizontal;
        }
    }

    Axis axisDirectionToAxis(AxisDirection axisDirection) {
        switch (axisDirection) {
            case AxisDirection::up:
            case AxisDirection::down:
                return Axis::vertical;
            case AxisDirection::left:
            case AxisDirection::right:
                return Axis::horizontal;
            default:
                // This should never happen as AxisDirection only has four values
                // Adding a default case for completeness and safety
                return Axis::horizontal;
        }
    }

    AxisDirection textDirectionToAxisDirection(TextDirection textDirection) {
        switch (textDirection) {
            case TextDirection::rtl:
                return AxisDirection::left;
            case TextDirection::ltr:
                return AxisDirection::right;
            default:
                // This should never happen as TextDirection only has two values
                // Adding a default case for completeness and safety
                return AxisDirection::right;
        }
    }

    AxisDirection flipAxisDirection(AxisDirection axisDirection) {
        switch (axisDirection) {
            case AxisDirection::up:
                return AxisDirection::down;
            case AxisDirection::right:
                return AxisDirection::left;
            case AxisDirection::down:
                return AxisDirection::up;
            case AxisDirection::left:
                return AxisDirection::right;
            default:
                // This should never happen as AxisDirection only has four values
                // Adding a default case for completeness and safety
                return AxisDirection::down;
        }
    }

    bool axisDirectionIsReversed(AxisDirection axisDirection) {
        switch (axisDirection) {
            case AxisDirection::up:
            case AxisDirection::left:
                return true;
            case AxisDirection::down:
            case AxisDirection::right:
                return false;
            default:
                // This should never happen as AxisDirection only has four values
                // Adding a default case for completeness and safety
                return false;
        }
    }
    
    // FontWeight implementation
    FontWeight::FontWeight(Weight weight) : weight(weight) {}

} // namespace keels