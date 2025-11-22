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

#include "virtual_rs_window.h"

#include <cmath>
#include <cstdint>
#include <memory>
#include <unordered_map>

#include <napi/native_api.h>

#include "ability_context.h"
#include "foundation/appframework/arkui/uicontent/ui_content.h"
#include "hilog.h"
#include "render_service_client/core/pipeline/rs_render_thread.h"
#include "transaction/rs_interfaces.h"
#include "window_view_adapter.h"
#include "foundation/appframework/ability/ability_runtime/cross_platform/interfaces/kits/native/ability/ability_context_impl.h"
#include "adapter/ohos_keels/entrance/interaction/interaction_impl.h"
#include "base/log/log.h"
#include "base/utils/utils.h"
#include "core/event/touch_event.h"
#include "pointer_event.h"

using namespace Keels::Ace::Platform;

namespace Keels::Rosen {
namespace {
static constexpr Rect EMPTY_RECT = { 0, 0, 0, 0 };
static constexpr int32_t ORIENTATION_LANDSCAPE = 0;
static constexpr int32_t ORIENTATION_PORTRAIT = 1;
} // namespace
void DummyWindowRelease(Window* window)
{
    window->DecStrongRef(window);
    LOGI("Rosenwindow rsWindow_Window: dummy release");
}

Ace::KeyCode KeyCodeToAceKeyCode(int keyCode)
{
    Ace::KeyCode aceKeyCode = Ace::KeyCode::KEY_UNKNOWN;
    const static std::map<int32_t, Ace::KeyCode> TO_OHOS_KEYCODE_MAP = {
        { 4 /* KEYCODE_BACK */, Ace::KeyCode::KEY_ESCAPE },
        { 7 /* KEYCODE_0 */, Ace::KeyCode::KEY_0 },
        { 8 /* KEYCODE_1 */, Ace::KeyCode::KEY_1 },
        { 9 /* KEYCODE_2 */, Ace::KeyCode::KEY_2 },
        { 10 /* KEYCODE_3 */, Ace::KeyCode::KEY_3 },
        { 11 /* KEYCODE_4 */, Ace::KeyCode::KEY_4 },
        { 12 /* KEYCODE_5 */, Ace::KeyCode::KEY_5 },
        { 13 /* KEYCODE_6 */, Ace::KeyCode::KEY_6 },
        { 14 /* KEYCODE_7 */, Ace::KeyCode::KEY_7 },
        { 15 /* KEYCODE_8 */, Ace::KeyCode::KEY_8 },
        { 16 /* KEYCODE_9 */, Ace::KeyCode::KEY_9 },
        { 19 /* KEYCODE_DPAD_UP */, Ace::KeyCode::KEY_DPAD_UP },
        { 20 /* KEYCODE_DPAD_DOWN */, Ace::KeyCode::KEY_DPAD_DOWN },
        { 21 /* KEYCODE_DPAD_LEFT */, Ace::KeyCode::KEY_DPAD_LEFT },
        { 22 /* KEYCODE_DPAD_RIGHT */, Ace::KeyCode::KEY_DPAD_RIGHT },
        { 23 /* KEYCODE_DPAD_CENTER */, Ace::KeyCode::KEY_DPAD_CENTER },
        { 29 /* KEYCODE_A */, Ace::KeyCode::KEY_A },
        { 30 /* KEYCODE_B */, Ace::KeyCode::KEY_B },
        { 31 /* KEYCODE_C */, Ace::KeyCode::KEY_C },
        { 32 /* KEYCODE_D */, Ace::KeyCode::KEY_D },
        { 33 /* KEYCODE_E */, Ace::KeyCode::KEY_E },
        { 34 /* KEYCODE_F */, Ace::KeyCode::KEY_F },
        { 35 /* KEYCODE_G */, Ace::KeyCode::KEY_G },
        { 36 /* KEYCODE_H */, Ace::KeyCode::KEY_H },
        { 37 /* KEYCODE_I */, Ace::KeyCode::KEY_I },
        { 38 /* KEYCODE_J */, Ace::KeyCode::KEY_J },
        { 39 /* KEYCODE_K */, Ace::KeyCode::KEY_K },
        { 40 /* KEYCODE_L */, Ace::KeyCode::KEY_L },
        { 41 /* KEYCODE_M */, Ace::KeyCode::KEY_M },
        { 42 /* KEYCODE_N */, Ace::KeyCode::KEY_N },
        { 43 /* KEYCODE_O */, Ace::KeyCode::KEY_O },
        { 44 /* KEYCODE_P */, Ace::KeyCode::KEY_P },
        { 45 /* KEYCODE_Q */, Ace::KeyCode::KEY_Q },
        { 46 /* KEYCODE_R */, Ace::KeyCode::KEY_R },
        { 47 /* KEYCODE_S */, Ace::KeyCode::KEY_S },
        { 48 /* KEYCODE_T */, Ace::KeyCode::KEY_T },
        { 49 /* KEYCODE_U */, Ace::KeyCode::KEY_U },
        { 50 /* KEYCODE_V */, Ace::KeyCode::KEY_V },
        { 51 /* KEYCODE_W */, Ace::KeyCode::KEY_W },
        { 52 /* KEYCODE_X */, Ace::KeyCode::KEY_X },
        { 53 /* KEYCODE_Y */, Ace::KeyCode::KEY_Y },
        { 54 /* KEYCODE_Z */, Ace::KeyCode::KEY_Z },
        { 55 /* KEYCODE_COMMA */, Ace::KeyCode::KEY_COMMA },
        { 56 /* KEYCODE_PERIOD */, Ace::KeyCode::KEY_PERIOD },
        { 57 /* KEYCODE_ALT_LEFT */, Ace::KeyCode::KEY_ALT_LEFT },
        { 58 /* KEYCODE_ALT_RIGHT */, Ace::KeyCode::KEY_ALT_RIGHT },
        { 59 /* KEYCODE_SHIFT_LEFT */, Ace::KeyCode::KEY_SHIFT_LEFT },
        { 60 /* KEYCODE_SHIFT_RIGHT */, Ace::KeyCode::KEY_SHIFT_RIGHT },
        { 61 /* KEYCODE_TAB */, Ace::KeyCode::KEY_TAB },
        { 62 /* KEYCODE_SPACE */, Ace::KeyCode::KEY_SPACE },
        { 66 /* KEYCODE_ENTER */, Ace::KeyCode::KEY_ENTER },
        { 67 /* KEYCODE_DEL */, Ace::KeyCode::KEY_DEL },
        { 68 /* KEYCODE_GRAVE */, Ace::KeyCode::KEY_GRAVE },
        { 69 /* KEYCODE_MINUS */, Ace::KeyCode::KEY_MINUS },
        { 70 /* KEYCODE_EQUALS */, Ace::KeyCode::KEY_EQUALS },
        { 71 /* KEYCODE_LEFT_BRACKET */, Ace::KeyCode::KEY_LEFT_BRACKET },
        { 72 /* KEYCODE_RIGHT_BRACKET */, Ace::KeyCode::KEY_RIGHT_BRACKET },
        { 73 /* KEYCODE_BACKSLASH */, Ace::KeyCode::KEY_BACKSLASH },
        { 74 /* KEYCODE_SEMICOLON */, Ace::KeyCode::KEY_SEMICOLON },
        { 75 /* KEYCODE_APOSTROPHE */, Ace::KeyCode::KEY_APOSTROPHE },
        { 76 /* KEYCODE_SLASH */, Ace::KeyCode::KEY_SLASH },
        { 82 /* KEYCODE_MENU */, (Ace::KeyCode)2466 },
        { 84 /* KEYCODE_SEARCH */, Ace::KeyCode::KEY_SEARCH },
        { 92 /* KEYCODE_PAGE_UP */, Ace::KeyCode::KEY_PAGE_UP },
        { 93 /* KEYCODE_PAGE_DOWN */, Ace::KeyCode::KEY_PAGE_DOWN },
        { 111 /* KEYCODE_ESCAPE */, Ace::KeyCode::KEY_ESCAPE },
        { 112 /* KEYCODE_FORWARD_DEL */, Ace::KeyCode::KEY_FORWARD_DEL },
        { 113 /* KEYCODE_CTRL_LEFT */, Ace::KeyCode::KEY_CTRL_LEFT },
        { 114 /* KEYCODE_CTRL_RIGHT */, Ace::KeyCode::KEY_CTRL_RIGHT },
        { 115 /* KEYCODE_CAPS_LOCK */, Ace::KeyCode::KEY_CAPS_LOCK },
        { 116 /* KEYCODE_SCROLL_LOCK */, Ace::KeyCode::KEY_SCROLL_LOCK },
        { 117 /* KEYCODE_META_LEFT */, Ace::KeyCode::KEY_META_LEFT },
        { 118 /* KEYCODE_META_RIGHT */, Ace::KeyCode::KEY_META_RIGHT },
        { 120 /* KEYCODE_SYSRQ */, Ace::KeyCode::KEY_SYSRQ },
        { 121 /* KEYCODE_BREAK */, Ace::KeyCode::KEY_BREAK },
        { 122 /* KEYCODE_MOVE_HOME */, Ace::KeyCode::KEY_MOVE_HOME },
        { 123 /* KEYCODE_MOVE_END */, Ace::KeyCode::KEY_MOVE_END },
        { 124 /* KEYCODE_INSERT */, Ace::KeyCode::KEY_INSERT },
        { 131 /* KEYCODE_F1 */, Ace::KeyCode::KEY_F1 },
        { 132 /* KEYCODE_F2 */, Ace::KeyCode::KEY_F2 },
        { 133 /* KEYCODE_F3 */, Ace::KeyCode::KEY_F3 },
        { 134 /* KEYCODE_F4 */, Ace::KeyCode::KEY_F4 },
        { 135 /* KEYCODE_F5 */, Ace::KeyCode::KEY_F5 },
        { 136 /* KEYCODE_F6 */, Ace::KeyCode::KEY_F6 },
        { 137 /* KEYCODE_F7 */, Ace::KeyCode::KEY_F7 },
        { 138 /* KEYCODE_F8 */, Ace::KeyCode::KEY_F8 },
        { 139 /* KEYCODE_F9 */, Ace::KeyCode::KEY_F9 },
        { 140 /* KEYCODE_F10 */, Ace::KeyCode::KEY_F10 },
        { 141 /* KEYCODE_F11 */, Ace::KeyCode::KEY_F11 },
        { 142 /* KEYCODE_F12 */, Ace::KeyCode::KEY_F12 },
        { 143 /* KEYCODE_NUM_LOCK */, Ace::KeyCode::KEY_NUM_LOCK },
        { 144 /* KEYCODE_NUMPAD_0 */, Ace::KeyCode::KEY_NUMPAD_0 },
        { 145 /* KEYCODE_NUMPAD_1 */, Ace::KeyCode::KEY_NUMPAD_1 },
        { 146 /* KEYCODE_NUMPAD_2 */, Ace::KeyCode::KEY_NUMPAD_2 },
        { 147 /* KEYCODE_NUMPAD_3 */, Ace::KeyCode::KEY_NUMPAD_3 },
        { 148 /* KEYCODE_NUMPAD_4 */, Ace::KeyCode::KEY_NUMPAD_4 },
        { 149 /* KEYCODE_NUMPAD_5 */, Ace::KeyCode::KEY_NUMPAD_5 },
        { 150 /* KEYCODE_NUMPAD_6 */, Ace::KeyCode::KEY_NUMPAD_6 },
        { 151 /* KEYCODE_NUMPAD_7 */, Ace::KeyCode::KEY_NUMPAD_7 },
        { 152 /* KEYCODE_NUMPAD_8 */, Ace::KeyCode::KEY_NUMPAD_8 },
        { 153 /* KEYCODE_NUMPAD_9 */, Ace::KeyCode::KEY_NUMPAD_9 },
        { 154 /* KEYCODE_NUMPAD_DIVIDE */, Ace::KeyCode::KEY_NUMPAD_DIVIDE },
        { 155 /* KEYCODE_NUMPAD_MULTIPLY */, Ace::KeyCode::KEY_NUMPAD_MULTIPLY },
        { 156 /* KEYCODE_NUMPAD_SUBTRACT */, Ace::KeyCode::KEY_NUMPAD_SUBTRACT },
        { 157 /* KEYCODE_NUMPAD_ADD */, Ace::KeyCode::KEY_NUMPAD_ADD },
        { 158 /* KEYCODE_NUMPAD_DOT */, Ace::KeyCode::KEY_NUMPAD_DOT },
        { 160 /* KEYCODE_NUMPAD_ENTER */, Ace::KeyCode::KEY_NUMPAD_ENTER },
    };
    auto checkIter = TO_OHOS_KEYCODE_MAP.find(keyCode);
    if (checkIter != TO_OHOS_KEYCODE_MAP.end()) {
        aceKeyCode = checkIter->second;
    }
    return aceKeyCode;
}

const std::map<ColorSpace, GraphicColorGamut> COLOR_SPACE_JS_TO_GAMUT_MAP {
    { ColorSpace::COLOR_SPACE_DEFAULT, GraphicColorGamut::GRAPHIC_COLOR_GAMUT_SRGB },
    { ColorSpace::COLOR_SPACE_WIDE_GAMUT, GraphicColorGamut::GRAPHIC_COLOR_GAMUT_DCI_P3 },
};

std::map<uint32_t, std::vector<std::shared_ptr<Window>>> Window::subWindowMap_;
std::map<std::string, std::pair<uint32_t, std::shared_ptr<Window>>> Window::windowMap_;
std::map<uint32_t, std::vector<sptr<IOccupiedAreaChangeListener>>> Window::occupiedAreaChangeListeners_;
std::map<uint32_t, std::vector<sptr<IWindowLifeCycle>>> Window::lifecycleListeners_;
std::map<uint32_t, std::vector<sptr<IWindowChangeListener>>> Window::windowChangeListeners_;
std::map<uint32_t, std::vector<sptr<ITouchOutsideListener>>> Window::touchOutsideListeners_;
std::map<uint32_t, std::vector<sptr<IWindowSurfaceNodeListener>>> Window::surfaceNodeListeners_;
std::recursive_mutex Window::globalMutex_;
std::recursive_mutex g_sysBarPropMapMutex;
uint32_t g_KeyboardHeight = 0;
bool g_IsFullScreen = false;
bool g_IsStatusBarHide = false;
bool g_IsNavigationIndicatorShow = false;

std::shared_ptr<Window> ohosWindow;

void CreateOhosWindow(void* window, uint64_t width, uint64_t height)
{
    ohosWindow = Window::Create("dev.cjmp.example", 0x000F0000);
    // [TODO] SetUIContent is a sub process of HandleDispatchOnForeground, maybe remove it later
    ohosWindow->SetUIContent("EntryView", false, nullptr, false);
    ohosWindow->CreateSurfaceNode(window);
    // [TODO] call the function below in 'ohosOnSurfaceChanged'
    ohosWindow->NotifySurfaceChanged(width, height, Keels::Ace::SystemProperties::GetResolution());
}

void DestroyOhosWindow()
{
    ohosWindow->Destroy();
}

Window::Window(std::shared_ptr<AbilityRuntime::Platform::Context> context, uint32_t windowId)
    : windowId_(windowId), context_(context), brightness_(0.0f)
{}

Window::Window(std::shared_ptr<AbilityRuntime::Platform::Context> context) : context_(context), brightness_(0.0f) {}

Window::~Window()
{
    LOGI("Rosenwindow rsWindow_Window: release id = %u", windowId_);
    ReleaseWindowView();
}

void Window::AddToWindowMap(std::shared_ptr<Window> window)
{
    DeleteFromWindowMap(window);
    windowMap_.insert(std::make_pair(
        window->GetWindowName(), std::pair<uint32_t, std::shared_ptr<Window>>(window->GetWindowId(), window)));
}

void Window::DeleteFromWindowMap(std::shared_ptr<Window> window)
{
    auto iter = windowMap_.find(window->GetWindowName());
    if (iter != windowMap_.end()) {
        windowMap_.erase(iter);
    }
}

void Window::DeleteFromWindowMap(Window* window)
{
    if (window == nullptr) {
        return;
    }
    auto iter = windowMap_.find(window->GetWindowName());
    if (iter != windowMap_.end()) {
        windowMap_.erase(iter);
    }
}

void Window::AddToSubWindowMap(std::shared_ptr<Window> window)
{
    if (window == nullptr) {
        LOGE("window is null");
        return;
    }
    if (window->GetType() != Keels::Rosen::WindowType::WINDOW_TYPE_APP_SUB_WINDOW ||
        window->GetParentId() == INVALID_WINDOW_ID) {
        LOGE("window is not subwindow");
        return;
    }
    DeleteFromSubWindowMap(window);
    uint32_t parentId = window->GetParentId();
    subWindowMap_[parentId].push_back(window);
}

void Window::DeleteFromSubWindowMap(std::shared_ptr<Window> window)
{
    if (window == nullptr) {
        return;
    }
    uint32_t parentId = window->GetParentId();
    if (parentId == INVALID_WINDOW_ID) {
        return;
    }
    auto iter1 = subWindowMap_.find(parentId);
    if (iter1 == subWindowMap_.end()) {
        return;
    }
    auto subWindows = iter1->second;
    auto iter2 = subWindows.begin();
    while (iter2 != subWindows.end()) {
        if (*iter2 == window) {
            subWindows.erase(iter2);
            ((*iter2)->Destroy());
            break;
        }
        iter2++;
    }
}

std::shared_ptr<Window> Window::Create(const std::string& windowName, uint32_t windowId)
{
    std::shared_ptr<Keels::AbilityRuntime::Platform::Context> context =
        std::make_shared<Keels::AbilityRuntime::Platform::AbilityContextImpl>();
    auto window = std::shared_ptr<Window>(new Window(context, windowId), DummyWindowRelease);
    window->SetWindowName(windowName);
    // [TODO] support ability info or remove
    // auto abilityContext = std::static_pointer_cast<Keels::AbilityRuntime::Platform::AbilityContext>(context);
    // std::shared_ptr<Keels::AppExecFwk::AbilityInfo> info;
    // CHECK_NULL_RETURN(abilityContext, nullptr);
    // info = abilityContext->GetAbilityInfo();
    // if (info) {
    //     LOGI("info->name = %s, info->instanceId = %d", info->name.c_str(), info->instanceId);
    //     window->SetWindowId(info->instanceId);
    // }
    window->IncStrongRef(window.get());
    AddToWindowMap(window);
    return window;
}

std::shared_ptr<Window> Window::Create(
    std::shared_ptr<Keels::AbilityRuntime::Platform::Context> context, void* windowView)
{
    std::string windowName = AbilityRuntime::Platform::WindowViewAdapter::GetInstance()->GetWindowName(windowView);
    if (windowName.empty()) {
        LOGE("Window::Create called failed due to null windowName");
        return nullptr;
    }

    LOGI("Window::Create called. windowName=%s", windowName.c_str());

    auto window = std::shared_ptr<Window>(new Window(context), DummyWindowRelease);

    auto abilityContext =
        Keels::AbilityRuntime::Platform::Context::ConvertTo<Keels::AbilityRuntime::Platform::AbilityContext>(context);
    std::shared_ptr<Keels::AppExecFwk::AbilityInfo> info;
    CHECK_NULL_RETURN(abilityContext, nullptr);
    info = abilityContext->GetAbilityInfo();
    if (info) {
        LOGI("info->name = %s, info->instanceId = %d", info->name.c_str(), info->instanceId);
        window->SetWindowId(info->instanceId);
    }
    window->IncStrongRef(window.get());
    AddToWindowMap(window);
    return window;
}

std::shared_ptr<Window> Window::CreateDragWindow(std::shared_ptr<Keels::AbilityRuntime::Platform::Context> context)
{
    LOGI("CreateDragWindow");
    auto mainWindow = Keels::Rosen::Window::GetTopWindow(context);
    CHECK_NULL_RETURN(mainWindow, nullptr);

    std::string windowName = mainWindow->GetWindowName() + ":Drag";
    std::shared_ptr<Keels::Rosen::WindowOption> option = std::make_shared<Keels::Rosen::WindowOption>();
    option->SetWindowType(Keels::Rosen::WindowType::WINDOW_TYPE_APP_SUB_WINDOW);
    option->SetWindowMode(Keels::Rosen::WindowMode::WINDOW_MODE_FLOATING);
    option->SetParentId(mainWindow->GetWindowId());
    option->SetWindowName(windowName);

    std::shared_ptr<Keels::Rosen::Window> window = Keels::Rosen::Window::CreateSubWindow(context, option);
    CHECK_NULL_RETURN(window, nullptr);

    window->SetFocusable(false);
    window->SetTouchable(false);
    window->SetFullScreen(true);
    window->SetOnTop(true);

    return window;
}

std::shared_ptr<Window> Window::CreateSubWindow(std::shared_ptr<Keels::AbilityRuntime::Platform::Context> context,
    std::shared_ptr<Keels::Rosen::WindowOption> option)
{
    return nullptr;
}

WMError Window::Destroy()
{
    LOGI("Window::Destroy: %s", this->GetWindowName().c_str());
    if (uiContent_ != nullptr) {
        uiContent_->Destroy();
        uiContent_ = nullptr;
    }

    NotifyBeforeDestroy(GetWindowName());

    // Remove subWindows of current window from subWindowMap_
    if (subWindowMap_.count(GetWindowId()) > 0) {
        auto& subWindows = subWindowMap_.at(GetWindowId());
        for (auto iter = subWindows.begin(); iter != subWindows.end(); iter = subWindows.begin()) {
            if ((*iter) == nullptr) {
                subWindows.erase(iter);
                continue;
            }

            auto windowPtr = (*iter);
            subWindows.erase(iter);
            LOGI("Window::Destroy SubWindow %s", (windowPtr)->GetWindowName().c_str());
            DeleteFromWindowMap(windowPtr);
            (windowPtr)->Destroy();
        }
        subWindowMap_[GetWindowId()].clear();
        subWindowMap_.erase(GetWindowId());
    }

    // Rmove current window from subWindowMap_ of parent window
    if (subWindowMap_.count(GetParentId()) > 0) {
        auto& subWindows = subWindowMap_.at(GetParentId());
        for (auto iter = subWindows.begin(); iter < subWindows.end(); ++iter) {
            if ((*iter) == nullptr) {
                continue;
            }
            if ((*iter)->GetWindowId() == GetWindowId()) {
                subWindows.erase(iter);
                break;
            }
        }
    }

    // Remove current window from windowMap_
    if (windowMap_.count(GetWindowName()) > 0) {
        DeleteFromWindowMap(this);
    }

    NotifyAfterBackground();
    ReleaseWindowView();
    ClearListenersById(GetWindowId());
    return WMError::WM_OK;
}

void Window::RegisterWindowDestroyedListener(const NotifyNativeWinDestroyFunc& func)
{
    LOGD("Start register");
    notifyNativefunc_ = std::move(func);
}

WMError Window::RegisterOccupiedAreaChangeListener(const sptr<IOccupiedAreaChangeListener>& listener)
{
    LOGD("Start register");
    std::lock_guard<std::recursive_mutex> lock(globalMutex_);
    return RegisterListener(occupiedAreaChangeListeners_[GetWindowId()], listener);
}

WMError Window::UnregisterOccupiedAreaChangeListener(const sptr<IOccupiedAreaChangeListener>& listener)
{
    LOGD("Start unregister");
    std::lock_guard<std::recursive_mutex> lock(globalMutex_);
    return UnregisterListener(occupiedAreaChangeListeners_[GetWindowId()], listener);
}

WMError Window::RegisterWindowChangeListener(const sptr<IWindowChangeListener>& listener)
{
    LOGD("Start register");
    std::lock_guard<std::recursive_mutex> lock(globalMutex_);
    return RegisterListener(windowChangeListeners_[GetWindowId()], listener);
}

WMError Window::UnregisterWindowChangeListener(const sptr<IWindowChangeListener>& listener)
{
    LOGD("Start unregister");
    std::lock_guard<std::recursive_mutex> lock(globalMutex_);
    return UnregisterListener(windowChangeListeners_[GetWindowId()], listener);
}

std::vector<std::shared_ptr<Window>> Window::GetSubWindow(uint32_t parentId)
{
    LOGI("Window::GetSubWindow called. parentId=%d", parentId);
    if (subWindowMap_.find(parentId) == subWindowMap_.end()) {
        return std::vector<std::shared_ptr<Window>>();
    }
    return subWindowMap_[parentId];
}

std::shared_ptr<Window> Window::FindWindow(const std::string& name)
{
    LOGI("Window::FindWindow called. name=%s", name.c_str());
    auto iter = windowMap_.find(name);
    if (iter == windowMap_.end()) {
        return nullptr;
    }
    return iter->second.second;
}

std::shared_ptr<Window> Window::GetTopWindow(const std::shared_ptr<Keels::AbilityRuntime::Platform::Context>& context)
{
    LOGI("Window::GetTopWindow");

    auto iter = windowMap_.begin();
    while (iter != windowMap_.end()) {
        std::pair<uint32_t, std::shared_ptr<Window>> pair = iter->second;
        std::shared_ptr<Window> window = pair.second;
        if (context.get() == window->GetContext().get() &&
            window->GetType() != Keels::Rosen::WindowType::WINDOW_TYPE_APP_SUB_WINDOW) {
            return window;
        }

        iter++;
    }

    LOGE("Window::GetTopWindow no window on forground");
    return nullptr;
}

WMError Window::ShowWindow()
{
    LOGI("Window::ShowWindow called.");
    if (this->GetWindowName().empty()) {
        LOGI("Window::ShowWindow called failed due to null option");
        return WMError::WM_ERROR_INVALID_WINDOW;
    }

    bool result = false; // TODO
    if (result) {
        NotifyAfterForeground();
        return WMError::WM_OK;
    } else {
        return WMError::WM_ERROR_INVALID_WINDOW;
    }
}

bool Window::IsWindowShow()
{
    if (this->GetWindowName().empty()) {
        LOGE("Window::IsWindowShow called failed due to null window name");
        return false;
    }
    return true;
}

WMError Window::MoveWindowTo(int32_t x, int32_t y)
{
    LOGI("Window::MoveWindowTo called. x=%d, y=%d", x, y);
    if (this->GetWindowName().empty()) {
        LOGI("Window::MoveWindowTo called failed due to null option");
        return WMError::WM_ERROR_INVALID_WINDOW;
    }
    rect_.posX_ = x;
    rect_.posY_ = y;
    bool result = false; // MoveWindowTo(this->GetWindowName(), x, y);
    if (result) {
        NotifySizeChange(rect_);
        return WMError::WM_OK;
    } else {
        return WMError::WM_ERROR_INVALID_WINDOW;
    }
}
WMError Window::ResizeWindowTo(int32_t width, int32_t height)
{
    LOGI("Window::ResizeWindowTo called. width=%d, height=%d", width, height);

    if (this->GetWindowName().empty()) {
        LOGI("Window::ResizeWindowTo called failed due to null option");
        return WMError::WM_ERROR_INVALID_WINDOW;
    }
    rect_.width_ = width;
    rect_.height_ = height;
    bool result = false; // ResizeWindowTo(this->GetWindowName(), width, height);
    if (result) {
        NotifySizeChange(rect_);
        return WMError::WM_OK;
    } else {
        LOGI("Window::ResizeWindowTo: failed");
        return WMError::WM_ERROR_INVALID_WINDOW;
    }
}

WMError Window::SetBackgroundColor(uint32_t color)
{
    LOGI("Window::SetBackgroundColor called. color=%u", color);
    backgroundColor_ = color;

    if (uiContent_) {
        uiContent_->SetBackgroundColor(color);
        return WMError::WM_OK;
    }
    return WMError::WM_ERROR_INVALID_OPERATION;
}

WMError Window::SetBrightness(float brightness)
{
    LOGI("Window::SetBrightness called. brightness=%.3f", brightness);
    if (brightness < MINIMUM_BRIGHTNESS || brightness > MAXIMUM_BRIGHTNESS) {
        LOGE("invalid brightness value: %{public}f", brightness);
        return WMError::WM_ERROR_INVALID_PARAM;
    }
    bool result = false; // SetAppScreenBrightness(brightness);

    brightness_ = brightness;
    if (result) {
        return WMError::WM_OK;
    } else {
        LOGI("Window::SetBrightness: failed");
        return WMError::WM_ERROR_INVALID_WINDOW;
    }
}
WMError Window::SetKeepScreenOn(bool keepScreenOn)
{
    LOGI("Window::SetKeepScreenOn called. keepScreenOn=%d", keepScreenOn);

    bool result = false; // SetKeepScreenOn(keepScreenOn);
    if (result) {
        return WMError::WM_OK;
    } else {
        LOGI("Window::SetKeepScreenOn: failed");
        return WMError::WM_ERROR_INVALID_WINDOW;
    }
}

ColorSpace Window::GetColorSpaceFromSurfaceGamut(GraphicColorGamut colorGamut) const
{
    for (auto& item : COLOR_SPACE_JS_TO_GAMUT_MAP) {
        if (item.second == colorGamut) {
            return item.first;
        }
    }
    return ColorSpace::COLOR_SPACE_DEFAULT;
}

GraphicColorGamut Window::GetSurfaceGamutFromColorSpace(ColorSpace colorSpace) const
{
    for (auto& item : COLOR_SPACE_JS_TO_GAMUT_MAP) {
        if (item.first == colorSpace) {
            return item.second;
        }
    }
    return GraphicColorGamut::GRAPHIC_COLOR_GAMUT_SRGB;
}

WMError Window::SetColorSpace(ColorSpace colorSpace)
{
    if (!surfaceNode_) {
        LOGE("Window::SetColorSpace called. surfaceNode_ is null");
        return WMError::WM_ERROR_NULLPTR;
    }
    auto surfaceGamut = GetSurfaceGamutFromColorSpace(colorSpace);
    LOGI("Window::SetColorSpace called. colorSpace=%{public}d, surfaceGamut=%{public}d", colorSpace, surfaceGamut);
    surfaceNode_->SetColorSpace(surfaceGamut);
    return WMError::WM_OK;
}

ColorSpace Window::GetColorSpace() const
{
    if (!surfaceNode_) {
        LOGE("Window::GetColorSpace called. surfaceNode_ is null");
        return ColorSpace::COLOR_SPACE_DEFAULT;
    }
    GraphicColorGamut gamut = surfaceNode_->GetColorSpace();
    ColorSpace colorSpace = GetColorSpaceFromSurfaceGamut(gamut);
    return colorSpace;
}

bool Window::IsKeepScreenOn()
{
    LOGI("Window::IsKeepScreenOn called.");

    return true; // IsKeepScreenOn();
}

WMError Window::SetSystemBarProperty(WindowType type, const SystemBarProperty& property)
{
    bool hide = !property.enable_;
    bool result = false;

    if (type == WindowType::WINDOW_TYPE_NAVIGATION_BAR) {
        result = false; // SetNavigationBarStatus(hide);
    } else if (type == WindowType::WINDOW_TYPE_STATUS_BAR) {
        result = false; // SetStatusBarStatus(hide);
        if (result) {
            g_IsStatusBarHide = hide;
        }
    } else {
        LOGE("The WindowType is not set to SystemBarProperty. The WindowType is %{public}d", type);
    }

    std::lock_guard<std::recursive_mutex> lock(g_sysBarPropMapMutex);
    sysBarPropMap_[type] = property;

    if (result) {
        return WMError::WM_OK;
    } else {
        LOGE("Window::SetSystemBarProperty: failed. The WindowType is %{public}d", type);
        return WMError::WM_ERROR_INVALID_WINDOW;
    }
}

void Window::SetRequestedOrientation(Orientation orientation)
{
    LOGI("Window::SetRequestedOrientation called.");
    bool result = false; // RequestOrientation(orientation);
    if (!result) {
        LOGI("Window::SetRequestedOrientation: failed");
    }
}

SystemBarProperty Window::GetSystemBarPropertyByType(WindowType type) const
{
    LOGI("Window::GetSystemBarPropertyByType called.");
    for (auto& it : sysBarPropMap_) {
        if (it.first == type) {
            return it.second;
        }
    }
}

void Window::ClearListenersById(uint32_t winId)
{
    std::lock_guard<std::recursive_mutex> lock(globalMutex_);
    ClearUselessListeners(lifecycleListeners_, winId);
}

WMError Window::RegisterLifeCycleListener(const sptr<IWindowLifeCycle>& listener)
{
    LOGD("Start register");
    std::lock_guard<std::recursive_mutex> lock(globalMutex_);
    return RegisterListener(lifecycleListeners_[GetWindowId()], listener);
}

WMError Window::UnregisterLifeCycleListener(const sptr<IWindowLifeCycle>& listener)
{
    LOGD("Start unregister");
    std::lock_guard<std::recursive_mutex> lock(globalMutex_);
    return UnregisterListener(lifecycleListeners_[GetWindowId()], listener);
}

WMError Window::RegisterTouchOutsideListener(const sptr<ITouchOutsideListener>& listener)
{
    LOGD("Start register TouchOutsideListener");
    std::lock_guard<std::recursive_mutex> lock(globalMutex_);
    return RegisterListener(touchOutsideListeners_[GetWindowId()], listener);
}

WMError Window::UnregisterTouchOutsideListener(const sptr<ITouchOutsideListener>& listener)
{
    LOGD("Start unregister TouchOutsideListener");
    std::lock_guard<std::recursive_mutex> lock(globalMutex_);
    return UnregisterListener(touchOutsideListeners_[GetWindowId()], listener);
}

WMError Window::RegisterSurfaceNodeListener(const sptr<IWindowSurfaceNodeListener>& listener)
{
    LOGI("Start register SurfaceNodeListener");
    std::lock_guard<std::recursive_mutex> lock(globalMutex_);
    return RegisterListener(surfaceNodeListeners_[GetWindowId()], listener);
}

WMError Window::UnregisterSurfaceNodeListener(const sptr<IWindowSurfaceNodeListener>& listener)
{
    LOGI("Start unregister SurfaceNodeListener");
    std::lock_guard<std::recursive_mutex> lock(globalMutex_);
    return UnregisterListener(surfaceNodeListeners_[GetWindowId()], listener);
}

template<typename T>
WMError Window::RegisterListener(std::vector<sptr<T>>& holder, const sptr<T>& listener)
{
    if (listener == nullptr) {
        LOGE("listener is nullptr");
        return WMError::WM_ERROR_NULLPTR;
    }
    if (std::find(holder.begin(), holder.end(), listener) != holder.end()) {
        LOGE("Listener already registered");
        return WMError::WM_OK;
    }
    holder.emplace_back(listener);
    return WMError::WM_OK;
}

template<typename T>
WMError Window::UnregisterListener(std::vector<sptr<T>>& holder, const sptr<T>& listener)
{
    if (listener == nullptr) {
        LOGE("listener could not be null");
        return WMError::WM_ERROR_NULLPTR;
    }
    holder.erase(std::remove_if(holder.begin(), holder.end(),
                     [listener](sptr<T> registeredListener) { return registeredListener == listener; }),
        holder.end());
    return WMError::WM_OK;
}

void Window::RequestVsync(const std::shared_ptr<VsyncCallback>& vsyncCallback)
{
    // stage model
    if (receiver_) {
        SetUpThreadInfo();
        auto callback = [vsyncCallback](int64_t timestamp, void*) { vsyncCallback->onCallback(timestamp, 0); };
        VSyncReceiver::FrameCallback fcb = {
            .userData_ = this,
            .callback_ = callback,
        };
        receiver_->RequestNextVSync(fcb);
        return;
    }
}

bool Window::CreateVSyncReceiver(std::shared_ptr<AppExecFwk::EventHandler> handler)
{
    if (receiver_) {
        return true;
    }
    auto& rsClient = Rosen::RSInterfaces::GetInstance();
    receiver_ = rsClient.CreateVSyncReceiver("Window_OHOS", handler);
    VsyncError ret = receiver_->Init();
    if (ret) {
        LOGE("Window_OHOS: vsync receiver init failed: %{public}d", ret);
        return false;
    }
    return true;
}

void Window::RequestNextVsync(std::function<void(int64_t, void*)> callback)
{
    if (!receiver_) {
        return;
    }
    VSyncReceiver::FrameCallback fcb = {
        .userData_ = this,
        .callback_ = callback,
    };
    receiver_->RequestNextVSync(fcb);
}

void Window::CreateSurfaceNode(void* nativeWindow)
{
    struct Rosen::RSSurfaceNodeConfig rsSurfaceNodeConfig = { .SurfaceNodeName = "keels_surface",
        .additionalData = nativeWindow };
    surfaceNode_ = Rosen::RSSurfaceNode::Create(rsSurfaceNodeConfig);

    if (!uiContent_) {
        LOGE("Window Notify uiContent_ Surface Created, uiContent_ is nullptr, delay notify.");
    } else {
        LOGI("Window Notify uiContent_ Surface Created");
        uiContent_->NotifySurfaceCreated();
    }
    delayNotifySurfaceCreated_ = true;

    auto surfaceNodeListeners = GetListeners<IWindowSurfaceNodeListener>();
    for (auto& listener : surfaceNodeListeners) {
        if (listener != nullptr) {
            listener->OnSurfaceNodeCreated();
        }
    }
}

void Window::NotifySurfaceChanged(int32_t width, int32_t height, float density)
{
    rect_.width_ = width;
    rect_.height_ = height;
    NotifySizeChange(rect_);
    if (!surfaceNode_) {
        LOGE("Window Notify Surface Changed, surfaceNode_ is nullptr!");
        return;
    }
    LOGI("Window Notify Surface Changed wh:[%{public}d, %{public}d]", width, height);
    surfaceWidth_ = width;
    surfaceHeight_ = height;
    density_ = density;
    surfaceNode_->SetBoundsWidth(surfaceWidth_);
    surfaceNode_->SetBoundsHeight(surfaceHeight_);
    if (!uiContent_) {
        LOGW("Window Notify uiContent_ Surface Changed, uiContent_ is nullptr, delay notify.");
    } else {
        Ace::ViewportConfig config;
        config.SetDensity(density_);
        config.SetSize(surfaceWidth_, surfaceHeight_);
        LOGI("Window Notify uiContent_ Surface Changed %{public}s", config.ToString().c_str());
        uiContent_->UpdateViewportConfig(config, WindowSizeChangeReason::RESIZE);
    }
    delayNotifySurfaceChanged_ = true;

    auto surfaceNodeListeners = GetListeners<IWindowSurfaceNodeListener>();
    for (auto& listener : surfaceNodeListeners) {
        if (listener != nullptr) {
            listener->OnSurfaceNodeChanged(width, height, density);
        }
    }
}

void Window::NotifyKeyboardHeightChanged(int32_t height)
{
    g_KeyboardHeight = height;
    auto occupiedAreaChangeListeners = GetListeners<IOccupiedAreaChangeListener>();
    for (auto& listener : occupiedAreaChangeListeners) {
        if (listener != nullptr) {
            Rect rect = { 0, 0, 0, height };
            listener->OnSizeChange(rect, OccupiedAreaType::TYPE_INPUT);
        }
    }
}

void Window::NotifySizeChange(Rect rect)
{
    auto windowChangeListeners = GetListeners<IWindowChangeListener>();
    for (auto& listener : windowChangeListeners) {
        if (listener != nullptr) {
            listener->OnSizeChange(rect);
        }
    }
}

void Window::NotifyTouchOutside()
{
    auto touchOutsideListeners = GetListeners<ITouchOutsideListener>();
    for (auto& listener : touchOutsideListeners) {
        if (listener != nullptr) {
            listener->OnTouchOutside();
        }
    }
}

void Window::SubWindowHide()
{
    NotifyAfterBackground();
}

void Window::NotifySurfaceDestroyed()
{
    surfaceNode_ = nullptr;

    if (!uiContent_) {
        LOGW("Window Notify Surface Destroyed, uiContent_ is nullptr, delay notify.");
        delayNotifySurfaceDestroyed_ = true;
    } else {
        LOGI("Window Notify uiContent_ Surface Destroyed");
        uiContent_->NotifySurfaceDestroyed();
    }

    auto surfaceNodeListeners = GetListeners<IWindowSurfaceNodeListener>();
    for (auto& listener : surfaceNodeListeners) {
        if (listener != nullptr) {
            listener->OnSurfaceNodeDestroyed();
        }
    }
}

void Window::WindowFocusChanged(bool hasWindowFocus)
{
    if (!uiContent_) {
        LOGW("Window::Focus uiContent_ is nullptr");
        return;
    }
    if (hasWindowFocus) {
        LOGI("Window(%{public}s): notify uiContent Focus", GetWindowName().c_str());
        uiContent_->Focus();
        NotifyAfterActive();
        isForground_ = true;
        isFocused_ = true;

        if (IsSubWindow() || subWindowMap_.count(GetWindowId()) == 0) {
            return;
        }
        auto windows = subWindowMap_.at(GetWindowId());
        for (auto const& window : windows) {
            if (!window->IsWindowShow()) {
                window->NotifyAfterInactive();
            }
        }
    } else {
        LOGI("Window(%{public}s): notify uiContent UnFocus", GetWindowName().c_str());
        uiContent_->UnFocus();
        NotifyAfterInactive();
        isForground_ = false;
        isFocused_ = false;
    }
}

void Window::Foreground()
{
    if (!uiContent_) {
        LOGW("Window::Foreground uiContent_ is nullptr");
        return;
    }
    LOGI("Window: notify uiContent Foreground");
    uiContent_->Foreground();
    NotifyAfterForeground();
    isForground_ = true;
}

void Window::Background()
{
    if (!uiContent_) {
        LOGW("Window::Background uiContent_ is nullptr");
        return;
    }
    LOGI("Window: notify uiContent Background");
    uiContent_->Background();
    NotifyAfterBackground();
    isForground_ = false;
}

bool Window::ProcessBackPressed()
{
    if (!uiContent_) {
        LOGW("Window::ProcessBackPressed uiContent_ is nullptr");
        return false;
    }
    return uiContent_->ProcessBackPressed();
}

bool Window::ProcessBasicEvent(const std::vector<Ace::TouchEvent>& touchEvents)
{
    if (!uiContent_) {
        LOGW("Window::ProcessBasicEvent uiContent_ is nullptr");
        return false;
    }
    return uiContent_->ProcessBasicEvent(touchEvents);
}

namespace {

// TODO: assume the event handler is on single thread for now
std::unordered_map<int32_t, int64_t> g_pointerDownTimes;

int32_t ConvertPointerAction(OH_NativeXComponent_TouchEventType type)
{
    switch (type) {
        case OH_NATIVEXCOMPONENT_DOWN:
            return MMI::PointerEvent::POINTER_ACTION_DOWN;
        case OH_NATIVEXCOMPONENT_UP:
            return MMI::PointerEvent::POINTER_ACTION_UP;
        case OH_NATIVEXCOMPONENT_MOVE:
            return MMI::PointerEvent::POINTER_ACTION_MOVE;
        case OH_NATIVEXCOMPONENT_CANCEL:
            return MMI::PointerEvent::POINTER_ACTION_CANCEL;
        default:
            LOGW("ConvertPointerAction unknown type ret=%{public}d", static_cast<int32_t>(type));
            return MMI::PointerEvent::POINTER_ACTION_UNKNOWN;
    }
}

int32_t MapToolType(OH_NativeXComponent_TouchPointToolType toolType)
{
    switch (toolType) {
        case OH_NATIVEXCOMPONENT_TOOL_TYPE_FINGER:
            return MMI::PointerEvent::TOOL_TYPE_FINGER;
        case OH_NATIVEXCOMPONENT_TOOL_TYPE_PEN:
            return MMI::PointerEvent::TOOL_TYPE_PEN;
        case OH_NATIVEXCOMPONENT_TOOL_TYPE_RUBBER:
            return MMI::PointerEvent::TOOL_TYPE_RUBBER;
        case OH_NATIVEXCOMPONENT_TOOL_TYPE_BRUSH:
            return MMI::PointerEvent::TOOL_TYPE_BRUSH;
        case OH_NATIVEXCOMPONENT_TOOL_TYPE_PENCIL:
            return MMI::PointerEvent::TOOL_TYPE_PENCIL;
        case OH_NATIVEXCOMPONENT_TOOL_TYPE_AIRBRUSH:
            return MMI::PointerEvent::TOOL_TYPE_AIRBRUSH;
        case OH_NATIVEXCOMPONENT_TOOL_TYPE_MOUSE:
            return MMI::PointerEvent::TOOL_TYPE_MOUSE;
        case OH_NATIVEXCOMPONENT_TOOL_TYPE_LENS:
            return MMI::PointerEvent::TOOL_TYPE_LENS;
        default:
            LOGW("MapToolType unknown type ret=%{public}d", static_cast<int32_t>(toolType));
            return MMI::PointerEvent::TOOL_TYPE_FINGER;
    }
}

int32_t QueryPointerToolType(OH_NativeXComponent* component, uint32_t index)
{
    if (component == nullptr) {
        return MMI::PointerEvent::TOOL_TYPE_FINGER;
    }
    OH_NativeXComponent_TouchPointToolType toolType = OH_NATIVEXCOMPONENT_TOOL_TYPE_FINGER;
    int32_t ret = OH_NativeXComponent_GetTouchPointToolType(component, index, &toolType);
    if (ret != 0) {
        LOGE("OH_NativeXComponent_GetTouchPointToolType failed ret=%{public}d", ret);
    }
    return MapToolType(toolType);
}

int32_t MapSourceType(OH_NativeXComponent_EventSourceType sourceType)
{
    switch (sourceType) {
        case OH_NATIVEXCOMPONENT_SOURCE_TYPE_MOUSE:
            return MMI::PointerEvent::SOURCE_TYPE_MOUSE;
        case OH_NATIVEXCOMPONENT_SOURCE_TYPE_TOUCHSCREEN:
            return MMI::PointerEvent::SOURCE_TYPE_TOUCHSCREEN;
        case OH_NATIVEXCOMPONENT_SOURCE_TYPE_TOUCHPAD:
            return MMI::PointerEvent::SOURCE_TYPE_TOUCHPAD;
        case OH_NATIVEXCOMPONENT_SOURCE_TYPE_JOYSTICK:
            return MMI::PointerEvent::SOURCE_TYPE_JOYSTICK;
        default:
            return MMI::PointerEvent::SOURCE_TYPE_UNKNOWN;
    }
}

int32_t QueryPointerSourceType(OH_NativeXComponent* component, int32_t pointerId)
{
    if (component == nullptr) {
        return MMI::PointerEvent::SOURCE_TYPE_TOUCHSCREEN;
    }
    OH_NativeXComponent_EventSourceType sourceType = OH_NATIVEXCOMPONENT_SOURCE_TYPE_UNKNOWN;
    int32_t ret = OH_NativeXComponent_GetTouchEventSourceType(component, pointerId, &sourceType);
    if (ret != 0) {
        LOGE("OH_NativeXComponent_GetTouchEventSourceType failed ret=%{public}d", ret);
    }
    return MapSourceType(sourceType);
}

} // namespace

bool ProcessOhosPointerEvent(OH_NativeXComponent* component, const OH_NativeXComponent_TouchEvent& touchEvent)
{
    if (!ohosWindow) {
        LOGE("ohosWindow is nullptr");
        return false;
    }
    return ohosWindow->ProcessPointerEvent(component, touchEvent);
}

bool Window::ProcessPointerEvent(OH_NativeXComponent* component, const OH_NativeXComponent_TouchEvent& touchEvent)
{
    if (!uiContent_) {
        LOGE("Window::ProcessPointerEvent uiContent_ is nullptr");
        return false;
    }
    auto pointerEvent = Keels::MMI::PointerEvent::Create();
    if (!pointerEvent) {
        LOGE("PointerEvent::Create failed");
        return false;
    }

    if (touchEvent.numPoints == 0) {
        LOGW("OH_NativeXComponent_GetTouchEvent numPoints 0");
        return false;
    }

    const int32_t pointerAction = ConvertPointerAction(touchEvent.type);
    if (pointerAction == MMI::PointerEvent::POINTER_ACTION_UNKNOWN) {
        LOGE("Unsupported touch action type=%{public}d", static_cast<int32_t>(touchEvent.type));
        return false;
    }

    pointerEvent->SetPointerAction(pointerAction);
    pointerEvent->SetPointerId(touchEvent.id);
    pointerEvent->SetDeviceId(static_cast<int32_t>(touchEvent.deviceId)); // 64bit -> 32bit
    pointerEvent->SetActionTime(touchEvent.timeStamp);
    pointerEvent->SetFingerCount(static_cast<int32_t>(touchEvent.numPoints));
    pointerEvent->SetSourceType(QueryPointerSourceType(component, touchEvent.id));
    pointerEvent->SetTargetDisplayId(0); // not available

    for (uint32_t index = 0; index < touchEvent.numPoints; ++index) {
        const auto& point = touchEvent.touchPoints[index];
        MMI::PointerEvent::PointerItem item;
        item.SetPointerId(point.id);
        item.SetOriginPointerId(point.id); // not available
        item.SetDeviceId(static_cast<int32_t>(touchEvent.deviceId));

        const int32_t windowX = static_cast<int32_t>(std::lround(point.x));
        const int32_t windowY = static_cast<int32_t>(std::lround(point.y));
        const int32_t displayX = static_cast<int32_t>(std::lround(point.screenX));
        const int32_t displayY = static_cast<int32_t>(std::lround(point.screenY));
        const int32_t contactSize = static_cast<int32_t>(std::lround(point.size));

        item.SetWindowX(windowX);
        item.SetWindowY(windowY);
        item.SetWindowXPos(static_cast<double>(point.x));
        item.SetWindowYPos(static_cast<double>(point.y));
        item.SetDisplayX(displayX);
        item.SetDisplayY(displayY);
        item.SetDisplayXPos(point.screenX);
        item.SetDisplayYPos(point.screenY);
        item.SetWidth(contactSize);
        item.SetHeight(contactSize);
        item.SetPressure(static_cast<double>(point.force));
        item.SetToolType(QueryPointerToolType(component, index));
        // TODO: other fields are not available

        if (pointerAction == MMI::PointerEvent::POINTER_ACTION_DOWN && point.id == touchEvent.id) {
            g_pointerDownTimes[point.id] = point.timeStamp;
        }
        auto downIter = g_pointerDownTimes.find(point.id);
        const int64_t downTime = (downIter != g_pointerDownTimes.end()) ? downIter->second : point.timeStamp;
        item.SetDownTime(downTime);

        bool pressed = point.isPressed;
        if (pointerAction == MMI::PointerEvent::POINTER_ACTION_DOWN && point.id == touchEvent.id) {
            pressed = true;
        }
        if ((pointerAction == MMI::PointerEvent::POINTER_ACTION_UP ||
                pointerAction == MMI::PointerEvent::POINTER_ACTION_CANCEL) &&
            point.id == touchEvent.id) {
            pressed = false;
            g_pointerDownTimes.erase(point.id);
        }
        if (pointerAction == MMI::PointerEvent::POINTER_ACTION_CANCEL) {
            pressed = false;
        }
        item.SetPressed(pressed);

        pointerEvent->AddPointerItem(item);
    }

    if (pointerAction == MMI::PointerEvent::POINTER_ACTION_CANCEL) {
        g_pointerDownTimes.clear();
    }

    if (g_pointerDownTimes.size() > 10) { // assume > 10 is too large
        LOGW("Window::ProcessPointerEvent g_pointerDownTimes leak risk");
    }

#ifdef ENABLE_DRAG_FRAMEWORK
    Ace::DragState dragState;
    Ace::InteractionInterface::GetInstance()->GetDragState(dragState);
    if (dragState == Ace::DragState::START) {
        static_cast<Ace::InteractionImpl*>(Ace::InteractionInterface::GetInstance())->UpdatePointAction(pointerEvent);
    }
#endif
    return uiContent_->ProcessPointerEvent(pointerEvent);
}

bool Window::ProcessMouseEvent(const std::vector<uint8_t>& data)
{
    if (!uiContent_) {
        LOGW("Window::ProcessMouseEvent uiContent_ is nullptr");
        return false;
    }
    return uiContent_->ProcessMouseEvent(data);
}

bool Window::ProcessKeyEvent(int32_t keyCode, int32_t keyAction, int32_t repeatTime, int64_t timeStamp,
    int64_t timeStampStart, int32_t source, int32_t deviceId, int32_t metaKey)
{
    if (!uiContent_) {
        LOGW("Window::ProcessKeyEvent uiContent_ is nullptr");
        return false;
    }
    Ace::KeyCode aceKeyCode = KeyCodeToAceKeyCode(keyCode);
    return uiContent_->ProcessKeyEvent(
        static_cast<int32_t>(aceKeyCode), keyAction, repeatTime, timeStamp, timeStampStart, metaKey, source, deviceId);
}

void Window::DelayNotifyUIContentIfNeeded()
{
    if (!uiContent_) {
        LOGE("Window Delay Notify uiContent_ is nullptr!");
        return;
    }
    if (delayNotifySurfaceCreated_) {
        LOGD("Window Delay Notify uiContent_ Surface Created");
        uiContent_->NotifySurfaceCreated();
    }
    if (delayNotifySurfaceChanged_) {
        LOGD("Window Delay Notify uiContent_ Surface Changed wh:[%{public}d, %{public}d]", surfaceWidth_,
            surfaceHeight_);
        Ace::ViewportConfig config;
        config.SetDensity(density_);
        config.SetSize(surfaceWidth_, surfaceHeight_);
        config.SetOrientation(surfaceHeight_ >= surfaceWidth_ ? 0 : 1);
        uiContent_->UpdateViewportConfig(config, WindowSizeChangeReason::RESIZE);
    }
    if (delayNotifySurfaceDestroyed_) {
        LOGD("Window Delay Notify uiContent_ Surface Destroyed");
        uiContent_->NotifySurfaceDestroyed();
        delayNotifySurfaceDestroyed_ = false;
    }
}

WMError Window::SetUIContent(const std::string& contentInfo, bool isdistributed,
    AbilityRuntime::Platform::Ability* ability, bool loadContentByName)
{
    using namespace Keels::Ace::Platform;
    (void)ability;
    if (uiContent_) {
        uiContent_->Destroy();
    }
    std::unique_ptr<UIContent> uiContent;
    uiContent = UIContent::Create(context_.get());
    if (uiContent == nullptr) {
        return WMError::WM_ERROR_NULLPTR;
    }
    if (loadContentByName) {
        uiContent->InitializeByName(this, contentInfo);
    } else {
        uiContent->Initialize(this, contentInfo);
    }
    // make uiContent available after Initialize/Restore
    uiContent_ = std::move(uiContent);
    DelayNotifyUIContentIfNeeded();
    uiContent_->Foreground();
    return WMError::WM_OK;
}

UIContent* Window::GetUIContent()
{
    return uiContent_.get();
}

void Window::ReleaseWindowView()
{
    if (windowView_ == nullptr) {
        return;
    }
    // TBD
    windowView_ = nullptr;
}

void Window::UpdateConfiguration(const std::shared_ptr<Keels::AbilityRuntime::Platform::Configuration>& config)
{
    if (uiContent_ != nullptr) {
        LOGI("Window::UpdateConfiguration called.");
        uiContent_->UpdateConfiguration(config);
    }
}

void Window::SetUpThreadInfo() {}

WMError Window::SetLayoutFullScreen(bool status)
{
    return WMError::WM_OK;
}

WMError Window::SetSpecificBarProperty(WindowType type, const SystemBarProperty& property)
{
    bool hide = !property.enable_;
    bool result = false;

    if (type == WindowType::WINDOW_TYPE_STATUS_BAR) {
        result = false; // SetStatusBarStatus(hide);
        if (result) {
            g_IsStatusBarHide = hide;
        }
    } else if (type == WindowType::WINDOW_TYPE_NAVIGATION_BAR) {
        result = false; // SetNavigationBarStatus(hide);
    } else if (type == WindowType::WINDOW_TYPE_NAVIGATION_INDICATOR) {
        result = false; // SetNavigationIndicatorStatus(hide);
        if (result) {
            g_IsNavigationIndicatorShow = property.enable_;
        }
    } else {
        LOGE("The WindowType is not set to SpecificBarProperty. The WindowType is %{public}d", type);
    }

    std::lock_guard<std::recursive_mutex> lock(g_sysBarPropMapMutex);
    sysBarPropMap_[type] = property;

    if (result) {
        return WMError::WM_OK;
    } else {
        LOGE("Window::SetSpecificBarProperty: failed. The WindowType is %{public}d", type);
        return WMError::WM_ERROR_INVALID_WINDOW;
    }
}

Rect Window::GetTopRect(const Rect& safeAreaRect)
{
    auto statusBarHeight = false; // GetStatusBarHeight();
    if (g_IsFullScreen && g_IsStatusBarHide || statusBarHeight == 0) {
        return EMPTY_RECT;
    }

    Rect rect = EMPTY_RECT;
    auto orientationType = false; // GetScreenOrientation();
    if (orientationType == ORIENTATION_PORTRAIT) {
        rect.width_ = safeAreaRect.width_;
        rect.height_ = statusBarHeight;
    } else if (!g_IsStatusBarHide) {
        rect.width_ = (safeAreaRect.posX_ > 0) ? (safeAreaRect.width_ + safeAreaRect.posX_) : safeAreaRect.width_;
        rect.height_ = statusBarHeight;
    }
    return rect;
}

Rect Window::GetLeftRect(const Rect& safeAreaRect)
{
    Rect rect = EMPTY_RECT;
    return rect;
}

Rect Window::GetRightRect(const Rect& safeAreaRect)
{
    Rect rect = EMPTY_RECT;
    return rect;
}

Rect Window::GetBottomRect(const Rect& safeAreaRect)
{
    Rect rect = EMPTY_RECT;
    return rect;
}

void Window::GetCutoutRect(const Rect& safeAreaRect, AvoidArea& avoidArea)
{
    auto cutoutBarHeight = false; // GetCutoutBarHeight();
    if (cutoutBarHeight == 0) {
        return;
    }
    auto orientationType = false; // GetScreenOrientation();
    if (orientationType == ORIENTATION_PORTRAIT) {
        avoidArea.topRect_ = GetTopRect(safeAreaRect);
    } else {
        orientationType == ORIENTATION_LANDSCAPE ? avoidArea.leftRect_ = GetLeftRect(safeAreaRect)
                                                 : avoidArea.rightRect_ = GetRightRect(safeAreaRect);
    }
}

WMError Window::GetAvoidAreaByType(AvoidAreaType type, AvoidArea& avoidArea)
{
    return WMError::WM_OK;
}

WMError Window::Hide()
{
    LOGI("Window::Hide called.");
    if (GetWindowName().empty()) {
        LOGI("Window::Hide called failed due to null option");
        return WMError::WM_ERROR_INVALID_WINDOW;
    }

    bool result = false; // Hide(GetWindowName());
    if (result) {
        NotifyAfterBackground();
        return WMError::WM_OK;
    } else {
        return WMError::WM_ERROR_INVALID_WINDOW;
    }
}

WMError Window::SetFocusable(bool isFocusable)
{
    LOGI("Window::SetFocusable called. isFocusable=%{public}d", isFocusable);
    bool result = false; // SetFocusable(this->GetWindowName(), isFocusable);
    if (result) {
        LOGI("Window::SetFocusable: success");
        return WMError::WM_OK;
    } else {
        LOGI("Window::SetFocusable: failed");
        return WMError::WM_ERROR_INVALID_WINDOW;
    }
}

WMError Window::SetTouchable(bool isTouchable)
{
    LOGI("Window::SetTouchable called. isTouchable=%{public}d", isTouchable);
    bool result = false; // SetTouchable(GetWindowName(), isTouchable);
    if (result) {
        LOGI("Window::SetTouchable: success");
        return WMError::WM_OK;
    } else {
        LOGI("Window::SetTouchable: failed");
        return WMError::WM_ERROR_INVALID_WINDOW;
    }
}

bool Window::RequestFocus()
{
    bool result = false; // RequestFocus(GetWindowName());
    LOGI("Window::RequestFocus return %{public}d", result);
    return result;
}

bool Window::IsFocused()
{
    LOGI("Window::IsFocused called(%{public}s). isFocused_=%{public}d", GetWindowName().c_str(), isFocused_);
    return isFocused_;
}

WMError Window::SetTouchHotAreas(const std::vector<Rect>& rects)
{
    LOGI("Window::SetTouchHotAreas called");
    if (rects.empty()) {
        LOGI("rects is empty");
        return WMError::WM_ERROR_INVALID_PARAM;
    }

    bool result = false; // SetTouchHotAreas(GetWindowName(), rects);
    if (result) {
        LOGI("Window::SetTouchable: success");
        return WMError::WM_OK;
    } else {
        LOGI("Window::SetTouchable: failed");
        return WMError::WM_ERROR_INVALID_WINDOW;
    }
}

WMError Window::SetFullScreen(bool status)
{
    LOGI("Window::SetFullScreen called. status=%{public}d", status);
    bool result = false; // SetFullScreen(GetWindowName(), status);
    if (result) {
        LOGI("Window::SetFullScreen: success");
        return WMError::WM_OK;
    } else {
        LOGI("Window::SetFullScreen: failed");
        return WMError::WM_ERROR_INVALID_WINDOW;
    }
}

WMError Window::SetOnTop(bool status)
{
    LOGI("Window::SetOnTop called. status=%{public}d", status);
    bool result = false; // SetOnTop(GetWindowName(), status);
    if (result) {
        LOGI("Window::SetOnTop: success");
        return WMError::WM_OK;
    } else {
        LOGI("Window::SetOnTop: failed");
        return WMError::WM_ERROR_INVALID_WINDOW;
    }
}

void MountThirdPartyUIContent(const std::shared_ptr<Window>& window)
{
    LOGE("MountThirdPartyUIContent not implemented yet");
}

void Window::MountThirdPartyUIRoot(const void* uiRoot)
{
    uiContent_->MountThirdPartyUIRoot(uiRoot);
}

void Window::UnmountThirdPartyUIRoot()
{
    uiContent_->UnmountThirdPartyUIRoot();
}
} // namespace Keels::Rosen
