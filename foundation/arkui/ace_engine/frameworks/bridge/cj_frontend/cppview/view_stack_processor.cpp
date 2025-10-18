/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include "bridge/cj_frontend/cppview/view_stack_processor.h"

#include "base/geometry/dimension.h"
#include "bridge/common/utils/utils.h"
#include "core/components_ng/base/view_stack_model_ng.h"

namespace Keels::Ace {

std::unique_ptr<ViewStackModel> ViewStackModel::instance_ = nullptr;
std::mutex ViewStackModel::mutex_;

ViewStackModel* ViewStackModel::GetInstance()
{
    if (!instance_) {
        std::lock_guard<std::mutex> lock(mutex_);
        if (!instance_) {
#ifdef NG_BUILD
            instance_.reset(new NG::ViewStackModelNG());
#else
            if (Container::IsCurrentUseNewPipeline()) {
                instance_.reset(new NG::ViewStackModelNG());
            } else {
                instance_.reset(new Framework::ViewStackModelImpl());
            }
#endif
        }
    }
    return instance_.get();
}

} // namespace Keels::Ace

namespace Keels::Ace::Framework {
void CJViewStackProcessor::StartGetAccessRecordingFor(int32_t elmtId)
{
    return ViewStackModel::GetInstance()->StartGetAccessRecordingFor(elmtId);
}

int32_t CJViewStackProcessor::GetElmtIdToAccountFor()
{
    return ViewStackModel::GetInstance()->GetElmtIdToAccountFor();
}

void CJViewStackProcessor::StopGetAccessRecording()
{
    return ViewStackModel::GetInstance()->StopGetAccessRecording();
}

void CJViewStackProcessor::ImplicitPopBeforeContinue()
{
    ViewStackModel::GetInstance()->ImplicitPopBeforeContinue();
}

} // namespace Keels::Ace::Framework
