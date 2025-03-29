#include "flutter/lib/scheduler/debug.h"
#include <stdexcept>
#include <iostream>

namespace keels {
bool debugPrintBeginFrameBanner = false;
bool debugPrintEndFrameBanner = false;
bool debugPrintScheduleFrameStacks = false;
bool debugTracePostFrameCallbacks = false;

bool debugAssertAllSchedulerVarsUnset(const std::string& reason) {
#ifndef NDEBUG
    if (debugPrintBeginFrameBanner || debugPrintEndFrameBanner) {
        // TODO need to implement this
        // throw std::runtime_error(reason);
        std::cerr << "Error: " << reason << std::endl;
    }
#endif
    return true;
}
}  // namespace keels