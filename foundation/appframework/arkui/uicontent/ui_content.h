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

#ifndef FOUNDATION_APPFRAMEWORK_UICONTENT_ACE_UI_CONTENT_H
#define FOUNDATION_APPFRAMEWORK_UICONTENT_ACE_UI_CONTENT_H

#include <memory>
#include <string>
#include <vector>

#include "base/image/pixel_map.h"
#include "interfaces/inner_api/ace/viewport_config.h"
#include "core/accessibility/accessibility_node.h"
#include "foundation/appframework/arkui/uicontent/component_info.h"

namespace Keels::Ace {
struct TouchEvent;
}

namespace Keels {
namespace AbilityRuntime::Platform {
class Context;
class Configuration;
class Ability;
} // namespace AbilityRuntime::Platform

namespace Rosen {
class Window;
enum class WindowSizeChangeReason : uint32_t;
enum class WindowMode : uint32_t;
} // namespace Rosen

namespace AAFwk {
class Want;
}

namespace MMI {
class PointerEvent;
class KeyEvent;
class AxisEvent;
} // namespace MMI

namespace AppExecFwk {
struct AbilityInfo;
}
} // namespace Keels

namespace Keels::Ace::Platform {
class UIContent {
public:
    static std::unique_ptr<UIContent> Create(Keels::AbilityRuntime::Platform::Context* context);
    static void ShowDumpHelp(std::vector<std::string>& info);

    static void AddUIContent(int32_t instanceId, UIContent* content);
    static void RemoveUIContent(int32_t instanceId);

    virtual ~UIContent() = default;

    // UI content life-cycles
    virtual void Initialize(Keels::Rosen::Window* window, const std::string& url) = 0;
    virtual void InitializeByName(Keels::Rosen::Window* window, const std::string& name) = 0;
    virtual void Foreground() = 0;
    virtual void Background() = 0;
    virtual void Focus() = 0;
    virtual void UnFocus() = 0;
    virtual void Destroy() = 0;
    virtual void OnNewWant(const Keels::AAFwk::Want& want) = 0;
    virtual void Finish() = 0;

    // UI content event process
    virtual bool ProcessBackPressed() = 0;
    virtual bool ProcessBasicEvent(const std::vector<TouchEvent>& touchEvents) = 0;
    virtual bool ProcessPointerEvent(const std::shared_ptr<Keels::MMI::PointerEvent>& pointerEvent) = 0;
    virtual bool ProcessMouseEvent(const std::vector<uint8_t>& data) = 0;
    virtual bool ProcessKeyEvent(int32_t keyCode, int32_t keyAction, int32_t repeatTime, int64_t timeStamp = 0,
        int64_t timeStampStart = 0, int32_t metaKey = 0, int32_t sourceDevice = 0, int32_t deviceId = 0,
        std::string msg = "") = 0;

    // surface and resregister
    virtual void NotifySurfaceCreated() = 0;
    virtual void NotifySurfaceDestroyed() = 0;
    virtual void UpdateViewportConfig(const ViewportConfig& config, Keels::Rosen::WindowSizeChangeReason reason) = 0;

    // config
    virtual void UpdateConfiguration(const std::shared_ptr<Keels::AbilityRuntime::Platform::Configuration>& config) = 0;

    // Window color
    virtual uint32_t GetBackgroundColor() = 0;
    virtual void SetBackgroundColor(uint32_t color) = 0;

    // Control filtering
    virtual bool GetAllComponents(NodeId nodeID, Keels::Ace::Platform::ComponentInfo& components) = 0;

    virtual void DumpInfo(const std::vector<std::string>& params, std::vector<std::string>& info) = 0;

    // Set UIContent callback for custom window animation
    virtual void SetNextFrameLayoutCallback(std::function<void()>&& callback) = 0;
    virtual bool WaitForIdle(int32_t idleTimeMs, int32_t timeoutMs) = 0;

    virtual RefPtr<Keels::Ace::PixelMap> GetPixelMapByComponentInfo(
        const Keels::Ace::Platform::ComponentInfo& componentInfo) = 0;
    // Capture pixel map from current page root node.
    virtual RefPtr<Keels::Ace::PixelMap> GetRootPixelMap()
    {
        return nullptr;
    }

    // Receive memory level notification
    virtual void NotifyMemoryLevel(int32_t level) = 0;

    virtual bool ProcessPointerEventWithCallback(
        const std::shared_ptr<Keels::MMI::PointerEvent>& pointerEvent, const std::function<void()>& callback)
    {
        return true;
    };

    virtual void MountThirdPartyUIRoot(const void* uiRoot) {}
    virtual void UnmountThirdPartyUIRoot() {}

#if defined(SUPPORT_TOUCH_TARGET_TEST)
    virtual bool ProcessPointerEventTargetHitTest(
        const std::shared_ptr<Keels::MMI::PointerEvent>& pointerEvent, const std::string& target) = 0;
#endif
};
} // namespace Keels::Ace::Platform
#endif // FOUNDATION_APPFRAMEWORK_UICONTENT_ACE_UI_CONTENT_H