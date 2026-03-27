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

#include "core/pipeline_ng/pipeline_focus_helper_register.h"

#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/event/focus_hub.h"
#include "core/components_ng/manager/focus/focus_manager.h"
#include "core/components_ng/manager/focus/pipeline_focus_helper_inner.h"
#include "core/components_ng/manager/focus/focus_view.h"
#include "core/pipeline_ng/pipeline_context.h"

namespace Keels::Ace::NG {
namespace {

class DefaultPipelineFocusHelper : public PipelineFocusHelperInner {
    DECLARE_ACE_TYPE(DefaultPipelineFocusHelper, PipelineFocusHelperInner);

public:
    explicit DefaultPipelineFocusHelper(const WeakPtr<PipelineContext>& pipeline) : pipeline_(pipeline) {}

    ~DefaultPipelineFocusHelper() override
    {
        ResetFocusListener();
    }

    void SetFocusNodeChangeCallback(FocusNodeChangeCallback&& callback) override
    {
        focusNodeChangeCallback_ = std::move(callback);
        ResetFocusListener();
        RegisterFocusListener();
    }

    void EnsureFocusManager() override
    {
        GetOrCreateFocusManager();
    }

    const RefPtr<FocusManager>& GetFocusManager() const override
    {
        return focusManager_;
    }

    const RefPtr<FocusManager>& GetOrCreateFocusManager() override
    {
        if (!focusManager_) {
            auto pipeline = pipeline_.Upgrade();
            if (pipeline) {
                focusManager_ = MakeRefPtr<FocusManager>(pipeline);
            }
            RegisterFocusListener();
        }
        return focusManager_;
    }

    void InitializeRootFocus(const RefPtr<FrameNodeBase>& rootNode) override
    {
        auto frameNode = AceType::DynamicCast<FrameNode>(rootNode);
        if (!frameNode) {
            return;
        }
        auto rootFocusHub = frameNode->GetOrCreateFocusHub();
        if (!rootFocusHub) {
            return;
        }
        rootFocusHub->SetFocusType(FocusType::SCOPE);
        rootFocusHub->SetFocusable(true);
    }

    bool RequestFocusImmediately(const RefPtr<FrameNodeBase>& focusNode) override
    {
        auto frameNode = AceType::DynamicCast<FrameNode>(focusNode);
        if (!frameNode) {
            return false;
        }
        auto focusNodeHub = frameNode->GetFocusHub();
        return focusNodeHub ? focusNodeHub->RequestFocusImmediately() : false;
    }

    bool RequestFocusById(const RefPtr<FrameNodeBase>& rootNode, const std::string& targetNodeId,
        bool isSyncRequest) override
    {
        auto frameNode = AceType::DynamicCast<FrameNode>(rootNode);
        if (!frameNode) {
            return false;
        }
        auto focusHub = frameNode->GetFocusHub();
        return focusHub ? focusHub->RequestFocusImmediatelyById(targetNodeId, isSyncRequest) : false;
    }

    void RootLostFocus(const RefPtr<FrameNodeBase>& rootNode, BlurReason reason) const override
    {
        auto frameNode = AceType::DynamicCast<FrameNode>(rootNode);
        if (!frameNode) {
            return;
        }
        auto focusHub = frameNode->GetFocusHub();
        if (focusHub) {
            focusHub->LostFocus(reason);
        }
    }

    bool SetFocusActive(const RefPtr<FrameNodeBase>& rootNode, bool isFocusActive) override
    {
        auto frameNode = AceType::DynamicCast<FrameNode>(rootNode);
        if (!frameNode) {
            return false;
        }
        auto rootFocusHub = frameNode->GetFocusHub();
        if (!rootFocusHub) {
            return false;
        }
        if (isFocusActive) {
            return rootFocusHub->PaintAllFocusState();
        }
        rootFocusHub->ClearAllFocusState();
        return true;
    }

    bool IsCurrentFocus(const RefPtr<FrameNodeBase>& node) const override
    {
        auto frameNode = AceType::DynamicCast<FrameNode>(node);
        if (!frameNode) {
            return false;
        }
        auto focusHub = frameNode->GetFocusHub();
        return focusHub && focusHub->IsCurrentFocus();
    }

    void FlushFocusView(bool isUIExtensionWindow, bool isDynamicRender) override
    {
        auto focusManager = GetOrCreateFocusManager();
        CHECK_NULL_VOID(focusManager);
        auto lastFocusView = focusManager->GetLastFocusView().Upgrade();
        CHECK_NULL_VOID(lastFocusView);
        auto lastFocusViewHub = lastFocusView->GetFocusHub();
        CHECK_NULL_VOID(lastFocusViewHub);
        if ((isUIExtensionWindow || isDynamicRender) && (!lastFocusView->IsRootScopeCurrentFocus())) {
            lastFocusView->SetIsViewRootScopeFocused(false);
        }
        if ((!lastFocusView->IsRootScopeCurrentFocus() || !lastFocusView->GetIsViewHasFocused()) &&
            lastFocusViewHub->IsFocusableNode()) {
            lastFocusView->RequestDefaultFocus();
        }
    }

    void FlushFocusScroll() override
    {
        auto focusManager = GetOrCreateFocusManager();
        CHECK_NULL_VOID(focusManager);
        if (!focusManager->GetNeedTriggerScroll()) {
            return;
        }
        auto lastFocusStateNode = focusManager->GetLastFocusStateNode();
        CHECK_NULL_VOID(lastFocusStateNode);
        if (!lastFocusStateNode->TriggerFocusScroll()) {
            focusManager->SetNeedTriggerScroll(false);
        }
    }

    RefPtr<FrameNodeBase> GetCurrentFocusedFrame() const override
    {
        auto focusHub = focusManager_ ? focusManager_->GetCurrentFocus() : nullptr;
        return focusHub ? focusHub->GetFrameNode() : nullptr;
    }

    RefPtr<FrameNodeBase> GetCurrentFocusViewTarget() const override
    {
        auto curFocusView = focusManager_ ? focusManager_->GetLastFocusView().Upgrade() : nullptr;
        auto curEntryFocusView = curFocusView ? curFocusView->GetEntryFocusView() : nullptr;
        return curEntryFocusView ? curEntryFocusView->GetFrameNode() : nullptr;
    }

    bool TriggerTabKeyFocusMove(const KeyEvent& event, bool& isTabJustTriggerOnKeyEvent,
        const std::function<bool(bool)>& setFocusActive) override
    {
        auto curFocusView = focusManager_ ? focusManager_->GetLastFocusView().Upgrade() : nullptr;
        auto curEntryFocusView = curFocusView ? curFocusView->GetEntryFocusView() : nullptr;
        auto curEntryFocusViewFrame = curEntryFocusView ? curEntryFocusView->GetFrameNode() : nullptr;
        auto isKeyTabDown = event.action == KeyAction::DOWN && event.IsKey({ KeyCode::KEY_TAB });
        auto isViewRootScopeFocused = curFocusView ? curFocusView->GetIsViewRootScopeFocused() : true;
        isTabJustTriggerOnKeyEvent = false;
        if (isKeyTabDown && isViewRootScopeFocused && curFocusView) {
            isTabJustTriggerOnKeyEvent = curFocusView->TriggerFocusMove();
        }
        bool isHandleFocusActive = isKeyTabDown && setFocusActive && setFocusActive(true);
        isTabJustTriggerOnKeyEvent = isTabJustTriggerOnKeyEvent || isHandleFocusActive;
        auto pipeline = pipeline_.Upgrade();
        CHECK_NULL_RETURN(pipeline, false);
        return pipeline->GetEventManager()->DispatchTabIndexEventNG(event, curEntryFocusViewFrame);
    }

    void DumpFocusTree(const RefPtr<FrameNodeBase>& node) const override
    {
        auto frameNode = AceType::DynamicCast<FrameNode>(node);
        if (!frameNode) {
            return;
        }
        auto focusHub = frameNode->GetFocusHub();
        if (focusHub) {
            focusHub->DumpFocusTree(0);
        }
    }

    void DumpFocusManager() const override
    {
        if (focusManager_) {
            focusManager_->DumpFocusManager();
        }
    }

    void WindowFocusMoveEnd() override
    {
        auto focusManager = GetOrCreateFocusManager();
        if (focusManager) {
            focusManager->WindowFocusMoveEnd();
        }
    }

    void WindowFocus(bool isFocus) override
    {
        auto focusManager = GetOrCreateFocusManager();
        if (focusManager) {
            focusManager->WindowFocus(isFocus);
        }
    }

    bool CurrentFocusViewHasDefaultFocusNode() const override
    {
        auto focusView = focusManager_ ? focusManager_->GetLastFocusView().Upgrade() : nullptr;
        CHECK_NULL_RETURN(focusView, false);
        auto focusHub = focusView->GetFocusHub();
        CHECK_NULL_RETURN(focusHub, false);
        return focusHub->GetChildFocusNodeByType();
    }

    void FocusViewShow(const RefPtr<FocusView>& focusView, bool isTriggerByStep) override
    {
        auto focusManager = GetOrCreateFocusManager();
        CHECK_NULL_VOID(focusManager);
        focusManager->FocusViewShow(focusView, isTriggerByStep);
    }

    void FocusViewHide(const RefPtr<FocusView>& focusView) override
    {
        auto focusManager = GetOrCreateFocusManager();
        CHECK_NULL_VOID(focusManager);
        focusManager->FocusViewHide(focusView);
    }

    void FocusViewClose(const RefPtr<FocusView>& focusView) override
    {
        auto focusManager = GetOrCreateFocusManager();
        CHECK_NULL_VOID(focusManager);
        focusManager->FocusViewClose(focusView);
    }

    RefPtr<FocusView> GetCurrentFocusView() const override
    {
        return focusManager_ ? focusManager_->GetLastFocusView().Upgrade() : nullptr;
    }

    void RequestFrame(const RefPtr<FrameNodeBase>& node) const override
    {
        CHECK_NULL_VOID(node);
        auto pipeline = node->GetContextRefPtr();
        CHECK_NULL_VOID(pipeline);
        pipeline->RequestFrame();
    }

    RefPtr<FrameNodeBase> GetCurrentScreenNode() const override
    {
        auto pipeline = pipeline_.Upgrade();
        CHECK_NULL_RETURN(pipeline, nullptr);
        return pipeline->GetScreenNode();
    }

private:
    void RegisterFocusListener()
    {
        if (!focusManager_ || !focusNodeChangeCallback_ || focusListenerId_ >= 0) {
            return;
        }
        focusListenerId_ = focusManager_->AddFocusListener([callback = focusNodeChangeCallback_](
                                                               const WeakPtr<FocusHub>& last,
                                                               const RefPtr<FocusHub>& current) {
            CHECK_NULL_VOID(current);
            auto node = current->GetFrameNode();
            CHECK_NULL_VOID(node);
            callback(node);
        });
    }

    void ResetFocusListener()
    {
        if (!focusManager_ || focusListenerId_ < 0) {
            return;
        }
        focusManager_->RemoveFocusListener(focusListenerId_);
        focusListenerId_ = -1;
    }

    WeakPtr<PipelineContext> pipeline_;
    RefPtr<FocusManager> focusManager_;
    FocusNodeChangeCallback focusNodeChangeCallback_;
    int32_t focusListenerId_ = -1;
};

RefPtr<PipelineFocusHelper> CreatePipelineFocusHelper(const WeakPtr<PipelineContext>& pipeline)
{
    return AceType::MakeRefPtr<DefaultPipelineFocusHelper>(pipeline);
}

const bool REGISTER_PIPELINE_FOCUS_HELPER = []() {
    PipelineFocusHelperRegister::GetInstance()->RegisterCreator(CreatePipelineFocusHelper);
    return true;
}();

} // namespace
} // namespace Keels::Ace::NG
