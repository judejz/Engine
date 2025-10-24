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
#include <sys/timerfd.h>
#include <unistd.h>
#include <unordered_set>
#include <uv.h>

#include "event_handler.h"
#include "event_queue.h"
#include "event_runner.h"
#include "hilog.h"
#include "io_waiter.h"
#include "epoll_io_waiter.h"

#include "utils/hiviewdfx/hilog/interfaces/native/kits/include/hilog/log.h"

extern std::thread::id g_mainThreadId;
extern uv_loop_s* g_loop;

namespace Keels {
namespace AppExecFwk {
class PlatformIoWaiter final : public IoWaiter {
public:
    using TimerCallback = std::function<void()>;
    PlatformIoWaiter()
    {
        uv_async_t* asyncHandle = new uv_async_t;
        uv_async_init(loop_, asyncHandle, HandleAsync);
        uv_timer_init(loop_, &timer_);
    }

    ~PlatformIoWaiter() final
    {
        StopTimer();
    }

    bool StartTimer(const TimerCallback& callback)
    {
        OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, "[keels]", "StartTimer");
        uv_timer_start(&timer_, OnTimer, 0, 0);
        if (std::this_thread::get_id() == g_mainThreadId) {
            uv_async_send(&loop_->wq_async);
        }
        timerCallback_ = callback;
        return true;
    }

    void StopTimer()
    {
        OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, "[keels]", "StopTimer");
        //timer_.data = nullptr;
        uv_timer_stop(&timer_);
        //uv_close((uv_handle_t*)&timer_, [](uv_handle_t* handle) {
        //    delete handle;
        //});
    }

    void SetTimer(int64_t nanoseconds)
    {
        OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, "[keels]", "SetTimer");
        uv_timer_start(&timer_, OnTimer, nanoseconds / 1e6, 0);
    }

    bool WaitFor(std::unique_lock<std::mutex>& lock, int64_t nanoseconds) final
    {
        OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, "[keels]", "WaitFor");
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
        OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, "[keels]", "NotifyAll");
        std::lock_guard lock(timerMutex_);
        uv_timer_start(&timer_, OnTimer, 0, 0);
    }

    bool SupportListeningFileDescriptor() const final
    {
        return true;
    }

    bool AddFileDescriptor(int32_t fd, uint32_t events) final
    {
        OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, "[keels]", "AddFileDescriptor fd = %{public}d, events = %{public}d", fd, events);
        //if (!ioWaiter_) {
        //    HILOG_ERROR("AddFileDescriptor ioWaiter_ is nullptr");
        //    return false;
        //}
        //fileDescriptors_.emplace(fileDescriptor);
        //return ioWaiter_->AddFileDescriptor(fileDescriptor, events);
        //if (pollMap_.find(fd) != pollMap_.end()) {
        //    return false;
        //}
//
        //pollMap_[fd] = {.data = this};
        //uv_poll_init(loop_, &pollMap_[fd], fd);
        //uv_poll_start(&pollMap_[fd], static_cast<uint8_t>(events), OnPoll);
        ////async_handle_.data = this;
        ////uv_async_init(loop, &async_handle_, OnAsyncCallback);
        //uv_async_send(&loop_->wq_async);

        return true;
    }

    void RemoveFileDescriptor(int32_t fileDescriptor) final
    {
    }

    void SetFileDescriptorEventCallback(const FileDescriptorEventCallback& callback) final
    {
        fdcallback_ = callback;
    }

private:
    static void OnTimer(uv_timer_t *timer)
    {
        OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, "[keels]", "OnTimer");
        auto &that = GetInstance(timer);
        std::lock_guard lock(that.timerMutex_);
        ////uv_timer_stop(timer);
        //that.StopTimer();
        //uv_stop(that.loop_);
        //that.overtime = true;
        if (that.timerCallback_) {
            that.timerCallback_();
        }
        
    }

    static void HandleAsync(uv_async_t* handle)
    {
        OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, "[keels]", "HandleAsync");
    }

    template<typename T>
    static PlatformIoWaiter &GetInstance(T *that)
    {
        return *reinterpret_cast<PlatformIoWaiter *>(that->data);
    }

    uv_loop_s* loop_ = g_loop;
    uv_timer_t timer_ = { .data = this };
    std::mutex timerMutex_;
    FileDescriptorEventCallback fdcallback_ = nullptr;
    TimerCallback timerCallback_;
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
    OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, "[keels]", "PlatformEventRunner::Run");
    InnerEvent::TimePoint wakeUpTime = InnerEvent::TimePoint::max();
    for (auto event = queue_->GetExpiredEvent(wakeUpTime); event; event = queue_->GetExpiredEvent(wakeUpTime)) {
        std::shared_ptr<EventHandler> handler = event->GetOwner();
        // Make sure owner of the event exists.
        if (handler) {
            handler->DistributeEvent(event);
        }
    }
    OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, "[keels]", "ioWaiter_->SetTimer %{public}d, %{public}d", wakeUpTime, TimePointToTimeOut(wakeUpTime));
    // ioWaiter_->SetTimer(TimePointToTimeOut(wakeUpTime));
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