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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_PIPELINE_NG_PIPELINE_FOCUS_HELPER_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_PIPELINE_NG_PIPELINE_FOCUS_HELPER_H

#include <functional>
#include <string>

#include "base/memory/referenced.h"
#include "core/event/key_event.h"

namespace Keels::Ace::NG {

class FrameNode;
class FrameNodeBase;

class ACE_FORCE_EXPORT PipelineFocusHelper : public virtual AceType {
    DECLARE_ACE_TYPE(PipelineFocusHelper, AceType);

public:
    using FocusNodeChangeCallback = std::function<void(const RefPtr<FrameNodeBase>&)>;

    ~PipelineFocusHelper() override = default;

    virtual void SetFocusNodeChangeCallback(FocusNodeChangeCallback&& callback) = 0;

    virtual void EnsureFocusManager() = 0;

    virtual void InitializeRootFocus(const RefPtr<FrameNodeBase>& rootNode) = 0;
    virtual bool RequestFocusImmediately(const RefPtr<FrameNodeBase>& focusNode) = 0;
    virtual bool RequestFocusById(const RefPtr<FrameNodeBase>& rootNode, const std::string& targetNodeId,
        bool isSyncRequest) = 0;
    virtual void RootLostFocus(const RefPtr<FrameNodeBase>& rootNode, BlurReason reason) const = 0;
    virtual bool SetFocusActive(const RefPtr<FrameNodeBase>& rootNode, bool isFocusActive) = 0;
    virtual bool IsCurrentFocus(const RefPtr<FrameNodeBase>& node) const = 0;
    virtual void FlushFocusView(bool isUIExtensionWindow, bool isDynamicRender) = 0;
    virtual void FlushFocusScroll() = 0;
    virtual RefPtr<FrameNodeBase> GetCurrentFocusedFrame() const = 0;
    virtual RefPtr<FrameNodeBase> GetCurrentFocusViewTarget() const = 0;
    virtual bool TriggerTabKeyFocusMove(
        const KeyEvent& event, bool& isTabJustTriggerOnKeyEvent, const std::function<bool(bool)>& setFocusActive) = 0;
    virtual void DumpFocusTree(const RefPtr<FrameNodeBase>& node) const = 0;
    virtual void DumpFocusManager() const = 0;
    virtual void WindowFocusMoveEnd() = 0;
    virtual void WindowFocus(bool isFocus) = 0;

    virtual bool CurrentFocusViewHasDefaultFocusNode() const = 0;
    virtual void RequestFrame(const RefPtr<FrameNodeBase>& node) const = 0;
    virtual RefPtr<FrameNodeBase> GetCurrentScreenNode() const = 0;
};

} // namespace Keels::Ace::NG

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_PIPELINE_NG_PIPELINE_FOCUS_HELPER_H
