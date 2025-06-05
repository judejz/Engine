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

#include "rs_frame_rate_policy.h"

#include "modifier/rs_modifier_type.h"
#include "platform/common/rs_log.h"
#include "rs_trace.h"
#include "transaction/rs_interfaces.h"
#include "ui/rs_ui_director.h"

namespace OHOS {
namespace Rosen {
namespace {
constexpr float INCH_2_MM = 25.4f;
}

RSFrameRatePolicy* RSFrameRatePolicy::GetInstance()
{
    static RSFrameRatePolicy instance;
    return &instance;
}

RSFrameRatePolicy::~RSFrameRatePolicy()
{
}

void RSFrameRatePolicy::HgmRefreshRateModeChangeCallback(int32_t refreshRateMode)
{
    RSUIDirector::PostFrameRateTask([this, refreshRateMode]() {
        ROSEN_LOGD("HgmRefreshRateModeChangeCallback refreshRateMode: %{public}d", refreshRateMode);
        currentRefreshRateModeName_ = refreshRateMode;
    });
}

int32_t RSFrameRatePolicy::GetRefreshRateModeName() const
{
    return currentRefreshRateModeName_;
}

int32_t RSFrameRatePolicy::GetPreferredFps(const std::string& scene, float speed)
{
    std::lock_guard<std::mutex> lock(mutex_);
    if (animAttributes_.count(scene) == 0 || ppi_ == 0) {
        return 0;
    }
    float speedMM = speed / ppi_ * INCH_2_MM;
    const auto& attributes = animAttributes_[scene];
    auto iter = std::find_if(attributes.begin(), attributes.end(), [&speedMM](const auto& pair) {
        return speedMM >= pair.second.minSpeed && (speedMM < pair.second.maxSpeed ||
            pair.second.maxSpeed == -1);
    });
    if (iter != attributes.end()) {
        RS_TRACE_NAME_FMT("GetPreferredFps: scene: %s, speed: %f, rate: %d",
            scene.c_str(), speedMM, iter->second.preferredFps);
        return iter->second.preferredFps;
    }
    return 0;
}

int32_t RSFrameRatePolicy::GetExpectedFrameRate(const RSPropertyUnit unit, float velocity)
{
    switch (unit) {
        case RSPropertyUnit::PIXEL_POSITION:
            return GetPreferredFps("translate", velocity);
        case RSPropertyUnit::PIXEL_SIZE:
        case RSPropertyUnit::RATIO_SCALE:
            return GetPreferredFps("scale", velocity);
        case RSPropertyUnit::ANGLE_ROTATION:
            return GetPreferredFps("rotation", velocity);
        default:
            return 0;
    }
}
} // namespace Rosen
} // namespace OHOS