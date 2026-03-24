/*
 * Copyright (c) 2023-2024 Huawei Device Co., Ltd.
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

#include "display_info_jni.h"
#include "adapter/android/entrance/java/jni/jni_environment.h"
#include "base/log/log.h"
#include "base/utils/utils.h"
namespace Keels::Ace::Platform {

DisplayInfoStruct DisplayInfoJni::displayInfoStruct_;

bool DisplayInfoJni::Register(const std::shared_ptr<JNIEnv>& env)
{
    static const JNINativeMethod methods[] = { {
        .name = "nativeSetupDisplayInfo",
        .signature = "()V",
        .fnPtr = reinterpret_cast<void*>(&SetupDisplayInfo),
    } };

    if (!env) {
        LOGE("JNI Window: null java env");
        return false;
    }

    const jclass clazz = env->FindClass("ohos/ace/adapter/DisplayInfo");
    if (clazz == nullptr) {
        LOGE("JNI: can't find java class Window");
        return false;
    }
    bool ret = env->RegisterNatives(clazz, methods, ArraySize(methods)) == 0;
    env->DeleteLocalRef(clazz);
    return ret;
}

void DisplayInfoJni::SetupDisplayInfo(JNIEnv* env, jobject obj)
{
    LOGI("DisplayInfoJni::SetupDisplayInfo called");

    jclass clazz = env->GetObjectClass(obj);
    displayInfoStruct_.object = env->NewGlobalRef(obj);
    displayInfoStruct_.clazz = (jclass)env->NewGlobalRef(clazz);
    displayInfoStruct_.getDisplayIdMethod = env->GetMethodID(clazz, "getDisplayId", "()I");
    displayInfoStruct_.getOrentationMethod = env->GetMethodID(clazz, "getOrentation", "()I");
    displayInfoStruct_.getWidthMethod = env->GetMethodID(clazz, "getWidth", "()I");
    displayInfoStruct_.getHeightMethod = env->GetMethodID(clazz, "getHeight", "()I");
    displayInfoStruct_.getRefreshRateMethod = env->GetMethodID(clazz, "getRefreshRate", "()F");
    displayInfoStruct_.getDensityPixelsMethod = env->GetMethodID(clazz, "getDensityPixels", "()F");
    displayInfoStruct_.getDensityDpiMethod = env->GetMethodID(clazz, "getDensityDpi", "()I");
    displayInfoStruct_.getScaledDensityMethod = env->GetMethodID(clazz, "getScaledDensity", "()F");
    env->DeleteLocalRef(clazz);
}

int DisplayInfoJni::getDisplayId()
{
    auto envHolder = JniEnvironment::GetInstance().GetJniEnv();
    if (!envHolder) {
        LOGE("DisplayInfoJni::getDisplayId: JNI env is null");
        return -1;
    }
    JNIEnv* env = envHolder.get();
    jint displayId = env->CallIntMethod(displayInfoStruct_.object, displayInfoStruct_.getDisplayIdMethod);

    return (int)displayId;
}

int32_t DisplayInfoJni::getDisplayWidth()
{
    auto envHolder = JniEnvironment::GetInstance().GetJniEnv();
    if (!envHolder) {
        LOGE("DisplayInfoJni::getDisplayWidth: JNI env is null");
        return -1;
    }
    JNIEnv* env = envHolder.get();
    jint width = env->CallIntMethod(displayInfoStruct_.object, displayInfoStruct_.getWidthMethod);

    return (int32_t)width;
}

int32_t DisplayInfoJni::getDisplayHeight()
{
    auto envHolder = JniEnvironment::GetInstance().GetJniEnv();
    if (!envHolder) {
        LOGE("DisplayInfoJni::getDisplayHeight: JNI env is null");
        return -1;
    }
    JNIEnv* env = envHolder.get();
    jint height = env->CallIntMethod(displayInfoStruct_.object, displayInfoStruct_.getHeightMethod);

    return (int32_t)height;
}

int DisplayInfoJni::getOrentation()
{
    auto envHolder = JniEnvironment::GetInstance().GetJniEnv();
    if (!envHolder) {
        LOGE("DisplayInfoJni::getOrentation: JNI env is null");
        return -1;
    }
    JNIEnv* env = envHolder.get();
    jint orentation = env->CallIntMethod(displayInfoStruct_.object, displayInfoStruct_.getOrentationMethod);

    return (int)orentation;
}

float DisplayInfoJni::getRefreshRate()
{
    auto envHolder = JniEnvironment::GetInstance().GetJniEnv();
    if (!envHolder) {
        LOGE("DisplayInfoJni::getRefreshRate: JNI env is null");
        return -1;
    }
    JNIEnv* env = envHolder.get();
    jfloat refreshRate = env->CallFloatMethod(displayInfoStruct_.object, displayInfoStruct_.getRefreshRateMethod);

    return (float)refreshRate;
}

float DisplayInfoJni::getDensityPixels()
{
    auto envHolder = JniEnvironment::GetInstance().GetJniEnv();
    if (!envHolder) {
        LOGE("DisplayInfoJni::getDensityPixels: JNI env is null");
        return -1;
    }
    JNIEnv* env = envHolder.get();
    jfloat density = env->CallFloatMethod(displayInfoStruct_.object, displayInfoStruct_.getDensityPixelsMethod);

    return (float)density;
}

int DisplayInfoJni::getDensityDpi()
{
    auto envHolder = JniEnvironment::GetInstance().GetJniEnv();
    if (!envHolder) {
        LOGE("DisplayInfoJni::getDensityDpi: JNI env is null");
        return -1;
    }
    JNIEnv* env = envHolder.get();
    jint dpi = env->CallIntMethod(displayInfoStruct_.object, displayInfoStruct_.getDensityDpiMethod);

    return (int)dpi;
}

float DisplayInfoJni::getScaledDensity()
{
    auto envHolder = JniEnvironment::GetInstance().GetJniEnv();
    if (!envHolder) {
        LOGE("DisplayInfoJni::getScaledDensity: JNI env is null");
        return -1;
    }
    JNIEnv* env = envHolder.get();
    jfloat scaledDensity = env->CallFloatMethod(displayInfoStruct_.object, displayInfoStruct_.getScaledDensityMethod);

    return (float)scaledDensity;
}
} // namespace Keels::Ace::Platform
