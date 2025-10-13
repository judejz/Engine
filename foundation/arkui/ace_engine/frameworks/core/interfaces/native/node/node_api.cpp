/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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

#include "core/interfaces/native/node/node_api.h"

#include <array>
#include <deque>
#include <securec.h>

#include "base/error/error_code.h"
#include "base/log/ace_trace.h"
#include "base/log/log_wrapper.h"
#include "base/utils/macros.h"
#include "base/utils/utils.h"
#include "core/common/container.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/observer_handler.h"
#include "core/components_ng/base/ui_node.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/pattern/navigation/navigation_stack.h"
#include "core/interfaces/arkoala/arkoala_api.h"
#include "core/interfaces/native/node/alphabet_indexer_modifier.h"
#include "core/interfaces/native/node/calendar_picker_modifier.h"
#include "core/interfaces/native/node/canvas_rendering_context_2d_modifier.h"
#include "core/interfaces/native/node/custom_dialog_model.h"
#include "core/interfaces/native/node/drag_adapter_impl.h"
#include "core/interfaces/native/node/grid_modifier.h"
#include "core/interfaces/native/node/image_animator_modifier.h"
#include "core/interfaces/native/node/node_adapter_impl.h"
#include "core/interfaces/native/node/node_animate.h"
#include "core/interfaces/native/node/node_canvas_modifier.h"
#include "core/interfaces/native/node/node_checkbox_modifier.h"
#include "core/interfaces/native/node/node_common_modifier.h"
#include "core/interfaces/native/node/node_drag_modifier.h"
#include "core/interfaces/native/node/node_date_picker_modifier.h"
#include "core/interfaces/native/node/node_image_modifier.h"
#include "core/interfaces/native/node/node_list_item_modifier.h"
#include "core/interfaces/native/node/node_list_modifier.h"
#include "core/interfaces/native/node/node_refresh_modifier.h"
#include "core/interfaces/native/node/node_scroll_modifier.h"
#include "core/interfaces/native/node/node_slider_modifier.h"
#include "core/interfaces/native/node/node_swiper_modifier.h"
#include "core/interfaces/native/node/node_span_modifier.h"
#include "core/interfaces/native/node/node_text_area_modifier.h"
#include "core/interfaces/native/node/node_text_input_modifier.h"
#include "core/interfaces/native/node/node_text_modifier.h"
#include "core/interfaces/native/node/node_textpicker_modifier.h"
#include "core/interfaces/native/node/node_timepicker_modifier.h"
#include "core/interfaces/native/node/node_toggle_modifier.h"
#include "core/interfaces/native/node/radio_modifier.h"
#include "core/interfaces/native/node/search_modifier.h"
#include "core/interfaces/native/node/select_modifier.h"
#include "core/interfaces/native/node/util_modifier.h"
#include "core/interfaces/native/node/view_model.h"
#include "core/interfaces/native/node/water_flow_modifier.h"
#include "core/pipeline_ng/pipeline_context.h"
#include "frameworks/core/common/container.h"
#include <hilog/log.h>
namespace OHOS::Ace::NG {
namespace {
constexpr int32_t INVLID_VALUE = -1;

int32_t WriteStringToBuffer(const std::string& src, char* buffer, int32_t bufferSize, int32_t* writeLen)
{
    CHECK_NULL_RETURN(buffer, ERROR_CODE_PARAM_INVALID);
    CHECK_NULL_RETURN(writeLen, ERROR_CODE_PARAM_INVALID);
    if (src.empty()) {
        return ERROR_CODE_NO_ERROR;
    }
    int32_t srcLength = static_cast<int32_t>(src.length());
    if (bufferSize - 1 < srcLength) {
        *writeLen = srcLength == INT32_MAX ? INT32_MAX : srcLength + 1;
        return ERROR_CODE_NATIVE_IMPL_BUFFER_SIZE_ERROR;
    }
    src.copy(buffer, srcLength);
    buffer[srcLength] = '\0';
    *writeLen = srcLength;
    return ERROR_CODE_NO_ERROR;
}

std::shared_ptr<NavDestinationInfo> GetNavDestinationInfoByNode(CJMP_ArkUINodeHandle node)
{
    FrameNode* currentNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_RETURN(currentNode, nullptr);
    return NG::UIObserverHandler::GetInstance().GetNavigationState(Ace::AceType::Claim<FrameNode>(currentNode));
}

std::shared_ptr<RouterPageInfoNG> GetRouterPageInfoByNode(CJMP_ArkUINodeHandle node)
{
    FrameNode* currentNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_RETURN(currentNode, nullptr);
    return NG::UIObserverHandler::GetInstance().GetRouterPageState(Ace::AceType::Claim<FrameNode>(currentNode));
}

RefPtr<NavigationStack> GetNavigationStackByNode(CJMP_ArkUINodeHandle node)
{
    FrameNode* currentNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_RETURN(currentNode, nullptr);
    auto pipeline = currentNode->GetContext();
    CHECK_NULL_RETURN(pipeline, nullptr);
    auto navigationMgr = pipeline->GetNavigationManager();
    CHECK_NULL_RETURN(navigationMgr, nullptr);
    auto result = navigationMgr->GetNavigationInfo(Ace::AceType::Claim<FrameNode>(currentNode));
    CHECK_NULL_RETURN(result, nullptr);
    return result->pathStack.Upgrade();
}
} // namespace

ArkUI_Int64 GetUIState(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_RETURN(frameNode, 0);
    auto eventHub = frameNode->GetEventHub<EventHub>();
    CHECK_NULL_RETURN(eventHub, 0);
    return eventHub->GetCurrentUIState();
}

void SetSupportedUIState(CJMP_ArkUINodeHandle node, ArkUI_Int64 state)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    auto eventHub = frameNode->GetEventHub<EventHub>();
    CHECK_NULL_VOID(eventHub);
    eventHub->AddSupportedState(static_cast<uint64_t>(state));
}

namespace NodeModifier {
const ArkUIStateModifier* GetUIStateModifier()
{
    static const ArkUIStateModifier modifier = { GetUIState, SetSupportedUIState };
    return &modifier;
}

const CJUIStateModifier* GetCJUIStateModifier()
{
    static const CJUIStateModifier modifier = { GetUIState, SetSupportedUIState };
    return &modifier;
}
} // namespace NodeModifier

namespace NodeEvent {
std::deque<CJMP_ArkUINodeEvent> g_eventQueue;
int CheckEvent(CJMP_ArkUINodeEvent* event)
{
    if (!g_eventQueue.empty()) {
        *event = g_eventQueue.front();
        g_eventQueue.pop_front();
        return 1;
    }
    return 0;
}

static EventReceiver globalEventReceiver = nullptr;

void SendArkUIAsyncEvent(CJMP_ArkUINodeEvent* event)
{
    if (globalEventReceiver) {
        globalEventReceiver(event);
    } else {
        g_eventQueue.push_back(*event);
    }
}
} // namespace NodeEvent

namespace CustomNodeEvent {
std::deque<CJMP_ArkUICustomNodeEvent> g_eventQueue;
int CheckEvent(CJMP_ArkUICustomNodeEvent* event)
{
    if (!g_eventQueue.empty()) {
        *event = g_eventQueue.front();
        g_eventQueue.pop_front();
        return 1;
    }
    return 0;
}

void (*g_fliter)(CJMP_ArkUICustomNodeEvent* event) = nullptr;
void SendArkUIAsyncEvent(CJMP_ArkUICustomNodeEvent* event)
{
    if (g_fliter) {
        g_fliter(event);
    } else {
        g_eventQueue.push_back(*event);
    }
}
} // namespace CustomNodeEvent

namespace {

void SetCustomCallback(ArkUIVMContext context, CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 callback)
{
    ViewModel::SetCustomCallback(context, node, callback);
}

CJMP_ArkUINodeHandle CreateNode(ArkUINodeType type, int peerId, CJMP_ArkUI_Int32 flags)
{
    OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, "[CJMP]", "CJMP_ArkUINodeHandle CreateNode %{public}d", type);
    TAG_LOGI(AceLogTag::ACE_NATIVE_NODE, "CJMP_ArkUINodeHandle CreateNode %d", type);
    CJMP_ArkUINodeHandle node = nullptr;
    if (flags == ARKUI_NODE_FLAG_C) {
        TAG_LOGI(AceLogTag::ACE_NATIVE_NODE, "ARKUI_NODE_FLAG_C");
        OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, "[CJMP]", "ARKUI_NODE_FLAG_C");
        ContainerScope Scope(Container::CurrentIdSafelyWithCheck());
        node = reinterpret_cast<CJMP_ArkUINodeHandle>(ViewModel::CreateNode(type, peerId));
    } else {
        node = reinterpret_cast<CJMP_ArkUINodeHandle>(ViewModel::CreateNode(type, peerId));
    }
    return node;
}

CJMP_ArkUINodeHandle CreateNodeWithParams(ArkUINodeType type, int peerId, CJMP_ArkUI_Int32 flags, const ArkUI_Params& params)
{
    auto* node = reinterpret_cast<CJMP_ArkUINodeHandle>(ViewModel::CreateNodeWithParams(type, peerId, params));
    return node;
}

void DisposeNode(CJMP_ArkUINodeHandle node)
{
    ViewModel::DisposeNode(node);
}

ArkUI_CharPtr GetName(CJMP_ArkUINodeHandle node)
{
    return ViewModel::GetName(node);
}

static void DumpTree(CJMP_ArkUINodeHandle node, int indent)
{
    TAG_LOGI(AceLogTag::ACE_NATIVE_NODE, "dumpTree %{public}p", node);
}

void DumpTreeNode(CJMP_ArkUINodeHandle node)
{
    DumpTree(node, 0);
}

CJMP_ArkUI_Int32 AddChild(CJMP_ArkUINodeHandle parent, CJMP_ArkUINodeHandle child)
{
    auto* nodeAdapter = NodeAdapter::GetNodeAdapterAPI()->getNodeAdapter(parent);
    if (nodeAdapter) {
        return ERROR_CODE_NATIVE_IMPL_NODE_ADAPTER_EXIST;
    }
    ViewModel::AddChild(parent, child);
    return ERROR_CODE_NO_ERROR;
}

CJMP_ArkUI_Int32 InsertChildAt(CJMP_ArkUINodeHandle parent, CJMP_ArkUINodeHandle child, int32_t position)
{
    auto* nodeAdapter = NodeAdapter::GetNodeAdapterAPI()->getNodeAdapter(parent);
    if (nodeAdapter) {
        return ERROR_CODE_NATIVE_IMPL_NODE_ADAPTER_EXIST;
    }
    ViewModel::InsertChildAt(parent, child, position);
    return ERROR_CODE_NO_ERROR;
}

void RemoveChild(CJMP_ArkUINodeHandle parent, CJMP_ArkUINodeHandle child)
{
    ViewModel::RemoveChild(parent, child);
}

CJMP_ArkUI_Int32 InsertChildAfter(CJMP_ArkUINodeHandle parent, CJMP_ArkUINodeHandle child, CJMP_ArkUINodeHandle sibling)
{
    auto* nodeAdapter = NodeAdapter::GetNodeAdapterAPI()->getNodeAdapter(parent);
    if (nodeAdapter) {
        return ERROR_CODE_NATIVE_IMPL_NODE_ADAPTER_EXIST;
    }
    ViewModel::InsertChildAfter(parent, child, sibling);
    return ERROR_CODE_NO_ERROR;
}

ArkUI_Bool IsBuilderNode(CJMP_ArkUINodeHandle node)
{
    return ViewModel::IsBuilderNode(node);
}

ArkUI_Float64 ConvertLengthMetricsUnit(ArkUI_Float64 value, CJMP_ArkUI_Int32 originUnit, CJMP_ArkUI_Int32 targetUnit)
{
    Dimension lengthMetric(value, static_cast<DimensionUnit>(originUnit));
    return lengthMetric.GetNativeValue(static_cast<DimensionUnit>(targetUnit));
}

CJMP_ArkUI_Int32 InsertChildBefore(CJMP_ArkUINodeHandle parent, CJMP_ArkUINodeHandle child, CJMP_ArkUINodeHandle sibling)
{
    auto* nodeAdapter = NodeAdapter::GetNodeAdapterAPI()->getNodeAdapter(parent);
    if (nodeAdapter) {
        return ERROR_CODE_NATIVE_IMPL_NODE_ADAPTER_EXIST;
    }
    ViewModel::InsertChildBefore(parent, child, sibling);
    return ERROR_CODE_NO_ERROR;
}

void SetAttribute(CJMP_ArkUINodeHandle node, ArkUI_CharPtr attribute, ArkUI_CharPtr value)
{
    TAG_LOGE(AceLogTag::ACE_NATIVE_NODE, "%{public}p SetAttribute %{public}s, %{public}s", node, attribute, value);
}

ArkUI_CharPtr GetAttribute(CJMP_ArkUINodeHandle node, ArkUI_CharPtr attribute)
{
    TAG_LOGE(AceLogTag::ACE_NATIVE_NODE, "%{public}p GetAttribute %{public}s", node, attribute);
    return "";
}

void ResetAttribute(CJMP_ArkUINodeHandle nodePtr, ArkUI_CharPtr attribute)
{
    TAG_LOGI(AceLogTag::ACE_NATIVE_NODE, "Reset attribute %{public}s", attribute);
}

typedef void (*ComponentAsyncEventHandler)(CJMP_ArkUINodeHandle node, void* extraParam);

typedef void (*ResetComponentAsyncEventHandler)(CJMP_ArkUINodeHandle node);

/**
 * IMPORTANT!!!
 * the order of declaring the handler must be same as the in the CJMP_ArkUIEventSubKind enum
 */
/* clang-format off */
const ComponentAsyncEventHandler commonNodeAsyncEventHandlers[] = {
    NodeModifier::SetOnAppear,
    NodeModifier::SetOnDisappear,
    NodeModifier::SetOnTouch,
    NodeModifier::SetOnClick,
    NodeModifier::SetOnHover,
    NodeModifier::SetOnBlur,
    nullptr,
    NodeModifier::SetOnMouse,
    NodeModifier::SetOnAreaChange,
    nullptr,
    nullptr,
    NodeModifier::SetOnFocus,
    NodeModifier::SetOnTouchIntercept,
    NodeModifier::SetOnAttach,
    NodeModifier::SetOnDetach,
    NodeModifier::SetOnAccessibilityActions,
    NodeModifier::SetOnDragStart,
    NodeModifier::SetOnDragEnter,
    NodeModifier::SetOnDragDrop,
    NodeModifier::SetOnDragMove,
    NodeModifier::SetOnDragLeave,
    NodeModifier::SetOnDragEnd,
    NodeModifier::SetOnPreDrag,
};

const ComponentAsyncEventHandler scrollNodeAsyncEventHandlers[] = {
    nullptr, // NodeModifier::SetOnScroll,
    nullptr, // NodeModifier::SetOnScrollFrameBegin,
    nullptr, // NodeModifier::SetScrollOnWillScroll,
    nullptr, // NodeModifier::SetScrollOnDidScroll,
    nullptr, // NodeModifier::SetOnScrollStart,
    nullptr, // NodeModifier::SetOnScrollStop,
    nullptr, // NodeModifier::SetOnScrollEdge,
    nullptr, // NodeModifier::SetOnScrollReachStart,
    nullptr, // NodeModifier::SetOnScrollReachEnd,
};

const ComponentAsyncEventHandler TEXT_NODE_ASYNC_EVENT_HANDLERS[] = {
    NodeModifier::SetOnDetectResultUpdate,
};

const ComponentAsyncEventHandler textInputNodeAsyncEventHandlers[] = {
    NodeModifier::SetOnTextInputEditChange,
    NodeModifier::SetTextInputOnSubmit,
    NodeModifier::SetOnTextInputChange,
    NodeModifier::SetOnTextInputCut,
    NodeModifier::SetOnTextInputPaste,
    NodeModifier::SetOnTextInputSelectionChange,
    NodeModifier::SetOnTextInputContentSizeChange,
    NodeModifier::SetOnTextInputInputFilterError,
    NodeModifier::SetTextInputOnTextContentScroll,
    NodeModifier::SetTextInputOnWillInsert,
    NodeModifier::SetTextInputOnDidInsert,
    NodeModifier::SetTextInputOnWillDelete,
    NodeModifier::SetTextInputOnDidDelete,
};

const ComponentAsyncEventHandler textAreaNodeAsyncEventHandlers[] = {
    nullptr, // NodeModifier::SetOnTextAreaEditChange,
    nullptr,
    nullptr, // NodeModifier::SetOnTextAreaChange,
    nullptr, // NodeModifier::SetOnTextAreaPaste,
    nullptr, // NodeModifier::SetOnTextAreaSelectionChange,
    nullptr, // NodeModifier::SetTextAreaOnSubmit,
    nullptr, // NodeModifier::SetOnTextAreaContentSizeChange,
    nullptr, // NodeModifier::SetOnTextAreaInputFilterError,
    nullptr, // NodeModifier::SetTextAreaOnTextContentScroll,
    nullptr, // NodeModifier::SetTextAreaOnWillInsertValue,
    nullptr, // NodeModifier::SetTextAreaOnDidInsertValue,
    nullptr, // NodeModifier::SetTextAreaOnWillDeleteValue,
    nullptr, // NodeModifier::SetTextAreaOnDidDeleteValue,
};

const ComponentAsyncEventHandler refreshNodeAsyncEventHandlers[] = {
    nullptr, // NodeModifier::SetRefreshOnStateChange,
    nullptr, // NodeModifier::SetOnRefreshing,
    nullptr, // NodeModifier::SetRefreshOnOffsetChange,
    nullptr, // NodeModifier::SetRefreshChangeEvent,
};

const ComponentAsyncEventHandler TOGGLE_NODE_ASYNC_EVENT_HANDLERS[] = {
    nullptr, // NodeModifier::SetOnToggleChange,
};

const ComponentAsyncEventHandler imageNodeAsyncEventHandlers[] = {
    nullptr, // NodeModifier::SetImageOnComplete,
    nullptr, // NodeModifier::SetImageOnError,
    nullptr, // NodeModifier::SetImageOnSvgPlayFinish,
    nullptr, // NodeModifier::SetImageOnDownloadProgress,
};

const ComponentAsyncEventHandler DATE_PICKER_NODE_ASYNC_EVENT_HANDLERS[] = {
    nullptr, // NodeModifier::SetDatePickerOnDateChange,
};

const ComponentAsyncEventHandler TIME_PICKER_NODE_ASYNC_EVENT_HANDLERS[] = {
    nullptr, // NodeModifier::SetTimePickerOnChange,
};

const ComponentAsyncEventHandler TEXT_PICKER_NODE_ASYNC_EVENT_HANDLERS[] = {
    nullptr, // NodeModifier::SetTextPickerOnChange,
};

const ComponentAsyncEventHandler CALENDAR_PICKER_NODE_ASYNC_EVENT_HANDLERS[] = {
    nullptr, // NodeModifier::SetCalendarPickerOnChange,
};

const ComponentAsyncEventHandler CHECKBOX_NODE_ASYNC_EVENT_HANDLERS[] = {
    nullptr, // NodeModifier::SetCheckboxChange,
};

const ComponentAsyncEventHandler SLIDER_NODE_ASYNC_EVENT_HANDLERS[] = {
    nullptr, // NodeModifier::SetSliderChange,
};

const ComponentAsyncEventHandler SWIPER_NODE_ASYNC_EVENT_HANDLERS[] = {
    nullptr, // NodeModifier::SetSwiperChange,
    nullptr, // NodeModifier::SetSwiperAnimationStart,
    nullptr, // NodeModifier::SetSwiperAnimationEnd,
    nullptr, // NodeModifier::SetSwiperGestureSwipe,
    nullptr, // NodeModifier::SetSwiperOnContentDidScroll,
};

const ComponentAsyncEventHandler CANVAS_NODE_ASYNC_EVENT_HANDLERS[] = {
    nullptr, // NodeModifier::SetCanvasOnReady,
};

const ComponentAsyncEventHandler listNodeAsyncEventHandlers[] = {
    nullptr, // NodeModifier::SetOnListScroll,
    nullptr, // NodeModifier::SetOnListScrollIndex,
    nullptr, // NodeModifier::SetOnListScrollStart,
    nullptr, // NodeModifier::SetOnListScrollStop,
    nullptr, // NodeModifier::SetOnListScrollFrameBegin,
    nullptr, // NodeModifier::SetOnListWillScroll,
    nullptr, // NodeModifier::SetOnListDidScroll,
    nullptr, // NodeModifier::SetOnListReachStart,
    nullptr, // NodeModifier::SetOnListReachEnd,
};

const ComponentAsyncEventHandler LIST_ITEM_NODE_ASYNC_EVENT_HANDLERS[] = {
    nullptr, // NodeModifier::SetListItemOnSelect,
};

const ComponentAsyncEventHandler WATER_FLOW_NODE_ASYNC_EVENT_HANDLERS[] = {
    nullptr, // NodeModifier::SetOnWillScroll,
    nullptr, // NodeModifier::SetOnWaterFlowReachEnd,
    nullptr, // NodeModifier::SetOnDidScroll,
    nullptr, // NodeModifier::SetOnWaterFlowScrollStart,
    nullptr, // NodeModifier::SetOnWaterFlowScrollStop,
    nullptr, // NodeModifier::SetOnWaterFlowScrollFrameBegin,
    nullptr, // NodeModifier::SetOnWaterFlowScrollIndex,
    nullptr, // NodeModifier::SetOnWaterFlowReachStart,
};

const ComponentAsyncEventHandler RADIO_NODE_ASYNC_EVENT_HANDLERS[] = {
    nullptr, // NodeModifier::SetOnRadioChange,
};

const ComponentAsyncEventHandler GRID_NODE_ASYNC_EVENT_HANDLERS[] = {
    nullptr,
    nullptr,
    nullptr,
    nullptr, // NodeModifier::SetOnGridScrollIndex,
};

const ComponentAsyncEventHandler IMAGE_ANIMATOR_NODE_ASYNC_EVENT_HANDLERS[] = {
    nullptr, // NodeModifier::SetImageAnimatorOnStart,
    nullptr, // NodeModifier::SetImageAnimatorOnPause,
    nullptr, // NodeModifier::SetImageAnimatorOnRepeat,
    nullptr, // NodeModifier::SetImageAnimatorOnCancel,
    nullptr, // NodeModifier::SetImageAnimatorOnFinish,
};

const ComponentAsyncEventHandler SEARCH_NODE_ASYNC_EVENT_HANDLERS[] = {
    nullptr, // NodeModifier::SetOnSearchSubmit,
    nullptr, // NodeModifier::SetOnSearchChange,
    nullptr, // NodeModifier::SetOnSearchCopy,
    nullptr, // NodeModifier::SetOnSearchCut,
    nullptr, // NodeModifier::SetOnSearchPaste,
};

const ComponentAsyncEventHandler ALPHABET_INDEXER_NODE_ASYNC_EVENT_HANDLERS[] = {
    NodeModifier::SetOnIndexerSelected,
    NodeModifier::SetOnIndexerRequestPopupData,
    NodeModifier::SetOnIndexerPopupSelected,
    NodeModifier::SetIndexerChangeEvent,
    NodeModifier::SetIndexerCreatChangeEvent,
};

const ComponentAsyncEventHandler SELECT_NODE_ASYNC_EVENT_HANDLERS[] = {
    nullptr, // NodeModifier::SetOnSelectSelect,
};

const ResetComponentAsyncEventHandler COMMON_NODE_RESET_ASYNC_EVENT_HANDLERS[] = {
    NodeModifier::ResetOnAppear,
    NodeModifier::ResetOnDisappear,
    NodeModifier::ResetOnTouch,
    NodeModifier::ResetOnClick,
    NodeModifier::ResetOnHover,
    NodeModifier::ResetOnBlur,
    nullptr,
    NodeModifier::ResetOnMouse,
    NodeModifier::ResetOnAreaChange,
    NodeModifier::ResetOnVisibleAreaChange,
    nullptr,
    NodeModifier::ResetOnFocus,
    NodeModifier::ResetOnTouchIntercept,
    NodeModifier::ResetOnAttach,
    NodeModifier::ResetOnDetach,
    nullptr,
};

const ResetComponentAsyncEventHandler SCROLL_NODE_RESET_ASYNC_EVENT_HANDLERS[] = {
    nullptr, // NodeModifier::ResetOnScroll,
    nullptr, // NodeModifier::ResetOnScrollFrameBegin,
    nullptr, // NodeModifier::ResetScrollOnWillScroll,
    nullptr, // NodeModifier::ResetScrollOnDidScroll,
    nullptr, // NodeModifier::ResetOnScrollStart,
    nullptr, // NodeModifier::ResetOnScrollStop,
    nullptr, // NodeModifier::ResetOnScrollEdge,
    nullptr, // NodeModifier::ResetOnScrollReachStart,
    nullptr, // NodeModifier::ResetOnScrollReachEnd,
};

const ResetComponentAsyncEventHandler TEXT_NODE_RESET_ASYNC_EVENT_HANDLERS[] = {
    NodeModifier::ResetOnDetectResultUpdate,
};

const ResetComponentAsyncEventHandler TEXT_INPUT_NODE_RESET_ASYNC_EVENT_HANDLERS[] = {
    NodeModifier::ResetOnTextInputEditChange,
    NodeModifier::ResetTextInputOnSubmit,
    NodeModifier::ResetOnTextInputChange,
    NodeModifier::ResetOnTextInputCut,
    NodeModifier::ResetOnTextInputPaste,
    NodeModifier::ResetOnTextInputSelectionChange,
    NodeModifier::ResetOnTextInputContentSizeChange,
    NodeModifier::ResetOnTextInputInputFilterError,
    NodeModifier::ResetTextInputOnTextContentScroll,
};

const ResetComponentAsyncEventHandler TEXT_AREA_NODE_RESET_ASYNC_EVENT_HANDLERS[] = {
    NodeModifier::ResetOnTextAreaEditChange,
    nullptr,
    NodeModifier::ResetOnTextAreaChange,
    NodeModifier::ResetOnTextAreaPaste,
    NodeModifier::ResetOnTextAreaSelectionChange,
    NodeModifier::ResetTextAreaOnSubmit,
    NodeModifier::ResetOnTextAreaContentSizeChange,
    NodeModifier::ResetOnTextAreaInputFilterError,
    NodeModifier::ResetTextAreaOnTextContentScroll,
};

const ResetComponentAsyncEventHandler REFRESH_NODE_RESET_ASYNC_EVENT_HANDLERS[] = {
    nullptr, // NodeModifier::ResetRefreshOnStateChange,
    nullptr, // NodeModifier::ResetOnRefreshing,
    nullptr, // NodeModifier::ResetRefreshOnOffsetChange,
    nullptr, // NodeModifier::ResetRefreshChangeEvent,
};

const ResetComponentAsyncEventHandler TOGGLE_NODE_RESET_ASYNC_EVENT_HANDLERS[] = {
    nullptr, // NodeModifier::ResetOnToggleChange,
};

const ResetComponentAsyncEventHandler IMAGE_NODE_RESET_ASYNC_EVENT_HANDLERS[] = {
    nullptr, // NodeModifier::ResetImageOnComplete,
    nullptr, // NodeModifier::ResetImageOnError,
    nullptr, // NodeModifier::ResetImageOnSvgPlayFinish,
    nullptr, // NodeModifier::ResetImageOnDownloadProgress,
};

const ResetComponentAsyncEventHandler DATE_PICKER_NODE_RESET_ASYNC_EVENT_HANDLERS[] = {
    nullptr,
};

const ResetComponentAsyncEventHandler TIME_PICKER_NODE_RESET_ASYNC_EVENT_HANDLERS[] = {
    nullptr,
};

const ResetComponentAsyncEventHandler TEXT_PICKER_NODE_RESET_ASYNC_EVENT_HANDLERS[] = {
    nullptr,
};

const ResetComponentAsyncEventHandler CALENDAR_PICKER_NODE_RESET_ASYNC_EVENT_HANDLERS[] = {
    nullptr,
};

const ResetComponentAsyncEventHandler CHECKBOX_NODE_RESET_ASYNC_EVENT_HANDLERS[] = {
    nullptr,
};

const ResetComponentAsyncEventHandler SLIDER_NODE_RESET_ASYNC_EVENT_HANDLERS[] = {
    nullptr,
};

const ResetComponentAsyncEventHandler SWIPER_NODE_RESET_ASYNC_EVENT_HANDLERS[] = {
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
};

const ResetComponentAsyncEventHandler CANVAS_NODE_RESET_ASYNC_EVENT_HANDLERS[] = {
    nullptr,
};

const ResetComponentAsyncEventHandler LIST_NODE_RESET_ASYNC_EVENT_HANDLERS[] = {
    nullptr, // NodeModifier::ResetOnListScroll,
    nullptr, // NodeModifier::ResetOnListScrollIndex,
    nullptr, // NodeModifier::ResetOnListScrollStart,
    nullptr, // NodeModifier::ResetOnListScrollStop,
    nullptr, // NodeModifier::ResetOnListScrollFrameBegin,
    nullptr, // NodeModifier::ResetOnListWillScroll,
    nullptr, // NodeModifier::ResetOnListDidScroll,
    nullptr, // NodeModifier::ResetOnListReachStart,
    nullptr, // NodeModifier::ResetOnListReachEnd,
};

const ResetComponentAsyncEventHandler LIST_ITEM_NODE_RESET_ASYNC_EVENT_HANDLERS[] = {
    nullptr, // NodeModifier::ResetListItemOnSelect,
};

const ResetComponentAsyncEventHandler WATERFLOW_NODE_RESET_ASYNC_EVENT_HANDLERS[] = {
    nullptr, // NodeModifier::ResetOnWillScroll,
    nullptr, // NodeModifier::ResetOnWaterFlowReachEnd,
    nullptr, // NodeModifier::ResetOnDidScroll,
    nullptr, // NodeModifier::ResetOnWaterFlowScrollStart,
    nullptr, // NodeModifier::ResetOnWaterFlowScrollStop,
    nullptr, // NodeModifier::ResetOnWaterFlowScrollFrameBegin,
    nullptr, // NodeModifier::ResetOnWaterFlowScrollIndex,
    nullptr, // NodeModifier::ResetOnWaterFlowReachStart,
};

const ResetComponentAsyncEventHandler GRID_NODE_RESET_ASYNC_EVENT_HANDLERS[] = {
    nullptr,
    nullptr,
    nullptr,
    nullptr, // NodeModifier::ResetOnGridScrollIndex,
};

const ResetComponentAsyncEventHandler ALPHABET_INDEXER_NODE_RESET_ASYNC_EVENT_HANDLERS[] = {
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
};

const ResetComponentAsyncEventHandler SEARCH_NODE_RESET_ASYNC_EVENT_HANDLERS[] = {
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
};

const ResetComponentAsyncEventHandler RADIO_NODE_RESET_ASYNC_EVENT_HANDLERS[] = {
    nullptr,
};

const ResetComponentAsyncEventHandler SELECT_NODE_RESET_ASYNC_EVENT_HANDLERS[] = {
    nullptr,
};

const ResetComponentAsyncEventHandler IMAGE_ANIMATOR_NODE_RESET_ASYNC_EVENT_HANDLERS[] = {
    nullptr, // NodeModifier::ResetImageAnimatorOnStart,
    nullptr, // NodeModifier::ResetImageAnimatorOnPause,
    nullptr, // NodeModifier::ResetImageAnimatorOnRepeat,
    nullptr, // NodeModifier::ResetImageAnimatorOnCancel,
    nullptr, // NodeModifier::ResetImageAnimatorOnFinish,
};

/* clang-format on */
void NotifyComponentAsyncEvent(CJMP_ArkUINodeHandle node, CJMP_ArkUIEventSubKind kind, ArkUI_Int64 extraParam)
{
    unsigned int subClassType = kind / ARKUI_MAX_EVENT_NUM;
    unsigned int subKind = kind % ARKUI_MAX_EVENT_NUM;
    ComponentAsyncEventHandler eventHandle = nullptr;
    switch (subClassType) {
        case 0: {
            // common event type.
            if (subKind >= sizeof(commonNodeAsyncEventHandlers) / sizeof(ComponentAsyncEventHandler)) {
                TAG_LOGE(AceLogTag::ACE_NATIVE_NODE, "NotifyComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = commonNodeAsyncEventHandlers[subKind];
            break;
        }
        case ARKUI_IMAGE: {
            if (subKind >= sizeof(imageNodeAsyncEventHandlers) / sizeof(ComponentAsyncEventHandler)) {
                TAG_LOGE(AceLogTag::ACE_NATIVE_NODE, "NotifyComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = imageNodeAsyncEventHandlers[subKind];
            break;
        }
        case ARKUI_SCROLL: {
            // scroll event type.
            if (subKind >= sizeof(scrollNodeAsyncEventHandlers) / sizeof(ComponentAsyncEventHandler)) {
                TAG_LOGE(AceLogTag::ACE_NATIVE_NODE, "NotifyComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = scrollNodeAsyncEventHandlers[subKind];
            break;
        }
        case ARKUI_TEXT: {
            // text event type.
            if (subKind >= sizeof(TEXT_NODE_ASYNC_EVENT_HANDLERS) / sizeof(ComponentAsyncEventHandler)) {
                TAG_LOGE(AceLogTag::ACE_NATIVE_NODE, "NotifyComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = TEXT_NODE_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_TEXT_INPUT: {
            // text input event type.
            if (subKind >= sizeof(textInputNodeAsyncEventHandlers) / sizeof(ComponentAsyncEventHandler)) {
                TAG_LOGE(AceLogTag::ACE_NATIVE_NODE, "NotifyComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = textInputNodeAsyncEventHandlers[subKind];
            break;
        }
        case ARKUI_TEXTAREA: {
            // textarea event type.
            if (subKind >= sizeof(textAreaNodeAsyncEventHandlers) / sizeof(ComponentAsyncEventHandler)) {
                TAG_LOGE(AceLogTag::ACE_NATIVE_NODE, "NotifyComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = textAreaNodeAsyncEventHandlers[subKind];
            break;
        }
        case ARKUI_REFRESH: {
            // refresh event type.
            if (subKind >= sizeof(refreshNodeAsyncEventHandlers) / sizeof(ComponentAsyncEventHandler)) {
                TAG_LOGE(AceLogTag::ACE_NATIVE_NODE, "NotifyComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = refreshNodeAsyncEventHandlers[subKind];
            break;
        }
        case ARKUI_TOGGLE: {
            // toggle event type.
            if (subKind >= sizeof(TOGGLE_NODE_ASYNC_EVENT_HANDLERS) / sizeof(ComponentAsyncEventHandler)) {
                TAG_LOGE(AceLogTag::ACE_NATIVE_NODE, "NotifyComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = TOGGLE_NODE_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_DATE_PICKER: {
            // datepicker event type.
            if (subKind >= sizeof(DATE_PICKER_NODE_ASYNC_EVENT_HANDLERS) / sizeof(ComponentAsyncEventHandler)) {
                TAG_LOGE(AceLogTag::ACE_NATIVE_NODE, "NotifyComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = DATE_PICKER_NODE_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_TIME_PICKER: {
            // timepicker event type.
            if (subKind >= sizeof(TIME_PICKER_NODE_ASYNC_EVENT_HANDLERS) / sizeof(ComponentAsyncEventHandler)) {
                TAG_LOGE(AceLogTag::ACE_NATIVE_NODE, "NotifyComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = TIME_PICKER_NODE_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_TEXT_PICKER: {
            if (subKind >= sizeof(TEXT_PICKER_NODE_ASYNC_EVENT_HANDLERS) / sizeof(ComponentAsyncEventHandler)) {
                TAG_LOGE(AceLogTag::ACE_NATIVE_NODE, "NotifyComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = TEXT_PICKER_NODE_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_CALENDAR_PICKER: {
            // calendar picker event type.
            if (subKind >= sizeof(CALENDAR_PICKER_NODE_ASYNC_EVENT_HANDLERS) / sizeof(ComponentAsyncEventHandler)) {
                TAG_LOGE(AceLogTag::ACE_NATIVE_NODE, "NotifyComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = CALENDAR_PICKER_NODE_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_CHECKBOX: {
            // timepicker event type.
            if (subKind >= sizeof(CHECKBOX_NODE_ASYNC_EVENT_HANDLERS) / sizeof(ComponentAsyncEventHandler)) {
                TAG_LOGE(AceLogTag::ACE_NATIVE_NODE, "NotifyComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = CHECKBOX_NODE_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_SLIDER: {
            // timepicker event type.
            if (subKind >= sizeof(SLIDER_NODE_ASYNC_EVENT_HANDLERS) / sizeof(ComponentAsyncEventHandler)) {
                TAG_LOGE(AceLogTag::ACE_NATIVE_NODE, "NotifyComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = SLIDER_NODE_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_SWIPER: {
            // swiper event type.
            if (subKind >= sizeof(SWIPER_NODE_ASYNC_EVENT_HANDLERS) / sizeof(ComponentAsyncEventHandler)) {
                TAG_LOGE(AceLogTag::ACE_NATIVE_NODE, "NotifyComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = SWIPER_NODE_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_CANVAS: {
            if (subKind >= sizeof(CANVAS_NODE_ASYNC_EVENT_HANDLERS) / sizeof(ComponentAsyncEventHandler)) {
                TAG_LOGE(AceLogTag::ACE_NATIVE_NODE, "NotifyComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = CANVAS_NODE_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_LIST: {
            // list event type.
            if (subKind >= sizeof(listNodeAsyncEventHandlers) / sizeof(ComponentAsyncEventHandler)) {
                TAG_LOGE(AceLogTag::ACE_NATIVE_NODE, "NotifyComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = listNodeAsyncEventHandlers[subKind];
            break;
        }
        case ARKUI_LIST_ITEM: {
            // list item event type.
            if (subKind >= sizeof(LIST_ITEM_NODE_ASYNC_EVENT_HANDLERS) / sizeof(ComponentAsyncEventHandler)) {
                TAG_LOGE(AceLogTag::ACE_NATIVE_NODE, "NotifyComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = LIST_ITEM_NODE_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_WATER_FLOW: {
            // swiper event type.
            if (subKind >= sizeof(WATER_FLOW_NODE_ASYNC_EVENT_HANDLERS) / sizeof(ComponentAsyncEventHandler)) {
                TAG_LOGE(AceLogTag::ACE_NATIVE_NODE, "NotifyComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = WATER_FLOW_NODE_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_GRID: {
            // grid event type.
            if (subKind >= sizeof(GRID_NODE_ASYNC_EVENT_HANDLERS) / sizeof(ComponentAsyncEventHandler)) {
                TAG_LOGE(AceLogTag::ACE_NATIVE_NODE, "NotifyComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = GRID_NODE_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_RADIO: {
            // search event type.
            if (subKind >= sizeof(RADIO_NODE_ASYNC_EVENT_HANDLERS) / sizeof(ComponentAsyncEventHandler)) {
                TAG_LOGE(AceLogTag::ACE_NATIVE_NODE, "NotifyComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = RADIO_NODE_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_IMAGE_ANIMATOR: {
            // imageAnimator event type.
            if (subKind >= sizeof(IMAGE_ANIMATOR_NODE_ASYNC_EVENT_HANDLERS) / sizeof(ComponentAsyncEventHandler)) {
                TAG_LOGE(AceLogTag::ACE_NATIVE_NODE, "NotifyComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = IMAGE_ANIMATOR_NODE_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_SEARCH: {
            // search event type.
            if (subKind >= sizeof(SEARCH_NODE_ASYNC_EVENT_HANDLERS) / sizeof(ComponentAsyncEventHandler)) {
                TAG_LOGE(AceLogTag::ACE_NATIVE_NODE, "NotifyComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = SEARCH_NODE_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_ALPHABET_INDEXER: {
            // alphabet indexer event type.
            if (subKind >= sizeof(ALPHABET_INDEXER_NODE_ASYNC_EVENT_HANDLERS) / sizeof(ComponentAsyncEventHandler)) {
                TAG_LOGE(AceLogTag::ACE_NATIVE_NODE, "NotifyComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = ALPHABET_INDEXER_NODE_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_SELECT: {
            // select event type.
            if (subKind >= sizeof(SELECT_NODE_ASYNC_EVENT_HANDLERS) / sizeof(ComponentAsyncEventHandler)) {
                TAG_LOGE(AceLogTag::ACE_NATIVE_NODE, "NotifyComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = SELECT_NODE_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        default: {
            TAG_LOGE(AceLogTag::ACE_NATIVE_NODE, "NotifyComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
        }
    }
    if (eventHandle) {
        // TODO: fix handlers.
        eventHandle(node, reinterpret_cast<void*>(static_cast<intptr_t>(extraParam)));
    } else {
        TAG_LOGE(AceLogTag::ACE_NATIVE_NODE, "NotifyComponentAsyncEvent kind:%{public}d EMPTY IMPLEMENT", kind);
    }
}

void NotifyResetComponentAsyncEvent(CJMP_ArkUINodeHandle node, CJMP_ArkUIEventSubKind kind)
{
    unsigned int subClassType = kind / ARKUI_MAX_EVENT_NUM;
    unsigned int subKind = kind % ARKUI_MAX_EVENT_NUM;
    ResetComponentAsyncEventHandler eventHandle = nullptr;
    switch (subClassType) {
        case 0: {
            // common event type.
            if (subKind >= sizeof(COMMON_NODE_RESET_ASYNC_EVENT_HANDLERS) / sizeof(ResetComponentAsyncEventHandler)) {
                TAG_LOGE(
                    AceLogTag::ACE_NATIVE_NODE, "NotifyResetComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = COMMON_NODE_RESET_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_IMAGE: {
            if (subKind >= sizeof(IMAGE_NODE_RESET_ASYNC_EVENT_HANDLERS) / sizeof(ResetComponentAsyncEventHandler)) {
                TAG_LOGE(
                    AceLogTag::ACE_NATIVE_NODE, "NotifyResetComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = IMAGE_NODE_RESET_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_SCROLL: {
            // scroll event type.
            if (subKind >= sizeof(SCROLL_NODE_RESET_ASYNC_EVENT_HANDLERS) / sizeof(ResetComponentAsyncEventHandler)) {
                TAG_LOGE(
                    AceLogTag::ACE_NATIVE_NODE, "NotifyResetComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = SCROLL_NODE_RESET_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_TEXT: {
            // text event type.
            if (subKind >= sizeof(TEXT_NODE_RESET_ASYNC_EVENT_HANDLERS) / sizeof(ResetComponentAsyncEventHandler)) {
                TAG_LOGE(
                    AceLogTag::ACE_NATIVE_NODE, "NotifyResetComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = TEXT_NODE_RESET_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_TEXT_INPUT: {
            // text input event type.
            if (subKind >=
                sizeof(TEXT_INPUT_NODE_RESET_ASYNC_EVENT_HANDLERS) / sizeof(ResetComponentAsyncEventHandler)) {
                TAG_LOGE(
                    AceLogTag::ACE_NATIVE_NODE, "NotifyResetComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = TEXT_INPUT_NODE_RESET_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_TEXTAREA: {
            // textarea event type.
            if (subKind >=
                sizeof(TEXT_AREA_NODE_RESET_ASYNC_EVENT_HANDLERS) / sizeof(ResetComponentAsyncEventHandler)) {
                TAG_LOGE(
                    AceLogTag::ACE_NATIVE_NODE, "NotifyResetComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = TEXT_AREA_NODE_RESET_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_REFRESH: {
            // refresh event type.
            if (subKind >= sizeof(REFRESH_NODE_RESET_ASYNC_EVENT_HANDLERS) / sizeof(ResetComponentAsyncEventHandler)) {
                TAG_LOGE(
                    AceLogTag::ACE_NATIVE_NODE, "NotifyResetComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = REFRESH_NODE_RESET_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_TOGGLE: {
            // toggle event type.
            if (subKind >= sizeof(TOGGLE_NODE_RESET_ASYNC_EVENT_HANDLERS) / sizeof(ResetComponentAsyncEventHandler)) {
                TAG_LOGE(
                    AceLogTag::ACE_NATIVE_NODE, "NotifyResetComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = TOGGLE_NODE_RESET_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_DATE_PICKER: {
            // datepicker event type.
            if (subKind >=
                sizeof(DATE_PICKER_NODE_RESET_ASYNC_EVENT_HANDLERS) / sizeof(ResetComponentAsyncEventHandler)) {
                TAG_LOGE(
                    AceLogTag::ACE_NATIVE_NODE, "NotifyResetComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = DATE_PICKER_NODE_RESET_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_TIME_PICKER: {
            // timepicker event type.
            if (subKind >=
                sizeof(TIME_PICKER_NODE_RESET_ASYNC_EVENT_HANDLERS) / sizeof(ResetComponentAsyncEventHandler)) {
                TAG_LOGE(
                    AceLogTag::ACE_NATIVE_NODE, "NotifyResetComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = TIME_PICKER_NODE_RESET_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_TEXT_PICKER: {
            if (subKind >=
                sizeof(TEXT_PICKER_NODE_RESET_ASYNC_EVENT_HANDLERS) / sizeof(ResetComponentAsyncEventHandler)) {
                TAG_LOGE(
                    AceLogTag::ACE_NATIVE_NODE, "NotifyResetComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = TEXT_PICKER_NODE_RESET_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_CALENDAR_PICKER: {
            // calendar picker event type.
            if (subKind >=
                sizeof(CALENDAR_PICKER_NODE_RESET_ASYNC_EVENT_HANDLERS) / sizeof(ResetComponentAsyncEventHandler)) {
                TAG_LOGE(
                    AceLogTag::ACE_NATIVE_NODE, "NotifyResetComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = CALENDAR_PICKER_NODE_RESET_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_CHECKBOX: {
            // timepicker event type.
            if (subKind >= sizeof(CHECKBOX_NODE_RESET_ASYNC_EVENT_HANDLERS) / sizeof(ResetComponentAsyncEventHandler)) {
                TAG_LOGE(
                    AceLogTag::ACE_NATIVE_NODE, "NotifyResetComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = CHECKBOX_NODE_RESET_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_SLIDER: {
            // timepicker event type.
            if (subKind >= sizeof(SLIDER_NODE_RESET_ASYNC_EVENT_HANDLERS) / sizeof(ResetComponentAsyncEventHandler)) {
                TAG_LOGE(
                    AceLogTag::ACE_NATIVE_NODE, "NotifyResetComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = SLIDER_NODE_RESET_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_SWIPER: {
            // swiper event type.
            if (subKind >= sizeof(SWIPER_NODE_RESET_ASYNC_EVENT_HANDLERS) / sizeof(ResetComponentAsyncEventHandler)) {
                TAG_LOGE(
                    AceLogTag::ACE_NATIVE_NODE, "NotifyResetComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = SWIPER_NODE_RESET_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_CANVAS: {
            if (subKind >= sizeof(CANVAS_NODE_RESET_ASYNC_EVENT_HANDLERS) / sizeof(ResetComponentAsyncEventHandler)) {
                TAG_LOGE(
                    AceLogTag::ACE_NATIVE_NODE, "NotifyResetComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = CANVAS_NODE_RESET_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_LIST: {
            // list event type.
            if (subKind >= sizeof(LIST_NODE_RESET_ASYNC_EVENT_HANDLERS) / sizeof(ResetComponentAsyncEventHandler)) {
                TAG_LOGE(
                    AceLogTag::ACE_NATIVE_NODE, "NotifyResetComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = LIST_NODE_RESET_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_LIST_ITEM: {
            // list item event type.
            if (subKind >=
                sizeof(LIST_ITEM_NODE_RESET_ASYNC_EVENT_HANDLERS) / sizeof(ResetComponentAsyncEventHandler)) {
                TAG_LOGE(
                    AceLogTag::ACE_NATIVE_NODE, "NotifyResetComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = LIST_ITEM_NODE_RESET_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_WATER_FLOW: {
            // swiper event type.
            if (subKind >=
                sizeof(WATERFLOW_NODE_RESET_ASYNC_EVENT_HANDLERS) / sizeof(ResetComponentAsyncEventHandler)) {
                TAG_LOGE(
                    AceLogTag::ACE_NATIVE_NODE, "NotifyResetComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = WATERFLOW_NODE_RESET_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_GRID: {
            // grid event type.
            if (subKind >= sizeof(GRID_NODE_RESET_ASYNC_EVENT_HANDLERS) / sizeof(ResetComponentAsyncEventHandler)) {
                TAG_LOGE(
                    AceLogTag::ACE_NATIVE_NODE, "NotifyResetComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = GRID_NODE_RESET_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_ALPHABET_INDEXER: {
            // alphabet indexer event type.
            if (subKind >=
                sizeof(ALPHABET_INDEXER_NODE_RESET_ASYNC_EVENT_HANDLERS) / sizeof(ResetComponentAsyncEventHandler)) {
                TAG_LOGE(
                    AceLogTag::ACE_NATIVE_NODE, "NotifyResetComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = ALPHABET_INDEXER_NODE_RESET_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_SEARCH: {
            // search event type.
            if (subKind >= sizeof(SEARCH_NODE_RESET_ASYNC_EVENT_HANDLERS) / sizeof(ResetComponentAsyncEventHandler)) {
                TAG_LOGE(
                    AceLogTag::ACE_NATIVE_NODE, "NotifyResetComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = SEARCH_NODE_RESET_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_RADIO: {
            // search event type.
            if (subKind >= sizeof(RADIO_NODE_RESET_ASYNC_EVENT_HANDLERS) / sizeof(ResetComponentAsyncEventHandler)) {
                TAG_LOGE(
                    AceLogTag::ACE_NATIVE_NODE, "NotifyResetComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = RADIO_NODE_RESET_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_SELECT: {
            // select event type.
            if (subKind >= sizeof(SELECT_NODE_RESET_ASYNC_EVENT_HANDLERS) / sizeof(ResetComponentAsyncEventHandler)) {
                TAG_LOGE(
                    AceLogTag::ACE_NATIVE_NODE, "NotifyResetComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = SELECT_NODE_RESET_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        case ARKUI_IMAGE_ANIMATOR: {
            // imageAnimator event type.
            if (subKind >=
                sizeof(IMAGE_ANIMATOR_NODE_RESET_ASYNC_EVENT_HANDLERS) / sizeof(ResetComponentAsyncEventHandler)) {
                TAG_LOGE(
                    AceLogTag::ACE_NATIVE_NODE, "NotifyResetComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
                return;
            }
            eventHandle = IMAGE_ANIMATOR_NODE_RESET_ASYNC_EVENT_HANDLERS[subKind];
            break;
        }
        default: {
            TAG_LOGE(AceLogTag::ACE_NATIVE_NODE, "NotifyResetComponentAsyncEvent kind:%{public}d NOT IMPLEMENT", kind);
        }
    }
    if (eventHandle) {
        eventHandle(node);
    } else {
        TAG_LOGE(AceLogTag::ACE_NATIVE_NODE, "NotifyResetComponentAsyncEvent kind:%{public}d EMPTY IMPLEMENT", kind);
    }
}

void RegisterNodeAsyncEventReceiver(EventReceiver eventReceiver)
{
    NodeEvent::globalEventReceiver = eventReceiver;
}

void UnregisterNodeAsyncEventReceiver()
{
    NodeEvent::globalEventReceiver = nullptr;
}

void ApplyModifierFinish(CJMP_ArkUINodeHandle nodePtr)
{
    auto* uiNode = reinterpret_cast<UINode*>(nodePtr);
    auto* frameNode = AceType::DynamicCast<FrameNode>(uiNode);
    if (frameNode) {
        frameNode->MarkModifyDone();
    }
}

void MarkDirty(CJMP_ArkUINodeHandle nodePtr, ArkUI_Uint32 flag)
{
    auto* uiNode = reinterpret_cast<UINode*>(nodePtr);
    if (uiNode) {
        uiNode->MarkDirtyNode(flag);
    }
}

static void SetCallbackMethod(ArkUIAPICallbackMethod* method)
{
    ViewModel::SetCallbackMethod(method);
}

ArkUIAPICallbackMethod* GetArkUIAPICallbackMethod()
{
    return ViewModel::GetCallbackMethod();
}

ArkUIPipelineContext GetPipelineContext(CJMP_ArkUINodeHandle node)
{
    auto frameNode = reinterpret_cast<FrameNode*>(node);
    return reinterpret_cast<ArkUIPipelineContext>(frameNode->GetContext());
}

void SetVsyncCallback(ArkUIVMContext vmContext, ArkUIPipelineContext pipelineContext, CJMP_ArkUI_Int32 callbackId)
{
    static int vsyncCount = 1;
    auto vsync = [vmContext, callbackId]() {
        ArkUIEventCallbackArg args[] = { { .i32 = vsyncCount++ } };
        ArkUIAPICallbackMethod* cbs = GetArkUIAPICallbackMethod();
        CHECK_NULL_VOID(vmContext);
        CHECK_NULL_VOID(cbs);
        cbs->CallInt(vmContext, callbackId, 1, &args[0]);
    };

    reinterpret_cast<PipelineContext*>(pipelineContext)->SetVsyncListener(vsync);
}

void UnblockVsyncWait(ArkUIVMContext vmContext, ArkUIPipelineContext pipelineContext)
{
    reinterpret_cast<PipelineContext*>(pipelineContext)->RequestFrame();
}

CJMP_ArkUI_Int32 MeasureNode(ArkUIVMContext vmContext, CJMP_ArkUINodeHandle node, ArkUI_Float32* data)
{
    return ViewModel::MeasureNode(vmContext, node, data);
}

CJMP_ArkUI_Int32 LayoutNode(ArkUIVMContext vmContext, CJMP_ArkUINodeHandle node, ArkUI_Float32 (*data)[2])
{
    return ViewModel::LayoutNode(vmContext, node, data);
}

CJMP_ArkUI_Int32 DrawNode(ArkUIVMContext vmContext, CJMP_ArkUINodeHandle node, ArkUI_Float32* data)
{
    return ViewModel::DrawNode(vmContext, node, data);
}

void SetAttachNodePtr(CJMP_ArkUINodeHandle node, void* value)
{
    return ViewModel::SetAttachNodePtr(node, value);
}

void* GetAttachNodePtr(CJMP_ArkUINodeHandle node)
{
    return ViewModel::GetAttachNodePtr(node);
}

CJMP_ArkUI_Int32 MeasureLayoutAndDraw(ArkUIVMContext vmContext, CJMP_ArkUINodeHandle rootPtr)
{
    auto* root = reinterpret_cast<FrameNode*>(rootPtr);
    float width = root->GetGeometryNode()->GetFrameSize().Width();
    float height = root->GetGeometryNode()->GetFrameSize().Height();
    // measure
    ArkUI_Float32 measureData[] = { width, height, width, height, width, height };
    MeasureNode(vmContext, rootPtr, &measureData[0]);
    // layout
    ArkUI_Float32 layoutData[] = { 0, 0 };
    LayoutNode(vmContext, rootPtr, &layoutData);
    // draw
    ArkUI_Float32 drawData[] = { 0, 0, 0, 0 };
    DrawNode(vmContext, rootPtr, &drawData[0]);

    return 0;
}

void RegisterCustomNodeAsyncEvent(CJMP_ArkUINodeHandle node, int32_t eventType, void* extraParam)
{
    auto companion = ViewModel::GetCompanion(node);
    if (!companion) {
        ViewModel::RegisterCompanion(node, -1, eventType);
        auto companion = ViewModel::GetCompanion(node);
        CHECK_NULL_VOID(companion);
        companion->SetExtraParam(eventType, extraParam);
    } else {
        auto originEventType = companion->GetFlags();
        companion->SetFlags(static_cast<uint32_t>(originEventType) | static_cast<uint32_t>(eventType));
        companion->SetExtraParam(eventType, extraParam);
    }
}

void RegisterCustomSpanAsyncEvent(CJMP_ArkUINodeHandle node, int32_t eventType, void* extraParam)
{
    switch (eventType) {
        case ArkUIAPINodeFlags::CUSTOM_MEASURE:
            NodeModifier::SetCustomSpanOnMeasure(node, extraParam);
            break;
        case ArkUIAPINodeFlags::CUSTOM_DRAW:
            NodeModifier::SetCustomSpanOnDraw(node, extraParam);
            break;
        default:
            break;
    }
}

CJMP_ArkUI_Int32 UnregisterCustomNodeEvent(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 eventType)
{
    auto companion = ViewModel::GetCompanion(node);
    CHECK_NULL_RETURN(companion, -1);
    auto originEventType = static_cast<uint32_t>(companion->GetFlags());
    // check is Contains
    if ((originEventType & static_cast<uint32_t>(eventType)) != static_cast<uint32_t>(eventType)) {
        return -1;
    }
    companion->SetFlags(static_cast<uint32_t>(originEventType) ^ static_cast<uint32_t>(eventType));
    companion->EraseExtraParam(eventType);
    return 0;
}

void RegisterCustomNodeEventReceiver(void (*eventReceiver)(CJMP_ArkUICustomNodeEvent* event))
{
    CustomNodeEvent::g_fliter = eventReceiver;
}

void SetMeasureWidth(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value)
{
    // directly set frameNode measure width.
    auto* frameNode = AceType::DynamicCast<FrameNode>(reinterpret_cast<UINode*>(node));
    if (!frameNode) {
        return;
    }
    frameNode->GetGeometryNode()->SetFrameWidth(value);
}

CJMP_ArkUI_Int32 GetMeasureWidth(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = AceType::DynamicCast<FrameNode>(reinterpret_cast<UINode*>(node));
    if (!frameNode) {
        return 0;
    }
    return frameNode->GetGeometryNode()->GetFrameSize().Width();
}

void SetMeasureHeight(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value)
{
    // directly set frameNode measure height.
    auto* frameNode = AceType::DynamicCast<FrameNode>(reinterpret_cast<UINode*>(node));
    if (!frameNode) {
        return;
    }
    frameNode->GetGeometryNode()->SetFrameHeight(value);
}

CJMP_ArkUI_Int32 GetMeasureHeight(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = AceType::DynamicCast<FrameNode>(reinterpret_cast<UINode*>(node));
    if (!frameNode) {
        return 0;
    }
    return frameNode->GetGeometryNode()->GetFrameSize().Height();
}

void SetX(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value)
{
    // directly set frameNode measure postionX.
    auto* frameNode = AceType::DynamicCast<FrameNode>(reinterpret_cast<UINode*>(node));
    if (!frameNode) {
        return;
    }
    frameNode->GetGeometryNode()->SetMarginFrameOffsetX(value);
}

void SetY(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value)
{
    // directly set frameNode measure postionY.
    auto* frameNode = AceType::DynamicCast<FrameNode>(reinterpret_cast<UINode*>(node));
    if (!frameNode) {
        return;
    }
    frameNode->GetGeometryNode()->SetMarginFrameOffsetY(value);
}

CJMP_ArkUI_Int32 GetX(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = AceType::DynamicCast<FrameNode>(reinterpret_cast<UINode*>(node));
    if (!frameNode) {
        return 0;
    }
    return frameNode->GetGeometryNode()->GetMarginFrameOffset().GetX();
}

CJMP_ArkUI_Int32 GetY(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = AceType::DynamicCast<FrameNode>(reinterpret_cast<UINode*>(node));
    if (!frameNode) {
        return 0;
    }
    return frameNode->GetGeometryNode()->GetMarginFrameOffset().GetY();
}

void SetCustomMethodFlag(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 flag)
{
    auto* companion = ViewModel::GetCompanion(node);
    CHECK_NULL_VOID(companion);
    companion->SetFlags(flag);
}

CJMP_ArkUI_Int32 GetCustomMethodFlag(CJMP_ArkUINodeHandle node)
{
    auto* companion = ViewModel::GetCompanion(node);
    CHECK_NULL_RETURN(companion, 0);
    return companion->GetFlags();
}

void SetAlignment(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value)
{
    auto* companion = ViewModel::GetCompanion(node);
    CHECK_NULL_VOID(companion);
    companion->SetAlignmentValue(value);
}

CJMP_ArkUI_Int32 GetAlignment(CJMP_ArkUINodeHandle node)
{
    auto* companion = ViewModel::GetCompanion(node);
    CHECK_NULL_RETURN(companion, 0);
    return companion->GetAlignmentValue();
}

void GetLayoutConstraint(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32* value)
{
    auto* frameNode = AceType::DynamicCast<FrameNode>(reinterpret_cast<UINode*>(node));
    CHECK_NULL_VOID(frameNode);
    auto layoutConstraint = frameNode->GetLayoutProperty()->GetContentLayoutConstraint();
    if (layoutConstraint.has_value()) {
        // min
        value[0] = static_cast<CJMP_ArkUI_Int32>(layoutConstraint.value().minSize.Width());
        // min
        value[1] = static_cast<CJMP_ArkUI_Int32>(layoutConstraint.value().minSize.Height());
        //.max
        value[2] = static_cast<CJMP_ArkUI_Int32>(layoutConstraint.value().maxSize.Width());
        //.max
        value[3] = static_cast<CJMP_ArkUI_Int32>(layoutConstraint.value().maxSize.Height());
        // percentReference
        value[4] = static_cast<CJMP_ArkUI_Int32>(layoutConstraint.value().percentReference.Width());
        // percentReference
        value[5] = static_cast<CJMP_ArkUI_Int32>(layoutConstraint.value().percentReference.Height());
    }
}

CJMP_ArkUI_Int32 GetNavigationId(CJMP_ArkUINodeHandle node, char* buffer, CJMP_ArkUI_Int32 bufferSize, CJMP_ArkUI_Int32* writeLen)
{
    auto navDesInfo = GetNavDestinationInfoByNode(node);
    CHECK_NULL_RETURN(navDesInfo, ERROR_CODE_NATIVE_IMPL_GET_INFO_FAILED);
    std::string navigationId = navDesInfo->navigationId;
    return WriteStringToBuffer(navigationId, buffer, bufferSize, writeLen);
}

CJMP_ArkUI_Int32 GetNavDestinationName(CJMP_ArkUINodeHandle node, char* buffer, CJMP_ArkUI_Int32 bufferSize, CJMP_ArkUI_Int32* writeLen)
{
    auto navDesInfo = GetNavDestinationInfoByNode(node);
    CHECK_NULL_RETURN(navDesInfo, ERROR_CODE_NATIVE_IMPL_GET_INFO_FAILED);
    std::string name = navDesInfo->name;
    return WriteStringToBuffer(name, buffer, bufferSize, writeLen);
}

CJMP_ArkUI_Int32 GetStackLength(CJMP_ArkUINodeHandle node)
{
    auto navigationStack = GetNavigationStackByNode(node);
    CHECK_NULL_RETURN(navigationStack, INVLID_VALUE);
    return navigationStack->Size();
}

CJMP_ArkUI_Int32 GetNavDesNameByIndex(
    CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 index, char* buffer, CJMP_ArkUI_Int32 bufferSize, CJMP_ArkUI_Int32* writeLen)
{
    auto navigationStack = GetNavigationStackByNode(node);
    CHECK_NULL_RETURN(navigationStack, ERROR_CODE_NATIVE_IMPL_GET_INFO_FAILED);
    if (index < 0 || index >= navigationStack->Size()) {
        return ERROR_CODE_NATIVE_IMPL_NODE_INDEX_INVALID;
    }

    std::string name = navigationStack->GetNavDesNameByIndex(index);
    return WriteStringToBuffer(name, buffer, bufferSize, writeLen);
}

CJMP_ArkUI_Int32 GetNavDestinationId(CJMP_ArkUINodeHandle node, char* buffer, CJMP_ArkUI_Int32 bufferSize, CJMP_ArkUI_Int32* writeLen)
{
    auto navDesInfo = GetNavDestinationInfoByNode(node);
    CHECK_NULL_RETURN(navDesInfo, ERROR_CODE_NATIVE_IMPL_GET_INFO_FAILED);
    std::string navDestinationId = navDesInfo->navDestinationId;
    return WriteStringToBuffer(navDestinationId, buffer, bufferSize, writeLen);
}

CJMP_ArkUI_Int32 GetNavDestinationState(CJMP_ArkUINodeHandle node)
{
    auto navDesInfo = GetNavDestinationInfoByNode(node);
    CHECK_NULL_RETURN(navDesInfo, INVLID_VALUE);
    return static_cast<int32_t>(navDesInfo->state);
}

CJMP_ArkUI_Int32 GetNavDestinationIndex(CJMP_ArkUINodeHandle node)
{
    auto navDesInfo = GetNavDestinationInfoByNode(node);
    CHECK_NULL_RETURN(navDesInfo, INVLID_VALUE);
    return navDesInfo->index;
}

void* GetNavDestinationParam(CJMP_ArkUINodeHandle node)
{
    auto navDesInfo = GetNavDestinationInfoByNode(node);
    CHECK_NULL_RETURN(navDesInfo, nullptr);
    return reinterpret_cast<void*>(navDesInfo->param);
}

CJMP_ArkUI_Int32 GetRouterPageIndex(CJMP_ArkUINodeHandle node)
{
    auto routerInfo = GetRouterPageInfoByNode(node);
    CHECK_NULL_RETURN(routerInfo, INVLID_VALUE);
    return routerInfo->index;
}

CJMP_ArkUI_Int32 GetRouterPageName(CJMP_ArkUINodeHandle node, char* buffer, CJMP_ArkUI_Int32 bufferSize, CJMP_ArkUI_Int32* writeLen)
{
    auto routerInfo = GetRouterPageInfoByNode(node);
    CHECK_NULL_RETURN(routerInfo, ERROR_CODE_NATIVE_IMPL_GET_INFO_FAILED);
    std::string name = routerInfo->name;
    return WriteStringToBuffer(name, buffer, bufferSize, writeLen);
}

CJMP_ArkUI_Int32 GetRouterPagePath(CJMP_ArkUINodeHandle node, char* buffer, CJMP_ArkUI_Int32 bufferSize, CJMP_ArkUI_Int32* writeLen)
{
    auto routerInfo = GetRouterPageInfoByNode(node);
    CHECK_NULL_RETURN(routerInfo, ERROR_CODE_NATIVE_IMPL_GET_INFO_FAILED);
    std::string path = routerInfo->path;
    return WriteStringToBuffer(path, buffer, bufferSize, writeLen);
}

CJMP_ArkUI_Int32 GetRouterPageState(CJMP_ArkUINodeHandle node)
{
    auto routerInfo = GetRouterPageInfoByNode(node);
    CHECK_NULL_RETURN(routerInfo, INVLID_VALUE);
    return static_cast<int32_t>(routerInfo->state);
}

CJMP_ArkUI_Int32 GetRouterPageId(CJMP_ArkUINodeHandle node, char* buffer, CJMP_ArkUI_Int32 bufferSize, CJMP_ArkUI_Int32* writeLen)
{
    auto routerInfo = GetRouterPageInfoByNode(node);
    CHECK_NULL_RETURN(routerInfo, ERROR_CODE_NATIVE_IMPL_GET_INFO_FAILED);
    std::string pageId = routerInfo->pageId;
    return WriteStringToBuffer(pageId, buffer, bufferSize, writeLen);
}

int32_t GetContextByNode(CJMP_ArkUINodeHandle node)
{
    int32_t instanceId = -1;
    FrameNode* currentNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_RETURN(currentNode, instanceId);
    auto pipeline = currentNode->GetContext();
    CHECK_NULL_RETURN(pipeline, instanceId);
    instanceId = pipeline->GetInstanceId();
    return instanceId;
}

const ArkUIBasicAPI* GetBasicAPI()
{
    /* clang-format off */
    static const ArkUIBasicAPI basicImpl = {
        CreateNode,
        CreateNodeWithParams,
        DisposeNode,
        GetName,
        DumpTreeNode,

        AddChild,
        RemoveChild,
        InsertChildAfter,
        InsertChildBefore,
        InsertChildAt,
        GetAttribute,
        SetAttribute,
        ResetAttribute,

        NotifyComponentAsyncEvent,
        NotifyResetComponentAsyncEvent,
        RegisterNodeAsyncEventReceiver,
        UnregisterNodeAsyncEventReceiver,

        nullptr,

        ApplyModifierFinish,
        MarkDirty,
        IsBuilderNode,
        ConvertLengthMetricsUnit,

        GetContextByNode,
    };
    /* clang-format on */

    return &basicImpl;
}

const CJUIBasicAPI* GetCJUIBasicAPI()
{
    /* clang-format off */
    static const CJUIBasicAPI basicImpl = {
        CreateNode,
        DisposeNode,
        GetName,
        DumpTreeNode,

        AddChild,
        RemoveChild,
        InsertChildAfter,
        InsertChildBefore,
        InsertChildAt,
        GetAttribute,
        SetAttribute,
        ResetAttribute,

        NotifyComponentAsyncEvent,
        NotifyResetComponentAsyncEvent,
        RegisterNodeAsyncEventReceiver,
        UnregisterNodeAsyncEventReceiver,

        nullptr,

        ApplyModifierFinish,
        MarkDirty,
        IsBuilderNode,
        ConvertLengthMetricsUnit,

        GetContextByNode,
    };
    /* clang-format on */

    return &basicImpl;
}

CJMP_ArkUIDialogHandle CreateDialog()
{
    return CustomDialog::CreateDialog();
}

void DisposeDialog(CJMP_ArkUIDialogHandle handle)
{
    CustomDialog::DisposeDialog(handle);
}

CJMP_ArkUI_Int32 SetDialogContent(CJMP_ArkUIDialogHandle handle, CJMP_ArkUINodeHandle contentNode)
{
    return CustomDialog::SetDialogContent(handle, contentNode);
}

CJMP_ArkUI_Int32 RemoveDialogContent(CJMP_ArkUIDialogHandle handle)
{
    return CustomDialog::RemoveDialogContent(handle);
}

CJMP_ArkUI_Int32 SetDialogContentAlignment(
    CJMP_ArkUIDialogHandle handle, CJMP_ArkUI_Int32 alignment, ArkUI_Float32 offsetX, ArkUI_Float32 offsetY)
{
    return CustomDialog::SetDialogContentAlignment(handle, alignment, offsetX, offsetY);
}

CJMP_ArkUI_Int32 ResetDialogContentAlignment(CJMP_ArkUIDialogHandle handle)
{
    return CustomDialog::ResetDialogContentAlignment(handle);
}

CJMP_ArkUI_Int32 SetDialogModalMode(CJMP_ArkUIDialogHandle handle, ArkUI_Bool isModal)
{
    return CustomDialog::SetDialogModalMode(handle, isModal);
}

CJMP_ArkUI_Int32 SetDialogAutoCancel(CJMP_ArkUIDialogHandle handle, ArkUI_Bool autoCancel)
{
    return CustomDialog::SetDialogAutoCancel(handle, autoCancel);
}

CJMP_ArkUI_Int32 SetDialogMask(CJMP_ArkUIDialogHandle handle, ArkUI_Uint32 maskColor, ArkUIRect* rect)
{
    return CustomDialog::SetDialogMask(handle, maskColor, rect);
}

CJMP_ArkUI_Int32 SetDialogBackgroundColor(CJMP_ArkUIDialogHandle handle, uint32_t backgroundColor)
{
    return CustomDialog::SetDialogBackgroundColor(handle, backgroundColor);
}

CJMP_ArkUI_Int32 SetDialogCornerRadius(
    CJMP_ArkUIDialogHandle handle, float topLeft, float topRight, float bottomLeft, float bottomRight)
{
    return CustomDialog::SetDialogCornerRadius(handle, topLeft, topRight, bottomLeft, bottomRight);
}

CJMP_ArkUI_Int32 SetDialogGridColumnCount(CJMP_ArkUIDialogHandle handle, int32_t gridCount)
{
    return CustomDialog::SetDialogGridColumnCount(handle, gridCount);
}

CJMP_ArkUI_Int32 EnableDialogCustomStyle(CJMP_ArkUIDialogHandle handle, ArkUI_Bool enableCustomStyle)
{
    return CustomDialog::EnableDialogCustomStyle(handle, enableCustomStyle);
}

CJMP_ArkUI_Int32 EnableDialogCustomAnimation(CJMP_ArkUIDialogHandle handle, ArkUI_Bool enableCustomAnimation)
{
    return CustomDialog::EnableDialogCustomAnimation(handle, enableCustomAnimation);
}

CJMP_ArkUI_Int32 ShowDialog(CJMP_ArkUIDialogHandle handle, ArkUI_Bool showInSubWindow)
{
    return CustomDialog::ShowDialog(handle, showInSubWindow);
}

CJMP_ArkUI_Int32 CloseDialog(CJMP_ArkUIDialogHandle handle)
{
    return CustomDialog::CloseDialog(handle);
}

// Register closing event
CJMP_ArkUI_Int32 RegisterOnWillDialogDismiss(CJMP_ArkUIDialogHandle handle, bool (*eventHandler)(CJMP_ArkUI_Int32))
{
    return CustomDialog::RegisterOnWillDialogDismiss(handle, eventHandler);
}

// Register closing event
CJMP_ArkUI_Int32 RegisterOnWillDismissWithUserData(
    CJMP_ArkUIDialogHandle handler, void* userData, void (*callback)(CJMP_ArkUI_DialogDismissEvent* event))
{
    return CustomDialog::RegisterOnWillDialogDismissWithUserData(handler, userData, callback);
}

const ArkUIDialogAPI* GetDialogAPI()
{
    static const ArkUIDialogAPI dialogImpl = {
        nullptr, // CreateDialog,
        nullptr, // DisposeDialog,
        nullptr, // SetDialogContent,
        nullptr, // RemoveDialogContent,
        nullptr, // SetDialogContentAlignment,
        nullptr, // ResetDialogContentAlignment,
        nullptr, // SetDialogModalMode,
        nullptr, // SetDialogAutoCancel,
        nullptr, // SetDialogMask,
        nullptr, // SetDialogBackgroundColor,
        nullptr, // SetDialogCornerRadius,
        nullptr, // SetDialogGridColumnCount,
        nullptr, // EnableDialogCustomStyle,
        nullptr, // EnableDialogCustomAnimation,
        nullptr, // ShowDialog,
        nullptr, // CloseDialog,
        nullptr, // RegisterOnWillDialogDismiss,
        nullptr, // RegisterOnWillDismissWithUserData
    };
    return &dialogImpl;
}

void ShowCrash(ArkUI_CharPtr message)
{
    TAG_LOGE(AceLogTag::ACE_NATIVE_NODE, "Arkoala crash: %{public}s", message);
}

/* clang-format off */
ArkUIExtendedNodeAPI impl_extended = {
    ARKUI_EXTENDED_API_VERSION,

    NodeModifier::GetUtilsModifier,
    nullptr, // NodeModifier::GetCanvasRenderingContext2DModifier,

    SetCallbackMethod,
    SetCustomMethodFlag,
    GetCustomMethodFlag,
    RegisterCustomNodeAsyncEvent,
    nullptr, // RegisterCustomSpanAsyncEvent,
    UnregisterCustomNodeEvent,
    RegisterCustomNodeEventReceiver,
    SetCustomCallback, // setCustomCallback
    MeasureLayoutAndDraw,
    MeasureNode,
    LayoutNode,
    DrawNode,
    SetAttachNodePtr,
    GetAttachNodePtr,
    SetMeasureWidth, // setMeasureWidth
    GetMeasureWidth, // getMeasureWidth
    SetMeasureHeight, // setMeasureHeight
    GetMeasureHeight, // getMeasureHeight
    SetX, // setX
    SetY, // setY
    GetX, // getX
    GetY, // getY
    GetLayoutConstraint,
    SetAlignment,
    GetAlignment,
    nullptr, // indexerChecker
    nullptr, // setRangeUpdater
    nullptr, // setLazyItemIndexer
    GetPipelineContext,
    SetVsyncCallback,
    UnblockVsyncWait,
    NodeEvent::CheckEvent,
    NodeEvent::SendArkUIAsyncEvent,
    nullptr, // callContinuation
    nullptr, // setChildTotalCount
    ShowCrash,
};
/* clang-format on */

void CanvasDrawRect(ArkUICanvasHandle canvas, ArkUI_Float32 left, ArkUI_Float32 top, ArkUI_Float32 right,
    ArkUI_Float32 bottom, ArkUIPaintHandle paint)
{
    TAG_LOGI(AceLogTag::ACE_NATIVE_NODE,
        "DrawRect canvas=%{public}p [%{public}f, %{public}f, %{public}f, %{public}f]\n", canvas, left, top, right,
        bottom);
}

const ArkUIGraphicsCanvas* GetCanvasAPI()
{
    static const ArkUIGraphicsCanvas modifier = { nullptr, nullptr, nullptr, nullptr, nullptr, CanvasDrawRect,
        nullptr };
    return &modifier;
}

struct DummyPaint {
    CJMP_ArkUI_Int32 color;
};

ArkUIPaintHandle PaintMake()
{
    return reinterpret_cast<ArkUIPaintHandle>(new DummyPaint());
}

void PaintFinalize(ArkUIPaintHandle paintPtr)
{
    auto* paint = reinterpret_cast<DummyPaint*>(paintPtr);
    delete paint;
}

const ArkUIGraphicsPaint* GetPaintAPI()
{
    static const ArkUIGraphicsPaint modifier = { PaintMake, PaintFinalize, nullptr, nullptr, nullptr, nullptr };
    return &modifier;
}

const ArkUIGraphicsFont* GetFontAPI()
{
    static const ArkUIGraphicsFont modifier = {
        nullptr,
    };
    return &modifier;
}

const ArkUIGraphicsAPI* GetGraphicsAPI()
{
    static const ArkUIGraphicsAPI api = { ARKUI_NODE_GRAPHICS_API_VERSION, SetCallbackMethod, GetCanvasAPI, GetPaintAPI,
        GetFontAPI };
    return &api;
}

void AnimateTo(ArkUIContext* context, ArkUIAnimateOption option, void* event, void* user)
{
    ViewAnimate::AnimateTo(context, option, reinterpret_cast<void (*)(void*)>(event), user);
}

void KeyframeAnimateTo(ArkUIContext* context, ArkUIKeyframeAnimateOption* animateOption)
{
    ViewAnimate::KeyframeAnimateTo(context, animateOption);
}

CJMP_ArkUIAnimatorHandle CreateAnimator(ArkUIContext* context, CJMP_ArkUIAnimatorOption* animateOption)
{
    return ViewAnimate::CreateAnimator(context, animateOption);
}

void DisposeAnimator(CJMP_ArkUIAnimatorHandle animator)
{
    ViewAnimate::DisposeAnimator(animator);
}

CJMP_ArkUI_Int32 AnimatorReset(CJMP_ArkUIAnimatorHandle animator, CJMP_ArkUIAnimatorOption* option)
{
    return ViewAnimate::AnimatorReset(animator, option);
}

CJMP_ArkUI_Int32 AnimatorPlay(CJMP_ArkUIAnimatorHandle animator)
{
    return ViewAnimate::AnimatorPlay(animator);
}

CJMP_ArkUI_Int32 AnimatorFinish(CJMP_ArkUIAnimatorHandle animator)
{
    return ViewAnimate::AnimatorFinish(animator);
}

CJMP_ArkUI_Int32 AnimatorPause(CJMP_ArkUIAnimatorHandle animator)
{
    return ViewAnimate::AnimatorPause(animator);
}

CJMP_ArkUI_Int32 AnimatorCancel(CJMP_ArkUIAnimatorHandle animator)
{
    return ViewAnimate::AnimatorCancel(animator);
}

CJMP_ArkUI_Int32 AnimatorReverse(CJMP_ArkUIAnimatorHandle animator)
{
    return ViewAnimate::AnimatorReverse(animator);
}

CJMP_ArkUICurveHandle CreateCurve(CJMP_ArkUI_Int32 curve)
{
    return ViewAnimate::CreateCurve(curve);
}

CJMP_ArkUICurveHandle CreateStepsCurve(CJMP_ArkUI_Int32 count, ArkUI_Bool end)
{
    return ViewAnimate::CreateStepsCurve(count, end);
}

CJMP_ArkUICurveHandle CreateCubicBezierCurve(ArkUI_Float32 x1, ArkUI_Float32 y1, ArkUI_Float32 x2, ArkUI_Float32 y2)
{
    return ViewAnimate::CreateCubicBezierCurve(x1, y1, x2, y2);
}

CJMP_ArkUICurveHandle CreateSpringCurve(
    ArkUI_Float32 velocity, ArkUI_Float32 mass, ArkUI_Float32 stiffness, ArkUI_Float32 damping)
{
    return ViewAnimate::CreateSpringCurve(velocity, mass, stiffness, damping);
}

CJMP_ArkUICurveHandle CreateSpringMotion(
    ArkUI_Float32 response, ArkUI_Float32 dampingFraction, ArkUI_Float32 overlapDuration)
{
    return ViewAnimate::CreateSpringMotion(response, dampingFraction, overlapDuration);
}

CJMP_ArkUICurveHandle CreateResponsiveSpringMotion(
    ArkUI_Float32 response, ArkUI_Float32 dampingFraction, ArkUI_Float32 overlapDuration)
{
    return ViewAnimate::CreateResponsiveSpringMotion(response, dampingFraction, overlapDuration);
}

CJMP_ArkUICurveHandle CreateInterpolatingSpring(
    ArkUI_Float32 velocity, ArkUI_Float32 mass, ArkUI_Float32 stiffness, ArkUI_Float32 damping)
{
    return ViewAnimate::CreateInterpolatingSpring(velocity, mass, stiffness, damping);
}

CJMP_ArkUICurveHandle CreateCustomCurve(ArkUI_Float32 (*interpolate)(ArkUI_Float32 fraction, void* userData), void* userData)
{
    return ViewAnimate::CreateCustomCurve(interpolate, userData);
}

void DisposeCurve(CJMP_ArkUICurveHandle curve)
{
    return ViewAnimate::DisposeCurve(curve);
}

const ArkUIAnimation* GetAnimationAPI()
{
    static const ArkUIAnimation modifier = {
        nullptr,
        nullptr,
        nullptr,
        nullptr, // AnimateTo,
        nullptr, // KeyframeAnimateTo,
        nullptr, // CreateAnimator,
        nullptr, // DisposeAnimator,
        nullptr, // AnimatorReset,
        nullptr, // AnimatorPlay,
        nullptr, // AnimatorFinish,
        nullptr, // AnimatorPause,
        nullptr, // AnimatorCancel,
        nullptr, // AnimatorReverse,
        nullptr, // CreateCurve,
        nullptr, // CreateStepsCurve,
        nullptr, // CreateCubicBezierCurve,
        nullptr, // CreateSpringCurve,
        nullptr, // CreateSpringMotion,
        nullptr, // CreateResponsiveSpringMotion,
        nullptr, // CreateInterpolatingSpring,
        nullptr, // CreateCustomCurve,
        nullptr, // DisposeCurve,
    };
    return &modifier;
}

const ArkUINavigation* GetNavigationAPI()
{
    static const ArkUINavigation modifier = {
        nullptr,
        nullptr,
        GetNavigationId,
        GetNavDestinationName,
        GetStackLength,
        nullptr, // GetNavDesNameByIndex,
        nullptr, // GetNavDestinationId,
        nullptr, // GetNavDestinationState,
        nullptr, // GetNavDestinationIndex,
        nullptr, // GetNavDestinationParam,
        nullptr, // GetRouterPageIndex,
        nullptr, // GetRouterPageName,
        nullptr, // GetRouterPagePath,
        nullptr, // GetRouterPageState,
        nullptr, // GetRouterPageId,
    };
    return &modifier;
}

const ArkUIExtendedNodeAPI* GetExtendedAPI()
{
    return &impl_extended;
}

/* clang-format off */
CJMP_ArkUIFullNodeAPI impl_full = {
    ARKUI_NODE_API_VERSION,
    SetCallbackMethod,      // CallbackMethod
    GetBasicAPI,            // BasicAPI
    GetArkUINodeModifiers,  // NodeModifiers
    GetAnimationAPI,        // Animation
    GetNavigationAPI,       // Navigation
    GetGraphicsAPI,         // Graphics
    GetDialogAPI,
    GetExtendedAPI,         // Extended
    NodeAdapter::GetNodeAdapterAPI,         // adapter.
    DragAdapter::GetDragAdapterAPI,        // drag adapter.
};
/* clang-format on */

const CJUIAnimation* GetCJUIAnimationAPI()
{
    static const CJUIAnimation modifier = {
        nullptr,
        nullptr,
        nullptr,
        AnimateTo,
        KeyframeAnimateTo,
        CreateAnimator,
        DisposeAnimator,
        AnimatorReset,
        AnimatorPlay,
        AnimatorFinish,
        AnimatorPause,
        AnimatorCancel,
        AnimatorReverse,
        CreateCurve,
        CreateStepsCurve,
        CreateCubicBezierCurve,
        CreateSpringCurve,
        CreateSpringMotion,
        CreateResponsiveSpringMotion,
        CreateInterpolatingSpring,
        CreateCustomCurve,
        DisposeCurve,
    };
    return &modifier;
}

const CJUINavigation* GetCJUINavigationAPI()
{
    static const CJUINavigation modifier = {
        nullptr,
        nullptr,
        GetNavigationId,
        GetNavDestinationName,
        GetStackLength,
        GetNavDesNameByIndex,
        GetNavDestinationId,
        GetNavDestinationState,
        GetNavDestinationIndex,
        GetNavDestinationParam,
        GetRouterPageIndex,
        GetRouterPageName,
        GetRouterPagePath,
        GetRouterPageState,
        GetRouterPageId,
    };
    return &modifier;
}

const CJUIGraphicsAPI* GetCJUIGraphicsAPI()
{
    static const CJUIGraphicsAPI api = { ARKUI_NODE_GRAPHICS_API_VERSION, SetCallbackMethod, GetCanvasAPI, GetPaintAPI,
        GetFontAPI };
    return &api;
}

const CJUIDialogAPI* GetCJUIDialogAPI()
{
    static const CJUIDialogAPI dialogImpl = {
        nullptr, // CreateDialog,
        nullptr, // DisposeDialog,
        nullptr, // SetDialogContent,
        nullptr, // RemoveDialogContent,
        nullptr, // SetDialogContentAlignment,
        nullptr, // ResetDialogContentAlignment,
        nullptr, // SetDialogModalMode,
        nullptr, // SetDialogAutoCancel,
        nullptr, // SetDialogMask,
        nullptr, // SetDialogBackgroundColor,
        nullptr, // SetDialogCornerRadius,
        nullptr, // SetDialogGridColumnCount,
        nullptr, // EnableDialogCustomStyle,
        nullptr, // EnableDialogCustomAnimation,
        nullptr, // ShowDialog,
        nullptr, // CloseDialog,
        nullptr, // RegisterOnWillDialogDismiss,
    };
    return &dialogImpl;
}

const CJUIExtendedNodeAPI* GetCJUIExtendedAPI()
{
    static CJUIExtendedNodeAPI impl_extended = {
        ARKUI_EXTENDED_API_VERSION,

        NodeModifier::GetUtilsModifier,
        nullptr, // NodeModifier::GetCanvasRenderingContext2DModifier,

        SetCallbackMethod,
        SetCustomMethodFlag,
        GetCustomMethodFlag,
        RegisterCustomNodeAsyncEvent,
        UnregisterCustomNodeEvent,
        RegisterCustomNodeEventReceiver,
        SetCustomCallback, // setCustomCallback
        MeasureLayoutAndDraw,
        MeasureNode,
        LayoutNode,
        DrawNode,
        SetAttachNodePtr,
        GetAttachNodePtr,
        SetMeasureWidth,  // setMeasureWidth
        GetMeasureWidth,  // getMeasureWidth
        SetMeasureHeight, // setMeasureHeight
        GetMeasureHeight, // getMeasureHeight
        SetX,             // setX
        SetY,             // setY
        GetX,             // getX
        GetY,             // getY
        GetLayoutConstraint,
        SetAlignment,
        GetAlignment,
        nullptr, // indexerChecker
        nullptr, // setRangeUpdater
        nullptr, // setLazyItemIndexer
        GetPipelineContext,
        SetVsyncCallback,
        UnblockVsyncWait,
        NodeEvent::CheckEvent,
        NodeEvent::SendArkUIAsyncEvent,
        nullptr, // callContinuation
        nullptr, // setChildTotalCount
        ShowCrash,
    };
    return &impl_extended;
}

CJUIFullNodeAPI fullCJUIApi {
    SetCallbackMethod,
    GetCJUIBasicAPI,      // BasicAPI
    GetCJUINodeModifiers, // NodeModifiers
    GetCJUIAnimationAPI,  // Animation
    GetCJUINavigationAPI, // Navigation
    GetCJUIGraphicsAPI,   // Graphics
    GetCJUIDialogAPI,
    GetCJUIExtendedAPI,                 // Extended
    NodeAdapter::GetCJUINodeAdapterAPI, // adapter.
};
} // namespace

} // namespace OHOS::Ace::NG

extern "C" {

ACE_FORCE_EXPORT CJUIFullNodeAPI* GetCJUIFullNodeAPI()
{
    return &OHOS::Ace::NG::fullCJUIApi;
}

ACE_FORCE_EXPORT ArkUIAnyAPI* GetArkUIAnyFullNodeAPI(int version)
{
    OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, "[CJMP]", "[CJMP] GetArkUIAnyFullNodeAPI");
    switch (version) {
        case ARKUI_NODE_API_VERSION:
            OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, "[CJMP]", "[CJMP] ARKUI_NODE_API_VERSION");
            return reinterpret_cast<ArkUIAnyAPI*>(&OHOS::Ace::NG::impl_full);
        default: {
            TAG_LOGE(OHOS::Ace::AceLogTag::ACE_NATIVE_NODE,
                "Requested version %{public}d is not supported, we're version %{public}d", version,
                ARKUI_NODE_API_VERSION);
            return nullptr;
        }
    }
}

const CJMP_ArkUIFullNodeAPI* GetArkUIFullNodeAPI()
{
    return &OHOS::Ace::NG::impl_full;
}

void SendArkUIAsyncEvent(CJMP_ArkUINodeEvent* event)
{
    OHOS::Ace::NG::NodeEvent::SendArkUIAsyncEvent(event);
}

void SendArkUIAsyncCustomEvent(CJMP_ArkUICustomNodeEvent* event)
{
    OHOS::Ace::NG::CustomNodeEvent::SendArkUIAsyncEvent(event);
}

ACE_FORCE_EXPORT const ArkUIAnyAPI* GetArkUIAPI(ArkUIAPIVariantKind kind, CJMP_ArkUI_Int32 version)
{
    switch (kind) {
        case ArkUIAPIVariantKind::BASIC: {
            switch (version) {
                case ARKUI_BASIC_API_VERSION:
                    return reinterpret_cast<const ArkUIAnyAPI*>(OHOS::Ace::NG::GetBasicAPI());
                default: {
                    TAG_LOGE(OHOS::Ace::AceLogTag::ACE_NATIVE_NODE,
                        "Requested basic version %{public}d is not supported, we're version %{public}d\n", version,
                        ARKUI_BASIC_API_VERSION);

                    return nullptr;
                }
            }
        }
        case ArkUIAPIVariantKind::FULL: {
            switch (version) {
                case ARKUI_FULL_API_VERSION:
                    return reinterpret_cast<const ArkUIAnyAPI*>(&OHOS::Ace::NG::impl_full);
                default: {
                    TAG_LOGE(OHOS::Ace::AceLogTag::ACE_NATIVE_NODE,
                        "Requested full version %{public}d is not supported, we're version %{public}d\n", version,
                        ARKUI_FULL_API_VERSION);

                    return nullptr;
                }
            }
        }
        case ArkUIAPIVariantKind::GRAPHICS: {
            switch (version) {
                case ARKUI_NODE_GRAPHICS_API_VERSION:
                    return reinterpret_cast<const ArkUIAnyAPI*>(OHOS::Ace::NG::GetGraphicsAPI());
                default: {
                    TAG_LOGE(OHOS::Ace::AceLogTag::ACE_NATIVE_NODE,
                        "Requested graphics version %{public}d is not supported, we're version %{public}d\n", version,
                        ARKUI_NODE_GRAPHICS_API_VERSION);

                    return nullptr;
                }
            }
        }
        case ArkUIAPIVariantKind::EXTENDED: {
            switch (version) {
                case ARKUI_EXTENDED_API_VERSION:
                    return reinterpret_cast<const ArkUIAnyAPI*>(&OHOS::Ace::NG::impl_extended);
                default: {
                    TAG_LOGE(OHOS::Ace::AceLogTag::ACE_NATIVE_NODE,
                        "Requested extended version %{public}d is not supported, we're version %{public}d\n", version,
                        ARKUI_EXTENDED_API_VERSION);

                    return nullptr;
                }
            }
        }
        default: {
            TAG_LOGE(OHOS::Ace::AceLogTag::ACE_NATIVE_NODE, "API kind %{public}d is not supported\n",
                static_cast<int>(kind));

            return nullptr;
        }
    }
}

__attribute__((constructor)) static void provideEntryPoint(void)
{
#ifdef WINDOWS_PLATFORM
    // mingw has no setenv :(.
    static char entryPointString[64];
    if (snprintf_s(entryPointString, sizeof entryPointString, sizeof entryPointString - 1, "__LIBACE_ENTRY_POINT=%llx",
            static_cast<unsigned long long>(reinterpret_cast<uintptr_t>(&GetArkUIAPI))) < 0) {
        return;
    }
    putenv(entryPointString);
#else
    char entryPointString[64];
    if (snprintf_s(entryPointString, sizeof entryPointString, sizeof entryPointString - 1, "%llx",
            static_cast<unsigned long long>(reinterpret_cast<uintptr_t>(&GetArkUIAPI))) < 0) {
        return;
    }
    setenv("__LIBACE_ENTRY_POINT", entryPointString, 1);
#endif
}
}
