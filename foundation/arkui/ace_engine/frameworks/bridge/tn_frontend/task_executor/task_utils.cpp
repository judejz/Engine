#include "task_utils.h"

namespace OHOS::Ace::Framework::TNFrontend {

void TaskUtils::MainThreadRunAsyncTask(TaskRunner::Task&& task)
{
    auto& runner = TaskExecutor::GetInstance();
    runner.RunTask(TaskThread::MAIN, [task]() { task(); });
}

} // namespace OHOS::Ace::Framework::TNFrontend