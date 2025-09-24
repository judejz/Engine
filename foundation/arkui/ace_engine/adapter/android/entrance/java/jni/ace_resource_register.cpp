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

#include "adapter/android/entrance/java/jni/ace_resource_register.h"

#include <cstdint>
#include <functional>
#include <sstream>

#include "base/log/log.h"
#include "base/utils/utils.h"
#include "core/common/container_scope.h"
#include "core/pipeline/pipeline_base.h"

namespace OHOS::Ace::Platform {

AceResourceRegister::AceResourceRegister(jobject object, int32_t instanceId)
    : object_(JniEnvironment::MakeJavaGlobalRef(JniEnvironment::GetInstance().GetJniEnv(), object)),
      instanceId_(instanceId)
{}

bool AceResourceRegister::Initialize(JNIEnv* env)
{
return true;
}

void AceResourceRegister::OnCallEvent(JNIEnv* env, jclass clazz, jlong resRegisterPtr, jstring id, jstring param)
{
}

bool AceResourceRegister::OnMethodCall(const std::string& method, const std::string& param, std::string& result)
{
return true;
}

int64_t AceResourceRegister::CreateResource(const std::string& resourceType, const std::string& param)
{
return 0;
}

bool AceResourceRegister::ReleaseResource(const std::string& resourceHash)
{
return true;
}

bool AceResourceRegister::IsRunOnPlatfromThread()
{
    auto context = GetPipelineContext().Upgrade();
    if (!context) {
        return false;
    }
    auto taskExecutor = SingleTaskExecutor::Make(context->GetTaskExecutor(), TaskExecutor::TaskType::PLATFORM);
    return taskExecutor.IsRunOnCurrentThread();
}

} // namespace OHOS::Ace::Platform
