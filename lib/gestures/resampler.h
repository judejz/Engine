#ifndef GESTURE_RESAMPLER
#define GESTURE_RESAMPLER

#include <functional>
#include <queue>
#include "pointer_event.h"
#include "flutter/lib/base/geometry.h"

namespace keels {

using _HandleEventCallback = std::function<void(PointerEvent)>;

class PointerResampler {

private:
    std::queue<PointerEvent> _queuedEvents = std::queue<PointerEvent>();
    // Pointer state required for resampling.
    std::shared_ptr<PointerEvent> _last;
    std::shared_ptr<PointerEvent> _next;
    Offset _position = Offset::zero;
    // TODO:
    // bool _isTracked = false;
    // bool _isDown = false;
    // int _pointerIdentifier = 0;
    // int _hasButtons = 0;
};

}
#endif // GESTURE_RESAMPLER