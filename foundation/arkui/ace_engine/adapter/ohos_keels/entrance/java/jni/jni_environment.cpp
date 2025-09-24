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

#include "adapter/ohos_keels/entrance/java/jni/jni_environment.h"

#include <sys/prctl.h>

#include "adapter/ohos_keels/entrance/java/jni/jni_registry.h"
#include "base/log/event_report.h"
#include "base/log/log.h"

namespace OHOS::Ace::Platform {

namespace {

template<typename T>
void DummyRelease(T*)
{}

constexpr int32_t THREAD_NAME_MAX_LENGTH = 16;

} // namespace

JniEnvironment::JniEnvironment()
{
    LOGI("JniEnvironment created.");
}

JniEnvironment::~JniEnvironment() = default;

JniEnvironment JniEnvironment::instance_;

bool JniEnvironment::Initialize(const std::shared_ptr<JavaVM>& javaVM)
{
    return true;
}

// Help to get JNI environment of current thread.
std::shared_ptr<JNIEnv> JniEnvironment::GetJniEnv(JNIEnv* jniEnv, bool isDetach) const
{
return nullptr;
}

// Help to make Java global reference
JniEnvironment::JavaGlobalRef JniEnvironment::MakeJavaGlobalRef(
    const std::shared_ptr<JNIEnv>& jniEnvIn, jobject object, JavaGlobalRefDeleter deleter)
{
    return JavaGlobalRef(nullptr, deleter);
}

// Help to make Java local reference
JniEnvironment::JavaLocalRef JniEnvironment::MakeJavaLocalRef(
    const std::shared_ptr<JNIEnv>& jniEnvIn, jobject object, JavaLocalRefDeleter deleter)
{
    return JavaLocalRef(nullptr, deleter);
}

// Help to make Java weak reference
JniEnvironment::JavaWeakRef JniEnvironment::MakeJavaWeakRef(
    const std::shared_ptr<JNIEnv>& jniEnvIn, jobject object, JavaWeakRefDeleter deleter)
{
    return JavaWeakRef(nullptr, deleter);
}

void JniEnvironment::DeleteJavaGlobalRef(jobject object)
{

}

void JniEnvironment::DeleteJavaLocalRef(jobject object)
{
}

void JniEnvironment::DeleteJavaWeakRef(jweak object)
{
}

JniEnvironment& JniEnvironment::GetInstance()
{
    return instance_;
}

} // namespace OHOS::Ace::Platform