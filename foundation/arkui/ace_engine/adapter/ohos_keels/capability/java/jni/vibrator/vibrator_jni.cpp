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
#include "adapter/ohos_keels/capability/java/jni/vibrator/vibrator_jni.h"

#include "adapter/ohos_keels/capability/java/jni/vibrator/vibrator_proxy_impl.h"
#include "adapter/ohos_keels/entrance/java/jni/jni_environment.h"
#include "base/json/json_util.h"
#include "base/log/log.h"
#include "core/common/vibrator/vibrator_proxy.h"

namespace OHOS::Ace::Platform {
namespace {

static const char* const VIBRATOR_PLUGIN_CLASS_NAME = "ohos/ace/adapter/capability/vibrator/VibratorPluginBase";

static const JNINativeMethod METHODS[] = {
    //{ "nativeInit", "()V", reinterpret_cast<void*>(VibratorJni::NativeInit) },
};

static const char* const METHOD_VIBRATE = "vibrate";

static const char* const SIGNATURE_VIBRATE = "(I)V";

static const char* const SPECIFIED_VIBRATE = "(Ljava/lang/String;)V";

JniEnvironment::JavaGlobalRef g_jobject(nullptr, nullptr);

struct {
    jmethodID vibrate;
    jmethodID specifiedVibrate;
} g_pluginClass;

} // namespace

bool VibratorJni::Register(std::shared_ptr<JNIEnv> env)
{
    return true;
}

void VibratorJni::OnJniRegistered()
{
    VibratorProxy::GetInstance().SetDelegate(std::make_unique<VibratorProxyImpl>());
}

void VibratorJni::NativeInit(JNIEnv* env, jobject jobj)
{
}

// Called by C++
void VibratorJni::Vibrate(int32_t duration)
{
}

// Called by C++
void VibratorJni::Vibrate(const std::string& effectId)
{
}

} // namespace OHOS::Ace::Platform
