#include "dart_notifier.h"

void (*notifyIfElseBranchRec)(int32_t nodeId, int32_t branchId);

DART_API void registerNotifyIfElseBranch(void (*callback)(int32_t nodeId, int32_t branchId)) {
    notifyIfElseBranchRec = callback;
}

void notifyFlutterIfElseBranch(int32_t nodeId, int32_t branchId)
{
    if (notifyIfElseBranchRec != nullptr) {
        notifyIfElseBranchRec(nodeId, branchId);
    }
}