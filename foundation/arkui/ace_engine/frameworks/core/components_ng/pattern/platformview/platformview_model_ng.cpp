/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#include "platformview_model_ng.h"

#include "platformview_event_hub.h"
#include "platformview_layout_property.h"
#include "platformview_pattern.h"

#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_v2/inspector/inspector_constants.h"

namespace Keels::Ace::NG {
const std::string PLATFORMVIEW_ETS_TAG = "PlatformView";
void PlatformViewModelNG::Create(const std::string& id)
{
    auto* stack = ViewStackProcessor::GetInstance();
    auto nodeId = stack->ClaimNodeId();
    ACE_LAYOUT_SCOPED_TRACE("Create[%s][self:%d]", PLATFORMVIEW_ETS_TAG.c_str(), nodeId);
    auto frameNode = FrameNode::GetOrCreateFrameNode(
        PLATFORMVIEW_ETS_TAG, nodeId, [id]() { return AceType::MakeRefPtr<PlatformViewPattern>(id); });
    stack->Push(frameNode);
}

std::unique_ptr<PlatformViewModelNG> NG::PlatformViewModelNG::instance_ = nullptr;
std::mutex NG::PlatformViewModelNG::mutex_;
NG::PlatformViewModelNG* NG::PlatformViewModelNG::GetInstance()
{
    if (!instance_) {
        std::lock_guard<std::mutex> lock(mutex_);
        if (!instance_) {
            instance_.reset(new NG::PlatformViewModelNG());
        }
    }
    return instance_.get();
} // namespace Keels::Ace::NG
}