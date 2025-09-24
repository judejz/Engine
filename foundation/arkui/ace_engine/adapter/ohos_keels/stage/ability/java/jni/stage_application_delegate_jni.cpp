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

#include "stage_application_delegate_jni.h"

#include "ability_context_adapter.h"
#include "app_main.h"
#include "application_context_adapter.h"
#include "foundation/arkui/ace_engine/adapter/ohos_keels/entrance/java/jni/apk_asset_provider.h"
#include "stage_application_info_adapter.h"
#include "stage_asset_provider.h"

#include "adapter/ohos_keels/entrance/java/jni/jni_environment.h"
#include "base/log/log.h"
#include "base/utils/utils.h"

namespace OHOS {
namespace AbilityRuntime {
namespace Platform {
bool StageApplicationDelegateJni::Register(const std::shared_ptr<JNIEnv>& env)
{
    return true;
}

void StageApplicationDelegateJni::SetNativeAssetManager(JNIEnv* env, jclass myclass, jobject assetManager)
{
}

void StageApplicationDelegateJni::SetHapPath(JNIEnv* env, jclass myclass, jstring str)
{
}

void StageApplicationDelegateJni::SetPackageName(JNIEnv* env, jclass myclass, jstring packageName)
{
}

void StageApplicationDelegateJni::SetAssetsFileRelativePath(JNIEnv* env, jclass myclass, jstring str)
{
}

void StageApplicationDelegateJni::LaunchApplication(JNIEnv* env, jclass clazz, jboolean isCopyNativeLibs)
{
}

void StageApplicationDelegateJni::SetCacheDir(JNIEnv* env, jclass myclass, jstring str)
{
}

void StageApplicationDelegateJni::SetFileDir(JNIEnv* env, jclass myclass, jstring str)
{
}

void StageApplicationDelegateJni::SetAppLibDir(JNIEnv* env, jclass myclass, jstring str)
{
}

void StageApplicationDelegateJni::SetResourcesFilePrefixPath(JNIEnv* env, jclass myclass, jstring str)
{
}

void StageApplicationDelegateJni::SetPidAndUid(JNIEnv* env, jclass myclass, jint pid, jint uid)
{
    AppMain::GetInstance()->SetPidAndUid(pid, uid);
}

void StageApplicationDelegateJni::InitConfiguration(JNIEnv* env, jclass myclass, jstring data)
{
}

void StageApplicationDelegateJni::OnConfigurationChanged(JNIEnv* env, jclass myclass, jstring data)
{
}

void StageApplicationDelegateJni::SetLocale(
    JNIEnv* env, jclass myclass, jstring jlanguage, jstring jcountry, jstring jscript)
{
}

void StageApplicationDelegateJni::AttachStageApplicationDelegate(JNIEnv* env, jclass myclass, jobject object)
{
    LOGI("Attach Stage Application.");
    if (env == nullptr) {
        LOGE("JNI JniStageApplicationDelegate: null java env");
        return;
    }
    ApplicationContextAdapter::GetInstance()->SetStageApplicationDelegate(object);
}
} // namespace Platform
} // namespace AbilityRuntime
} // namespace OHOS