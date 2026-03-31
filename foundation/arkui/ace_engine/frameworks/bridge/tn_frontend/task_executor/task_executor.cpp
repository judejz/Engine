#include "task_executor.h"

#include "api/native_node_api.h"
#include "napi_task_runner.h"

namespace OHOS::Ace::Framework::TNFrontend {

TaskExecutor::TaskExecutor(napi_env mainEnv)
{
    auto mainTaskRunner = std::make_shared<NapiTaskRunner>(mainEnv);
    taskRunners_ = { mainTaskRunner };
}

TaskExecutor& TaskExecutor::GetInstance()
{
    static TaskExecutor globalTaskExecutor(NapiEnvironment::GetEnv());
    return globalTaskExecutor;
}

void TaskExecutor::RunTask(TaskThread thread, Task&& task)
{
    taskRunners_[static_cast<size_t>(thread)]->RunAsyncTask(std::move(task));
}

void TaskExecutor::RunSyncTask(TaskThread thread, Task&& task)
{
    auto waitsOnThread = waitsOnThread_[static_cast<size_t>(thread)];
    if (waitsOnThread != TaskThread::UNKNOWN && IsOnTaskThread(waitsOnThread)) {
        // [TODO] Try catch is not supported for now
        OH_LOG_Print(
            LOG_APP, LOG_ERROR, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG, "[TaskExecutor::RunSyncTask] Deadlock detected");
        return;
    }
    auto currentThread = GetCurrentTaskThread();
    if (currentThread != TaskThread::UNKNOWN) {
        waitsOnThread_[static_cast<size_t>(currentThread)] = thread;
    }
    // std::exception_ptr thrownError;
    // taskRunners_[static_cast<size_t>(thread)]->RunSyncTask([task = std::move(task), &thrownError]() {
    //     try {
    //         task();
    //     } catch (const std::exception& e) {
    //         thrownError = std::current_exception();
    //     }
    // });
    // if (thrownError) {
    //     std::rethrow_exception(thrownError);
    // }
    // [TODO] Try catch is not supported for now
    taskRunners_[static_cast<size_t>(thread)]->RunSyncTask([task = std::move(task)]() { task(); });
    if (currentThread != TaskThread::UNKNOWN) {
        waitsOnThread_[static_cast<size_t>(currentThread)] = TaskThread::UNKNOWN;
    }
}

void TaskExecutor::EnsureRunOnMainTask(Task&& task, bool isSync)
{
    if (IsOnTaskThread(TaskThread::MAIN)) {
        task();
        return;
    }
    OH_LOG_Print(LOG_APP, LOG_ERROR, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG,
        "[TaskExecutor::EnsureRunOnMainTask] operation must be called on main thread");
    if (isSync) {
        RunSyncTask(TaskThread::MAIN, std::move(task));
    } else {
        RunTask(TaskThread::MAIN, std::move(task));
    }
}

bool TaskExecutor::IsOnTaskThread(TaskThread thread) const
{
    auto runner = taskRunners_[static_cast<size_t>(thread)];
    return runner && runner->IsOnCurrentThread();
}

TaskThread TaskExecutor::GetCurrentTaskThread() const
{
    if (IsOnTaskThread(TaskThread::MAIN)) {
        return TaskThread::MAIN;
    } else if (IsOnTaskThread(TaskThread::JS)) {
        return TaskThread::JS;
    } else if (IsOnTaskThread(TaskThread::BACKGROUND)) {
        return TaskThread::BACKGROUND;
    } else {
        return TaskThread::UNKNOWN;
    }
}

void TaskExecutor::SetExceptionHandler(ExceptionHandler handler)
{
    for (auto& taskRunner : taskRunners_) {
        if (taskRunner) {
            taskRunner->SetExceptionHandler(handler);
        }
    }
}
} // namespace OHOS::Ace::Framework::TNFrontend
