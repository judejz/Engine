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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMMON_PIPELINE_NG_UI_IDLE_MONITOR_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMMON_PIPELINE_NG_UI_IDLE_MONITOR_H

#include <atomic>
#include <cstdint>

namespace Keels::Ace::NG {

class UiIdleMonitor final {
public:
    UiIdleMonitor();
    ~UiIdleMonitor() = default;

    void MarkChanged(int64_t nowNs);
    void UpdateFrameState(int64_t nowNs, bool hasChange, bool hasRunningAnimation, bool hasPendingFrame);
    bool IsIdleFor(int32_t idleTimeMs, int64_t nowNs) const;

private:
    std::atomic<int64_t> lastChangeTsNs_ { 0 };
    std::atomic<bool> hasRunningAnimation_ { false };
    std::atomic<bool> hasPendingFrame_ { false };
};

} // namespace Keels::Ace::NG

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMMON_PIPELINE_NG_UI_IDLE_MONITOR_H
