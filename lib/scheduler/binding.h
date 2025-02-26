#ifndef FLUTTER_LIB_SCHEDULER_RENDERING_H
#define FLUTTER_LIB_SCHEDULER_RENDERING_H

#include <functional>
#include "flutter/lib/foundation/binding.h"

namespace keels {

class SchedulerBinding : public BindingBase {
public:
    using FrameCallback = std::function<void(Duration)>;
    void addPersistentFrameCallback(FrameCallback callback) {
        _persistentCallbacks.push_back(callback);
    }
    void scheduleFrame();
    void addPostFrameCallback(FrameCallback callback, std::string debugLabel = "callback") {
        // TODO
    }
    void ensureVisualUpdate() {
        // TODO
    }
    void scheduleForcedFrame() {
        // TODO
    }
    void scheduleWarmUpFrame() {
        // TODO
    }
    std::vector<FrameCallback> _persistentCallbacks;
};

}

#endif // FLUTTER_LIB_SCHEDULER_RENDERING_H