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

#include "event_handler.h"
#include "event_queue.h"
#include "event_runner.h"
#include "hilog.h"
#include "io_waiter.h"
#include "epoll_io_waiter.h"

#include "utils/hiviewdfx/hilog/interfaces/native/kits/include/hilog/log.h"

extern std::thread::id g_mainThreadId;

namespace Keels {
namespace AppExecFwk {
class PlatformIoWaiter final : public IoWaiter {
public:
    using TimerCallback = std::function<void()>;
    PlatformIoWaiter() : ioWaiter_(std::make_shared<EpollIoWaiter>())
    {
        ioWaiter_->Init();
    }

    ~PlatformIoWaiter() final
    {
        StopTimer();

        for (int32_t fileDescriptor : fileDescriptors_) {
            RemoveFileDescriptor(fileDescriptor);
        }
    }

    bool StartTimer(const TimerCallback& callback)
    {
        if (!callback) {
            HILOG_ERROR("StartTimer: Invalid callback");
            return false;
        }
        if (timerFd_ < 0) {
            int32_t fd = timerfd_create(CLOCK_MONOTONIC, TFD_NONBLOCK);
            if (fd < 0) {
                HILOG_ERROR("StartTimer Failed to create timer");
                return false;
            }

            if (!AddFileDescriptor(fd, FILE_DESCRIPTOR_INPUT_EVENT)) {
                HILOG_ERROR("StartTimer Failed to listen timer");
                close(fd);
                return false;
            }
            timerFd_ = fd;
        }

        timerCallback_ = callback;
        return true;
    }

    void StopTimer()
    {
        if (timerFd_ >= 0) {
            RemoveFileDescriptor(timerFd_);
            close(timerFd_);
            timerFd_ = -1;
        }
        timerCallback_ = nullptr;
    }

    void SetTimer(int64_t nanoseconds)
    {
        if (timerFd_ < 0) {
            HILOG_ERROR("SetTimer. Timer is not start yet");
            return;
        }

        int32_t flags = 0;
        struct itimerspec value = {
            .it_interval = { .tv_sec = 0, .tv_nsec = 0 },
            .it_value = { .tv_sec = 0, .tv_nsec = 0 },
        };
        if (nanoseconds > 0) {
            value.it_value = {
                .tv_sec = nanoseconds / NANOSECONDS_PER_ONE_SECOND,
                .tv_nsec = nanoseconds % NANOSECONDS_PER_ONE_SECOND,
            };
        } else if (nanoseconds == 0) {
            if (clock_gettime(CLOCK_MONOTONIC, &value.it_value) < 0) {
                HILOG_ERROR("SetTimer Failed to get current time");
                return;
            }
            flags = TFD_TIMER_ABSTIME;
        }
        if (timerfd_settime(timerFd_, flags, &value, nullptr) < 0) {
            HILOG_ERROR("SetTimer Failed to set timer");
            return;
        }
    }

    bool WaitFor(std::unique_lock<std::mutex>& lock, int64_t nanoseconds) final
    {
        if (!ioWaiter_) {
            HILOG_ERROR("WaitFor ioWaiter_ is nullptr");
            return false;
        }
        return ioWaiter_->WaitFor(lock, nanoseconds);
    }
    void NotifyOne() final
    {
        NotifyAll();
    }

    void NotifyAll() final
    {
        if (!ioWaiter_) {
            HILOG_ERROR("NotifyAll ioWaiter_ is nullptr");
            return;
        }
        ioWaiter_->NotifyAll();
    }

    bool SupportListeningFileDescriptor() const final
    {
        return true;
    }

    bool AddFileDescriptor(int32_t fileDescriptor, uint32_t events) final
    {
        if (!ioWaiter_) {
            HILOG_ERROR("AddFileDescriptor ioWaiter_ is nullptr");
            return false;
        }
        fileDescriptors_.emplace(fileDescriptor);
        return ioWaiter_->AddFileDescriptor(fileDescriptor, events);
    }

    void RemoveFileDescriptor(int32_t fileDescriptor) final
    {
        if (!ioWaiter_) {
            HILOG_ERROR("RemoveFileDescriptor ioWaiter_ is nullptr");
            return;
        }
        ioWaiter_->RemoveFileDescriptor(fileDescriptor);
    }

    void SetFileDescriptorEventCallback(const FileDescriptorEventCallback& callback) final
    {
        callback_ = callback;
    }

private:
    static int OnFileDescriptorEvent(int32_t fileDescriptor, int32_t events, void* userData)
    {
        auto me = reinterpret_cast<PlatformIoWaiter*>(userData);
        if (me != nullptr) {
            //me->OnFileDescriptorEvent(fileDescriptor, static_cast<uint32_t>(events));
            // Continue listening.
            return 1;
        }

        HILOG_ERROR("OnFileDescriptorEvent: MUST NOT RUN HERE !!!");
        return 0;
    }

    void ResetTimerFileDescriptor() const
    {
        uint64_t value = 0;
        ssize_t retVal = read(timerFd_, &value, sizeof(value));
        if (retVal < 0) {
            HILOG_ERROR("ResetTimerFileDescriptor. Failed to read data from timer fd");
        }
    }

    std::shared_ptr<EpollIoWaiter> ioWaiter_ = nullptr;
    FileDescriptorEventCallback callback_;
    TimerCallback timerCallback_;
    int32_t timerFd_ { -1 };
    std::unordered_set<int32_t> fileDescriptors_;
};

bool PlatformEventRunner::CheckCurrent()
{
    auto currentId = std::this_thread::get_id();
    OH_LOG_Print(LOG_APP, LOG_DEBUG, LOG_DOMAIN, "[keels]", "currentId : %{public}lu, mainThreadId : %{public}lu", currentId, g_mainThreadId);
    return currentId == g_mainThreadId;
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