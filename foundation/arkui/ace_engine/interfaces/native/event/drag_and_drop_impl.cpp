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

int32_t CJMP_ArkUI_DragEvent_GetModifierKeyStates(CJMP_ArkUI_DragEvent* event, uint64_t* keys)
{
    if (!event || !keys) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);
    *keys = dragEvent->modifierKeyState;
    return CJMP_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_DragEvent_SetData(CJMP_ArkUI_DragEvent* event, CJMP_UdmfData* data)
{
    auto dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);

    if (!event || !data || !dragEvent) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    dragEvent->unifiedData = data;

    return CJMP_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_DragEvent_GetUdmfData(CJMP_ArkUI_DragEvent* event, CJMP_UdmfData* data)
{
/*  // TODO: NOT USED
    auto dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);

    if (!event || !dragEvent || (dragEvent->unifiedData == nullptr) || !data) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }

    if (!(dragEvent->isSuitGetData)) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto unifiedData =
        std::make_shared<OHOS::UDMF::UnifiedData>(*reinterpret_cast<OHOS::UDMF::UnifiedData*>(dragEvent->unifiedData));

    auto status = OHOS::UDMF::NdkDataConversion::GetNdkUnifiedData(unifiedData, data);
    if (status) {
        return ARKUI_ERROR_CODE_PARAM_INVALID;
    }
*/
    return CJMP_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_DragEvent_GetDataTypeCount(CJMP_ArkUI_DragEvent* event, int32_t* count)
{
    auto dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);

    if (!event || !count || !dragEvent) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    *count = dragEvent->dataTypesCount;
    return CJMP_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_DragEvent_GetDataTypes(
    CJMP_ArkUI_DragEvent* event, char* eventTypeArray[], int32_t length, int32_t maxStrLen)
{
    auto dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);
    if (!event || !eventTypeArray || !dragEvent) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }

    if (length < dragEvent->dataTypesCount || maxStrLen < dragEvent->dataTypesMaxStrLength) {
        return CJMP_ARKUI_ERROR_CODE_BUFFER_SIZE_ERROR;
    }
    for (int32_t i = 0; i < length; i++) {
        if (dragEvent->dataTypes[i]) {
            auto strLeng = strlen(dragEvent->dataTypes[i]) + 1;
            auto ret = strncpy_s(eventTypeArray[i], strLeng, dragEvent->dataTypes[i], strLeng - 1);
            if (ret != 0) {
                return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
            }
            eventTypeArray[i][strLeng - 1] = '\0';
        } else {
            eventTypeArray[i][0] = '\0';
        }
    }
    return CJMP_ARKUI_ERROR_CODE_NO_ERROR;
}

CJMP_ArkUI_DragAction* CJMP_ArkUI_CreateDragActionWithNode(CJMP_ArkUI_NodeHandle node)
{
    auto* impl = OHOS::Ace::NodeModel::GetFullImpl();
    if (!impl || !node) {
        return nullptr;
    }
    auto dragActions = impl->getDragAdapterAPI()->createDragActionWithNode(node->uiNodeHandle);
    return reinterpret_cast<CJMP_ArkUI_DragAction*>(dragActions);
}

CJMP_ArkUI_DragAction* CJMP_ArkUI_CreateDragActionWithContext(CJMP_ArkUI_ContextHandle uiContext)
{
    auto* impl = OHOS::Ace::NodeModel::GetFullImpl();
    if (!impl || !uiContext) {
        return nullptr;
    }
    auto* context = reinterpret_cast<ArkUIContext*>(uiContext);
    auto dragActions = impl->getDragAdapterAPI()->createDragActionWithContext(context);
    return reinterpret_cast<CJMP_ArkUI_DragAction*>(dragActions);
}

void CJMP_ArkUI_DragAction_Dispose(CJMP_ArkUI_DragAction* dragAction)
{
    if (!dragAction) {
        return;
    }
    delete reinterpret_cast<ArkUIDragAction*>(dragAction);
    dragAction = nullptr;
}

int32_t CJMP_ArkUI_DragAction_SetPointerId(CJMP_ArkUI_DragAction* dragAction, int32_t pointer)
{
    if (!dragAction) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto* dragActions = reinterpret_cast<ArkUIDragAction*>(dragAction);
    if (!dragActions) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    if (pointer > MAX_POINTID || pointer < MIN_POINTID) {
        dragActions->pointerId = -1;
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    dragActions->pointerId = pointer;
    return CJMP_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_DragAction_SetTouchPointX(CJMP_ArkUI_DragAction* dragAction, float x)
{
    if (!dragAction) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto* dragActions = reinterpret_cast<ArkUIDragAction*>(dragAction);
    if (!dragActions) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    dragActions->touchPointX = x;
    dragActions->hasTouchPoint = true;
    return CJMP_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_DragAction_SetTouchPointY(CJMP_ArkUI_DragAction* dragAction, float y)
{
    if (!dragAction) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto* dragActions = reinterpret_cast<ArkUIDragAction*>(dragAction);
    if (!dragActions) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    dragActions->touchPointY = y;
    dragActions->hasTouchPoint = true;
    return CJMP_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_DragAction_SetData(CJMP_ArkUI_DragAction* dragAction, CJMP_UdmfData* data)
{
    if (!dragAction || !data) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto* dragActions = reinterpret_cast<ArkUIDragAction*>(dragAction);
    dragActions->unifiedData = data;
    return CJMP_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_DragAction_SetDragPreviewOption(CJMP_ArkUI_DragAction* dragAction, CJMP_ArkUI_DragPreviewOption* option)
{
    if (!dragAction || !option) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto* dragActions = reinterpret_cast<ArkUIDragAction*>(dragAction);
    auto* options = reinterpret_cast<ArkUIDragPreViewAndInteractionOptions*>(option);
    if (!dragActions || !options) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    dragActions->dragPreviewOption = *options;
    return CJMP_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_DragAction_RegisterStatusListener(CJMP_ArkUI_DragAction* dragAction, void* userData,
    void (*listener)(CJMP_ArkUI_DragAndDropInfo* dragAndDropInfo, void* userData))
{
    auto* impl = OHOS::Ace::NodeModel::GetFullImpl();
    if (!impl || !dragAction) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    impl->getDragAdapterAPI()->registerStatusListener(
        reinterpret_cast<ArkUIDragAction*>(dragAction), userData, (reinterpret_cast<DragStatusCallback>(listener)));
    return CJMP_ARKUI_ERROR_CODE_NO_ERROR;
}

void CJMP_ArkUI_DragAction_UnregisterStatusListener(CJMP_ArkUI_DragAction* dragAction)
{
    auto* impl = OHOS::Ace::NodeModel::GetFullImpl();
    if (!impl || !dragAction) {
        return;
    }
    impl->getDragAdapterAPI()->unregisterStatusListener(reinterpret_cast<ArkUIDragAction*>(dragAction));
}

CJMP_ArkUI_DragStatus CJMP_ArkUI_DragAndDropInfo_GetDragStatus(CJMP_ArkUI_DragAndDropInfo* dragAndDropInfo)
{
    if (!dragAndDropInfo) {
        return CJMP_ArkUI_DragStatus::ARKUI_DRAG_STATUS_UNKNOWN;
    }
    auto* dragAndDropInfos = reinterpret_cast<ArkUIDragAndDropInfo*>(dragAndDropInfo);
    if (!dragAndDropInfos) {
        return CJMP_ArkUI_DragStatus::ARKUI_DRAG_STATUS_UNKNOWN;
    }
    return static_cast<CJMP_ArkUI_DragStatus>(dragAndDropInfos->status);
}

CJMP_ArkUI_DragEvent* CJMP_ArkUI_DragAndDropInfo_GetDragEvent(CJMP_ArkUI_DragAndDropInfo* dragAndDropInfo)
{
    if (!dragAndDropInfo) {
        return nullptr;
    }
    auto* dragAndDropInfos = reinterpret_cast<ArkUIDragAndDropInfo*>(dragAndDropInfo);
    return reinterpret_cast<CJMP_ArkUI_DragEvent*>(dragAndDropInfos->dragEvent);
}

CJMP_ArkUI_PreDragStatus CJMP_ArkUI_NodeEvent_GetPreDragStatus(CJMP_ArkUI_NodeEvent* nodeEvent)
{
    if (!nodeEvent || nodeEvent->category != static_cast<int32_t>(NODE_EVENT_CATEGORY_COMPONENT_EVENT)) {
        return CJMP_ArkUI_PreDragStatus::ARKUI_PRE_DRAG_STATUS_UNKNOWN;
    }
    const auto* originNodeEvent = reinterpret_cast<CJMP_ArkUINodeEvent*>(nodeEvent->origin);
    if (!originNodeEvent) {
        return CJMP_ArkUI_PreDragStatus::ARKUI_PRE_DRAG_STATUS_UNKNOWN;
    }
    auto status = static_cast<CJMP_ArkUI_PreDragStatus>(originNodeEvent->componentAsyncEvent.data[0].i32);
    return status;
}

int32_t CJMP_ArkUI_DragEvent_DisableDefaultDropAnimation(CJMP_ArkUI_DragEvent* event, bool disable)
{
    if (!event) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto* dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);
    dragEvent->useCustomDropAnimation = disable;
    return CJMP_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_SetNodeDraggable(CJMP_ArkUI_NodeHandle node, bool enabled)
{
    auto* impl = OHOS::Ace::NodeModel::GetFullImpl();
    if (!impl || !node) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    impl->getNodeModifiers()->getCommonModifier()->setDraggable(node->uiNodeHandle, enabled);
    return CJMP_ARKUI_ERROR_CODE_NO_ERROR;
}

CJMP_ArkUI_DragPreviewOption* CJMP_ArkUI_CreateDragPreviewOption(void)
{
    auto* previewOptions = new ArkUIDragPreViewAndInteractionOptions();
    return reinterpret_cast<CJMP_ArkUI_DragPreviewOption*>(previewOptions);
}

void CJMP_ArkUI_DragPreviewOption_Dispose(CJMP_ArkUI_DragPreviewOption* option)
{
    delete reinterpret_cast<ArkUIDragPreViewAndInteractionOptions*>(option);
    option = nullptr;
}

int32_t CJMP_ArkUI_DragPreviewOption_SetScaleMode(CJMP_ArkUI_DragPreviewOption* option, CJMP_ArkUI_DragPreviewScaleMode scaleMode)
{
    if (!option) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto* options = reinterpret_cast<ArkUIDragPreViewAndInteractionOptions*>(option);
    if (scaleMode == CJMP_ArkUI_DragPreviewScaleMode::ARKUI_DRAG_PREVIEW_SCALE_AUTO) {
        options->isScaleEnabled = true;
        options->isDefaultShadowEnabled = false;
        options->isDefaultRadiusEnabled = false;
    } else {
        options->isScaleEnabled = false;
    }
    return CJMP_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_DragPreviewOption_SetDefaultShadowEnabled(CJMP_ArkUI_DragPreviewOption* option, bool enabled)
{
    if (!option) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto* options = reinterpret_cast<ArkUIDragPreViewAndInteractionOptions*>(option);
    options->isDefaultShadowEnabled = enabled;
    return CJMP_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_DragPreviewOption_SetDefaultRadiusEnabled(CJMP_ArkUI_DragPreviewOption* option, bool enabled)
{
    if (!option) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto* options = reinterpret_cast<ArkUIDragPreViewAndInteractionOptions*>(option);
    options->isDefaultRadiusEnabled = enabled;
    return CJMP_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_DragPreviewOption_SetNumberBadgeEnabled(CJMP_ArkUI_DragPreviewOption* option, bool enabled)
{
    if (!option) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto* options = reinterpret_cast<ArkUIDragPreViewAndInteractionOptions*>(option);
    options->isNumberBadgeEnabled = false;
    options->isShowBadge = enabled;
    return CJMP_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_DragPreviewOption_SetBadgeNumber(CJMP_ArkUI_DragPreviewOption* option, uint32_t forcedNumber)
{
    if (!option) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto* options = reinterpret_cast<ArkUIDragPreViewAndInteractionOptions*>(option);
    options->isNumberBadgeEnabled = true;
    options->badgeNumber = static_cast<CJMP_ArkUI_Int32>(forcedNumber);
    return CJMP_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_DragPreviewOption_SetDefaultAnimationBeforeLiftingEnabled(
    CJMP_ArkUI_DragPreviewOption* option, bool enabled)
{
    if (!option) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto* options = reinterpret_cast<ArkUIDragPreViewAndInteractionOptions*>(option);
    options->defaultAnimationBeforeLifting = enabled;
    return CJMP_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_SetNodeDragPreviewOption(CJMP_ArkUI_NodeHandle node, CJMP_ArkUI_DragPreviewOption* option)
{
    auto* impl = OHOS::Ace::NodeModel::GetFullImpl();
    if (!impl || !node) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto* previewOption = reinterpret_cast<ArkUIDragPreViewAndInteractionOptions*>(option);
    ArkUIDragPreViewOptions dragPreviewOptions;
    CJMP_ArkUI_Int32 modeArray[3] = { -1, -1, -1 };
    CJMP_ArkUI_Int32 modeSize = 0;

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

    return CJMP_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_SetNodeAllowedDropDataTypes(CJMP_ArkUI_NodeHandle node, const char* typesArray[], int32_t count)
{
    auto* fullImpl = OHOS::Ace::NodeModel::GetFullImpl();
    if (!fullImpl || !node || !typesArray) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    fullImpl->getNodeModifiers()->getCommonModifier()->setAllowDrop(node->uiNodeHandle, typesArray, count);
    return CJMP_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_SetDragEventStrictReportWithNode(CJMP_ArkUI_NodeHandle node, bool enabled)
{
    auto* fullImpl = OHOS::Ace::NodeModel::GetFullImpl();
    if (!fullImpl || !node) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    fullImpl->getDragAdapterAPI()->setDragEventStrictReportingEnabledWithNode(enabled);
    return CJMP_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_SetDragEventStrictReportWithContext(CJMP_ArkUI_ContextHandle uiContext, bool enabled)
{
    auto* fullImpl = OHOS::Ace::NodeModel::GetFullImpl();
    if (!fullImpl || !uiContext) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto* context = reinterpret_cast<CJMP_ArkUI_Context*>(uiContext);
    auto id = context->id;
    fullImpl->getDragAdapterAPI()->setDragEventStrictReportingEnabledWithContext(id, enabled);
    return CJMP_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_DisallowNodeAnyDropDataTypes(CJMP_ArkUI_NodeHandle node)
{
    auto* fullImpl = OHOS::Ace::NodeModel::GetFullImpl();
    if (!fullImpl || !node) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    fullImpl->getNodeModifiers()->getCommonModifier()->setDisAllowDrop(node->uiNodeHandle);
    return CJMP_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_AllowNodeAllDropDataTypes(CJMP_ArkUI_NodeHandle node)
{
    auto* fullImpl = OHOS::Ace::NodeModel::GetFullImpl();
    if (!fullImpl || !node) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    fullImpl->getNodeModifiers()->getCommonModifier()->resetAllowDrop(node->uiNodeHandle);
    return CJMP_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_DragEvent_GetDragResult(CJMP_ArkUI_DragEvent* event, CJMP_ArkUI_DragResult* result)
{
    if (!event || !result) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto* dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);
    *result = static_cast<CJMP_ArkUI_DragResult>(dragEvent->dragResult);
    return CJMP_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_DragEvent_SetDragResult(CJMP_ArkUI_DragEvent* event, CJMP_ArkUI_DragResult result)
{
    if (!event) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto* dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);
    dragEvent->dragResult = static_cast<CJMP_ArkUI_Int32>(result);
    return CJMP_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_DragEvent_SetSuggestedDropOperation(CJMP_ArkUI_DragEvent* event, CJMP_ArkUI_DropOperation proposal)
{
    if (!event) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto* dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);
    dragEvent->dragBehavior = static_cast<CJMP_ArkUI_Int32>(proposal);
    return CJMP_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_DragEvent_GetDropOperation(CJMP_ArkUI_DragEvent* event, CJMP_ArkUI_DropOperation* operation)
{
    if (!event || !operation) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto* dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);
    if (dragEvent->dragBehavior >= static_cast<int32_t>(CJMP_ArkUI_DropOperation::ARKUI_DROP_OPERATION_COPY) &&
        dragEvent->dragBehavior <= static_cast<int32_t>(CJMP_ArkUI_DropOperation::ARKUI_DROP_OPERATION_MOVE)) {
        *operation = static_cast<CJMP_ArkUI_DropOperation>(dragEvent->dragBehavior);
    } else {
        *operation = ARKUI_DROP_OPERATION_COPY;
    }
    return CJMP_ARKUI_ERROR_CODE_NO_ERROR;
}

float CJMP_ArkUI_DragEvent_GetPreviewTouchPointX(CJMP_ArkUI_DragEvent* event)
{
    if (!event) {
        return 0.0f;
    }
    auto* dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);
    auto result = static_cast<float>(dragEvent->touchPointX);
    return result;
}

float CJMP_ArkUI_DragEvent_GetPreviewTouchPointY(CJMP_ArkUI_DragEvent* event)
{
    if (!event) {
        return 0.0f;
    }
    auto* dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);
    auto result = static_cast<float>(dragEvent->touchPointY);
    return result;
}

float CJMP_ArkUI_DragEvent_GetPreviewRectWidth(CJMP_ArkUI_DragEvent* event)
{
    if (!event) {
        return 0.0f;
    }
    auto* dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);
    auto result = static_cast<float>(dragEvent->previewRectWidth);
    return result;
}

float CJMP_ArkUI_DragEvent_GetPreviewRectHeight(CJMP_ArkUI_DragEvent* event)
{
    if (!event) {
        return 0.0f;
    }
    auto* dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);
    auto result = static_cast<float>(dragEvent->previewRectHeight);
    return result;
}

float CJMP_ArkUI_DragEvent_GetTouchPointXToWindow(CJMP_ArkUI_DragEvent* event)
{
    if (!event) {
        return 0.0f;
    }
    auto* dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);
    auto result = static_cast<float>(dragEvent->windowX);
    return result;
}

float CJMP_ArkUI_DragEvent_GetTouchPointYToWindow(CJMP_ArkUI_DragEvent* event)
{
    if (!event) {
        return 0.0f;
    }
    auto* dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);
    auto result = static_cast<float>(dragEvent->windowY);
    return result;
}

float CJMP_ArkUI_DragEvent_GetTouchPointXToDisplay(CJMP_ArkUI_DragEvent* event)
{
    if (!event) {
        return 0.0f;
    }
    auto* dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);
    auto result = static_cast<float>(dragEvent->displayX);
    return result;
}

float CJMP_ArkUI_DragEvent_GetTouchPointYToDisplay(CJMP_ArkUI_DragEvent* event)
{
    if (!event) {
        return 0.0f;
    }
    auto* dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);
    auto result = static_cast<float>(dragEvent->displayY);
    return result;
}

float CJMP_ArkUI_DragEvent_GetVelocityX(CJMP_ArkUI_DragEvent* event)
{
    if (!event) {
        return 0.0f;
    }
    auto* dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);
    auto result = static_cast<float>(dragEvent->velocityX);
    return result;
}

float CJMP_ArkUI_DragEvent_GetVelocityY(CJMP_ArkUI_DragEvent* event)
{
    if (!event) {
        return 0.0f;
    }
    auto* dragEvent = reinterpret_cast<ArkUIDragEvent*>(event);
    auto result = static_cast<float>(dragEvent->velocityY);
    return result;
}

float CJMP_ArkUI_DragEvent_GetVelocity(CJMP_ArkUI_DragEvent* event)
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