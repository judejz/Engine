/*
 * Copyright (c) 2023-2024 Huawei Device Co., Ltd.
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

#include "display_info_jni.h"
#include "base/log/log.h"
#include "base/utils/utils.h"
#include "adapter/ohos_keels/entrance/java/jni/jni_environment.h"

namespace OHOS::Ace::Platform {

DisplayInfoStruct DisplayInfoJni::displayInfoStruct_;

bool DisplayInfoJni::Register(const std::shared_ptr<JNIEnv>& env)
{
    return true;
}

void DisplayInfoJni::SetupDisplayInfo(JNIEnv* env, jobject obj)
{
}

int DisplayInfoJni::getDisplayId()
{
    return 0;
}

int32_t DisplayInfoJni::getDisplayWidth()
{
return 0;
}

int32_t DisplayInfoJni::getDisplayHeight()
{
return 0;
}

int DisplayInfoJni::getOrentation()
{
return 0;
}

float DisplayInfoJni::getRefreshRate()
{
return 0.0f;
}

float DisplayInfoJni::getDensityPixels()
{
return 0.0f;
}

int DisplayInfoJni::getDensityDpi()
{
return 0;
}

float DisplayInfoJni::getScaledDensity()
{
return 0.0f;
}
} // namespace OHOS::Ace::Platform
