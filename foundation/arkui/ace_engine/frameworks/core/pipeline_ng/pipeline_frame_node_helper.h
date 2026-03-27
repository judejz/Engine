/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_PIPELINE_NG_PIPELINE_FRAME_NODE_HELPER_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_PIPELINE_NG_PIPELINE_FRAME_NODE_HELPER_H

#include <string>
#include <unordered_set>

#include "base/memory/referenced.h"
#include "core/accessibility/accessibility_manager_ng.h"
#include "core/components_ng/base/frame_node_base.h"
#include "core/common/event_manager.h"

namespace Keels::Ace {
class Window;
}

namespace Keels::Ace::NG {

class AppBarView;
class DragDropManager;
class ExclusiveRecognizer;
class FullScreenManager;
class OverlayManager;
class Pattern;
class PrivacySensitiveManager;
class SelectOverlayManager;
class SharedOverlayManager;
class StageManager;
class UITaskScheduler;

class ACE_FORCE_EXPORT PipelineFrameNodeHelper : public virtual AceType {
    DECLARE_ACE_TYPE(PipelineFrameNodeHelper, AceType);

public:
    ~PipelineFrameNodeHelper() override = default;

    virtual RefPtr<FrameNodeBase> CreateFrameNodeWithTree(
        const std::string& tag, int32_t nodeId, const RefPtr<Pattern>& pattern) const = 0;
    virtual RefPtr<FrameNodeBase> CreateFrameNode(
        const std::string& tag, int32_t nodeId, const RefPtr<Pattern>& pattern) const = 0;
    virtual void AddDirtyLayoutNode(UITaskScheduler& scheduler, const RefPtr<FrameNodeBase>& dirty) const = 0;
    virtual void AddLayoutNode(UITaskScheduler& scheduler, const RefPtr<FrameNodeBase>& layoutNode) const = 0;
    virtual void AddDirtyRenderNode(UITaskScheduler& scheduler, const RefPtr<FrameNodeBase>& dirty) const = 0;
    virtual void AttachFrameNode(
        const RefPtr<ExclusiveRecognizer>& recognizer, const RefPtr<FrameNodeBase>& node) const = 0;
    virtual RefPtr<StageManager> CreateStageManager(const RefPtr<FrameNodeBase>& stageNode) const = 0;
    virtual void SetRootFrameNode(::Keels::Ace::Window& window, const RefPtr<FrameNodeBase>& root) const = 0;
    virtual RefPtr<FrameNodeBase> CreateAtomicService(
        AppBarView& appBar, const RefPtr<FrameNodeBase>& stageNode) const = 0;
    virtual RefPtr<UINode> CreateContainerModalView(
        const RefPtr<FrameNodeBase>& content, MaximizeMode mode) const = 0;
    virtual RefPtr<OverlayManager> CreateOverlayManager(const RefPtr<FrameNodeBase>& root) const = 0;
    virtual RefPtr<FullScreenManager> CreateFullScreenManager(const RefPtr<FrameNodeBase>& root) const = 0;
    virtual RefPtr<SelectOverlayManager> CreateSelectOverlayManager(const RefPtr<FrameNodeBase>& root) const = 0;
    virtual RefPtr<SharedOverlayManager> CreateSharedOverlayManager(const RefPtr<FrameNodeBase>& root) const = 0;
    virtual void TouchTest(EventManager& eventManager, const TouchEvent& touchPoint, const RefPtr<FrameNodeBase>& node,
        TouchRestrict& touchRestrict, const Offset& offset = Offset(), float viewScale = 1.0f,
        bool needAppend = false) const = 0;
    virtual void TouchTest(
        EventManager& eventManager, const AxisEvent& event, const RefPtr<FrameNodeBase>& node,
        TouchRestrict& touchRestrict) const = 0;
    virtual void AxisTest(
        EventManager& eventManager, const AxisEvent& event, const RefPtr<FrameNodeBase>& node) const = 0;
    virtual void MouseTest(
        EventManager& eventManager, const MouseEvent& event, const RefPtr<FrameNodeBase>& node,
        TouchRestrict& touchRestrict) const = 0;
    virtual void AccessibilityHoverTest(EventManager& eventManager, const TouchEvent& event,
        const RefPtr<FrameNodeBase>& node, TouchRestrict& touchRestrict) const = 0;
    virtual void HandleAccessibilityHoverEvent(
        AccessibilityManagerNG& accessibilityManager, const RefPtr<FrameNodeBase>& node, const TouchEvent& event) const = 0;
    virtual void HandleAccessibilityHoverEvent(
        AccessibilityManagerNG& accessibilityManager, const RefPtr<FrameNodeBase>& node, const MouseEvent& event) const = 0;
    virtual std::vector<RefPtr<FrameNodeBase>> GetFrameNodesById(const std::unordered_set<int32_t>& nodeIds) const = 0;
    virtual std::string GetPageUrl(const RefPtr<FrameNodeBase>& pageNode) const = 0;
    virtual void RemovePrivacySensitiveNode(
        PrivacySensitiveManager& privacySensitiveManager, const RefPtr<FrameNodeBase>& node) const = 0;
    virtual void NotifyFocusNodeChangeForInputMethod(const RefPtr<FrameNodeBase>& node) const = 0;
    virtual bool DispatchKeyEventNG(
        EventManager& eventManager, const KeyEvent& event, const RefPtr<FrameNodeBase>& node) const = 0;
    virtual bool IsSkipEventNode(const RefPtr<FrameNodeBase>& node) const = 0;
    virtual bool IsFocusNode(const RefPtr<FrameNodeBase>& node) const = 0;
    virtual bool IsFocusScope(const RefPtr<FrameNodeBase>& node) const = 0;
    virtual void OnDragMove(DragDropManager& manager, const PointerEvent& pointerEvent, const std::string& extraInfo,
        const RefPtr<FrameNodeBase>& node) const = 0;
    virtual void OnDragEnd(DragDropManager& manager, const PointerEvent& pointerEvent, const std::string& extraInfo,
        const RefPtr<FrameNodeBase>& node) const = 0;
    virtual void ContainerModalUnFocus(const RefPtr<FrameNodeBase>& containerNode) const = 0;
    virtual void ShowContainerTitle(
        const RefPtr<FrameNodeBase>& containerNode, bool isShow, bool hasDeco, bool needUpdate) const = 0;
    virtual void UpdateTitleInTargetPos(
        const RefPtr<FrameNodeBase>& containerNode, bool isShow, int32_t height) const = 0;
    virtual void SetAppTitle(const RefPtr<FrameNodeBase>& containerNode, const std::string& title) const = 0;
    virtual void SetAppIcon(const RefPtr<FrameNodeBase>& containerNode, const RefPtr<PixelMap>& icon) const = 0;
    virtual void SetContainerButtonHide(
        const RefPtr<FrameNodeBase>& containerNode, bool hideSplit, bool hideMaximize, bool hideMinimize) const = 0;
    virtual void SetCloseButtonStatus(const RefPtr<FrameNodeBase>& containerNode, bool isEnabled) const = 0;
    virtual void SetContainerModalTitleVisible(
        const RefPtr<FrameNodeBase>& containerNode, bool customTitleSettedShow, bool floatingTitleSettedShow) const = 0;
    virtual void SetContainerModalTitleHeight(const RefPtr<FrameNodeBase>& containerNode, int32_t height) const = 0;
    virtual int32_t GetContainerModalTitleHeight(const RefPtr<FrameNodeBase>& containerNode) const = 0;
    virtual Dimension GetCustomTitleHeight(const RefPtr<FrameNodeBase>& containerNode) const = 0;
    virtual bool GetContainerModalButtonsRect(
        const RefPtr<FrameNodeBase>& containerNode, RectF& containerModal, RectF& buttons) const = 0;
    virtual void SubscribeContainerModalButtonsRectChange(const RefPtr<FrameNodeBase>& containerNode,
        std::function<void(RectF& containerModal, RectF& buttons)>&& callback) const = 0;
    virtual void GetWindowPaintRectWithoutMeasureAndLayout(
        const RefPtr<FrameNodeBase>& containerNode, RectInt& rect) const = 0;
};

} // namespace Keels::Ace::NG

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_PIPELINE_NG_PIPELINE_FRAME_NODE_HELPER_H
