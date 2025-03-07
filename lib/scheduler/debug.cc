#include "debug.h"
#include <stdexcept>

namespace keels {
bool debugPrintBeginFrameBanner = false;
bool debugPrintEndFrameBanner = false;
bool debugPrintScheduleFrameStacks = false;
bool debugTracePostFrameCallbacks = false;

bool debugAssertAllSchedulerVarsUnset(const std::string& reason) {
#ifndef NDEBUG  // 仅在调试模式检查
    if (debugPrintBeginFrameBanner || debugPrintEndFrameBanner) {
        throw std::runtime_error(reason);
    }
#endif
    return true;
}
}  // namespace keels