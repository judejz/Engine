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
#include "adapter/ohos_keels/capability/java/jni/environment/environment_jni.h"

#include "adapter/ohos_keels/capability/java/jni/environment/environment_proxy_impl.h"
#include "adapter/ohos_keels/entrance/java/jni/jni_environment.h"
#include "base/json/json_util.h"
#include "base/log/log.h"
#include "core/common/environment/environment_proxy.h"

namespace OHOS::Ace::Platform {
namespace {

static const char* const ENVIRONMENT_PLUGIN_CLASS_NAME = "ohos/ace/adapter/capability/environment/EnvironmentBase";

static const JNINativeMethod METHODS[] = {};

static const char* const METHOD_GET_ACCESSIBILITY_ENABLED = "getAccessibilityEnabled";

static const char* const SIGNATURE_GET_ACCESSIBILITY_ENABLED = "()Ljava/lang/String;";

// JniEnvironment is used in JVM, and EnvironmentJni is for plugin. Make sure use the correct name.
JniEnvironment::JavaGlobalRef g_jobject(nullptr, nullptr);

struct {
    jmethodID getAccessibilityEnabled;
} g_pluginClass;

} // namespace

bool EnvironmentJni::Register(std::shared_ptr<JNIEnv> env)
{
    return true;
}

void EnvironmentJni::OnJniRegistered()
{
    EnvironmentProxy::GetInstance()->SetDelegate(std::make_unique<EnvironmentProxyImpl>());
}

void EnvironmentJni::NativeInit(JNIEnv* env, jobject jobj)
{

}

// Called by C++
std::string EnvironmentJni::GetAccessibilityEnabled()
{
    return "result";
}

} // namespace OHOS::Ace::Platform
