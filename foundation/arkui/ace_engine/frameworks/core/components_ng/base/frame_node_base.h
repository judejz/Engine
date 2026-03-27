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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_BASE_FRAME_NODE_BASE_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_BASE_FRAME_NODE_BASE_H

#include <string>

#include "base/view_data/view_data_wrap.h"
#include "core/components_ng/base/ui_node.h"
#include "core/components_ng/base/geometry_node.h"
#include "core/components_ng/event/event_hub.h"
#include "core/components_ng/layout/layout_property.h"
#include "core/components_ng/property/measure_property.h"
#include "core/components_ng/render/render_context.h"

namespace Keels::Ace {
struct VisibleCallbackInfo;
}

namespace Keels::Ace::NG {

class ACE_FORCE_EXPORT FrameNodeBase : public UINode {
    DECLARE_ACE_TYPE(FrameNodeBase, UINode);

public:
    FrameNodeBase(const std::string& tag, int32_t nodeId, bool isRoot = false);
    ~FrameNodeBase() override = default;

    virtual void AddPredictLayoutNode(const RefPtr<FrameNodeBase>& node) = 0;
    virtual RefPtr<FrameNodeBase> GetAncestorNodeOfFrameNode(bool checkBoundary = false) const = 0;
    virtual const RefPtr<GeometryNode>& GetGeometryNode() const = 0;
    virtual RefPtr<FrameNodeBase> GetPageNode() const = 0;
    virtual const RefPtr<RenderContext>& GetRenderContext() const = 0;
    virtual const RefPtr<LayoutProperty>& GetLayoutProperty() const = 0;
    virtual RefPtr<GestureEventHub> GetOrCreateGestureEventHub() const = 0;
    virtual void UpdateLayoutConstraint(const MeasureProperty& calcLayoutConstraint) = 0;
    virtual void SetOnAreaChangeCallback(OnAreaChangedFunc&& callback) = 0;
    virtual bool IsLayoutDirtyMarked() const = 0;
    virtual LayoutConstraintF GetLayoutConstraint() const = 0;
    virtual void SetVisibleAreaUserCallback(
        const std::vector<double>& ratios, const VisibleCallbackInfo& callback) = 0;
    virtual void SetVisibleAreaInnerCallback(
        const std::vector<double>& ratios, const VisibleCallbackInfo& callback, bool isCalculateInnerClip = false) = 0;
    virtual void TriggerVisibleAreaChangeCallback(uint64_t timestamp, bool forceDisappear = false) = 0;
    virtual void TriggerOnAreaChangeCallback(uint64_t nanoTimestamp) = 0;
    virtual bool IsPrivacySensitive() const = 0;
    virtual void NotifyFillRequestSuccess(
        RefPtr<ViewDataWrap> viewDataWrap, RefPtr<PageNodeInfoWrap> nodeWrap, AceAutoFillType autoFillType) = 0;
    virtual void NotifyFillRequestFailed(int32_t errCode, const std::string& fillContent = "", bool isPopup = false) = 0;
    virtual std::string ProvideRestoreInfo() const = 0;
    virtual void Measure(const std::optional<LayoutConstraintF>& parentConstraint) = 0;
    virtual void Layout() = 0;
    virtual void ProcessFreezeNode() = 0;
    virtual void ProcessPropertyDiff() = 0;
    virtual void ClearChangeInfoFlag() = 0;
    virtual void ProcessFrameNodeChangeFlag() = 0;
};

} // namespace Keels::Ace::NG

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_BASE_FRAME_NODE_BASE_H
