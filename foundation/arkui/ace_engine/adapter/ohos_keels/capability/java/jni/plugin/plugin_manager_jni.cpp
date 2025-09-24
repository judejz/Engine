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

#include "adapter/ohos_keels/capability/java/jni/plugin/plugin_manager_jni.h"

#include "adapter/ohos_keels/entrance/java/jni/jni_environment.h"
#include "base/log/log.h"
#include "base/utils/utils.h"

namespace OHOS::Ace::Platform {
namespace {

const char PLUGIN_MANAGER_PLUGIN_CLASS_NAME[] = "ohos/ace/adapter/capability/plugin/PluginManager";

const JNINativeMethod METHODS[] = {
};

const char METHOD_INIT_PLUGIN[] = "initPlugin";
const char METHOD_REGISTER_PLUGIN[] = "registerPlugin";

const char SIGNATURE_INIT_PLUGIN[] = "(Ljava/lang/String;)V";
const char SIGNATURE_REGISTER_PLUGIN[] = "(JLjava/lang/String;)V";

JniEnvironment::JavaGlobalRef g_jobject(nullptr, nullptr);

struct {
    jmethodID initPlugin;
    jmethodID registerPlugin;
} g_pluginClass;

} // namespace

bool PluginManagerJni::Register(std::shared_ptr<JNIEnv> env)
{
    return true;
}

void PluginManagerJni::NativeInit(JNIEnv* env, jobject jobj)
{
}

void PluginManagerJni::NativeRegister(JNIEnv* env, jobject jobj, jlong jPluginRegisterFunc, jstring jPluginPackageName)
{
}

void PluginManagerJni::RegisterPlugin(RegisterCallback pluginFunc, const std::string& pluginPackageName)
{
}

void PluginManagerJni::InitPlugin(const std::string& packageName)
{
}

} // namespace OHOS::Ace::Platform
