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

#include "stage_activity_delegate_jni.h"

#include "ability_context_adapter.h"
#include "app_main.h"
#include "window_view_adapter.h"

#include "adapter/ohos_keels/entrance/java/jni/jni_environment.h"
#include "base/utils/utils.h"

namespace OHOS {
namespace AbilityRuntime {
namespace Platform {
bool StageActivityDelegateJni::Register(const std::shared_ptr<JNIEnv>& env)
{
    return true;
}

void StageActivityDelegateJni::AttachStageActivity(JNIEnv* env, jclass myclass, jstring jinstanceName, jobject object)
{
}

void StageActivityDelegateJni::DispatchOnCreate(JNIEnv* env, jclass myclass, jstring str, jstring params)
{
}

void StageActivityDelegateJni::DispatchOnDestroy(JNIEnv* env, jclass myclass, jstring str)
{

}

void StageActivityDelegateJni::DispatchOnForeground(JNIEnv* env, jclass myclass, jstring str)
{

}

void StageActivityDelegateJni::DispatchOnBackground(JNIEnv* env, jclass myclass, jstring str)
{

}

void StageActivityDelegateJni::DispatchOnNewWant(JNIEnv* env, jclass myclass, jstring str)
{

}

void StageActivityDelegateJni::SetWindowView(JNIEnv* env, jclass myclass, jstring str, jobject jwindowView)
{

}

void StageActivityDelegateJni::CreateAbilityDelegator(
    JNIEnv* env, jclass myclass, jstring jbundleName, jstring jmoduleName, jstring jtestName, jstring jtimeout)
{

}

void StageActivityDelegateJni::DispatchOnAbilityResult(
    JNIEnv* env, jclass myclass, jstring str, jint requestCode, jint resultCode, jstring resultWantParams)
{

}
} // namespace Platform
} // namespace AbilityRuntime
} // namespace OHOS