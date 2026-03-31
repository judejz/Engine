#ifndef TNFRONTEND_TASKEXECUTOR_TASKUTILS_H
#define TNFRONTEND_TASKEXECUTOR_TASKUTILS_H

#include "task_executor.h"

namespace OHOS::Ace::Framework::TNFrontend {
class TaskUtils {
public:
    static void MainThreadRunAsyncTask(TaskRunner::Task&& task);
};
} // namespace OHOS::Ace::Framework::TNFrontend
#endif // TNFRONTEND_TASKEXECUTOR_TASKUTILS_H
