#pragma once

namespace keels {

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

} // namespace keels