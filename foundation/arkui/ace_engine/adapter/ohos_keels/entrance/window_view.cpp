#include "window_view.h"

#include <hilog/log.h>

#include <stdio.h>
void LTF_print(const char*);
extern char buffer[1024];

namespace Keels {
namespace Rosen {
void RestRsRenderThreadWaitingFlag();
void WaitForRSRenderThreadInit();
void StopRSRenderThread();
} // namespace Rosen
namespace Ace::NG {
void OhosInitializeRenderPipeline();
void OhosResetNodeId();
} // namespace Ace::NG
} // namespace Keels

namespace {
const constexpr char KEELS_XCOMPONENT_PREFIX[] = "Keels_XComponent_";
const constexpr char KEELS_OHOS_WINDOW_SUFFIX[] = "_Keels_OHOS_Window";
const constexpr uint32_t KEELS_XCOMPONENT_BACKGROUND_COLOR = 0xFFFFFFFF;
} // namespace

namespace Keels::Ace::Platform {
WindowViewManager::WindowViewManager()
{
    if (isNativeAPIInitialized_) {
        return;
    }
    OH_ArkUI_GetModuleInterface(ARKUI_NATIVE_NODE, ArkUI_NativeNodeAPI_1, api_);
    callback_.OnSurfaceCreated = OnSurfaceCreated;
    callback_.OnSurfaceChanged = OnSurfaceChanged;
    callback_.OnSurfaceDestroyed = OnSurfaceDestroyed;
    callback_.DispatchTouchEvent = DispatchTouchEvent;
    isNativeAPIInitialized_ = true;
}

WindowViewManager& WindowViewManager::GetInstance()
{
    static WindowViewManager inst{};
    return inst;
}

ArkUI_NativeNodeAPI_1* WindowViewManager::GetNodeApi()
{
    return GetInstance().api_;
}

OH_NativeXComponent_Callback* WindowViewManager::GetXComponentCallback()
{
    return &GetInstance().callback_;
}

std::string WindowViewManager::CreateOrGetXComponentId(OH_NativeXComponent* component)
{
    if (component == nullptr) {
        std::string xCompnentId = KEELS_XCOMPONENT_PREFIX + std::to_string(GetInstance().windowCnt_++);
        sprintf(buffer, "[WindowViewManager::CreateOrGetWindowName][component:%p][xCompnentId:%s]", component,xCompnentId.c_str());
        LTF_print(buffer);
        return xCompnentId;
    }
    char id[OH_XCOMPONENT_ID_LEN_MAX + 1]{};
    size_t size = OH_XCOMPONENT_ID_LEN_MAX + 1;
    auto errCode = OH_NativeXComponent_GetXComponentId(component, id, &size);
    sprintf(buffer, "[WindowViewManager::CreateOrGetWindowName][component:%p][xCompnentId:%s]", component,id);
    LTF_print(buffer);
    if (errCode != 0) {
        // [TODO] log error
        return "";
    }
    return std::string{id, size};
}

std::shared_ptr<Rosen::Window> WindowViewManager::GetWindow(OH_NativeXComponent* component)
{
    auto xComponentId = WindowViewManager::CreateOrGetXComponentId(component);
    return Rosen::Window::FindWindow(xComponentId + KEELS_OHOS_WINDOW_SUFFIX);
}

void WindowViewManager::RegisterWindowView(OH_NativeXComponent* component, WindowView* windowView)
{
    auto ret = GetInstance().componentToWindowViewMap_.emplace(component, windowView);
    if (!ret.second) {
        // [TOOD] log error
    }
}

void WindowViewManager::UnregisterWindowView(OH_NativeXComponent* component)
{
    GetInstance().componentToWindowViewMap_.erase(component);
}

void WindowViewManager::OnSurfaceCreated(OH_NativeXComponent* component, void* window)
{
    sprintf(buffer, "[WindowView::OnSurfaceCreated][called][component:%p][window:%p]", component,window);
    LTF_print(buffer);
    // GetInstance().isSelfRenderingReady_ = false;
    if (BeforeSurfaceCreated(component, window)) {
        sprintf(buffer, "[WindowView::OnSurfaceCreated][skiped][component:%p][window:%p]", component,window);
        LTF_print(buffer);
        return;
    }
    auto rsWindow = WindowViewManager::GetWindow(component);
    if (rsWindow == nullptr) {
        // [TODO] log error
        return;
    }
    Keels::Rosen::RestRsRenderThreadWaitingFlag();
    rsWindow->SetUIContent("EntryView", false, nullptr, false);
    rsWindow->CreateSurfaceNode(window);
    uint64_t width, height;
    OH_NativeXComponent_GetXComponentSize(component, window, &width, &height);
    rsWindow->NotifySurfaceChanged(width, height, Keels::Ace::SystemProperties::GetResolution());
    Keels::Rosen::WaitForRSRenderThreadInit();
    Keels::Ace::NG::OhosInitializeRenderPipeline();
    auto it = GetInstance().componentToWindowViewMap_.find(component);
    if (it == GetInstance().componentToWindowViewMap_.end() || it->second == nullptr) {
        // [TODO] log error
        return;
    }
    it->second->isReady_ = true;
    sprintf(buffer, "[WindowView::OnSurfaceCreated][windowView is ready:%p]",it->second);
    LTF_print(buffer);
    // GetInstance().isSelfRenderingReady_ = true;
}

void WindowViewManager::OnSurfaceChanged(OH_NativeXComponent* component, void* window)
{
    sprintf(buffer, "[WindowView::OnSurfaceChanged][called][component:%p][window:%p]", component,window);
    LTF_print(buffer);
    auto rsWindow = WindowViewManager::GetWindow(component);
    if (rsWindow == nullptr) {
        // [TODO] log error
        return;
    }
    uint64_t width, height;
    OH_NativeXComponent_GetXComponentSize(component, window, &width, &height);
    rsWindow->NotifySurfaceChanged(width, height, Keels::Ace::SystemProperties::GetResolution());
}

void WindowViewManager::OnSurfaceDestroyed(OH_NativeXComponent* component, void* window)
{
    sprintf(buffer, "[WindowView::OnSurfaceDestroyed][called][component:%p][window:%p]", component,window);
    LTF_print(buffer);
    auto rsWindow = WindowViewManager::GetWindow(component);
    if (rsWindow == nullptr) {
        // [TODO] log error
        return;
    }
    Keels::Rosen::StopRSRenderThread();
    rsWindow->NotifySurfaceDestroyed();
    rsWindow->Destroy();
    Keels::Ace::NG::OhosResetNodeId();
    AfterSurfaceDestroyed(component, window);
}

void WindowViewManager::DispatchTouchEvent(OH_NativeXComponent* component, void* window)
{
    sprintf(buffer, "[WindowView::DispatchTouchEvent][called][component:%p][window:%p]", component,window);
    LTF_print(buffer);
    auto rsWindow = WindowViewManager::GetWindow(component);
    if (rsWindow == nullptr) {
        // [TODO] log error
        return;
    }
    OH_NativeXComponent_TouchEvent touchEvent{};
    int32_t ret = OH_NativeXComponent_GetTouchEvent(component, window, &touchEvent);
    if (ret != 0) {
        // [TODO] log error
        return;
    }
    if (rsWindow->ProcessPointerEvent(component, touchEvent)) {
        // [TODO] log error
    }
}

bool WindowViewManager::BeforeSurfaceCreated(OH_NativeXComponent* component, void* window)
{
    auto& xcInfoList = GetInstance().xComponentList_;
    xcInfoList.remove_if([component, window](const XcInfo& xcInfo) { 
        return component == xcInfo.component && window == xcInfo.window;
    });
    xcInfoList.emplace_back(component, window);
    // if there's any other component and window not been destroyed, return true to skip OnSurfaceCreated this time
    return xcInfoList.size() != 1;
}

void WindowViewManager::AfterSurfaceDestroyed(OH_NativeXComponent* component, void* window)
{
    auto& xcInfoList = GetInstance().xComponentList_;
    xcInfoList.remove_if([component, window](const XcInfo& xcInfo) { 
        return component == xcInfo.component && window == xcInfo.window;
    });
    if (!xcInfoList.empty()) {
        OnSurfaceCreated(xcInfoList.back().component, xcInfoList.back().window);
    }
}

WindowView::WindowView()
{
    Initialize();
}

WindowView::~WindowView()
{
    Release();
}

ArkUI_NodeHandle WindowView::GetNodeHandle() const
{
    return xComponent_;
}

bool WindowView::IsReady() const {
    return isReady_;
}

void WindowView::Initialize()
{
    sprintf(buffer, "[WindowView::Initialize][called]");
    LTF_print(buffer);
    auto api = WindowViewManager::GetNodeApi();
    if (api == nullptr) {
        // [TODO] log error
        return;
    }

    auto xComponentId = WindowViewManager::CreateOrGetXComponentId();
    Rosen::Window::Create(xComponentId + KEELS_OHOS_WINDOW_SUFFIX);

    xComponent_ = api->createNode(ARKUI_NODE_XCOMPONENT);
    if (xComponent_ == nullptr) {
        // [TODO] log error
        sprintf(buffer, "[WindowView::Initialize][xComponent_:%p]",xComponent_);
        LTF_print(buffer);
        return;
    }

    ArkUI_NumberValue typeValue[] = {{.u32 = ARKUI_XCOMPONENT_TYPE_SURFACE}};
    ArkUI_AttributeItem typeItem = {typeValue, sizeof(typeValue) / sizeof(ArkUI_NumberValue)};
    api->setAttribute(xComponent_, NODE_XCOMPONENT_TYPE, &typeItem);

    ArkUI_AttributeItem idItem = {.string = xComponentId.c_str()};
    api->setAttribute(xComponent_, NODE_XCOMPONENT_ID, &idItem);

    ArkUI_NumberValue focusableValue[] = {{.i32 = 1}};
    ArkUI_AttributeItem focusableItem = {focusableValue, sizeof(focusableValue) / sizeof(ArkUI_NumberValue)};
    api->setAttribute(xComponent_, NODE_FOCUSABLE, &focusableItem);

    ArkUI_NumberValue bgColorValue[] = {{.u32 = KEELS_XCOMPONENT_BACKGROUND_COLOR}};
    ArkUI_AttributeItem bgColorItem = {bgColorValue, sizeof(bgColorValue) / sizeof(ArkUI_NumberValue)};
    api->setAttribute(xComponent_, NODE_BACKGROUND_COLOR, &bgColorItem);

    component_ = OH_NativeXComponent_GetNativeXComponent(xComponent_);
    if (component_ == nullptr) {
        // [TODO] log error
        sprintf(buffer, "[WindowView::Initialize][OH_NativeXComponent_GetNativeXComponent failed]");
        LTF_print(buffer);
        return;
    }
    auto err = OH_NativeXComponent_RegisterCallback(component_, WindowViewManager::GetXComponentCallback());
    if (err != 0) {
        // [TODO] log error
        sprintf(buffer, "[WindowView::Initialize][OH_NativeXComponent_RegisterCallback failed]");
        LTF_print(buffer);
    }

    sprintf(buffer, "[WindowView::Initialize][xComponent_:%p][component_:%p]", xComponent_, component_);
    LTF_print(buffer);
    WindowViewManager::RegisterWindowView(component_, this);
}

void WindowView::Release()
{
    WindowViewManager::UnregisterWindowView(component_);
    if (xComponent_ != nullptr) {
        WindowViewManager::GetNodeApi()->disposeNode(xComponent_);
        sprintf(buffer, "[WindowView::Release][xComponent_:%p][component_:%p]", xComponent_, component_);
        LTF_print(buffer);
    }
    xComponent_ = nullptr;
    component_ = nullptr;
    isReady_ = false;
}
} // namespace Keels::Ace::Platform