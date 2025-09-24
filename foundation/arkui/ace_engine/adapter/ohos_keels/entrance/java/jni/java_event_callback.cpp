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

#include "adapter/ohos_keels/entrance/java/jni/java_event_callback.h"

#include "base/log/log.h"

namespace OHOS::Ace::Platform {

JavaEventCallback::JavaEventCallback(jobject object)
    : env_(JniEnvironment::GetInstance().GetJniEnv()),
      object_(JniEnvironment::MakeJavaGlobalRef(JniEnvironment::GetInstance().GetJniEnv(), object))
{}

bool JavaEventCallback::Initialize()
{
    return true;
}

bool JavaEventCallback::OnEvent(
    int32_t pageId, const std::string& eventId, const std::string& param, std::string& result) const
{
    return true;
}

void JavaEventCallback::OnFinish() const
{
}

void JavaEventCallback::OnStatusBarBgColorChanged(uint32_t color)
{
}

} // namespace OHOS::Ace::Platform
