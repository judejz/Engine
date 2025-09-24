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

#include "adapter/ohos_keels/capability/java/jni/editing/text_input_jni.h"

#include <unordered_map>

#include "adapter/ohos_keels/capability/java/jni/editing/text_input_client_handler.h"
#include "adapter/ohos_keels/capability/java/jni/editing/text_input_plugin.h"
#include "adapter/ohos_keels/entrance/java/jni/jni_environment.h"
#include "base/json/json_util.h"
#include "base/log/log.h"
#include "core/common/ime/text_input_proxy.h"

namespace OHOS::Ace::Platform {
namespace {

static const char* const TEXT_INPUT_PLUGIN_CLASS_NAME = "ohos/ace/adapter/capability/editing/TextInputPluginBase";

static const JNINativeMethod METHODS[] = {
    
};

static const char* const METHOD_SET_CLIENT = "setTextInputClient";
static const char* const METHOD_CLEAR_CLIENT = "clearTextInputClient";
static const char* const METHOD_SET_EDITING_STATE = "setTextInputEditingState";
static const char* const METHOD_SHOW = "showTextInput";
static const char* const METHOD_HIDE = "hideTextInput";

static const char* const SIGNATURE_SET_CLIENT = "(ILjava/lang/String;)V";
static const char* const SIGNATURE_CLEAR_CLIENT = "()V";
static const char* const SIGNATURE_SET_EDITING_STATE = "(Ljava/lang/String;)V";
static const char* const SIGNATURE_SHOW = "(Z)V";
static const char* const SIGNATURE_HIDE = "()V";

std::unordered_map<jint, JniEnvironment::JavaGlobalRef> g_jobjects;

struct {
    jmethodID setClient;
    jmethodID clearClient;
    jmethodID setEditingState;
    jmethodID showTextInput;
    jmethodID hideTextInput;
} g_pluginClass;

} // namespace

bool TextInputJni::needFireChangeEvent_ = true;

bool TextInputJni::Register(std::shared_ptr<JNIEnv> env)
{
    return true;
}

void TextInputJni::OnJniRegistered()
{
    TextInputProxy::GetInstance().SetDelegate(std::make_unique<TextInputPlugin>());
}

void TextInputJni::NativeInit(JNIEnv* env, jobject jobj, jint instanceId)
{
}

// Java -> C++
void TextInputJni::UpdateEditingState(JNIEnv* env, jclass clazz, jint clientId, jstring editingState)
{
}

void TextInputJni::PerformAction(JNIEnv* env, jclass clazz, jint clientId, jint actionValue)
{
}

void TextInputJni::UpdateInputFilterErrorText(JNIEnv* env, jclass clazz, jint clientId, jstring errorText)
{
}

void TextInputJni::NotifyKeyboardClosedByUser(JNIEnv* env, jclass clazz, jint clientId)
{
}

bool TextInputJni::ShowTextInput(bool isFocusViewChanged, int32_t instanceId)
{
    return true;
}

bool TextInputJni::SetClient(const int32_t clientId, const TextInputConfiguration& config, int32_t instanceId)
{
    return true;
}

bool TextInputJni::HideTextInput(int32_t instanceId)
{
    return true;
}

bool TextInputJni::SetEditingState(const TextEditingValue& state, int32_t instanceId, bool needFireChangeEvent)
{
    return true;
}

bool TextInputJni::ClearClient(int32_t instanceId)
{
    return true;
}

void TextInputJni::ReleaseInstance(int32_t instanceId)
{
    g_jobjects.erase(instanceId);
}

} // namespace OHOS::Ace::Platform
