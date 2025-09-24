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

#include "adapter/android/entrance/java/jni/ace_platform_plugin_jni.h"

#include "flutter/fml/platform/android/jni_weak_ref.h"
#include "adapter/android/entrance/java/jni/jni_environment.h"
#include "adapter/android/entrance/java/jni/native_window_surface.h"
#include "base/log/event_report.h"
#include "base/log/log.h"
#include "base/utils/macros.h"
#include "base/utils/utils.h"

namespace OHOS::Ace::Platform {
using NativeWindowMap = std::unordered_map<int64_t, void*>;
using NativeTextureMap = std::unordered_map<int64_t, fml::jni::JavaObjectWeakGlobalRef>;
std::unordered_map<int, RefPtr<AceResourceRegister>> g_resRegisters;
std::unordered_map<int, NativeWindowMap> g_nativeWindowMaps;
std::unordered_map<int, NativeTextureMap> g_surfaceTextureMaps;
bool AcePlatformPluginJni::Register(const std::shared_ptr<JNIEnv>& env)
{
return true;
}

jlong AcePlatformPluginJni::InitResRegister(JNIEnv* env, jobject myObject, jobject resRegister, jint instanceId)
{
return 0;
}

RefPtr<AceResourceRegister> AcePlatformPluginJni::GetResRegister(int32_t instanceId)
{
    return g_resRegisters[instanceId];
}

void* AcePlatformPluginJni::GetNativeWindow(int32_t instanceId, int64_t textureId)
{
    auto iter = g_nativeWindowMaps.find(static_cast<int32_t>(instanceId));
    if (iter != g_nativeWindowMaps.end()) {
        auto map = iter->second;
        auto nativeWindowIter = map.find(static_cast<int64_t>(textureId));
        if (nativeWindowIter != map.end()) {
            return nativeWindowIter->second;
        }
    }
    return nullptr;
}

void AcePlatformPluginJni::RegisterSurface(
    JNIEnv* env, jobject myObject, jint instanceId, jlong textureId, jobject surface)
{
}

void AcePlatformPluginJni::UnregisterSurface(JNIEnv* env, jobject myObject, jint instanceId, jlong textureId)
{
}

void AcePlatformPluginJni::RegisterTexture(
    JNIEnv* env, jobject myObject, jint instanceId, jlong textureId, jobject surfaceTexture)
{
}

void AcePlatformPluginJni::UnregisterTexture(JNIEnv* env, jobject myObject, jint instanceId, jlong textureId)
{
    if (env == nullptr) {
        LOGW("env is null");
        return;
    }

    auto iter = g_surfaceTextureMaps.find(static_cast<int32_t>(instanceId));
    if (iter == g_surfaceTextureMaps.end()) {
        LOGW("UnregisterSurface fail, instanceId :%{public}d", instanceId);
        return;
    }

    iter->second.erase(static_cast<int64_t>(textureId));
}

jlong AcePlatformPluginJni::AttachNativeWindow(JNIEnv* env, jobject myObject, jobject surface)
{
return 0;
}

void AcePlatformPluginJni::ReleaseInstance(int32_t instanceId)
{
    g_nativeWindowMaps.erase(instanceId);
    g_resRegisters.erase(instanceId);
    g_surfaceTextureMaps.erase(instanceId);
}
} // namespace OHOS::Ace::Platform