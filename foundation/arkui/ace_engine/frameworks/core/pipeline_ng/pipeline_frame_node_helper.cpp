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

#include "core/pipeline_ng/pipeline_frame_node_helper_register.h"

#include "core/common/window.h"
#include "core/common/ime/input_method_manager.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/event/focus_hub.h"
#include "core/components_ng/gestures/recognizers/exclusive_recognizer.h"
#include "core/components_ng/manager/drag_drop/drag_drop_manager.h"
#include "core/components_ng/manager/full_screen/full_screen_manager.h"
#include "core/components_ng/manager/privacy_sensitive/privacy_sensitive_manager.h"
#include "core/components_ng/manager/select_overlay/select_overlay_manager.h"
#include "core/components_ng/manager/shared_overlay/shared_overlay_manager.h"
#include "core/components_ng/pattern/app_bar/app_bar_view.h"
#include "core/components_ng/pattern/container_modal/container_modal_view_factory.h"
#ifdef CONTAINER_MODAL_SUPPORTED
#include "core/components_ng/pattern/container_modal/container_modal_pattern.h"
#include "core/components_ng/pattern/container_modal/enhance/container_modal_pattern_enhance.h"
#endif
#include "core/components_ng/pattern/overlay/overlay_manager.h"
#include "core/components_ng/pattern/stage/page_pattern.h"
#include "core/components_ng/pattern/stage/stage_manager.h"
#include "core/components_ng/base/view_advanced_register.h"
#include "core/pipeline_ng/ui_task_scheduler.h"

namespace Keels::Ace::NG {
namespace {

RefPtr<FrameNode> CastToFrameNode(const RefPtr<FrameNodeBase>& node)
{
    return AceType::DynamicCast<FrameNode>(node);
}

class DefaultPipelineFrameNodeHelper final : public PipelineFrameNodeHelper {
    DECLARE_ACE_TYPE(DefaultPipelineFrameNodeHelper, PipelineFrameNodeHelper);

public:
    RefPtr<FrameNodeBase> CreateFrameNodeWithTree(
        const std::string& tag, int32_t nodeId, const RefPtr<Pattern>& pattern) const override
    {
        return FrameNode::CreateFrameNodeWithTree(tag, nodeId, pattern);
    }

    RefPtr<FrameNodeBase> CreateFrameNode(
        const std::string& tag, int32_t nodeId, const RefPtr<Pattern>& pattern) const override
    {
        return FrameNode::CreateFrameNode(tag, nodeId, pattern);
    }

    void AddDirtyLayoutNode(UITaskScheduler& scheduler, const RefPtr<FrameNodeBase>& dirty) const override
    {
        scheduler.AddDirtyLayoutNode(CastToFrameNode(dirty));
    }

    void AddLayoutNode(UITaskScheduler& scheduler, const RefPtr<FrameNodeBase>& layoutNode) const override
    {
        scheduler.AddLayoutNode(CastToFrameNode(layoutNode));
    }

    void AddDirtyRenderNode(UITaskScheduler& scheduler, const RefPtr<FrameNodeBase>& dirty) const override
    {
        scheduler.AddDirtyRenderNode(CastToFrameNode(dirty));
    }

    void AttachFrameNode(const RefPtr<ExclusiveRecognizer>& recognizer, const RefPtr<FrameNodeBase>& node) const override
    {
        CHECK_NULL_VOID(recognizer);
        recognizer->AttachFrameNode(CastToFrameNode(node));
    }

    RefPtr<StageManager> CreateStageManager(const RefPtr<FrameNodeBase>& stageNode) const override
    {
        auto frameNode = CastToFrameNode(stageNode);
        CHECK_NULL_RETURN(frameNode, nullptr);
        auto stageManager = ViewAdvancedRegister::GetInstance()->GenerateStageManager(frameNode);
        if (!stageManager) {
            stageManager = AceType::MakeRefPtr<StageManager>(frameNode);
        }
        return stageManager;
    }

    void SetRootFrameNode(::Keels::Ace::Window& window, const RefPtr<FrameNodeBase>& root) const override
    {
        window.SetRootFrameNode(CastToFrameNode(root));
    }

    RefPtr<FrameNodeBase> CreateAtomicService(AppBarView& appBar, const RefPtr<FrameNodeBase>& stageNode) const override
    {
        return appBar.Create(CastToFrameNode(stageNode));
    }

    RefPtr<UINode> CreateContainerModalView(const RefPtr<FrameNodeBase>& content, MaximizeMode mode) const override
    {
#ifdef CONTAINER_MODAL_SUPPORTED
        auto frameNode = CastToFrameNode(content);
        CHECK_NULL_RETURN(frameNode, nullptr);
        return ContainerModalViewFactory::GetView(frameNode, mode);
#else
        return nullptr;
#endif
    }

    RefPtr<OverlayManager> CreateOverlayManager(const RefPtr<FrameNodeBase>& root) const override
    {
        auto frameNode = CastToFrameNode(root);
        CHECK_NULL_RETURN(frameNode, nullptr);
        return AceType::MakeRefPtr<OverlayManager>(frameNode);
    }

    RefPtr<FullScreenManager> CreateFullScreenManager(const RefPtr<FrameNodeBase>& root) const override
    {
        auto frameNode = CastToFrameNode(root);
        CHECK_NULL_RETURN(frameNode, nullptr);
        return AceType::MakeRefPtr<FullScreenManager>(frameNode);
    }

    RefPtr<SelectOverlayManager> CreateSelectOverlayManager(const RefPtr<FrameNodeBase>& root) const override
    {
        auto frameNode = CastToFrameNode(root);
        CHECK_NULL_RETURN(frameNode, nullptr);
        return AceType::MakeRefPtr<SelectOverlayManager>(frameNode);
    }

    RefPtr<SharedOverlayManager> CreateSharedOverlayManager(const RefPtr<FrameNodeBase>& root) const override
    {
        auto frameNode = CastToFrameNode(root);
        CHECK_NULL_RETURN(frameNode, nullptr);
        return AceType::MakeRefPtr<SharedOverlayManager>(frameNode);
    }

    void TouchTest(EventManager& eventManager, const TouchEvent& touchPoint, const RefPtr<FrameNodeBase>& node,
        TouchRestrict& touchRestrict, const Offset& offset = Offset(), float viewScale = 1.0f,
        bool needAppend = false) const override
    {
        eventManager.TouchTest(touchPoint, CastToFrameNode(node), touchRestrict, offset, viewScale, needAppend);
    }

    void TouchTest(
        EventManager& eventManager, const AxisEvent& event, const RefPtr<FrameNodeBase>& node,
        TouchRestrict& touchRestrict) const override
    {
        eventManager.TouchTest(event, CastToFrameNode(node), touchRestrict);
    }

    void AxisTest(
        EventManager& eventManager, const AxisEvent& event, const RefPtr<FrameNodeBase>& node) const override
    {
        eventManager.AxisTest(event, CastToFrameNode(node));
    }

    void MouseTest(
        EventManager& eventManager, const MouseEvent& event, const RefPtr<FrameNodeBase>& node,
        TouchRestrict& touchRestrict) const override
    {
        eventManager.MouseTest(event, CastToFrameNode(node), touchRestrict);
    }

    void AccessibilityHoverTest(EventManager& eventManager, const TouchEvent& event, const RefPtr<FrameNodeBase>& node,
        TouchRestrict& touchRestrict) const override
    {
        eventManager.AccessibilityHoverTest(event, CastToFrameNode(node), touchRestrict);
    }

    void HandleAccessibilityHoverEvent(
        AccessibilityManagerNG& accessibilityManager, const RefPtr<FrameNodeBase>& node, const TouchEvent& event) const override
    {
        accessibilityManager.HandleAccessibilityHoverEvent(CastToFrameNode(node), event);
    }

    void HandleAccessibilityHoverEvent(
        AccessibilityManagerNG& accessibilityManager, const RefPtr<FrameNodeBase>& node, const MouseEvent& event) const override
    {
        accessibilityManager.HandleAccessibilityHoverEvent(CastToFrameNode(node), event);
    }

    std::vector<RefPtr<FrameNodeBase>> GetFrameNodesById(const std::unordered_set<int32_t>& nodeIds) const override
    {
        std::vector<RefPtr<FrameNodeBase>> nodes;
        for (const auto& node : FrameNode::GetNodesById(nodeIds)) {
            nodes.emplace_back(node);
        }
        return nodes;
    }

    std::string GetPageUrl(const RefPtr<FrameNodeBase>& pageNode) const override
    {
        auto frameNode = CastToFrameNode(pageNode);
        CHECK_NULL_RETURN(frameNode, "");
        auto pagePattern = frameNode->GetPattern<NG::PagePattern>();
        CHECK_NULL_RETURN(pagePattern, "");
        auto pageInfo = pagePattern->GetPageInfo();
        CHECK_NULL_RETURN(pageInfo, "");
        return pageInfo->GetPageUrl();
    }

    void RemovePrivacySensitiveNode(
        PrivacySensitiveManager& privacySensitiveManager, const RefPtr<FrameNodeBase>& node) const override
    {
        auto frameNode = CastToFrameNode(node);
        CHECK_NULL_VOID(frameNode);
        privacySensitiveManager.RemoveNode(AceType::WeakClaim(AceType::RawPtr(frameNode)));
    }

    void NotifyFocusNodeChangeForInputMethod(const RefPtr<FrameNodeBase>& node) const override
    {
        auto frameNode = CastToFrameNode(node);
        CHECK_NULL_VOID(frameNode);
        InputMethodManager::GetInstance()->OnFocusNodeChange(frameNode);
    }

    bool DispatchKeyEventNG(EventManager& eventManager, const KeyEvent& event, const RefPtr<FrameNodeBase>& node) const override
    {
        return eventManager.DispatchKeyEventNG(event, CastToFrameNode(node));
    }

    bool IsSkipEventNode(const RefPtr<FrameNodeBase>& node) const override
    {
        return EventManager::IsSkipEventNode(CastToFrameNode(node));
    }

    bool IsFocusNode(const RefPtr<FrameNodeBase>& node) const override
    {
        auto frameNode = CastToFrameNode(node);
        return frameNode && frameNode->GetFocusType() == FocusType::NODE;
    }

    bool IsFocusScope(const RefPtr<FrameNodeBase>& node) const override
    {
        auto frameNode = CastToFrameNode(node);
        return frameNode && frameNode->GetFocusType() == FocusType::SCOPE;
    }

    void OnDragMove(DragDropManager& manager, const PointerEvent& pointerEvent, const std::string& extraInfo,
        const RefPtr<FrameNodeBase>& node) const override
    {
        manager.OnDragMove(pointerEvent, extraInfo, CastToFrameNode(node));
    }

    void OnDragEnd(DragDropManager& manager, const PointerEvent& pointerEvent, const std::string& extraInfo,
        const RefPtr<FrameNodeBase>& node) const override
    {
        manager.OnDragEnd(pointerEvent, extraInfo, CastToFrameNode(node));
    }

    void ContainerModalUnFocus(const RefPtr<FrameNodeBase>& containerNode) const override
    {
#ifdef CONTAINER_MODAL_SUPPORTED
        auto frameNode = CastToFrameNode(containerNode);
        CHECK_NULL_VOID(frameNode);
        auto containerPattern = frameNode->GetPattern<ContainerModalPattern>();
        CHECK_NULL_VOID(containerPattern);
        containerPattern->OnWindowForceUnfocused();
#endif
    }

    void ShowContainerTitle(
        const RefPtr<FrameNodeBase>& containerNode, bool isShow, bool hasDeco, bool needUpdate) const override
    {
#ifdef CONTAINER_MODAL_SUPPORTED
        auto frameNode = CastToFrameNode(containerNode);
        CHECK_NULL_VOID(frameNode);
        auto containerPattern = frameNode->GetPattern<ContainerModalPattern>();
        CHECK_NULL_VOID(containerPattern);
        containerPattern->ShowTitle(isShow, hasDeco, needUpdate);
#endif
    }

    void UpdateTitleInTargetPos(
        const RefPtr<FrameNodeBase>& containerNode, bool isShow, int32_t height) const override
    {
#ifdef CONTAINER_MODAL_SUPPORTED
        auto frameNode = CastToFrameNode(containerNode);
        CHECK_NULL_VOID(frameNode);
        auto containerPattern = frameNode->GetPattern<ContainerModalPatternEnhance>();
        CHECK_NULL_VOID(containerPattern);
        containerPattern->UpdateTitleInTargetPos(isShow, height);
#endif
    }

    void SetAppTitle(const RefPtr<FrameNodeBase>& containerNode, const std::string& title) const override
    {
#ifdef CONTAINER_MODAL_SUPPORTED
        auto frameNode = CastToFrameNode(containerNode);
        CHECK_NULL_VOID(frameNode);
        auto containerPattern = frameNode->GetPattern<ContainerModalPattern>();
        CHECK_NULL_VOID(containerPattern);
        containerPattern->SetAppTitle(title);
#endif
    }

    void SetAppIcon(const RefPtr<FrameNodeBase>& containerNode, const RefPtr<PixelMap>& icon) const override
    {
#ifdef CONTAINER_MODAL_SUPPORTED
        auto frameNode = CastToFrameNode(containerNode);
        CHECK_NULL_VOID(frameNode);
        auto containerPattern = frameNode->GetPattern<ContainerModalPattern>();
        CHECK_NULL_VOID(containerPattern);
        containerPattern->SetAppIcon(icon);
#endif
    }

    void SetContainerButtonHide(
        const RefPtr<FrameNodeBase>& containerNode, bool hideSplit, bool hideMaximize, bool hideMinimize) const override
    {
#ifdef CONTAINER_MODAL_SUPPORTED
        auto frameNode = CastToFrameNode(containerNode);
        CHECK_NULL_VOID(frameNode);
        auto containerPattern = frameNode->GetPattern<ContainerModalPattern>();
        CHECK_NULL_VOID(containerPattern);
        containerPattern->SetContainerButtonHide(hideSplit, hideMaximize, hideMinimize);
#endif
    }

    void SetCloseButtonStatus(const RefPtr<FrameNodeBase>& containerNode, bool isEnabled) const override
    {
#ifdef CONTAINER_MODAL_SUPPORTED
        auto frameNode = CastToFrameNode(containerNode);
        CHECK_NULL_VOID(frameNode);
        auto containerPattern = frameNode->GetPattern<ContainerModalPattern>();
        CHECK_NULL_VOID(containerPattern);
        containerPattern->SetCloseButtonStatus(isEnabled);
#endif
    }

    void SetContainerModalTitleVisible(
        const RefPtr<FrameNodeBase>& containerNode, bool customTitleSettedShow, bool floatingTitleSettedShow) const override
    {
#ifdef CONTAINER_MODAL_SUPPORTED
        auto frameNode = CastToFrameNode(containerNode);
        CHECK_NULL_VOID(frameNode);
        auto containerPattern = frameNode->GetPattern<ContainerModalPattern>();
        CHECK_NULL_VOID(containerPattern);
        containerPattern->SetContainerModalTitleVisible(customTitleSettedShow, floatingTitleSettedShow);
#endif
    }

    void SetContainerModalTitleHeight(const RefPtr<FrameNodeBase>& containerNode, int32_t height) const override
    {
#ifdef CONTAINER_MODAL_SUPPORTED
        auto frameNode = CastToFrameNode(containerNode);
        CHECK_NULL_VOID(frameNode);
        auto containerPattern = frameNode->GetPattern<ContainerModalPattern>();
        CHECK_NULL_VOID(containerPattern);
        containerPattern->SetContainerModalTitleHeight(height);
#endif
    }

    int32_t GetContainerModalTitleHeight(const RefPtr<FrameNodeBase>& containerNode) const override
    {
#ifdef CONTAINER_MODAL_SUPPORTED
        auto frameNode = CastToFrameNode(containerNode);
        CHECK_NULL_RETURN(frameNode, -1);
        auto containerPattern = frameNode->GetPattern<ContainerModalPattern>();
        CHECK_NULL_RETURN(containerPattern, -1);
        return containerPattern->GetContainerModalTitleHeight();
#else
        return -1;
#endif
    }

    Dimension GetCustomTitleHeight(const RefPtr<FrameNodeBase>& containerNode) const override
    {
#ifdef CONTAINER_MODAL_SUPPORTED
        auto frameNode = CastToFrameNode(containerNode);
        CHECK_NULL_RETURN(frameNode, Dimension());
        auto containerPattern = frameNode->GetPattern<ContainerModalPattern>();
        CHECK_NULL_RETURN(containerPattern, Dimension());
        return containerPattern->GetCustomTitleHeight();
#else
        return Dimension();
#endif
    }

    bool GetContainerModalButtonsRect(
        const RefPtr<FrameNodeBase>& containerNode, RectF& containerModal, RectF& buttons) const override
    {
#ifdef CONTAINER_MODAL_SUPPORTED
        auto frameNode = CastToFrameNode(containerNode);
        CHECK_NULL_RETURN(frameNode, false);
        auto containerPattern = frameNode->GetPattern<ContainerModalPattern>();
        CHECK_NULL_RETURN(containerPattern, false);
        return containerPattern->GetContainerModalButtonsRect(containerModal, buttons);
#else
        return false;
#endif
    }

    void SubscribeContainerModalButtonsRectChange(const RefPtr<FrameNodeBase>& containerNode,
        std::function<void(RectF& containerModal, RectF& buttons)>&& callback) const override
    {
#ifdef CONTAINER_MODAL_SUPPORTED
        auto frameNode = CastToFrameNode(containerNode);
        CHECK_NULL_VOID(frameNode);
        auto containerPattern = frameNode->GetPattern<ContainerModalPattern>();
        CHECK_NULL_VOID(containerPattern);
        containerPattern->SubscribeContainerModalButtonsRectChange(std::move(callback));
#endif
    }

    void GetWindowPaintRectWithoutMeasureAndLayout(
        const RefPtr<FrameNodeBase>& containerNode, RectInt& rect) const override
    {
#ifdef CONTAINER_MODAL_SUPPORTED
        auto frameNode = CastToFrameNode(containerNode);
        CHECK_NULL_VOID(frameNode);
        auto containerPattern = frameNode->GetPattern<ContainerModalPattern>();
        CHECK_NULL_VOID(containerPattern);
        containerPattern->GetWindowPaintRectWithoutMeasureAndLayout(rect);
#endif
    }
};

[[maybe_unused]] const bool REGISTERED = []() {
    PipelineFrameNodeHelperRegister::GetInstance()->RegisterCreator(
        []() -> RefPtr<PipelineFrameNodeHelper> { return AceType::MakeRefPtr<DefaultPipelineFrameNodeHelper>(); });
    return true;
}();

} // namespace
} // namespace Keels::Ace::NG
