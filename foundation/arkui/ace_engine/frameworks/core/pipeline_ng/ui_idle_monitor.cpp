/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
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

#include "core/pipeline_ng/ui_idle_monitor.h"

namespace Keels::Ace::NG {

UiIdleMonitor::UiIdleMonitor()
{
    lastChangeTsNs_.store(0, std::memory_order_relaxed);
}

void UiIdleMonitor::MarkChanged(int64_t nowNs)
{
    lastChangeTsNs_.store(nowNs, std::memory_order_relaxed);
    hasPendingFrame_.store(true, std::memory_order_relaxed);
}

void UiIdleMonitor::UpdateFrameState(int64_t nowNs, bool hasChange, bool hasRunningAnimation, bool hasPendingFrame)
{
    if (hasChange) {
        lastChangeTsNs_.store(nowNs, std::memory_order_relaxed);
    }
    hasRunningAnimation_.store(hasRunningAnimation, std::memory_order_relaxed);
    hasPendingFrame_.store(hasPendingFrame, std::memory_order_relaxed);
}

bool UiIdleMonitor::IsIdleFor(int32_t idleTimeMs, int64_t nowNs) const
{
    if (hasRunningAnimation_.load(std::memory_order_relaxed) || hasPendingFrame_.load(std::memory_order_relaxed)) {
        return false;
    }
    if (idleTimeMs <= 0) {
        return true;
    }
    const int64_t lastChangeTs = lastChangeTsNs_.load(std::memory_order_relaxed);
    if (lastChangeTs <= 0) {
        return false;
    }
    constexpr int64_t NS_PER_MS = 1000000;
    return nowNs - lastChangeTs >= static_cast<int64_t>(idleTimeMs) * NS_PER_MS;
}

} // namespace Keels::Ace::NG
