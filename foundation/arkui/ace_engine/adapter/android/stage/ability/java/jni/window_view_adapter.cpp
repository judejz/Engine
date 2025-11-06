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

#include "window_view_adapter.h"

#include "jni_environment.h"

#include "base/log/log.h"

namespace Keels {
namespace AbilityRuntime {
namespace Platform {
jint printIdentityHashCode(JNIEnv* env, jobject obj) {
    jclass systemClass = env->FindClass("java/lang/System");
    if (systemClass == NULL) {
        LOGE("printIdentityHashCode: Cannot find System class");
        return 0;
    }

    jmethodID identityHashCodeMethod = env->GetStaticMethodID(systemClass, "identityHashCode", "(Ljava/lang/Object;)I");
    if (identityHashCodeMethod == NULL) {
        LOGE("printIdentityHashCode: Cannot find identityHashCode method");
        return 0;
    }

    jint hash = env->CallStaticIntMethod(systemClass, identityHashCodeMethod, obj);

    return hash;
}

std::shared_ptr<WindowViewAdapter> WindowViewAdapter::instance_ = nullptr;
std::mutex WindowViewAdapter::mutex_;
WindowViewAdapter::WindowViewAdapter() {}

WindowViewAdapter::~WindowViewAdapter() {}

std::shared_ptr<WindowViewAdapter> WindowViewAdapter::GetInstance()
{
    if (instance_ == nullptr) {
        std::lock_guard<std::mutex> lock(mutex_);
        if (instance_ == nullptr) {
            instance_ = std::make_shared<WindowViewAdapter>();
        }
    }

    return instance_;
}

void WindowViewAdapter::AddWindowView(const std::string& instanceName, jobject windowView)
{
    auto env = Ace::Platform::JniEnvironment::GetInstance().GetJniEnv();
    if (env == nullptr) {
        LOGE("env is nullptr");
        return;
    }
    LOGI("WindowViewAdapter::AddWindowView instanceName: %{public}s windowView %{public}x",
        instanceName.c_str(), printIdentityHashCode(env.get(), windowView));
    auto result = jobjects_.emplace(instanceName, Ace::Platform::JniEnvironment::MakeJavaGlobalRef(env, windowView));
    if (!result.second) {
        LOGE("WindowViewAdapter::AddWindowView instanceName: %{public}s already exists, not replaced, bug !!!", instanceName.c_str());
    }
}

jobject WindowViewAdapter::GetWindowView(const std::string& instanceName)
{
    auto finder = jobjects_.find(instanceName);
    if (finder != jobjects_.end()) {
        auto env = Ace::Platform::JniEnvironment::GetInstance().GetJniEnv();
        LOGI("WindowViewAdapter::GetWindowView instancename: %{public}s windowView %{public}x",
            instanceName.c_str(), printIdentityHashCode(env.get(), finder->second.get()));
        return finder->second.get();
    }
    LOGI("WindowViewAdapter::GetWindowView instancename: %{public}s not found", instanceName.c_str());
    return nullptr;
}

std::shared_ptr<JNIEnv> WindowViewAdapter::GetJniEnv()
{
    return Ace::Platform::JniEnvironment::GetInstance().GetJniEnv();
}

void WindowViewAdapter::RemoveWindowView(const std::string& instanceName)
{
    auto env = Ace::Platform::JniEnvironment::GetInstance().GetJniEnv();
    auto finder = jobjects_.find(instanceName);
    if (finder != jobjects_.end()) {
        LOGI("WindowViewAdapter::RemoveWindowView instancename: %{public}s windowView %{public}x",
            instanceName.c_str(), printIdentityHashCode(env.get(), finder->second.get()));
        // TODO: delete java global reference
        // Ace::Platform::JniEnvironment::DeleteJavaGlobalRef(finder->second.get());
        jobjects_.erase(finder);
    }
    LOGI("WindowViewAdapter::RemoveWindowView instancename: %{public}s not found", instanceName.c_str());
}

std::string WindowViewAdapter::GetWindowName(void* windowView)
{
    auto env = Ace::Platform::JniEnvironment::GetInstance().GetJniEnv();
    if (windowView != nullptr) {
        auto iterator = jobjects_.begin();
        while (iterator != jobjects_.end()) {
            if (iterator->second.get() == windowView) {
                LOGI("WindowViewAdapter::GetWindowName windowView %{public}x name %{public}s",
                    printIdentityHashCode(env.get(), reinterpret_cast<jobject>(windowView)), iterator->first.c_str());
                return iterator->first;
            }
            iterator++;
        }
        LOGI("WindowViewAdapter::GetWindowName windowView %{public}p", windowView);
    } else {
        LOGI("WindowViewAdapter::GetWindowName windowView null");
    }
    return std::string("");
}
} // namespace Platform
} // namespace AbilityRuntime
} // namespace Keels