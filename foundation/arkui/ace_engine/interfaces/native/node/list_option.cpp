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

Keels_ArkUI_ListItemSwipeActionItem* Keels_ArkUI_ListItemSwipeActionItem_Create()
{
    Keels_ArkUI_ListItemSwipeActionItem* item =
        new Keels_ArkUI_ListItemSwipeActionItem { nullptr, 0.0f, nullptr, nullptr, nullptr, nullptr };
    return item;
}

void Keels_ArkUI_ListItemSwipeActionItem_Dispose(Keels_ArkUI_ListItemSwipeActionItem* item)
{
    delete item;
}

void Keels_ArkUI_ListItemSwipeActionItem_SetContent(Keels_ArkUI_ListItemSwipeActionItem* item, Keels_ArkUI_NodeHandle node)
{
    CHECK_NULL_VOID(item);
    item->node = node->uiNodeHandle;
}

void Keels_ArkUI_ListItemSwipeActionItem_SetActionAreaDistance(Keels_ArkUI_ListItemSwipeActionItem* item, float distance)
{
    CHECK_NULL_VOID(item);
    item->actionAreaDistance = distance;
}

float Keels_ArkUI_ListItemSwipeActionItem_GetActionAreaDistance(Keels_ArkUI_ListItemSwipeActionItem* item)
{
    CHECK_NULL_RETURN(item, 0.0f);
    return item->actionAreaDistance;
}

void Keels_ArkUI_ListItemSwipeActionItem_SetOnEnterActionArea(Keels_ArkUI_ListItemSwipeActionItem* item, void (*callback)())
{
    CHECK_NULL_VOID(item);
    item->onEnterActionArea = reinterpret_cast<void*>(callback);
}

void Keels_ArkUI_ListItemSwipeActionItem_SetOnEnterActionAreaWithUserData(
    Keels_ArkUI_ListItemSwipeActionItem* item, void* userData, void (*callback)(void* userData))
{
    CHECK_NULL_VOID(item);
    item->onEnterActionArea = reinterpret_cast<void*>(callback);
    item->onEnterActionAreaUserData = userData;
}

void Keels_ArkUI_ListItemSwipeActionItem_SetOnAction(Keels_ArkUI_ListItemSwipeActionItem* item, void (*callback)())
{
    CHECK_NULL_VOID(item);
    item->onAction = reinterpret_cast<void*>(callback);
}

void Keels_ArkUI_ListItemSwipeActionItem_SetOnActionWithUserData(
    Keels_ArkUI_ListItemSwipeActionItem* item, void* userData, void (*callback)(void* userData))
{
    CHECK_NULL_VOID(item);
    item->onAction = reinterpret_cast<void*>(callback);
    item->onActionUserData = userData;
}

void Keels_ArkUI_ListItemSwipeActionItem_SetOnExitActionArea(Keels_ArkUI_ListItemSwipeActionItem* item, void (*callback)())
{
    CHECK_NULL_VOID(item);
    item->onExitActionArea = reinterpret_cast<void*>(callback);
}

void Keels_ArkUI_ListItemSwipeActionItem_SetOnExitActionAreaWithUserData(
    Keels_ArkUI_ListItemSwipeActionItem* item, void* userData, void (*callback)(void* userData))
{
    CHECK_NULL_VOID(item);
    item->onExitActionArea = reinterpret_cast<void*>(callback);
    item->onExitActionAreaUserData = userData;
}

void Keels_ArkUI_ListItemSwipeActionItem_SetOnStateChange(
    Keels_ArkUI_ListItemSwipeActionItem* item, void (*callback)(Keels_ArkUI_ListItemSwipeActionState swipeActionState))
{
    CHECK_NULL_VOID(item);
    item->onStateChange = reinterpret_cast<void*>(callback);
}

void Keels_ArkUI_ListItemSwipeActionItem_SetOnStateChangeWithUserData(Keels_ArkUI_ListItemSwipeActionItem* item, void* userData,
    void (*callback)(Keels_ArkUI_ListItemSwipeActionState swipeActionState, void* userData))
{
    CHECK_NULL_VOID(item);
    item->onStateChange = reinterpret_cast<void*>(callback);
    item->onStateChangeUserData = userData;
}

Keels_ArkUI_ListItemSwipeActionOption* Keels_ArkUI_ListItemSwipeActionOption_Create()
{
    Keels_ArkUI_ListItemSwipeActionOption* option = new Keels_ArkUI_ListItemSwipeActionOption { nullptr, nullptr, 0, nullptr };
    return option;
}

void Keels_ArkUI_ListItemSwipeActionOption_Dispose(Keels_ArkUI_ListItemSwipeActionOption* option)
{
    delete option;
}

void Keels_ArkUI_ListItemSwipeActionOption_SetStart(
    Keels_ArkUI_ListItemSwipeActionOption* option, Keels_ArkUI_ListItemSwipeActionItem* item)
{
    CHECK_NULL_VOID(option);
    option->start = item;
}

void Keels_ArkUI_ListItemSwipeActionOption_SetEnd(
    Keels_ArkUI_ListItemSwipeActionOption* option, Keels_ArkUI_ListItemSwipeActionItem* item)
{
    CHECK_NULL_VOID(option);
    option->end = item;
}

void Keels_ArkUI_ListItemSwipeActionOption_SetEdgeEffect(
    Keels_ArkUI_ListItemSwipeActionOption* option, Keels_ArkUI_ListItemSwipeEdgeEffect edgeEffect)
{
    CHECK_NULL_VOID(option);
    option->edgeEffect = edgeEffect;
}

int32_t Keels_ArkUI_ListItemSwipeActionOption_GetEdgeEffect(Keels_ArkUI_ListItemSwipeActionOption* option)
{
    CHECK_NULL_RETURN(option, 0);
    return option->edgeEffect;
}

void Keels_ArkUI_ListItemSwipeActionOption_SetOnOffsetChange(
    Keels_ArkUI_ListItemSwipeActionOption* option, void (*callback)(float offset))
{
    CHECK_NULL_VOID(option);
    option->onOffsetChange = reinterpret_cast<void*>(callback);
}

void Keels_ArkUI_ListItemSwipeActionOption_SetOnOffsetChangeWithUserData(
    Keels_ArkUI_ListItemSwipeActionOption* option, void* userData, void (*callback)(float offset, void* userData))
{
    CHECK_NULL_VOID(option);
    option->onOffsetChange = reinterpret_cast<void*>(callback);
    option->userData = userData;
}

int32_t Keels_ArkUI_List_CloseAllSwipeActions(Keels_ArkUI_NodeHandle node, void* userData, void (*onFinish)(void* userData))
{
    CHECK_NULL_RETURN(node, Keels::Ace::ERROR_CODE_PARAM_INVALID);
    if (node->type != KEELS_ARKUI_NODE_LIST) {
        return Keels::Ace::ERROR_CODE_NATIVE_IMPL_TYPE_NOT_SUPPORTED;
    }
    auto* fullImpl = Keels::Ace::NodeModel::GetFullImpl();
    CHECK_NULL_RETURN(fullImpl, Keels::Ace::ERROR_CODE_NATIVE_IMPL_LIBRARY_NOT_FOUND);

    fullImpl->getNodeModifiers()->getListModifier()->setListCloseAllSwipeActions(
        node->uiNodeHandle, userData, onFinish);
    return Keels::Ace::ERROR_CODE_NO_ERROR;
}

Keels_ArkUI_ListChildrenMainSize* Keels_ArkUI_ListChildrenMainSizeOption_Create()
{
    Keels_ArkUI_ListChildrenMainSize* option = new Keels_ArkUI_ListChildrenMainSize { 0, { -1.0f } };
    return option;
}

void Keels_ArkUI_ListChildrenMainSizeOption_Dispose(Keels_ArkUI_ListChildrenMainSize* option)
{
    delete option;
}

int32_t Keels_ArkUI_ListChildrenMainSizeOption_SetDefaultMainSize(
    Keels_ArkUI_ListChildrenMainSize* option, float defaultMainSize)
{
    CHECK_NULL_RETURN(option, Keels::Ace::ERROR_CODE_PARAM_INVALID;);
    if (defaultMainSize < 0) {
        return Keels::Ace::ERROR_CODE_PARAM_INVALID;
    }
    option->defaultMainSize = defaultMainSize;
    return Keels::Ace::ERROR_CODE_NO_ERROR;
}

float Keels_ArkUI_ListChildrenMainSizeOption_GetDefaultMainSize(Keels_ArkUI_ListChildrenMainSize* option)
{
    CHECK_NULL_RETURN(option, -1);
    return option->defaultMainSize;
}

void Keels_ArkUI_ListChildrenMainSizeOption_Resize(Keels_ArkUI_ListChildrenMainSize* option, int32_t totalSize)
{
    CHECK_NULL_VOID(option);
    if (totalSize <= 0) {
        return;
    }
    option->mainSize.resize(std::max(totalSize, 0), -1.0f);
}

int32_t Keels_ArkUI_ListChildrenMainSizeOption_Splice(
    Keels_ArkUI_ListChildrenMainSize* option, int32_t index, int32_t deleteCount, int32_t addCount)
{
    CHECK_NULL_RETURN(option, Keels::Ace::ERROR_CODE_PARAM_INVALID);
    if (index < 0 || deleteCount < 0 || addCount < 0 || option->mainSize.size() - 1 < static_cast<size_t>(index)) {
        return Keels::Ace::ERROR_CODE_PARAM_INVALID;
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

int32_t Keels_ArkUI_ListChildrenMainSizeOption_UpdateSize(
    Keels_ArkUI_ListChildrenMainSize* option, int32_t index, float mainSize)
{
    CHECK_NULL_RETURN(option, Keels::Ace::ERROR_CODE_PARAM_INVALID);
    if (index < 0 || mainSize < 0 || option->mainSize.size() - 1 < static_cast<size_t>(index)) {
        return Keels::Ace::ERROR_CODE_PARAM_INVALID;
    }
    option->mainSize[index] = mainSize;
    return Keels::Ace::ERROR_CODE_NO_ERROR;
}

float Keels_ArkUI_ListChildrenMainSizeOption_GetMainSize(Keels_ArkUI_ListChildrenMainSize* option, int32_t index)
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
