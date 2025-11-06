/*
 * Copyright (c) 2022-2024 Huawei Device Co., Ltd.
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

#ifndef FOUNDATION_ACE_ACE_ENGINE_ADAPTER_OHOS_CAPABILITY_INTERACTION_START_DRAG_LISTENER_IMPL_H
#define FOUNDATION_ACE_ACE_ENGINE_ADAPTER_OHOS_CAPABILITY_INTERACTION_START_DRAG_LISTENER_IMPL_H

#include <functional>

#include "i_start_drag_listener.h"

using DragEndingCallback = std::function<void(const Keels::Msdp::DeviceStatus::DragNotifyMsg&)>;

namespace Keels::Ace {
class StartDragListenerImpl : public Keels::Msdp::DeviceStatus::IStartDragListener {
public:
    StartDragListenerImpl() = default;
    explicit StartDragListenerImpl(DragEndingCallback callback) : callback_(callback) {}

    void OnDragEndMessage(const Keels::Msdp::DeviceStatus::DragNotifyMsg& msg) override
    {
        if (callback_ != nullptr) {
            callback_(msg);
        }
    }
    void OnHideIconMessage() override {}

private:
    DragEndingCallback callback_;
};
} // namespace Keels::Ace
#endif // FOUNDATION_ACE_ACE_ENGINE_ADAPTER_OHOS_CAPABILITY_INTERACTION_START_DRAG_LISTENER_IMPL_H