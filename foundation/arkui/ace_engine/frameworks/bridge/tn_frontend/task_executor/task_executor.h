#ifndef TNFRONTEND_TASKEXECUTOR_TASKEXECUTOR_H
#define TNFRONTEND_TASKEXECUTOR_TASKEXECUTOR_H

#include <array>
#include <cstdint>
#include <memory>
#include <napi/native_api.h>
#include <optional>

#include "napi_task_runner.h"

namespace OHOS::Ace::Framework::TNFrontend {
enum class TaskThread : uint8_t {
    MAIN = 0,
    JS,
    BACKGROUND,
    UNKNOWN,
};

class TaskExecutor {
public:
    using Task = TaskRunner::Task;
    using ExceptionHandler = TaskRunner::ExceptionHandler;

    TaskExecutor(napi_env mainEnv);
    static TaskExecutor& GetInstance();

    void RunTask(TaskThread thread, Task&& task);
    void RunSyncTask(TaskThread thread, Task&& task);
    void EnsureRunOnMainTask(Task&& task, bool isSync = false);

    bool IsOnTaskThread(TaskThread thread) const;

    TaskThread GetCurrentTaskThread() const;

    void SetExceptionHandler(ExceptionHandler handler);

private:
    std::array<std::shared_ptr<TaskRunner>, static_cast<size_t>(TaskThread::BACKGROUND) + 1> taskRunners_;
    std::array<TaskThread, static_cast<size_t>(TaskThread::BACKGROUND) + 1> waitsOnThread_;
};

} // namespace OHOS::Ace::Framework::TNFrontend
#endif // TNFRONTEND_TASKEXECUTOR_TASKEXECUTOR_H
