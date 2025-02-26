#ifndef FLUTTER_LIB_SCHEDULER_RENDERING_H
#define FLUTTER_LIB_SCHEDULER_RENDERING_H

#include <functional>
#include "flutter/lib/foundation/binding.h"

namespace keels {
enum class SchedulerPhase {
    IDLE,
    TRANSIENTCALLBACKS,
    MIDFRAMEMICROTASKS,
    PERSISTENTCALLBACKS,
    POSTFRAMECALLBACKS
};

class SchedulerBinding : public virtual BindingBase {
public:
    using FrameCallback = std::function<void(Duration)>;
    void initInstances() override;

    static SchedulerBinding& getInstance();

    void scheduleFrame();
    int scheduleFrameCallback(FrameCallback callback, bool rescheduling = false);

    SchedulerPhase getSchedulerPhase();

    void addPersistentFrameCallback(FrameCallback callback);
    void addPostFrameCallback(FrameCallback callback, std::string debugLabel = "callback");
    void ensureVisualUpdate();
    void scheduleForcedFrame();
    void scheduleWarmUpFrame();
    std::vector<FrameCallback> _persistentCallbacks;

private:
    static SchedulerBinding* _instance;
    SchedulerPhase _schedulerPhase = SchedulerPhase::IDLE;
};

}

#endif // FLUTTER_LIB_SCHEDULER_RENDERING_H