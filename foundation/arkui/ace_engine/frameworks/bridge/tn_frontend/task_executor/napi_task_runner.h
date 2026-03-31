#ifndef TNFRONTEND_TASKEXECUTOR_NAPITASKRUNNER_H
#define TNFRONTEND_TASKEXECUTOR_NAPITASKRUNNER_H

#include <atomic>
#include <hilog/log.h>
#include <mutex>
#include <queue>
#include <thread>
#include <napi/native_api.h>
#include <uv.h>

#include "general/constants.h"
#include "task_runner.h"

namespace OHOS::Ace::Framework::TNFrontend {
static void DefaultExceptionHandler(std::exception_ptr e)
{
    // try {
    //     std::rethrow_exception(e);
    // } catch (std::exception const& e) {
    //     OH_LOG_Print(LOG_APP, LOG_ERROR, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG, "[CJMP_THREAD] Exception thrown in
    //     task"); OH_LOG_Print(LOG_APP, LOG_ERROR, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG, "[CJMP_THREAD]: %{public}s",
    //     e.what()); try {
    //         std::rethrow_if_nested(e);
    //     } catch (const std::exception& nested) {
    //         OH_LOG_Print(
    //             LOG_APP, LOG_ERROR, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG, "[CJMP_THREAD]: %{public}s", nested.what());
    //     }
    // }
    // [TODO] Try catch is not supported for now
    (void)e;
    OH_LOG_Print(LOG_APP, LOG_ERROR, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG, "[CJMP_THREAD] Task execution failed");
};

class NapiTaskRunner : public TaskRunner {
public:
    NapiTaskRunner(napi_env env, ExceptionHandler exceptionHandler = DefaultExceptionHandler);
    ~NapiTaskRunner() override;

    NapiTaskRunner(const NapiTaskRunner&) = delete;
    NapiTaskRunner& operator=(const NapiTaskRunner&) = delete;

    void RunAsyncTask(Task&& task) override;
    void RunSyncTask(Task&& task) override;

    bool IsOnCurrentThread() const override;

    void SetExceptionHandler(ExceptionHandler handler) override;

private:
    napi_env env_;
    uv_loop_t* GetLoop() const;

    uv_async_t asyncHandle_;
    std::mutex tasksMutex_;
    std::queue<Task> tasksQueue_;
    std::thread::id threadId_;
    std::condition_variable cv_;
    std::shared_ptr<std::atomic_bool> running_ = std::make_shared<std::atomic_bool>(true);
    ExceptionHandler exceptionHandler_;
};

} // namespace OHOS::Ace::Framework::TNFrontend
#endif // TNFRONTEND_TASKEXECUTOR_NAPITASKRUNNER_H
