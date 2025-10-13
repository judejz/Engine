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

#include "list_option.h"

#include <cstdint>
#include <vector>

#include "native_node.h"
#include "native_type.h"
#include "node_model.h"

#include "base/error/error_code.h"
#include "base/utils/utils.h"
#include "core/interfaces/arkoala/arkoala_api.h"

#ifdef __cplusplus
extern "C" {
#endif

CJMP_ArkUI_ListItemSwipeActionItem* CJMP_ArkUI_ListItemSwipeActionItem_Create()
{
    CJMP_ArkUI_ListItemSwipeActionItem* item =
        new CJMP_ArkUI_ListItemSwipeActionItem { nullptr, 0.0f, nullptr, nullptr, nullptr, nullptr };
    return item;
}

void CJMP_ArkUI_ListItemSwipeActionItem_Dispose(CJMP_ArkUI_ListItemSwipeActionItem* item)
{
    delete item;
}

void CJMP_ArkUI_ListItemSwipeActionItem_SetContent(CJMP_ArkUI_ListItemSwipeActionItem* item, CJMP_ArkUI_NodeHandle node)
{
    CHECK_NULL_VOID(item);
    item->node = node->uiNodeHandle;
}

void CJMP_ArkUI_ListItemSwipeActionItem_SetActionAreaDistance(CJMP_ArkUI_ListItemSwipeActionItem* item, float distance)
{
    CHECK_NULL_VOID(item);
    item->actionAreaDistance = distance;
}

float CJMP_ArkUI_ListItemSwipeActionItem_GetActionAreaDistance(CJMP_ArkUI_ListItemSwipeActionItem* item)
{
    CHECK_NULL_RETURN(item, 0.0f);
    return item->actionAreaDistance;
}

void CJMP_ArkUI_ListItemSwipeActionItem_SetOnEnterActionArea(CJMP_ArkUI_ListItemSwipeActionItem* item, void (*callback)())
{
    CHECK_NULL_VOID(item);
    item->onEnterActionArea = reinterpret_cast<void*>(callback);
}

void CJMP_ArkUI_ListItemSwipeActionItem_SetOnEnterActionAreaWithUserData(
    CJMP_ArkUI_ListItemSwipeActionItem* item, void* userData, void (*callback)(void* userData))
{
    CHECK_NULL_VOID(item);
    item->onEnterActionArea = reinterpret_cast<void*>(callback);
    item->onEnterActionAreaUserData = userData;
}

void CJMP_ArkUI_ListItemSwipeActionItem_SetOnAction(CJMP_ArkUI_ListItemSwipeActionItem* item, void (*callback)())
{
    CHECK_NULL_VOID(item);
    item->onAction = reinterpret_cast<void*>(callback);
}

void CJMP_ArkUI_ListItemSwipeActionItem_SetOnActionWithUserData(
    CJMP_ArkUI_ListItemSwipeActionItem* item, void* userData, void (*callback)(void* userData))
{
    CHECK_NULL_VOID(item);
    item->onAction = reinterpret_cast<void*>(callback);
    item->onActionUserData = userData;
}

void CJMP_ArkUI_ListItemSwipeActionItem_SetOnExitActionArea(CJMP_ArkUI_ListItemSwipeActionItem* item, void (*callback)())
{
    CHECK_NULL_VOID(item);
    item->onExitActionArea = reinterpret_cast<void*>(callback);
}

void CJMP_ArkUI_ListItemSwipeActionItem_SetOnExitActionAreaWithUserData(
    CJMP_ArkUI_ListItemSwipeActionItem* item, void* userData, void (*callback)(void* userData))
{
    CHECK_NULL_VOID(item);
    item->onExitActionArea = reinterpret_cast<void*>(callback);
    item->onExitActionAreaUserData = userData;
}

void CJMP_ArkUI_ListItemSwipeActionItem_SetOnStateChange(
    CJMP_ArkUI_ListItemSwipeActionItem* item, void (*callback)(CJMP_ArkUI_ListItemSwipeActionState swipeActionState))
{
    CHECK_NULL_VOID(item);
    item->onStateChange = reinterpret_cast<void*>(callback);
}

void CJMP_ArkUI_ListItemSwipeActionItem_SetOnStateChangeWithUserData(CJMP_ArkUI_ListItemSwipeActionItem* item, void* userData,
    void (*callback)(CJMP_ArkUI_ListItemSwipeActionState swipeActionState, void* userData))
{
    CHECK_NULL_VOID(item);
    item->onStateChange = reinterpret_cast<void*>(callback);
    item->onStateChangeUserData = userData;
}

CJMP_ArkUI_ListItemSwipeActionOption* CJMP_ArkUI_ListItemSwipeActionOption_Create()
{
    CJMP_ArkUI_ListItemSwipeActionOption* option = new CJMP_ArkUI_ListItemSwipeActionOption { nullptr, nullptr, 0, nullptr };
    return option;
}

void CJMP_ArkUI_ListItemSwipeActionOption_Dispose(CJMP_ArkUI_ListItemSwipeActionOption* option)
{
    delete option;
}

void CJMP_ArkUI_ListItemSwipeActionOption_SetStart(
    CJMP_ArkUI_ListItemSwipeActionOption* option, CJMP_ArkUI_ListItemSwipeActionItem* item)
{
    CHECK_NULL_VOID(option);
    option->start = item;
}

void CJMP_ArkUI_ListItemSwipeActionOption_SetEnd(
    CJMP_ArkUI_ListItemSwipeActionOption* option, CJMP_ArkUI_ListItemSwipeActionItem* item)
{
    CHECK_NULL_VOID(option);
    option->end = item;
}

void CJMP_ArkUI_ListItemSwipeActionOption_SetEdgeEffect(
    CJMP_ArkUI_ListItemSwipeActionOption* option, CJMP_ArkUI_ListItemSwipeEdgeEffect edgeEffect)
{
    CHECK_NULL_VOID(option);
    option->edgeEffect = edgeEffect;
}

int32_t CJMP_ArkUI_ListItemSwipeActionOption_GetEdgeEffect(CJMP_ArkUI_ListItemSwipeActionOption* option)
{
    CHECK_NULL_RETURN(option, 0);
    return option->edgeEffect;
}

void CJMP_ArkUI_ListItemSwipeActionOption_SetOnOffsetChange(
    CJMP_ArkUI_ListItemSwipeActionOption* option, void (*callback)(float offset))
{
    CHECK_NULL_VOID(option);
    option->onOffsetChange = reinterpret_cast<void*>(callback);
}

void CJMP_ArkUI_ListItemSwipeActionOption_SetOnOffsetChangeWithUserData(
    CJMP_ArkUI_ListItemSwipeActionOption* option, void* userData, void (*callback)(float offset, void* userData))
{
    CHECK_NULL_VOID(option);
    option->onOffsetChange = reinterpret_cast<void*>(callback);
    option->userData = userData;
}

int32_t CJMP_ArkUI_List_CloseAllSwipeActions(CJMP_ArkUI_NodeHandle node, void* userData, void (*onFinish)(void* userData))
{
    CHECK_NULL_RETURN(node, OHOS::Ace::ERROR_CODE_PARAM_INVALID);
    if (node->type != CJMP_ARKUI_NODE_LIST) {
        return OHOS::Ace::ERROR_CODE_NATIVE_IMPL_TYPE_NOT_SUPPORTED;
    }
    auto* fullImpl = OHOS::Ace::NodeModel::GetFullImpl();
    CHECK_NULL_RETURN(fullImpl, OHOS::Ace::ERROR_CODE_NATIVE_IMPL_LIBRARY_NOT_FOUND);

    fullImpl->getNodeModifiers()->getListModifier()->setListCloseAllSwipeActions(
        node->uiNodeHandle, userData, onFinish);
    return OHOS::Ace::ERROR_CODE_NO_ERROR;
}

CJMP_ArkUI_ListChildrenMainSize* CJMP_ArkUI_ListChildrenMainSizeOption_Create()
{
    CJMP_ArkUI_ListChildrenMainSize* option = new CJMP_ArkUI_ListChildrenMainSize { 0, { -1.0f } };
    return option;
}

void CJMP_ArkUI_ListChildrenMainSizeOption_Dispose(CJMP_ArkUI_ListChildrenMainSize* option)
{
    delete option;
}

int32_t CJMP_ArkUI_ListChildrenMainSizeOption_SetDefaultMainSize(
    CJMP_ArkUI_ListChildrenMainSize* option, float defaultMainSize)
{
    CHECK_NULL_RETURN(option, OHOS::Ace::ERROR_CODE_PARAM_INVALID;);
    if (defaultMainSize < 0) {
        return OHOS::Ace::ERROR_CODE_PARAM_INVALID;
    }
    option->defaultMainSize = defaultMainSize;
    return OHOS::Ace::ERROR_CODE_NO_ERROR;
}

float CJMP_ArkUI_ListChildrenMainSizeOption_GetDefaultMainSize(CJMP_ArkUI_ListChildrenMainSize* option)
{
    CHECK_NULL_RETURN(option, -1);
    return option->defaultMainSize;
}

void CJMP_ArkUI_ListChildrenMainSizeOption_Resize(CJMP_ArkUI_ListChildrenMainSize* option, int32_t totalSize)
{
    CHECK_NULL_VOID(option);
    if (totalSize <= 0) {
        return;
    }
    option->mainSize.resize(std::max(totalSize, 0), -1.0f);
}

int32_t CJMP_ArkUI_ListChildrenMainSizeOption_Splice(
    CJMP_ArkUI_ListChildrenMainSize* option, int32_t index, int32_t deleteCount, int32_t addCount)
{
    CHECK_NULL_RETURN(option, OHOS::Ace::ERROR_CODE_PARAM_INVALID);
    if (index < 0 || deleteCount < 0 || addCount < 0 || option->mainSize.size() - 1 < static_cast<size_t>(index)) {
        return OHOS::Ace::ERROR_CODE_PARAM_INVALID;
    }
    while (deleteCount > 0) {
        if (static_cast<size_t>(index) < option->mainSize.size()) {
            option->mainSize.erase(option->mainSize.begin() + index);
        }
        deleteCount--;
    }
    while (addCount > 0) {
        option->mainSize.insert(option->mainSize.begin() + index, -1.0f);
        addCount--;
    }
    return 0;
}

int32_t CJMP_ArkUI_ListChildrenMainSizeOption_UpdateSize(
    CJMP_ArkUI_ListChildrenMainSize* option, int32_t index, float mainSize)
{
    CHECK_NULL_RETURN(option, OHOS::Ace::ERROR_CODE_PARAM_INVALID);
    if (index < 0 || mainSize < 0 || option->mainSize.size() - 1 < static_cast<size_t>(index)) {
        return OHOS::Ace::ERROR_CODE_PARAM_INVALID;
    }
    option->mainSize[index] = mainSize;
    return OHOS::Ace::ERROR_CODE_NO_ERROR;
}

float CJMP_ArkUI_ListChildrenMainSizeOption_GetMainSize(CJMP_ArkUI_ListChildrenMainSize* option, int32_t index)
{
    CHECK_NULL_RETURN(option, -1);
    if (index < 0 || option->mainSize.size() - 1 < static_cast<uint32_t>(index)) {
        return -1;
    }
    return option->mainSize[index];
}

#ifdef __cplusplus
};
#endif
