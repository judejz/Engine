#include "binding.h"

namespace keels {
void SchedulerBinding::initInstances() {
    BindingBase::initInstances();
}

SchedulerBinding& SchedulerBinding::getInstance() {
    static std::unique_ptr<SchedulerBinding> instance;
    if (!instance) {
        instance = std::make_unique<SchedulerBinding>();
        instance->initInstances();
        instance->initServiceExtensions();
        BindingBase::checkInstance(instance);
    }
    return *instance;
}

void SchedulerBinding::scheduleFrame() {
    // [TODO]
    // if (_hasScheduledFrame || !framesEnabled) {
    //     return;
    // }
    // assert(() {
    //     if (debugPrintScheduleFrameStacks) {
    //     debugPrintStack(label: 'scheduleFrame() called. Current phase is $schedulerPhase.');
    //     }
    //     return true;
    // }());
    // ensureFrameCallbacksRegistered();
    PlatformDispatcher::instance().scheduleFrame();
    // _hasScheduledFrame = true;
}

int SchedulerBinding::scheduleFrameCallback(FrameCallback callback, bool rescheduling) {
    // TODO
    return 0;
}

SchedulerPhase SchedulerBinding::getSchedulerPhase() {
    return _schedulerPhase;
}

void SchedulerBinding::addPersistentFrameCallback(FrameCallback callback) {
    _persistentCallbacks.push_back(callback);
}
void SchedulerBinding::addPostFrameCallback(FrameCallback callback, std::string debugLabel) {
    // TODO
}
void SchedulerBinding::ensureVisualUpdate() {
    // TODO
}
void SchedulerBinding::scheduleForcedFrame() {
    // TODO
}
void SchedulerBinding::scheduleWarmUpFrame() {
    // TODO
}

} // namespace keels