/*
 * Copyright (c) 2022 Huawei Device Co., Ltd.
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

#include "adapter/ohos_keels/capability/java/jni/editing/text_input_connection_impl.h"

#include "adapter/ohos_keels/capability/java/jni/editing/text_input_client_handler.h"
#include "base/log/event_report.h"
#include "base/log/log.h"

namespace OHOS::Ace::Platform {

constexpr uint32_t KEYBOARD_SHOW_DELAY_TIME = 50;

TextInputConnectionImpl::TextInputConnectionImpl(
    const WeakPtr<TextInputClient>& client, const RefPtr<TaskExecutor>& taskExecutor)
    : TextInputConnection(client, taskExecutor)
{}

void TextInputConnectionImpl::Show(bool isFocusViewChanged, int32_t instanceId)
{
}

void TextInputConnectionImpl::SetEditingState(
    const TextEditingValue& value, int32_t instanceId, bool needFireChangeEvent)
{
}

void TextInputConnectionImpl::Close(int32_t instanceId)
{
}

bool TextInputConnectionImpl::Attached(int32_t instanceId)
{
    // Should be called on AceUI thread.
    return TextInputClientHandler::GetInstance().ConnectionIsCurrent(instanceId, this);
}

} // namespace OHOS::Ace::Platform
