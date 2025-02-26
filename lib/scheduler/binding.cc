#include "binding.h"

namespace keels {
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
} // namespace keels