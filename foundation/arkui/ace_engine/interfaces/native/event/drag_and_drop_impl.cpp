/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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
#include <cstdint>

#include "interfaces/native/drag_and_drop.h"
#include "interfaces/native/node/event_converter.h"
#include "interfaces/native/node/node_model.h"
#include "native_node.h"
#include "native_type.h"
// TODO: NOT USED
// #include "ndk_data_conversion.h"
// TODO: NOT USED
// #include "pixelmap_native_impl.h"
#include "securec.h"

#include "base/error/error_code.h"
#include "base/log/log_wrapper.h"
#include "base/utils/utils.h"
#include "core/interfaces/arkoala/arkoala_api.h"
#include "frameworks/core/common/ace_engine.h"
#include "frameworks/core/common/container.h"
#include "frameworks/core/interfaces/native/node/node_api.h"

#ifdef __cplusplus
extern "C" {
#endif

namespace {
constexpr int32_t MAX_POINTID = 9;
constexpr int32_t MIN_POINTID = 0;
} // namespace

int32_t Keels_ArkUI_DragEvent_GetModifierKeyStates(Keels_ArkUI_DragEvent* event, uint64_t* keys)
{
    if (!event || !keys) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);
    *keys = dragEvent->modifierKeyState;
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t Keels_ArkUI_DragEvent_SetData(Keels_ArkUI_DragEvent* event, KEELS_OH_UdmfData* data)
{
    auto dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);

    if (!event || !data || !dragEvent) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    dragEvent->unifiedData = data;

    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t Keels_ArkUI_DragEvent_GetUdmfData(Keels_ArkUI_DragEvent* event, KEELS_OH_UdmfData* data)
{
/*  // TODO: NOT USED
    auto dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);

    if (!event || !dragEvent || (dragEvent->unifiedData == nullptr) || !data) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }

    if (!(dragEvent->isSuitGetData)) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto unifiedData =
        std::make_shared<Keels::UDMF::UnifiedData>(*reinterpret_cast<Keels::UDMF::UnifiedData*>(dragEvent->unifiedData));

    auto status = Keels::UDMF::NdkDataConversion::GetNdkUnifiedData(unifiedData, data);
    if (status) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
*/
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t Keels_ArkUI_DragEvent_GetDataTypeCount(Keels_ArkUI_DragEvent* event, int32_t* count)
{
    auto dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);

    if (!event || !count || !dragEvent) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    *count = dragEvent->dataTypesCount;
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t Keels_ArkUI_DragEvent_GetDataTypes(
    Keels_ArkUI_DragEvent* event, char* eventTypeArray[], int32_t length, int32_t maxStrLen)
{
    auto dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);
    if (!event || !eventTypeArray || !dragEvent) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }

    if (length < dragEvent->dataTypesCount || maxStrLen < dragEvent->dataTypesMaxStrLength) {
        return KEELS_ARKUI_ERROR_CODE_BUFFER_SIZE_ERROR;
    }
    for (int32_t i = 0; i < length; i++) {
        if (dragEvent->dataTypes[i]) {
            auto strLeng = strlen(dragEvent->dataTypes[i]) + 1;
            auto ret = strncpy_s(eventTypeArray[i], strLeng, dragEvent->dataTypes[i], strLeng - 1);
            if (ret != 0) {
                return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
            }
            eventTypeArray[i][strLeng - 1] = '\0';
        } else {
            eventTypeArray[i][0] = '\0';
        }
    }
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}

Keels_ArkUI_DragAction* Keels_ArkUI_CreateDragActionWithNode(Keels_ArkUI_NodeHandle node)
{
    auto* impl = Keels::Ace::NodeModel::GetFullImpl();
    if (!impl || !node) {
        return nullptr;
    }
    auto dragActions = impl->getDragAdapterAPI()->createDragActionWithNode(node->uiNodeHandle);
    return reinterpret_cast<Keels_ArkUI_DragAction*>(dragActions);
}

Keels_ArkUI_DragAction* Keels_ArkUI_CreateDragActionWithContext(Keels_ArkUI_ContextHandle uiContext)
{
    auto* impl = Keels::Ace::NodeModel::GetFullImpl();
    if (!impl || !uiContext) {
        return nullptr;
    }
    auto* context = reinterpret_cast<ArkUIContext*>(uiContext);
    auto dragActions = impl->getDragAdapterAPI()->createDragActionWithContext(context);
    return reinterpret_cast<Keels_ArkUI_DragAction*>(dragActions);
}

void Keels_ArkUI_DragAction_Dispose(Keels_ArkUI_DragAction* dragAction)
{
    if (!dragAction) {
        return;
    }
    delete reinterpret_cast<ArkUIDragAction*>(dragAction);
    dragAction = nullptr;
}

int32_t Keels_ArkUI_DragAction_SetPointerId(Keels_ArkUI_DragAction* dragAction, int32_t pointer)
{
    if (!dragAction) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto* dragActions = reinterpret_cast<ArkUIDragAction*>(dragAction);
    if (!dragActions) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    if (pointer > MAX_POINTID || pointer < MIN_POINTID) {
        dragActions->pointerId = -1;
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    dragActions->pointerId = pointer;
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}
/* // TODO: NOT USED
int32_t Keels_ArkUI_DragAction_SetPixelMaps(Keels_ArkUI_DragAction* dragAction, Keels_PixelmapNative* pixelmapArray[], int32_t size)
{
    if (!dragAction || !pixelmapArray) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto* dragActions = reinterpret_cast<ArkUIDragAction*>(dragAction);
    if (!dragActions) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    int32_t count = 0;
    for (int32_t index = 0; index < size; index++) {
        if (!pixelmapArray[index]) {
            continue;
        }
        count++;
    }
    if (count < size || size < 0) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    dragActions->pixelmapNativeList = reinterpret_cast<void**>(pixelmapArray);
    dragActions->size = size;
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}
*/
int32_t Keels_ArkUI_DragAction_SetTouchPointX(Keels_ArkUI_DragAction* dragAction, float x)
{
    if (!dragAction) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto* dragActions = reinterpret_cast<ArkUIDragAction*>(dragAction);
    if (!dragActions) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    dragActions->touchPointX = x;
    dragActions->hasTouchPoint = true;
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t Keels_ArkUI_DragAction_SetTouchPointY(Keels_ArkUI_DragAction* dragAction, float y)
{
    if (!dragAction) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto* dragActions = reinterpret_cast<ArkUIDragAction*>(dragAction);
    if (!dragActions) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    dragActions->touchPointY = y;
    dragActions->hasTouchPoint = true;
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t Keels_ArkUI_DragAction_SetData(Keels_ArkUI_DragAction* dragAction, KEELS_OH_UdmfData* data)
{
    if (!dragAction || !data) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto* dragActions = reinterpret_cast<ArkUIDragAction*>(dragAction);
    dragActions->unifiedData = data;
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t Keels_ArkUI_DragAction_SetDragPreviewOption(Keels_ArkUI_DragAction* dragAction, Keels_ArkUI_DragPreviewOption* option)
{
    if (!dragAction || !option) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto* dragActions = reinterpret_cast<ArkUIDragAction*>(dragAction);
    auto* options = reinterpret_cast<ArkUIDragPreViewAndInteractionOptions*>(option);
    if (!dragActions || !options) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    dragActions->dragPreviewOption = *options;
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t Keels_ArkUI_DragAction_RegisterStatusListener(Keels_ArkUI_DragAction* dragAction, void* userData,
    void (*listener)(Keels_ArkUI_DragAndDropInfo* dragAndDropInfo, void* userData))
{
    auto* impl = Keels::Ace::NodeModel::GetFullImpl();
    if (!impl || !dragAction) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    impl->getDragAdapterAPI()->registerStatusListener(
        reinterpret_cast<ArkUIDragAction*>(dragAction), userData, (reinterpret_cast<DragStatusCallback>(listener)));
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}

void Keels_ArkUI_DragAction_UnregisterStatusListener(Keels_ArkUI_DragAction* dragAction)
{
    auto* impl = Keels::Ace::NodeModel::GetFullImpl();
    if (!impl || !dragAction) {
        return;
    }
    impl->getDragAdapterAPI()->unregisterStatusListener(reinterpret_cast<ArkUIDragAction*>(dragAction));
}

Keels_ArkUI_DragStatus Keels_ArkUI_DragAndDropInfo_GetDragStatus(Keels_ArkUI_DragAndDropInfo* dragAndDropInfo)
{
    if (!dragAndDropInfo) {
        return Keels_ArkUI_DragStatus::KEELS_ARKUI_DRAG_STATUS_UNKNOWN;
    }
    auto* dragAndDropInfos = reinterpret_cast<ArkUIDragAndDropInfo*>(dragAndDropInfo);
    if (!dragAndDropInfos) {
        return Keels_ArkUI_DragStatus::KEELS_ARKUI_DRAG_STATUS_UNKNOWN;
    }
    return static_cast<Keels_ArkUI_DragStatus>(dragAndDropInfos->status);
}

Keels_ArkUI_DragEvent* Keels_ArkUI_DragAndDropInfo_GetDragEvent(Keels_ArkUI_DragAndDropInfo* dragAndDropInfo)
{
    if (!dragAndDropInfo) {
        return nullptr;
    }
    auto* dragAndDropInfos = reinterpret_cast<ArkUIDragAndDropInfo*>(dragAndDropInfo);
    return reinterpret_cast<Keels_ArkUI_DragEvent*>(dragAndDropInfos->dragEvent);
}
/*  // TODO: NOT USED
int32_t Keels_ArkUI_StartDrag(Keels_ArkUI_DragAction* dragAction)
{
    if (!dragAction) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto* dragActions = reinterpret_cast<ArkUIDragAction*>(dragAction);
    auto* impl = Keels::Ace::NodeModel::GetFullImpl();
    if (!dragActions || !impl) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    std::vector<std::shared_ptr<Keels::Media::PixelMap>> pixelMapList;
    auto pixelmapArray = reinterpret_cast<Keels_PixelmapNative**>(dragActions->pixelmapNativeList);
    for (int32_t index = 0; index < dragActions->size; index++) {
        if (!pixelmapArray[index]) {
            continue;
        }
        pixelMapList.push_back(pixelmapArray[index]->GetInnerPixelmap());
    }
    dragActions->pixelmapArray = reinterpret_cast<void**>(pixelMapList.data());
    impl->getDragAdapterAPI()->startDrag(dragActions);
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}
*/
Keels_ArkUI_PreDragStatus Keels_ArkUI_NodeEvent_GetPreDragStatus(Keels_ArkUI_NodeEvent* nodeEvent)
{
    if (!nodeEvent || nodeEvent->category != static_cast<int32_t>(NODE_EVENT_CATEGORY_COMPONENT_EVENT)) {
        return Keels_ArkUI_PreDragStatus::KEELS_ARKUI_PRE_DRAG_STATUS_UNKNOWN;
    }
    const auto* originNodeEvent = reinterpret_cast<ArkUINodeEvent*>(nodeEvent->origin);
    if (!originNodeEvent) {
        return Keels_ArkUI_PreDragStatus::KEELS_ARKUI_PRE_DRAG_STATUS_UNKNOWN;
    }
    auto status = static_cast<Keels_ArkUI_PreDragStatus>(originNodeEvent->componentAsyncEvent.data[0].i32);
    return status;
}

int32_t Keels_ArkUI_DragEvent_DisableDefaultDropAnimation(Keels_ArkUI_DragEvent* event, bool disable)
{
    if (!event) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto* dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);
    dragEvent->useCustomDropAnimation = disable;
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t Keels_ArkUI_SetNodeDraggable(Keels_ArkUI_NodeHandle node, bool enabled)
{
    auto* impl = Keels::Ace::NodeModel::GetFullImpl();
    if (!impl || !node) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    impl->getNodeModifiers()->getCommonModifier()->setDraggable(node->uiNodeHandle, enabled);
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}

Keels_ArkUI_DragPreviewOption* Keels_ArkUI_CreateDragPreviewOption(void)
{
    auto* previewOptions = new ArkUIDragPreViewAndInteractionOptions();
    return reinterpret_cast<Keels_ArkUI_DragPreviewOption*>(previewOptions);
}

void Keels_ArkUI_DragPreviewOption_Dispose(Keels_ArkUI_DragPreviewOption* option)
{
    delete reinterpret_cast<ArkUIDragPreViewAndInteractionOptions*>(option);
    option = nullptr;
}

int32_t Keels_ArkUI_DragPreviewOption_SetScaleMode(Keels_ArkUI_DragPreviewOption* option, Keels_ArkUI_DragPreviewScaleMode scaleMode)
{
    if (!option) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto* options = reinterpret_cast<ArkUIDragPreViewAndInteractionOptions*>(option);
    if (scaleMode == Keels_ArkUI_DragPreviewScaleMode::KEELS_ARKUI_DRAG_PREVIEW_SCALE_AUTO) {
        options->isScaleEnabled = true;
        options->isDefaultShadowEnabled = false;
        options->isDefaultRadiusEnabled = false;
    } else {
        options->isScaleEnabled = false;
    }
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t Keels_ArkUI_DragPreviewOption_SetDefaultShadowEnabled(Keels_ArkUI_DragPreviewOption* option, bool enabled)
{
    if (!option) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto* options = reinterpret_cast<ArkUIDragPreViewAndInteractionOptions*>(option);
    options->isDefaultShadowEnabled = enabled;
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t Keels_ArkUI_DragPreviewOption_SetDefaultRadiusEnabled(Keels_ArkUI_DragPreviewOption* option, bool enabled)
{
    if (!option) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto* options = reinterpret_cast<ArkUIDragPreViewAndInteractionOptions*>(option);
    options->isDefaultRadiusEnabled = enabled;
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t Keels_ArkUI_DragPreviewOption_SetNumberBadgeEnabled(Keels_ArkUI_DragPreviewOption* option, bool enabled)
{
    if (!option) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto* options = reinterpret_cast<ArkUIDragPreViewAndInteractionOptions*>(option);
    options->isNumberBadgeEnabled = false;
    options->isShowBadge = enabled;
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t Keels_ArkUI_DragPreviewOption_SetBadgeNumber(Keels_ArkUI_DragPreviewOption* option, uint32_t forcedNumber)
{
    if (!option) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto* options = reinterpret_cast<ArkUIDragPreViewAndInteractionOptions*>(option);
    options->isNumberBadgeEnabled = true;
    options->badgeNumber = static_cast<ArkUI_Int32>(forcedNumber);
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t Keels_ArkUI_DragPreviewOption_SetDefaultAnimationBeforeLiftingEnabled(
    Keels_ArkUI_DragPreviewOption* option, bool enabled)
{
    if (!option) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto* options = reinterpret_cast<ArkUIDragPreViewAndInteractionOptions*>(option);
    options->defaultAnimationBeforeLifting = enabled;
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t Keels_ArkUI_SetNodeDragPreviewOption(Keels_ArkUI_NodeHandle node, Keels_ArkUI_DragPreviewOption* option)
{
    auto* impl = Keels::Ace::NodeModel::GetFullImpl();
    if (!impl || !node) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto* previewOption = reinterpret_cast<ArkUIDragPreViewAndInteractionOptions*>(option);
    ArkUIDragPreViewOptions dragPreviewOptions;
    ArkUI_Int32 modeArray[3] = { -1, -1, -1 };
    ArkUI_Int32 modeSize = 0;

    if (previewOption->isScaleEnabled) {
        modeArray[modeSize] = 1; // 1: DragPreviewMode::AUTO
        modeSize++;
    } else {
        modeArray[modeSize] = 2; // 2:  DragPreviewMode::DISABLE_SCAL
        modeSize++;
        if (previewOption->isDefaultShadowEnabled) {
            modeArray[modeSize] = 3; // 3: DragPreviewMode::ENABLE_DEFAULT_SHADOW
            modeSize++;
        }
        if (previewOption->isDefaultRadiusEnabled) {
            modeArray[modeSize] = 4; // 4: DragPreviewMode::ENABLE_DEFAULT_RADIUS
            modeSize++;
        }
    }
    dragPreviewOptions.isModeArray = true;
    dragPreviewOptions.modeArray = modeArray;
    dragPreviewOptions.modeArrayLength = modeSize;
    dragPreviewOptions.isBadgeNumber = previewOption->isNumberBadgeEnabled;
    dragPreviewOptions.badgeNumber = previewOption->badgeNumber;
    dragPreviewOptions.isShowBadge = previewOption->isShowBadge;

    ArkUIDragInteractionOptions dragInteractionOptions;
    dragInteractionOptions.defaultAnimationBeforeLifting = previewOption->defaultAnimationBeforeLifting;
    dragInteractionOptions.isMultiSelectionEnabled = previewOption->isMultiSelectionEnabled;

    impl->getNodeModifiers()->getCommonModifier()->setDragPreviewOptions(
        node->uiNodeHandle, dragPreviewOptions, dragInteractionOptions);

    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}
/*  // TODO: NOT USED
int32_t Keels_ArkUI_SetNodeDragPreview(Keels_ArkUI_NodeHandle node, Keels_PixelmapNative* preview)
{
    auto* impl = Keels::Ace::NodeModel::GetFullImpl();
    if (!impl || !node) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    if (!preview) {
        impl->getNodeModifiers()->getCommonModifier()->resetDragPreview(node->uiNodeHandle);
        return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
    }
    auto previewPixelNative = reinterpret_cast<Keels_OH_PixelmapNativeHandle>(preview);
    auto pixelMap = previewPixelNative->GetInnerPixelmap();
    impl->getDragAdapterAPI()->setDragPreview(node->uiNodeHandle, &pixelMap);
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}
*/
int32_t Keels_ArkUI_SetNodeAllowedDropDataTypes(Keels_ArkUI_NodeHandle node, const char* typesArray[], int32_t count)
{
    auto* fullImpl = Keels::Ace::NodeModel::GetFullImpl();
    if (!fullImpl || !node || !typesArray) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    fullImpl->getNodeModifiers()->getCommonModifier()->setAllowDrop(node->uiNodeHandle, typesArray, count);
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t Keels_ArkUI_SetDragEventStrictReportWithNode(Keels_ArkUI_NodeHandle node, bool enabled)
{
    auto* fullImpl = Keels::Ace::NodeModel::GetFullImpl();
    if (!fullImpl || !node) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    fullImpl->getDragAdapterAPI()->setDragEventStrictReportingEnabledWithNode(enabled);
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t Keels_ArkUI_SetDragEventStrictReportWithContext(Keels_ArkUI_ContextHandle uiContext, bool enabled)
{
    auto* fullImpl = Keels::Ace::NodeModel::GetFullImpl();
    if (!fullImpl || !uiContext) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto* context = reinterpret_cast<Keels_ArkUI_Context*>(uiContext);
    auto id = context->id;
    fullImpl->getDragAdapterAPI()->setDragEventStrictReportingEnabledWithContext(id, enabled);
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t Keels_ArkUI_DisallowNodeAnyDropDataTypes(Keels_ArkUI_NodeHandle node)
{
    auto* fullImpl = Keels::Ace::NodeModel::GetFullImpl();
    if (!fullImpl || !node) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    fullImpl->getNodeModifiers()->getCommonModifier()->setDisAllowDrop(node->uiNodeHandle);
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t Keels_ArkUI_AllowNodeAllDropDataTypes(Keels_ArkUI_NodeHandle node)
{
    auto* fullImpl = Keels::Ace::NodeModel::GetFullImpl();
    if (!fullImpl || !node) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    fullImpl->getNodeModifiers()->getCommonModifier()->resetAllowDrop(node->uiNodeHandle);
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t Keels_ArkUI_DragEvent_GetDragResult(Keels_ArkUI_DragEvent* event, Keels_ArkUI_DragResult* result)
{
    if (!event || !result) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto* dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);
    *result = static_cast<Keels_ArkUI_DragResult>(dragEvent->dragResult);
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t Keels_ArkUI_DragEvent_SetDragResult(Keels_ArkUI_DragEvent* event, Keels_ArkUI_DragResult result)
{
    if (!event) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto* dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);
    dragEvent->dragResult = static_cast<ArkUI_Int32>(result);
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t Keels_ArkUI_DragEvent_SetSuggestedDropOperation(Keels_ArkUI_DragEvent* event, Keels_ArkUI_DropOperation proposal)
{
    if (!event) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto* dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);
    dragEvent->dragBehavior = static_cast<ArkUI_Int32>(proposal);
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t Keels_ArkUI_DragEvent_GetDropOperation(Keels_ArkUI_DragEvent* event, Keels_ArkUI_DropOperation* operation)
{
    if (!event || !operation) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto* dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);
    if (dragEvent->dragBehavior >= static_cast<int32_t>(Keels_ArkUI_DropOperation::KEELS_ARKUI_DROP_OPERATION_COPY) &&
        dragEvent->dragBehavior <= static_cast<int32_t>(Keels_ArkUI_DropOperation::KEELS_ARKUI_DROP_OPERATION_MOVE)) {
        *operation = static_cast<Keels_ArkUI_DropOperation>(dragEvent->dragBehavior);
    } else {
        *operation = KEELS_ARKUI_DROP_OPERATION_COPY;
    }
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}

float Keels_ArkUI_DragEvent_GetPreviewTouchPointX(Keels_ArkUI_DragEvent* event)
{
    if (!event) {
        return 0.0f;
    }
    auto* dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);
    auto result = static_cast<float>(dragEvent->touchPointX);
    return result;
}

float Keels_ArkUI_DragEvent_GetPreviewTouchPointY(Keels_ArkUI_DragEvent* event)
{
    if (!event) {
        return 0.0f;
    }
    auto* dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);
    auto result = static_cast<float>(dragEvent->touchPointY);
    return result;
}

float Keels_ArkUI_DragEvent_GetPreviewRectWidth(Keels_ArkUI_DragEvent* event)
{
    if (!event) {
        return 0.0f;
    }
    auto* dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);
    auto result = static_cast<float>(dragEvent->previewRectWidth);
    return result;
}

float Keels_ArkUI_DragEvent_GetPreviewRectHeight(Keels_ArkUI_DragEvent* event)
{
    if (!event) {
        return 0.0f;
    }
    auto* dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);
    auto result = static_cast<float>(dragEvent->previewRectHeight);
    return result;
}

float Keels_ArkUI_DragEvent_GetTouchPointXToWindow(Keels_ArkUI_DragEvent* event)
{
    if (!event) {
        return 0.0f;
    }
    auto* dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);
    auto result = static_cast<float>(dragEvent->windowX);
    return result;
}

float Keels_ArkUI_DragEvent_GetTouchPointYToWindow(Keels_ArkUI_DragEvent* event)
{
    if (!event) {
        return 0.0f;
    }
    auto* dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);
    auto result = static_cast<float>(dragEvent->windowY);
    return result;
}

float Keels_ArkUI_DragEvent_GetTouchPointXToDisplay(Keels_ArkUI_DragEvent* event)
{
    if (!event) {
        return 0.0f;
    }
    auto* dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);
    auto result = static_cast<float>(dragEvent->displayX);
    return result;
}

float Keels_ArkUI_DragEvent_GetTouchPointYToDisplay(Keels_ArkUI_DragEvent* event)
{
    if (!event) {
        return 0.0f;
    }
    auto* dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);
    auto result = static_cast<float>(dragEvent->displayY);
    return result;
}

float Keels_ArkUI_DragEvent_GetVelocityX(Keels_ArkUI_DragEvent* event)
{
    if (!event) {
        return 0.0f;
    }
    auto* dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);
    auto result = static_cast<float>(dragEvent->velocityX);
    return result;
}

float Keels_ArkUI_DragEvent_GetVelocityY(Keels_ArkUI_DragEvent* event)
{
    if (!event) {
        return 0.0f;
    }
    auto* dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);
    auto result = static_cast<float>(dragEvent->velocityY);
    return result;
}

float Keels_ArkUI_DragEvent_GetVelocity(Keels_ArkUI_DragEvent* event)
{
    if (!event) {
        return 0.0f;
    }
    auto* dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);
    auto result = static_cast<float>(dragEvent->velocity);
    return result;
}
#ifdef __cplusplus
};
#endif