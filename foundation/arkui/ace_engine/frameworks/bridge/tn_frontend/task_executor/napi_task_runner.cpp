#include "napi_task_runner.h"

#include <atomic>
#include <napi/native_api.h>
#include <uv.h>

#include "scope.h"

namespace OHOS::Ace::Framework::TNFrontend {
NapiTaskRunner::NapiTaskRunner(napi_env env, ExceptionHandler exceptionHandler)
    : env_(env), exceptionHandler_(std::move(exceptionHandler))
{
    // NOTE: let's hope the JS runtime doesn't move between system threads...
    threadId_ = std::this_thread::get_id();
    auto loop = GetLoop();
    asyncHandle_.data = static_cast<void*>(this);
    // Initialize the asynchronous handle asyncHandle. After calling uv_async_send, the main thread will invoke the
    // callback function passed in uv_async_init at an appropriate point in the event loop.
    uv_async_init(loop, &asyncHandle_, [](auto handle) {
        auto runner = static_cast<NapiTaskRunner*>(handle->data);

        // https://nodejs.org/api/n-api.html#napi_handle_scope
        // "For any invocations of code outside the execution of a native method
        // (...) the module is required to create a scope before invoking any
        // functions that can result in the creation of JavaScript values"
        NapiHandleScopeWrapper wrapper(runner->env_);

        std::queue<Task> tasksQueue;
        {
            std::unique_lock<std::mutex> lock(runner->tasksMutex_);
            std::swap(tasksQueue, runner->tasksQueue_);
        }
        while (!tasksQueue.empty()) {
            auto task = std::move(tasksQueue.front());
            tasksQueue.pop();
            try {
                task();
            } catch (std::exception const& e) {
                runner->exceptionHandler_(std::current_exception());
            }
        }
    });
}

NapiTaskRunner::~NapiTaskRunner()
{
    running_->store(false);
    cv_.notify_all();
    uv_close(reinterpret_cast<uv_handle_t*>(&asyncHandle_), nullptr);
}

void NapiTaskRunner::RunAsyncTask(Task&& task)
{
    {
        std::unique_lock<std::mutex> lock(tasksMutex_);
        tasksQueue_.push(task);
    }
    uv_async_send(&asyncHandle_);
}

void NapiTaskRunner::RunSyncTask(Task&& task)
{
    if (IsOnCurrentThread()) {
        task();
        return;
    }
    std::unique_lock<std::mutex> lock(tasksMutex_);
    std::atomic_bool done { false };
    tasksQueue_.push([this, &done, task = std::move(task)]() {
        task();
        done = true;
        cv_.notify_all();
    });
    uv_async_send(&asyncHandle_);
    cv_.wait(lock, [running = this->running_, &done] { return !(running->load()) || done.load(); });
}

bool NapiTaskRunner::IsOnCurrentThread() const
{
    return threadId_ == std::this_thread::get_id();
}

void NapiTaskRunner::SetExceptionHandler(ExceptionHandler handler)
{
    exceptionHandler_ = std::move(handler);
}

uv_loop_t* NapiTaskRunner::GetLoop() const
{
    uv_loop_t* loop = nullptr;
    napi_get_uv_event_loop(env_, &loop);
    return loop;
}

} // namespace OHOS::Ace::Framework::TNFrontend
