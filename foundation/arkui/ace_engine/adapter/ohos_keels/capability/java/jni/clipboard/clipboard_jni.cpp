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

#include "adapter/ohos_keels/capability/java/jni/clipboard/clipboard_jni.h"

#include "adapter/ohos_keels/capability/java/jni/clipboard/clipboard_proxy_impl.h"
#include "adapter/ohos_keels/entrance/java/jni/jni_environment.h"
#include "base/json/json_util.h"
#include "base/log/log.h"
#include "base/utils/utils.h"
#include "core/common/clipboard/clipboard_proxy.h"

namespace OHOS::Ace::Platform {

namespace {

static const char CLIPBOARD_PLUGIN_CLASS_NAME[] = "ohos/ace/adapter/capability/clipboard/ClipboardPluginBase";

static const JNINativeMethod METHODS[] = {
    { },
};

static const char METHOD_SET_DATA[] = "setData";
static const char METHOD_GET_DATA[] = "getData";
static const char METHOD_HAS_DATA[] = "hasData";
static const char METHOD_CLEAR[] = "clear";

static const char SIGNATURE_SET_DATA[] = "(Ljava/lang/String;)V";
static const char SIGNATURE_GET_DATA[] = "()Ljava/lang/String;";
static const char SIGNATURE_HAS_DATA[] = "()Z";
static const char SIGNATURE_CLEAR[] = "()V";

JniEnvironment::JavaGlobalRef g_clipboardObj(nullptr, nullptr);

struct {
    jmethodID setData;
    jmethodID getData;
    jmethodID hasData;
    jmethodID clear;
} g_pluginMethods;

} // namespace

bool ClipboardJni::Register(std::shared_ptr<JNIEnv> env)
{
    return true;
}

void ClipboardJni::OnJniRegistered()
{
    ClipboardProxy::GetInstance()->SetDelegate(std::make_unique<ClipboardProxyImpl>());
}

void ClipboardJni::NativeInit(JNIEnv* env, jobject object)
{

}

bool ClipboardJni::SetData(const std::string& data)
{

    return true;
}

bool ClipboardJni::GetData(
    const std::function<void(const std::string&)>& callback, const WeakPtr<TaskExecutor>& taskExecutor)
{

    return true;
}

bool ClipboardJni::HasData(const std::function<void(const bool)>& callback, const WeakPtr<TaskExecutor>& taskExecutor)
{

    return true;
}

bool ClipboardJni::Clear()
{

    return true;
}

} // namespace OHOS::Ace::Platform
