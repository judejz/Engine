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

#include "core/pipeline_ng/pipeline_context.h"

#include "core/common/container.h"
#include "base/log/ace_tracker.h"
#include "core/event/key_event.h"
#include "base/log/log_wrapper.h"
#include "core/pipeline_ng/pipeline_frame_node_helper_register.h"
#include "core/pipeline_ng/pipeline_focus_helper.h"
#include "core/pipeline_ng/pipeline_focus_helper_register.h"

namespace Keels::Ace::NG {
namespace {

RefPtr<PipelineFrameNodeHelper> GetPipelineFrameNodeHelper()
{
    return PipelineFrameNodeHelperRegister::GetInstance()->CreatePipelineFrameNodeHelper();
}

} // namespace

const RefPtr<PipelineFocusHelper>& PipelineContext::GetOrCreatePipelineFocusHelper()
{
    if (!pipelineFocusHelper_) {
        pipelineFocusHelper_ =
            PipelineFocusHelperRegister::GetInstance()->CreatePipelineFocusHelper(AceType::WeakClaim(this));
        if (pipelineFocusHelper_) {
            RegisterFocusCallback();
        }
    }
    return pipelineFocusHelper_;
}

void PipelineContext::FlushFocus()
{
    CHECK_RUN_ON(UI);
    ACE_FUNCTION_TRACK();
    ACE_FUNCTION_TRACE();

    FlushRequestFocus();

    auto helper = GetPipelineFrameNodeHelper();
    CHECK_NULL_VOID(helper);
    auto focusNode = dirtyFocusNode_.Upgrade();
    if (!focusNode || !helper->IsFocusNode(focusNode)) {
        dirtyFocusNode_.Reset();
    } else {
        FlushFocusWithNode(focusNode, false);
        return;
    }
    auto focusScope = dirtyFocusScope_.Upgrade();
    if (!focusScope || !helper->IsFocusScope(focusScope)) {
        dirtyFocusScope_.Reset();
    } else {
        FlushFocusWithNode(focusScope, true);
        return;
    }
    auto focusHelper = GetOrCreatePipelineFocusHelper();
    CHECK_NULL_VOID(focusHelper);
    focusHelper->WindowFocusMoveEnd();
}

void PipelineContext::FlushFocusWithNode(RefPtr<FrameNodeBase> focusNode, bool isScope)
{
    auto focusHelper = GetOrCreatePipelineFocusHelper();
    CHECK_NULL_VOID(focusHelper);
    if (!focusHelper->RequestFocusImmediately(focusNode)) {
        TAG_LOGI(AceLogTag::ACE_FOCUS, "Request focus on %{public}s: %{public}s/%{public}d return false",
            isScope ? "scope" : "node", focusNode->GetTag().c_str(), focusNode->GetId());
    }
    dirtyFocusNode_.Reset();
    dirtyFocusScope_.Reset();
    dirtyRequestFocusNode_.Reset();
    focusHelper->WindowFocusMoveEnd();
}

void PipelineContext::FlushRequestFocus()
{
    CHECK_RUN_ON(UI);

    auto requestFocusNode = dirtyRequestFocusNode_.Upgrade();
    if (!requestFocusNode) {
        dirtyRequestFocusNode_.Reset();
    } else {
        auto focusHelper = GetOrCreatePipelineFocusHelper();
        CHECK_NULL_VOID(focusHelper);
        if (!focusHelper->RequestFocusImmediately(requestFocusNode)) {
            TAG_LOGI(AceLogTag::ACE_FOCUS, "Request focus by id on node: %{public}s/%{public}d return false",
                requestFocusNode->GetTag().c_str(), requestFocusNode->GetId());
        }
        dirtyFocusNode_.Reset();
        dirtyFocusScope_.Reset();
        dirtyRequestFocusNode_.Reset();
        return;
    }
}

void PipelineContext::FlushFocusView()
{
    auto container = Container::Current();
    auto focusHelper = GetOrCreatePipelineFocusHelper();
    CHECK_NULL_VOID(focusHelper);
    focusHelper->FlushFocusView(container && container->IsUIExtensionWindow(), container && container->IsDynamicRender());
}

void PipelineContext::FlushFocusScroll()
{
    auto focusHelper = GetOrCreatePipelineFocusHelper();
    CHECK_NULL_VOID(focusHelper);
    focusHelper->FlushFocusScroll();
}

bool PipelineContext::SetIsFocusActive(bool isFocusActive)
{
    if (isFocusActive_ == isFocusActive) {
        return false;
    }
    TAG_LOGI(AceLogTag::ACE_FOCUS, "Pipeline focus turns to %{public}s", isFocusActive ? "active" : "inactive");
    isFocusActive_ = isFocusActive;
    for (auto& pair : isFocusActiveUpdateEvents_) {
        if (pair.second) {
            pair.second(isFocusActive_);
        }
    }
    auto focusHelper = GetOrCreatePipelineFocusHelper();
    CHECK_NULL_RETURN(focusHelper, false);
    return focusHelper->SetFocusActive(rootNode_, isFocusActive_);
}

bool PipelineContext::CheckOverlayFocus()
{
    CHECK_NULL_RETURN(overlayManager_, false);
    auto overlayNode = overlayManager_->GetOverlayNode();
    CHECK_NULL_RETURN(overlayNode, false);
    auto focusHelper = GetOrCreatePipelineFocusHelper();
    CHECK_NULL_RETURN(focusHelper, false);
    return focusHelper->IsCurrentFocus(overlayNode);
}

bool PipelineContext::TriggerKeyEventDispatch(const KeyEvent& event)
{
    auto focusHelper = GetOrCreatePipelineFocusHelper();
    CHECK_NULL_RETURN(focusHelper, false);
    auto curEntryFocusViewFrame = focusHelper->GetCurrentFocusViewTarget();
    auto helper = GetPipelineFrameNodeHelper();
    CHECK_NULL_RETURN(helper, false);
    if (event.isPreIme) {
        return helper->DispatchKeyEventNG(*eventManager_, event, curEntryFocusViewFrame);
    }

    if (!IsSkipShortcutAndFocusMove() && DispatchTabKey(event)) {
        return true;
    }
    return helper->DispatchKeyEventNG(*eventManager_, event, curEntryFocusViewFrame);
}

bool PipelineContext::IsSkipShortcutAndFocusMove()
{
    auto focusHelper = GetOrCreatePipelineFocusHelper();
    CHECK_NULL_RETURN(focusHelper, false);
    auto helper = GetPipelineFrameNodeHelper();
    CHECK_NULL_RETURN(helper, false);
    return helper->IsSkipEventNode(focusHelper->GetCurrentFocusedFrame());
}

bool PipelineContext::DispatchTabKey(const KeyEvent& event)
{
    auto focusHelper = GetOrCreatePipelineFocusHelper();
    CHECK_NULL_RETURN(focusHelper, false);
    return focusHelper->TriggerTabKeyFocusMove(event, isTabJustTriggerOnKeyEvent_,
        [this](bool isFocusActive) { return SetIsFocusActive(isFocusActive); });
}

void PipelineContext::ReDispatch(KeyEvent& keyEvent)
{
    CHECK_NULL_VOID(eventManager_);
    TAG_LOGD(AceLogTag::ACE_WEB, "Web ReDispach key event: code:%{public}d/action:%{public}d.", keyEvent.code,
        keyEvent.action);
    keyEvent.isRedispatch = true;

    if (eventManager_->DispatchKeyboardShortcut(keyEvent)) {
        return;
    }

    auto focusHelper = GetOrCreatePipelineFocusHelper();
    CHECK_NULL_VOID(focusHelper);
    auto curEntryFocusViewFrame = focusHelper->GetCurrentFocusViewTarget();
    if (DispatchTabKey(keyEvent)) {
        return;
    }
    auto helper = GetPipelineFrameNodeHelper();
    CHECK_NULL_VOID(helper);
    helper->DispatchKeyEventNG(*eventManager_, keyEvent, curEntryFocusViewFrame);
}

bool PipelineContext::OnKeyEvent(const KeyEvent& event)
{
    CHECK_NULL_RETURN(eventManager_, false);
    eventManager_->SetPressedKeyCodes(event.pressedCodes);

    if (event.isPreIme) {
        if (TriggerKeyEventDispatch(event)) {
            return true;
        }
        if (!IsSkipShortcutAndFocusMove()) {
            return eventManager_->DispatchKeyboardShortcut(event);
        }
        return false;
    }

    if (event.code == KeyCode::KEY_ESCAPE) {
        auto manager = GetDragDropManager();
        if (manager && manager->IsMSDPDragging()) {
            manager->SetIsDragCancel(true);
            manager->OnDragEnd(PointerEvent(0, 0), "");
            manager->SetIsDragCancel(false);
            return true;
        }
    }

    if (TriggerKeyEventDispatch(event)) {
        return true;
    }

    if (event.code == KeyCode::KEY_ESCAPE && event.action == KeyAction::DOWN) {
        CHECK_NULL_RETURN(overlayManager_, false);
        auto currentContainer = Container::Current();
        if (currentContainer->IsSubContainer()) {
            return overlayManager_->RemoveOverlayInSubwindow();
        }
        return overlayManager_->RemoveOverlay(false);
    }
    return false;
}

bool PipelineContext::RequestFocus(const std::string& targetNodeId, bool isSyncRequest)
{
    auto rootNode = GetFocusedWindowSceneNode();
    if (!rootNode) {
        rootNode = rootNode_;
    }
    CHECK_NULL_RETURN(rootNode, false);
    auto focusHelper = GetOrCreatePipelineFocusHelper();
    CHECK_NULL_RETURN(focusHelper, false);
    auto currentFocusChecked = focusHelper->RequestFocusById(rootNode, targetNodeId, isSyncRequest);
    if (!isSubPipeline_ || currentFocusChecked) {
        return currentFocusChecked;
    }
    auto parentPipelineBase = parentPipeline_.Upgrade();
    CHECK_NULL_RETURN(parentPipelineBase, false);
    auto parentPipelineContext = AceType::DynamicCast<NG::PipelineContext>(parentPipelineBase);
    CHECK_NULL_RETURN(parentPipelineContext, false);
    return parentPipelineContext->RequestFocus(targetNodeId, isSyncRequest);
}

void PipelineContext::AddDirtyFocus(const RefPtr<FrameNodeBase>& node)
{
    CHECK_RUN_ON(UI);
    CHECK_NULL_VOID(node);
    auto helper = GetPipelineFrameNodeHelper();
    CHECK_NULL_VOID(helper);
    if (helper->IsFocusNode(node)) {
        dirtyFocusNode_ = WeakClaim(RawPtr(node));
    } else {
        dirtyFocusScope_ = WeakClaim(RawPtr(node));
    }
    RequestFrame();
}

void PipelineContext::AddDirtyRequestFocus(const RefPtr<FrameNodeBase>& node)
{
    CHECK_RUN_ON(UI);
    CHECK_NULL_VOID(node);
    dirtyRequestFocusNode_ = WeakPtr<FrameNodeBase>(node);
    RequestFrame();
}

void PipelineContext::RootLostFocus(BlurReason reason) const
{
    if (pipelineFocusHelper_) {
        pipelineFocusHelper_->RootLostFocus(rootNode_, reason);
    }
    CHECK_NULL_VOID(overlayManager_);
    overlayManager_->HideAllMenus();
}

void PipelineContext::RegisterFocusCallback()
{
    auto focusHelper = pipelineFocusHelper_;
    CHECK_NULL_VOID(focusHelper);
    focusHelper->SetFocusNodeChangeCallback([](const RefPtr<FrameNodeBase>& node) {
        CHECK_NULL_VOID(node);
        auto helper = PipelineFrameNodeHelperRegister::GetInstance()->CreatePipelineFrameNodeHelper();
        CHECK_NULL_VOID(helper);
        helper->NotifyFocusNodeChangeForInputMethod(node);
    });
}

} // namespace Keels::Ace::NG
