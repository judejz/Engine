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
#include "adapter/ohos_keels/capability/java/jni/storage/storage_jni.h"

#include "adapter/ohos_keels/capability/java/jni/storage/storage_proxy_impl.h"
#include "adapter/ohos_keels/entrance/java/jni/jni_environment.h"
#include "base/json/json_util.h"
#include "base/log/log.h"
#include "core/common/storage/storage_proxy.h"

namespace OHOS::Ace::Platform {
namespace {

static const char* const STORAGE_PLUGIN_CLASS_NAME = "ohos/ace/adapter/capability/storage/PersistentStorageBase";

static const JNINativeMethod METHODS[] = {
    //{ "nativeInit", "()V", reinterpret_cast<void*>(StorageJni::NativeInit) },
};

static const char* const METHOD_SET = "set";
static const char* const METHOD_GET = "get";
static const char* const METHOD_CLEAR = "clear";
static const char* const METHOD_DELETE = "delete";

static const char* const SIGNATURE_SET = "(Ljava/lang/String;Ljava/lang/String;)V";
static const char* const SIGNATURE_GET = "(Ljava/lang/String;)Ljava/lang/String;";
static const char* const SIGNATURE_CLEAR = "()V";
static const char* const SIGNATURE_DELETE = "(Ljava/lang/String;)V";

JniEnvironment::JavaGlobalRef g_jobject(nullptr, nullptr);

struct {
    jmethodID set;
    jmethodID get;
    jmethodID clear;
    jmethodID remove;
} g_pluginClass;

} // namespace

bool StorageJni::Register(std::shared_ptr<JNIEnv> env)
{
    return true;
}

void StorageJni::OnJniRegistered()
{
    StorageProxy::GetInstance()->SetDelegate(std::make_unique<StorageProxyImpl>());
}

void StorageJni::NativeInit(JNIEnv* env, jobject jobj)
{
}

// Called by C++
void StorageJni::Set(const std::string& key, const std::string& value)
{
    return;
}

std::string StorageJni::Get(const std::string& data)
{
    return "result";
}

void StorageJni::Clear()
{
}

void StorageJni::Delete(const std::string& key)
{
}

} // namespace OHOS::Ace::Platform
