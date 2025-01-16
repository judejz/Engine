// gesture_types.h
#pragma once

namespace flutter {

enum class DragStartBehavior {
    kDown,
    kStart,
};

enum class GestureRecognizerState {
    ready,
    possible,
    accepted,
    rejected,
};

} // namespace flutter