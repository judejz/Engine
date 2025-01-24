#ifndef DART_NOTIFIER_H
#define DART_NOTIFIER_H

#include <stdint.h>

#include "bridge/cj_frontend/interfaces/cj_ffi/cj_macro.h"

#define DART_API extern "C" __attribute__((visibility("default"))) __attribute__((used))

DART_API void registerNotifyIfElseBranch(void (*callback)(int32_t nodeId, int32_t branchId));

extern "C" {
CJ_EXPORT void notifyFlutterIfElseBranch(int32_t nodeId, int32_t branchId);
}

#endif
