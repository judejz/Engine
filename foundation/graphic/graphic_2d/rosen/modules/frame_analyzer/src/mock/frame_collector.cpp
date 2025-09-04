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

#include "frame_collector.h"

#include <chrono>
#include <mutex>
#include <map>
#include <string>


#include "frame_saver.h"

namespace OHOS {
namespace Rosen {

FrameCollector& FrameCollector::GetInstance()
{
    static FrameCollector instance;
    return instance;
}

void FrameCollector::SetRepaintCallback(std::function<void()> repaint)
{
    repaint_ = repaint;
}

const FrameInfoQueue& FrameCollector::LockGetFrameQueue()
{
    frameQueueMutex_.lock();
    return frameQueue_;
}

void FrameCollector::UnlockFrameQueue()
{
    frameQueueMutex_.unlock();
}

bool FrameCollector::IsEnabled() const
{
    return enabled_;
}

void FrameCollector::SetEnabled(bool enable)
{
    enabled_ = enable;
}

void FrameCollector::MarkFrameEvent(const FrameEventType& type, int64_t timeNs)
{
}

void FrameCollector::ProcessFrameEvent(int32_t index, int64_t timeNs)
{
}

bool FrameCollector::ProcessUIMarkLocked(int32_t index, int64_t timeNs)
{
    return true;
}

void FrameCollector::ClearEvents()
{

}

FrameCollector::FrameCollector()
{
}

void FrameCollector::SwitchFunction(const char* key, const char* value, void* context)
{
}
} // namespace Rosen
} // namespace OHOS
