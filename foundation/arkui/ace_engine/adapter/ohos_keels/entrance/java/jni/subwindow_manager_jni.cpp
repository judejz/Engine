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

#include "subwindow_manager_jni.h"

#include "adapter/ohos_keels/entrance/java/jni/jni_environment.h"
#include "adapter/ohos_keels/entrance/java/jni/virtual_rs_window.h"
#include "base/log/log.h"
#include "base/utils/utils.h"

namespace OHOS::Ace::Platform {
namespace {
static constexpr uint32_t ERROR_ENV = 0;
} // namespace

SubWindowManagerStruct SubWindowManagerJni::subWindowManagerStruct_;

bool SubWindowManagerJni::Register(const std::shared_ptr<JNIEnv>& env)
{
    return true;
}

void SubWindowManagerJni::SetupSubWindowManager(JNIEnv* env, jobject obj)
{
}

void SubWindowManagerJni::OnWindowTouchOutside(JNIEnv* env, jobject obj, jlong window)
{
    auto windowPtr = JavaLongToPointer<Rosen::Window>(window);
    if (windowPtr != nullptr) {
        windowPtr->NotifyTouchOutside();
    }
}

void SubWindowManagerJni::OnSubWindowHide(JNIEnv* env, jobject obj, jlong window)
{
}

bool SubWindowManagerJni::CreateSubWindow(std::shared_ptr<OHOS::Rosen::WindowOption> option)
{
return true;
}

jobject SubWindowManagerJni::GetContentView(const std::string& name)
{
    return nullptr;
}

uint32_t SubWindowManagerJni::GetWindowId(const std::string& name)
{
return 0;
}

bool SubWindowManagerJni::ShowWindow(const std::string& name)
{
return true;
}

bool SubWindowManagerJni::MoveWindowTo(const std::string& name, int32_t x, int32_t y)
{
return true;
}

bool SubWindowManagerJni::ResizeWindowTo(const std::string& name, int32_t width, int32_t height)
{
return true;
}

bool SubWindowManagerJni::DestroyWindow(const std::string& name)
{
return true;
}

bool SubWindowManagerJni::SetBackgroundColor(uint32_t color)
{
return true;
}

bool SubWindowManagerJni::SetAppScreenBrightness(float brightness)
{
return true;
}

float SubWindowManagerJni::GetAppScreenBrightness()
{
return 0.0f;
}

bool SubWindowManagerJni::SetKeepScreenOn(bool keepScreenOn)
{
return true;
}

bool SubWindowManagerJni::IsKeepScreenOn()
{
return true;
}

bool SubWindowManagerJni::RequestOrientation(Rosen::Orientation orientation)
{
return true;
}

bool SubWindowManagerJni::SetWindowLayoutFullScreen(bool isFullScreen)
{
return true;
}

bool SubWindowManagerJni::SetNavigationBarStatus(bool hide)
{
return true;
}

bool SubWindowManagerJni::SetNavigationIndicatorStatus(bool hide)
{
return true;
}

bool SubWindowManagerJni::SetStatusBarStatus(bool hide)
{
return true;
}

bool SubWindowManagerJni::SetActionBarStatus(bool hide)
{
return true;
}

bool SubWindowManagerJni::IsWindowShowing(const std::string& name)
{
return true;
}

uint32_t SubWindowManagerJni::GetStatusBarHeight()
{
return 0;
}

uint32_t SubWindowManagerJni::GetCutoutBarHeight()
{
return 0;
}

uint32_t SubWindowManagerJni::GetNavigationBarHeight()
{
return 0;
}

uint32_t SubWindowManagerJni::GetNavigationIndicatorHeight()
{
return 0;
}

int32_t SubWindowManagerJni::GetScreenOrientation()
{
return 0;
}

OHOS::Rosen::Rect SubWindowManagerJni::GetSafeArea()
{
return {};
}

bool SubWindowManagerJni::Hide(const std::string& name)
{
return true;
}

bool SubWindowManagerJni::SetFocusable(const std::string& name, bool isFocusable)
{
return true;
}

bool SubWindowManagerJni::SetTouchable(const std::string& name, bool isTouchable)
{
return true;
}

bool SubWindowManagerJni::RequestFocus(const std::string& name)
{
return true;
}

bool SubWindowManagerJni::SetTouchHotAreas(const std::string& name, const std::vector<OHOS::Rosen::Rect>& rects)
{
return true;
}

bool SubWindowManagerJni::SetFullScreen(const std::string& name, bool status)
{
return true;
}

bool SubWindowManagerJni::SetOnTop(const std::string& name, bool status)
{
 return true;
}

bool SubWindowManagerJni::RegisterSubWindow(const std::string& name, void* subWindow)
{
return true;
}

bool SubWindowManagerJni::UnregisterSubWindow(const std::string& name)
{
return true;
}
} // namespace OHOS::Ace::Platform
