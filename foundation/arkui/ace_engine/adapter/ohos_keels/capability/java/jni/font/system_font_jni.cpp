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
#include "adapter/ohos_keels/capability/java/jni/font/system_font_jni.h"

#include "adapter/ohos_keels/capability/java/jni/font/font_platform_proxy_impl.h"
#include "adapter/ohos_keels/entrance/java/jni/jni_environment.h"
#include "base/log/log.h"
#ifdef USE_PLATFORM_FONT
#include "core/common/font/font_platform_proxy.h"
#endif

namespace OHOS::Ace::Platform {
namespace {

static const char* const SYSTEM_FONT_MANAGER_PLUGIN_CLASS_NAME = "ohos/ace/adapter/capability/font/SystemFontManager";

static const char* const METHOD_GET_SYSTEM_FONT_INFO_LIST = "getSystemFontInfoList";
static const char* const SIGNATURE_GET_SYSTEM_FONT_INFO_LIST = "()[Lohos/ace/adapter/capability/font/SystemFontInfo;";

static const JNINativeMethod METHODS[] = {

};

static const char* const SYSTEM_FONT_INFO_PLUGIN_CLASS_NAME = "ohos/ace/adapter/capability/font/SystemFontInfo";

static const char* const METHOD_SYSTEM_FONT_INFO_GET_NAME = "getName";
static const char* const SIGNATURE_SYSTEM_FONT_INFO_GET_NAME = "()Ljava/lang/String;";
static const char* const METHOD_SYSTEM_FONT_INFO_GET_PATH = "getPath";
static const char* const SIGNATURE_SYSTEM_FONT_INFO_GET_PATH = "()Ljava/lang/String;";
static const char* const METHOD_SYSTEM_FONT_INFO_GET_WEIGHT = "getWeight";
static const char* const SIGNATURE_SYSTEM_FONT_INFO_GET_WEIGHT = "()I";
static const char* const METHOD_SYSTEM_FONT_INFO_IS_ITALIC = "isItalic";
static const char* const SIGNATURE_SYSTEM_FONT_INFO_IS_ITALIC = "()Z";

JniEnvironment::JavaGlobalRef g_jobject(nullptr, nullptr);

struct {
    jmethodID getSystemFontInfoList;
    jmethodID getName;
    jmethodID getPath;
    jmethodID getWeight;
    jmethodID isItalic;
} g_pluginClass;

} // namespace

bool SystemFontJni::Register(std::shared_ptr<JNIEnv> env)
{
    return true;
}

void SystemFontJni::OnJniRegistered()
{
#ifdef USE_PLATFORM_FONT
    FontPlatformProxy::GetInstance().SetDelegate(std::make_unique<FontPlatformProxyImpl>());
#endif
}

void SystemFontJni::NativeInit(JNIEnv* env, jobject jobj)
{
}

void SystemFontJni::InitFontInfo(JNIEnv* env)
{
}

void SystemFontJni::ConvertFontInfo(jobjectArray jObjArray, std::vector<FontInfoAndroid>& fontInfos)
{
}

// Called by C++
void SystemFontJni::GetSystemFontInfo(std::vector<FontInfoAndroid>& fontInfos)
{
}
} // namespace OHOS::Ace::Platform