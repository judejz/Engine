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

#include "adapter/android/entrance/java/jni/window_view_jni.h"

#include "adapter/android/entrance/java/jni/virtual_rs_window.h"
#include "adapter/android/entrance/java/jni/jni_environment.h"
#include "adapter/android/entrance/java/jni/native_window_surface.h"
#include "base/log/log.h"
#include "base/utils/utils.h"

namespace OHOS::Ace::Platform {
namespace {
static jmethodID gRegisterWindowMethodID;
static jmethodID gUnRegisterWindowMethodID;

static const JNINativeMethod ANDROID_METHODS[] = {

};

static const JNINativeMethod COMMON_METHODS[] = {

};
} // namespace

void WindowViewJni::SurfaceCreated(JNIEnv* env, jobject myObject, jlong window, jobject jsurface)
{

}

void WindowViewJni::SurfaceChanged(JNIEnv* env, jobject myObject, jlong window, jint width, jint height, jfloat density)
{

}

void WindowViewJni::KeyboardHeightChanged(JNIEnv* env, jobject myObject, jlong window, jint height)
{

}

void WindowViewJni::SurfaceDestroyed(JNIEnv* env, jobject myObject, jlong window)
{

}

void WindowViewJni::RegisterWindow(JNIEnv* env, void* window, jobject windowView)
{

}

void WindowViewJni::UnRegisterWindow(JNIEnv* env, jobject windowView)
{

}

void WindowViewJni::OnWindowFocusChanged(JNIEnv* env, jobject myObject, jlong window, jboolean hasWindowFocus)
{

}

void WindowViewJni::Foreground(JNIEnv* env, jobject myObject, jlong window)
{

}

void WindowViewJni::Background(JNIEnv* env, jobject myObject, jlong window)
{

}

void WindowViewJni::Destroy(JNIEnv* env, jobject myObject, jlong window)
{

}

jboolean WindowViewJni::BackPressed(JNIEnv* env, jobject myObject, jlong window)
{
    return true;

jboolean WindowViewJni::DispatchPointerDataPacket(
    JNIEnv* env, jobject myObject, jlong window, jobject buffer, jint position)
{
    return true;
}

jboolean WindowViewJni::DispatchMouseDataPacket(
    JNIEnv* env, jobject myObject, jlong window, jobject buffer, jint position)
{
    return true;
}

jboolean WindowViewJni::DispatchKeyEvent(JNIEnv* env, jobject myObject, jlong window, jint keyCode, jint action,
    jint repeatTime, jlong timeStamp, jlong timeStampStart, jint source, jint deviceId, jint metaKey)
{
    return true;
}

bool WindowViewJni::RegisterCommonNatives(JNIEnv* env, const jclass myClass)
{

    return true;

}

bool WindowViewJni::RegisterNatives(JNIEnv* env)
{
    return true;
}
} // namespace OHOS::Ace::Platform
