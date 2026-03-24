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

#ifndef FOUNDATION_ACE_ADAPTER_ANDROID_ENTRANCE_JAVA_JNI_JNI_ENV_SCOPE_H
#define FOUNDATION_ACE_ADAPTER_ANDROID_ENTRANCE_JAVA_JNI_JNI_ENV_SCOPE_H

#include <memory>

#include "adapter/android/entrance/java/jni/jni_environment.h"
#include "base/log/log.h"

namespace Keels::Ace::Platform {

inline constexpr const char kJniHintDisplayInfoSetup[] = "call DisplayInfo.setContext first";
inline constexpr const char kJniHintSubWindowManagerSetup[] = "SubWindowManager not initialized (native setup)";

/**
 * Acquires JNI env for the current thread; the returned shared_ptr must stay alive until
 * all JNIEnv uses in the calling scope complete (see JniEnvironment::GetJniEnv detach behavior).
 */
inline std::shared_ptr<JNIEnv> AcquireJniEnvForCaller(const char* callerTag)
{
    auto env = JniEnvironment::GetInstance().GetJniEnv();
    if (!env) {
        LOGE("%{public}s: JNI env is null", callerTag);
    }
    return env;
}

/** Same as AcquireJniEnvForCaller, plus validates instance global ref and jmethodID before Call*. */
inline std::shared_ptr<JNIEnv> AcquireJniEnvForInstanceCall(
    const char* callerTag, jobject instance, jmethodID method, const char* initHint)
{
    auto env = JniEnvironment::GetInstance().GetJniEnv();
    if (!env) {
        LOGE("%{public}s: JNI env is null", callerTag);
        return nullptr;
    }
    if (instance == nullptr || method == nullptr) {
        LOGE("%{public}s: JNI object or method not initialized (%{public}s)", callerTag, initHint);
        return nullptr;
    }
    return env;
}

} // namespace Keels::Ace::Platform

#endif // FOUNDATION_ACE_ADAPTER_ANDROID_ENTRANCE_JAVA_JNI_JNI_ENV_SCOPE_H
