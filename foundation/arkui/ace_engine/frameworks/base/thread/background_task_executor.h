/*
 * Copyright (c) 2021 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef FOUNDATION_ACE_FRAMEWORKS_BASE_THREAD_BACKGROUND_TASK_EXECUTOR_H
#define FOUNDATION_ACE_FRAMEWORKS_BASE_THREAD_BACKGROUND_TASK_EXECUTOR_H

#include <condition_variable>
#include <functional>
#include <list>
#include <memory>
#include <mutex>
#include <thread>
#include <future>
#include <atomic>
#include "base/thread/task_executor.h"
#include "base/utils/noncopyable.h"

namespace OHOS::Ace {

template<typename T>
struct BackgroundTask {
public:
    BackgroundTask(BackgroundTask<T>&&)=delete;
    BackgroundTask(const BackgroundTask<T>&)=delete;
    BackgroundTask<T>& operator = (BackgroundTask<T>&&) = delete;
    BackgroundTask<T>& operator = (const BackgroundTask<T>&) = delete;
    BackgroundTask() = default;
    BackgroundTask(std::function<T()> && task) {
        setTask(std::move(task));
    }
    void setTask(std::function<T()> && task) {
        bgtask_ = std::make_shared<std::packaged_task<T()>>(std::move(task));
        val_ = bgtask_->get_future();
    }
    std::function<void()> getTask() const {
        return [this](){
            (*(this->bgtask_))();
        };
    }
    std::unique_ptr<T>& getResultPtr() {
        if(!flag_.load()) {
            ptr_ = std::make_unique<T>(std::move(val_.get()));
            flag_.store(true);
        }
        return ptr_;
    }
private:
    std::shared_ptr<std::packaged_task<T()>> bgtask_;
    std::atomic_bool flag_{false};
    std::future<T> val_;
    std::unique_ptr<T> ptr_;
};

enum class BgTaskPriority {
    DEFAULT,
    LOW,
};

class BackgroundTaskExecutor {
    ACE_DISALLOW_COPY_AND_MOVE(BackgroundTaskExecutor);

public:
    using Task = std::function<void()>;

    static BackgroundTaskExecutor& GetInstance();

    bool PostTask(Task&& task, BgTaskPriority priority = BgTaskPriority::DEFAULT);
    bool PostTask(const Task& task, BgTaskPriority priority = BgTaskPriority::DEFAULT);
    template<typename T>
    bool PostTask(BackgroundTask<T> &bgtask, BgTaskPriority priority = BgTaskPriority::DEFAULT) {
        return PostTask(bgtask.getTask(), priority);
    }

    void TriggerGarbageCollection();

private:
    BackgroundTaskExecutor();
    ~BackgroundTaskExecutor();

    void StartNewThreads(size_t num = 1);
    void ThreadLoop(uint32_t threadNo);

    std::mutex mutex_;
    std::condition_variable condition_;
    std::list<Task> tasks_;
    std::list<Task> lowPriorityTasks_;
    std::list<std::thread> threads_;
    size_t currentThreadNum_ { 0 };
    size_t maxThreadNum_ { 0 };
    bool running_ { true };
    uint32_t purgeFlags_ { 0 };
};

} // namespace OHOS::Ace

#endif // FOUNDATION_ACE_FRAMEWORKS_BASE_THREAD_BACKGROUND_TASK_EXECUTOR_H
