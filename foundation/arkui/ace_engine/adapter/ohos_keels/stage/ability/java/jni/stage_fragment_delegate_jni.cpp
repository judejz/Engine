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

#include "stage_fragment_delegate_jni.h"

#include "ability_context_adapter.h"
#include "app_main.h"
#include "window_view_adapter.h"

#include "adapter/ohos_keels/entrance/java/jni/jni_environment.h"
#include "base/utils/utils.h"

namespace OHOS {
namespace AbilityRuntime {
namespace Platform {
bool StageFragmentDelegateJni::Register(const std::shared_ptr<JNIEnv>& env)
{
    return true;
}

void StageFragmentDelegateJni::AttachFragment(JNIEnv* env, jclass myclass, jstring jinstanceName, jobject object)
{
}

void StageFragmentDelegateJni::SetWindowView(JNIEnv* env, jclass myclass, jstring str, jobject jwindowView)
{
}

void StageFragmentDelegateJni::DispatchOnCreate(JNIEnv* env, jclass myclass, jstring str, jstring params)
{
}

void StageFragmentDelegateJni::DispatchOnForeground(JNIEnv* env, jclass myclass, jstring str)
{
}

void StageFragmentDelegateJni::DispatchOnBackground(JNIEnv* env, jclass myclass, jstring str)
{
}

void StageFragmentDelegateJni::DispatchOnDestroy(JNIEnv* env, jclass myclass, jstring str)
{
}
} // namespace Platform
} // namespace AbilityRuntime
} // namespace OHOS