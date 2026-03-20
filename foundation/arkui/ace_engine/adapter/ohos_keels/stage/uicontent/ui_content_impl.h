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

#ifndef FOUNDATION_ACE_ADAPTER_OHOS_KEELS_STAGE_UI_CONTENT_IMPL_H
#define FOUNDATION_ACE_ADAPTER_OHOS_KEELS_STAGE_UI_CONTENT_IMPL_H

#include "adapter/ohos_keels/entrance/virtual_rs_window.h"

#include "base/utils/macros.h"
#include "core/accessibility/accessibility_node.h"
#include "core/event/key_event.h"
#include "foundation/appframework/arkui/uicontent/component_info.h"
#include "foundation/appframework/arkui/uicontent/ui_content.h"
#include "interfaces/inner_api/ace/viewport_config.h"

#include "core/event/touch_event.h"

namespace Keels {
class Window;
} // namespace Keels

namespace Keels::Ace::Platform {
class ACE_FORCE_EXPORT UIContentImpl : public UIContent {
public:
    UIContentImpl(Keels::AbilityRuntime::Platform::Context* context);
    ~UIContentImpl()
    {
        DestroyCallback();
        Ace::Platform::UIContent::RemoveUIContent(instanceId_);
    }
    // UI content lifecycles
    void Initialize(Keels::Rosen::Window* window, const std::string& url) override;
    void InitializeByName(Keels::Rosen::Window* window, const std::string& name) override;
    void Foreground() override;
    void Background() override;
    void Focus() override;
    void UnFocus() override;
    void Destroy() override;
    void OnNewWant(const Keels::AAFwk::Want& want) override;
    void Finish() override;

    // UI content event process
    bool ProcessBackPressed() override;
    bool ProcessBasicEvent(const std::vector<TouchEvent>& touchEvents) override;
    bool ProcessPointerEvent(const std::shared_ptr<Keels::MMI::PointerEvent>& pointerEvent) override;
    bool ProcessMouseEvent(const std::vector<uint8_t>& data) override;
    bool ProcessKeyEvent(int32_t keyCode, int32_t keyAction, int32_t repeatTime, int64_t timeStamp = 0,
        int64_t timeStampStart = 0, int32_t metaKey = 0, int32_t sourceDevice = 0, int32_t deviceId = 0,
        std::string msg = "") override;

    void NotifySurfaceCreated() override;
    void NotifySurfaceDestroyed() override;
    void UpdateViewportConfig(const ViewportConfig& config, Keels::Rosen::WindowSizeChangeReason reason) override;

    void UpdateConfiguration(const std::shared_ptr<Keels::AbilityRuntime::Platform::Configuration>& config) override;

    // Window color
    uint32_t GetBackgroundColor() override;
    void SetBackgroundColor(uint32_t color) override;

    // Control filtering
    bool GetAllComponents(NodeId nodeID, Keels::Ace::Platform::ComponentInfo& components) override;

    RefPtr<Keels::Ace::PixelMap> GetPixelMapByComponentInfo(
        const Keels::Ace::Platform::ComponentInfo& componentInfo) override;
    RefPtr<Keels::Ace::PixelMap> GetRootPixelMap() override;

    void DumpInfo(const std::vector<std::string>& params, std::vector<std::string>& info) override;

    // Set UIContent callback for custom window animation
    void SetNextFrameLayoutCallback(std::function<void()>&& callback) override;
    bool WaitForIdle(int32_t idleTimeMs, int32_t timeoutMs) override;

    // Receive memory level notification
    void NotifyMemoryLevel(int32_t level) override;

    void MountThirdPartyUIRoot(const void* uiRoot) override;
    void UnmountThirdPartyUIRoot() override;

private:
    void InitializeInner(Keels::Rosen::Window* window, const std::string& url, bool isNamedRouter);
    void CommonInitialize(Keels::Rosen::Window* window, const std::string& url);
    void InitializeSubWindow();
    void DestroyCallback() const;

    void InitOnceAceInfo();
    void InitAceInfoFromResConfig();

    std::weak_ptr<Keels::AbilityRuntime::Platform::Context> context_;

    Keels::Rosen::Window* window_ = nullptr;
    std::string startUrl_;
    int32_t instanceId_ = -1;
    Keels::Rosen::IOccupiedAreaChangeListener* occupiedAreaChangeListener_ = nullptr;
    Keels::Rosen::ITouchOutsideListener* touchOutsideListener_ = nullptr;
    Keels::Rosen::IWindowLifeCycle* windowLifeCycleListener_ = nullptr;
};
} // namespace Keels::Ace::Platform
#endif // FOUNDATION_ACE_ADAPTER_OHOS_KEELS_STAGE_UI_CONTENT_IMPL_H
