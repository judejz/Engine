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

#include "native_interface.h"
#include "native_node.h"
#include "native_animate.h"
#include "node/animate_impl.h"
#include "node/dialog_model.h"
#include "node/gesture_impl.h"
#include "node/native_compatible.h"
#include "node/node_model.h"
#include "node_extened.h"

#include "base/log/log_wrapper.h"

namespace {

constexpr int32_t CURRENT_NATIVE_NODE_API_VERSION = 1;

ArkUI_NativeNodeAPI_Compatible nodeImpl_compatible = {
    CURRENT_NATIVE_NODE_API_VERSION,
    Keels::Ace::NodeModel::CreateNode,
    Keels::Ace::NodeModel::DisposeNode,
    Keels::Ace::NodeModel::AddChild,
    Keels::Ace::NodeModel::RemoveChild,
    Keels::Ace::NodeModel::InsertChildAfter,
    Keels::Ace::NodeModel::InsertChildBefore,
    Keels::Ace::NodeModel::InsertChildAt,
    Keels::Ace::NodeModel::SetAttribute,
    Keels::Ace::NodeModel::GetAttribute,
    Keels::Ace::NodeModel::ResetAttribute,
    Keels::Ace::NodeModel::RegisterNodeEvent,
    Keels::Ace::NodeModel::UnregisterNodeEvent,
    Keels::Ace::NodeModel::RegisterOnEvent,
    Keels::Ace::NodeModel::UnregisterOnEvent,
    Keels::Ace::NodeModel::MarkDirty,
};

Keels_ArkUI_NativeNodeAPI_1 nodeImpl_1 = {
    CURRENT_NATIVE_NODE_API_VERSION,
    Keels::Ace::NodeModel::CreateNode,
    Keels::Ace::NodeModel::DisposeNode,
    Keels::Ace::NodeModel::AddChild,
    Keels::Ace::NodeModel::RemoveChild,
    Keels::Ace::NodeModel::InsertChildAfter,
    Keels::Ace::NodeModel::InsertChildBefore,
    Keels::Ace::NodeModel::InsertChildAt,
    Keels::Ace::NodeModel::SetAttribute,
    Keels::Ace::NodeModel::GetAttribute,
    Keels::Ace::NodeModel::ResetAttribute,
    Keels::Ace::NodeModel::RegisterNodeEvent,
    Keels::Ace::NodeModel::UnregisterNodeEvent,
    Keels::Ace::NodeModel::RegisterOnEvent,
    Keels::Ace::NodeModel::UnregisterOnEvent,
    Keels::Ace::NodeModel::MarkDirty,
    Keels::Ace::NodeModel::GetTotalChildCount,
    Keels::Ace::NodeModel::GetChildAt,
    Keels::Ace::NodeModel::GetFirstChild,
    Keels::Ace::NodeModel::GetLastChild,
    Keels::Ace::NodeModel::GetPreviousSibling,
    Keels::Ace::NodeModel::GetNextSibling,
    Keels::Ace::NodeModel::RegisterNodeCustomEvent,
    Keels::Ace::NodeModel::UnregisterNodeCustomEvent,
    Keels::Ace::NodeModel::RegisterNodeCustomReceiver,
    Keels::Ace::NodeModel::UnregisterNodeCustomEventReceiver,
    Keels::Ace::NodeModel::SetMeasuredSize,
    Keels::Ace::NodeModel::SetLayoutPosition,
    Keels::Ace::NodeModel::GetMeasuredSize,
    Keels::Ace::NodeModel::GetLayoutPosition,
    Keels::Ace::NodeModel::MeasureNode,
    Keels::Ace::NodeModel::LayoutNode,
    Keels::Ace::NodeModel::AddNodeEventReceiver,
    Keels::Ace::NodeModel::RemoveNodeEventReceiver,
    Keels::Ace::NodeModel::AddNodeCustomEventReceiver,
    Keels::Ace::NodeModel::RemoveNodeCustomEventReceiver,
    Keels::Ace::NodeModel::SetUserData,
    Keels::Ace::NodeModel::GetUserData,
    Keels::Ace::NodeModel::SetLengthMetricUnit,
    Keels::Ace::NodeModel::GetParent,
    Keels::Ace::NodeModel::RemoveAllChildren,
};

Keels_ArkUI_NativeDialogAPI_1 dialogImpl_1 = {
    Keels::Ace::DialogModel::Create,
    Keels::Ace::DialogModel::Dispose,
    Keels::Ace::DialogModel::SetContent,
    Keels::Ace::DialogModel::RemoveContent,
    Keels::Ace::DialogModel::SetContentAlignment,
    Keels::Ace::DialogModel::ResetContentAlignment,
    Keels::Ace::DialogModel::SetModalMode,
    Keels::Ace::DialogModel::SetAutoCancel,
    Keels::Ace::DialogModel::SetMask,
    Keels::Ace::DialogModel::SetBackgroundColor,
    Keels::Ace::DialogModel::SetCornerRadius,
    Keels::Ace::DialogModel::SetGridColumnCount,
    Keels::Ace::DialogModel::EnableCustomStyle,
    Keels::Ace::DialogModel::EnableCustomAnimation,
    Keels::Ace::DialogModel::RegisterOnWillDismiss,
    Keels::Ace::DialogModel::Show,
    Keels::Ace::DialogModel::Close,
    Keels::Ace::DialogModel::RegisterOnWillDismissWithUserData,
};

constexpr int32_t CURRENT_NATIVE_GESTURE_API_VERSION = 1;
Keels_ArkUI_NativeGestureAPI_1 gestureImpl_1 = {
    CURRENT_NATIVE_GESTURE_API_VERSION,
    Keels::Ace::GestureModel::CreateTapGesture,
    Keels::Ace::GestureModel::CreateLongPressGesture,
    Keels::Ace::GestureModel::CreatePanGesture,
    Keels::Ace::GestureModel::CreatePinchGesture,
    Keels::Ace::GestureModel::CreateRotationGesture,
    Keels::Ace::GestureModel::CreateSwipeGesture,
    Keels::Ace::GestureModel::CreateGroupGesture,
    Keels::Ace::GestureModel::DisposeGesture,
    Keels::Ace::GestureModel::AddChildGesture,
    Keels::Ace::GestureModel::RemoveChildGesture,
    Keels::Ace::GestureModel::SetGestureEventTarget,
    Keels::Ace::GestureModel::AddGestureToNode,
    Keels::Ace::GestureModel::RemoveGestureFromNode,
    Keels::Ace::GestureModel::SetGestureInterrupterToNode,
    Keels::Ace::GestureModel::GetGestureType,
    Keels::Ace::GestureModel::SetInnerGestureParallelTo,
    Keels::Ace::GestureModel::CreateTapGestureWithDistanceThreshold,
};

Keels_ArkUI_NativeAnimateAPI_1 animateImpl_1 = {
    Keels::Ace::AnimateModel::AnimateTo,
    Keels::Ace::AnimateModel::KeyframeAnimateTo,
    Keels::Ace::AnimateModel::CreateAnimator,
    Keels::Ace::AnimateModel::DisposeAnimator,
};

} // namespace

#ifdef __cplusplus
extern "C" {
#endif

void* OH_ArkUI_QueryModuleInterface(Keels_ArkUI_NativeAPIVariantKind type, int32_t version)
{
    if (!Keels::Ace::NodeModel::InitialFullImpl()) {
        TAG_LOGE(Keels::Ace::AceLogTag::ACE_NATIVE_NODE,
            "fail to get %{public}d node api family of %{public}d version, impl library is not found", type, version);
        return nullptr;
    }
    switch (type) {
        case KEELS_ARKUI_NATIVE_NODE: {
            switch (version) {
                case 0:
                case 1:
                    return &nodeImpl_compatible;
                default: {
                    TAG_LOGE(Keels::Ace::AceLogTag::ACE_NATIVE_NODE,
                        "fail to get basic node api family, version is incorrect: %{public}d", version);
                    return nullptr;
                }
            }
            break;
        }
        case KEELS_ARKUI_NATIVE_DIALOG: {
            switch (version) {
                case 0:
                case 1:
                    return &dialogImpl_1;
                default: {
                    TAG_LOGE(Keels::Ace::AceLogTag::ACE_NATIVE_NODE,
                        "fail to get dialog api family, version is incorrect: %{public}d", version);
                    return nullptr;
                }
            }
        }
        case KEELS_ARKUI_NATIVE_GESTURE: {
            switch (version) {
                case 0:
                case 1:
                    return &gestureImpl_1;
                default: {
                    TAG_LOGE(Keels::Ace::AceLogTag::ACE_NATIVE_NODE,
                        "fail to get gesture api family, version is incorrect: %{public}d", version);
                    return nullptr;
                }
            }
            break;
        }
        default: {
            TAG_LOGE(Keels::Ace::AceLogTag::ACE_NATIVE_NODE,
                "fail to get %{public}d node api family, version is incorrect: %{public}d", type, version);
            return nullptr;
        }
    }
}

void* OH_ArkUI_GetNativeAPI(Keels_ArkUI_NativeAPIVariantKind type, int32_t version)
{
    return OH_ArkUI_QueryModuleInterface(type, version);
}

void* Keels_ArkUI_QueryModuleInterfaceByName(Keels_ArkUI_NativeAPIVariantKind type, const char* structName)
{
    if (!Keels::Ace::NodeModel::InitialFullImpl()) {
        TAG_LOGE(Keels::Ace::AceLogTag::ACE_NATIVE_NODE,
            "fail to get %{public}d node api family, impl library is not found", type);
        return nullptr;
    }
    switch (type) {
        case KEELS_ARKUI_NATIVE_NODE:
            if (strcmp(structName, "Keels_ArkUI_NativeNodeAPI_1") == 0) {
                return &nodeImpl_1;
            }
            break;
        case KEELS_ARKUI_NATIVE_DIALOG:
            if (strcmp(structName, "Keels_ArkUI_NativeDialogAPI_1") == 0) {
                return &dialogImpl_1;
            }
            break;
        case KEELS_ARKUI_NATIVE_GESTURE:
            if (strcmp(structName, "Keels_ArkUI_NativeGestureAPI_1") == 0) {
                return &gestureImpl_1;
            }
            break;
        case KEELS_ARKUI_NATIVE_ANIMATE:
            if (strcmp(structName, "Keels_ArkUI_NativeAnimateAPI_1") == 0) {
                return &animateImpl_1;
            }
            break;
        default:
            break;
    }
    return nullptr;
}

#ifdef __cplusplus
};
#endif
