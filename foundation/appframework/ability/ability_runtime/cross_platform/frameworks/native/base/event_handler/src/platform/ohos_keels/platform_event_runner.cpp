/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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

#include "platform_event_runner.h"

#include <dlfcn.h>
#include <functional>
#include <memory>
#include <unistd.h>
#include <unordered_set>
#include <uv.h>

#include "event_handler.h"
#include "event_queue.h"
#include "event_runner.h"
#include "hilog.h"
#include "io_waiter.h"

std::thread::id g_mainThreadId;
uv_loop_s* g_loop;

namespace Keels {
namespace AppExecFwk {
class PlatformIoWaiter final : public IoWaiter {
public:
    using TimerCallback = std::function<void()>;
    PlatformIoWaiter()
    {
        loop_ = g_loop;
        if (loop_ == nullptr) {
            HILOG_ERROR("loop_ is nullptr, please set it first.");
        }
        uv_async_t* asyncHandle = new uv_async_t;
        uv_async_init(loop_, asyncHandle, HandleAsync);
        uv_timer_init(loop_, &timer_);
    }

    ~PlatformIoWaiter() final
    {
        timer_.data = nullptr;
        uv_timer_stop(&timer_);
        uv_close((uv_handle_t*)&timer_, [](uv_handle_t* handle) {
            delete handle;
        });
    }

    bool StartTimer(const TimerCallback& callback)
    {
        int ret = uv_timer_start(&timer_, OnTimer, 0, 0);
        if (ret != 0) {
            HILOG_ERROR("uv timer start failed.");
            return false;
        }
        if (std::this_thread::get_id() == g_mainThreadId) {
            uv_async_send(&loop_->wq_async);
        }
        timerCallback_ = callback;
        return true;
    }

    void StopTimer()
    {
        uv_timer_stop(&timer_);
    }

    void SetTimer(int64_t nanoseconds)
    {
        uv_timer_start(&timer_, OnTimer, nanoseconds / 1e6, 0);
    }

    bool WaitFor(std::unique_lock<std::mutex>& lock, int64_t nanoseconds) final
    {
        uv_timer_start(&timer_, OnTimer, nanoseconds / 1e6, 0);
        lock.unlock();
        uv_run(loop_, UV_RUN_DEFAULT);
        lock.lock();
        return true;
    }

    void NotifyOne() final
    {
        NotifyAll();
    }

    void NotifyAll() final
    {
        std::lock_guard lock(timerMutex_);
        uv_timer_start(&timer_, OnTimer, 0, 0);
    }

    bool SupportListeningFileDescriptor() const final
    {
        return true;
    }

    bool AddFileDescriptor(int32_t fd, uint32_t events) final
    {
        // TODO
        return true;
    }

    void RemoveFileDescriptor(int32_t fileDescriptor) final
    {
        // TODO
    }

    void SetFileDescriptorEventCallback(const FileDescriptorEventCallback& callback) final
    {
        fdCallback_ = callback;
    }

private:
    static void OnTimer(uv_timer_t *timer)
    {
        auto &that = GetInstance(timer);
        std::lock_guard lock(that.timerMutex_);
        that.StopTimer();
        if (that.timerCallback_) {
            that.timerCallback_();
        }
    }

    static void HandleAsync(uv_async_t* handle) {
        // TODO
    }

    template<typename T>
    static PlatformIoWaiter &GetInstance(T *that)
    {
        return *reinterpret_cast<PlatformIoWaiter *>(that->data);
    }

    uv_loop_s* loop_ = nullptr;
    uv_timer_t timer_ = { .data = this };
    std::mutex timerMutex_;
    TimerCallback timerCallback_;
    FileDescriptorEventCallback fdCallback_;
};

bool PlatformEventRunner::CheckCurrent()
{
    return std::this_thread::get_id() == g_mainThreadId;
}

PlatformEventRunner::PlatformEventRunner(const std::shared_ptr<EventRunner>& runner)
    : EventInnerRunner(runner), ioWaiter_(std::make_shared<PlatformIoWaiter>())
{
    queue_ = std::make_shared<EventQueue>(ioWaiter_);

    // Set current event runner
    currentEventRunner = owner_;
}

PlatformEventRunner::~PlatformEventRunner()
{
    ioWaiter_->StopTimer();
}

void PlatformEventRunner::Run()
{
    InnerEvent::TimePoint wakeUpTime = InnerEvent::TimePoint::max();
    for (auto event = queue_->GetExpiredEvent(wakeUpTime); event; event = queue_->GetExpiredEvent(wakeUpTime)) {
        std::shared_ptr<EventHandler> handler = event->GetOwner();
        // Make sure owner of the event exists.
        if (handler) {
            handler->DistributeEvent(event);
        }
    }
    ioWaiter_->SetTimer(TimePointToTimeOut(wakeUpTime));
}

void PlatformEventRunner::Stop() {}

bool PlatformEventRunner::Init()
{
    threadId_ = std::this_thread::get_id();
    return ioWaiter_->StartTimer(std::bind(&PlatformEventRunner::Run, this));
}
} // namespace AppExecFwk
} // namespace Keels