#ifndef TNFRONTEND_TTASKEXECUTOR_TASKRUNNER_H
#define TNFRONTEND_TASKEXECUTOR_TASKRUNNER_H

#include <exception>
#include <functional>

namespace OHOS::Ace::Framework::TNFrontend {
class TaskRunner {
public:
    using Task = std::function<void()>;
    using ExceptionHandler = std::function<void(std::exception_ptr const)>;

    virtual void RunAsyncTask(Task&& task) = 0;
    virtual void RunSyncTask(Task&& task) = 0;

    virtual bool IsOnCurrentThread() const = 0;

    virtual void SetExceptionHandler(ExceptionHandler handler) = 0;

    virtual ~TaskRunner() = default;
};
} // namespace OHOS::Ace::Framework::TNFrontend
#endif // TNFRONTEND_TASKEXECUTOR_TASKRUNNER_H
