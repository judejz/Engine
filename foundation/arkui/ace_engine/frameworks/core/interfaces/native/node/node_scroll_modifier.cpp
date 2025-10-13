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
#include "core/interfaces/native/node/node_scroll_modifier.h"

#include "interfaces/native/node/node_model.h"
#include "base/geometry/calc_dimension.h"
#include "base/utils/utils.h"
#include "core/components/common/layout/constants.h"
#include "core/components/scroll/scroll_bar_theme.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/pattern/list/list_model_ng.h"
#include "core/components_ng/pattern/scroll/scroll_model_ng.h"
#include "core/components_ng/pattern/scrollable/scrollable_model_ng.h"
#include "core/components_ng/pattern/scrollable/scrollable_pattern.h"
#include "core/components_ng/pattern/scrollable/scrollable_properties.h"
#include "core/components_ng/pattern/waterflow/water_flow_model_ng.h"
#include "core/components_ng/pattern/grid/grid_model_ng.h"
#include "core/interfaces/native/node/node_api.h"
#include "frameworks/bridge/common/utils/utils.h"
#include "core/components/scroll/scroll_position_controller.h"
#include "core/animation/curves.h"

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t SNAP_START_INDEX = 0;
constexpr int32_t DEFAULT_SNAP_ALIGN_VALUE = 0;
constexpr int32_t DEFAULT_SCROLLABLE_AXIS_VALUE = 0;
constexpr double FRICTION_DEFAULT = 0.6;
constexpr double DEFAULT_DIMENSION_VALUE = 0.0;
constexpr double DEFAULT_SCROLLBARWIDTH_VALUE = 4.0;
constexpr int32_t PARAM_SIZE = 4;
constexpr float DEFAULT_OFFSET_VALUE = 0.0;
constexpr int32_t ERROR_INT_CODE = -1;
constexpr int32_t SCROLL_TO_INDEX_0 = 0;
constexpr int32_t SCROLL_TO_INDEX_1 = 1;
constexpr int32_t SCROLL_TO_INDEX_2 = 2;
constexpr int32_t SCROLL_TO_INDEX_CURVE = 5;

constexpr int32_t EDGE_NONE = -1;

const std::vector<RefPtr<Curve>> CurvesVector = { Curves::LINEAR, Curves::EASE, Curves::EASE_IN, Curves::EASE_OUT,
    Curves::EASE_IN_OUT, Curves::FAST_OUT_SLOW_IN, Curves::LINEAR_OUT_SLOW_IN, Curves::FAST_OUT_LINEAR_IN,
    Curves::EXTREME_DECELERATION, Curves::SHARP, Curves::RHYTHM, Curves::SMOOTH, Curves::FRICTION };

bool CheckSnapPagination(const std::vector<Dimension>& snapPagination)
{
    CHECK_NULL_RETURN(!snapPagination.empty(), false);
    float preValue = (*snapPagination.begin()).Value();
    CHECK_NULL_RETURN(!Negative(preValue), false);
    auto unit = (*snapPagination.begin()).Unit();
    for (auto iter = snapPagination.begin() + 1; iter < snapPagination.end(); ++iter) {
        if (Negative((*iter).Value()) || (*iter).Unit() != unit || LessOrEqual((*iter).Value(), preValue)) {
            return false;
        }
        preValue = (*iter).Value();
    }
    return true;
}
void SetScrollNestedScroll(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 scrollForward, CJMP_ArkUI_Int32 scrollBackward)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    NestedScrollOptions nestedOpt = {
        .forward = NestedScrollMode::SELF_ONLY,
        .backward = NestedScrollMode::SELF_ONLY,
    };
    nestedOpt.forward = static_cast<NestedScrollMode>(scrollForward);
    nestedOpt.backward = static_cast<NestedScrollMode>(scrollBackward);
    ScrollModelNG::SetNestedScroll(frameNode, nestedOpt);
}

void ResetScrollNestedScroll(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    NestedScrollOptions nestedOpt = {
        .forward = NestedScrollMode::SELF_ONLY,
        .backward = NestedScrollMode::SELF_ONLY,
    };
    ScrollModelNG::SetNestedScroll(frameNode, nestedOpt);
}

ArkUI_Bool GetScrollEnableScroll(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_RETURN(frameNode, ERROR_INT_CODE);
    return ScrollModelNG::GetScrollEnabled(frameNode);
}

void SetScrollEnableScroll(CJMP_ArkUINodeHandle node, ArkUI_Bool isEnabled)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    ScrollModelNG::SetScrollEnabled(frameNode, isEnabled);
}

void ResetScrollEnableScroll(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    ScrollModelNG::SetScrollEnabled(frameNode, true);
}

ArkUI_Float32 GetScrollFriction(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_RETURN(frameNode, ERROR_INT_CODE);
    return ScrollModelNG::GetFriction(frameNode);
}

void SetScrollFriction(CJMP_ArkUINodeHandle node, ArkUI_Float32 friction)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    ScrollModelNG::SetFriction(frameNode, friction);
}

void ResetScrollFriction(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    ScrollModelNG::SetFriction(frameNode, FRICTION_DEFAULT);
}

CJMP_ArkUI_Int32 GetScrollScrollSnap(CJMP_ArkUINodeHandle node, ArkUI_Float32 (*values)[32])
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_RETURN(frameNode, 0);
    ScrollSnapOptions options = ScrollModelNG::GetScrollSnap(frameNode);
    (*values)[0] = static_cast<CJMP_ArkUI_Int32>(options.snapAlign);
    (*values)[1] = static_cast<CJMP_ArkUI_Int32>(options.enableSnapToStart);
    (*values)[2] = static_cast<CJMP_ArkUI_Int32>(options.enableSnapToEnd);
    auto index = 3;
    for (auto item : options.paginationParams) {
        (*values)[index] = item.ConvertToVp();
        index++;
    }
    return index;
}

void SetScrollScrollSnap(CJMP_ArkUINodeHandle node, const ArkUI_Float32* paginationValue, CJMP_ArkUI_Int32 paginationSize,
    const int32_t* paginationParam, CJMP_ArkUI_Int32 paramSize)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);

    int32_t snapAlign = 0;
    auto snapToStart = false;
    auto snapToEnd = false;
    auto isArray = false;
    auto snapAlignIndex = paginationSize;
    auto snapToStartIndex = paginationSize + 1;
    auto snapToEndIndex = paginationSize + 2;
    auto isArrayIndex = paginationSize + 3;
    if (paramSize - paginationSize == PARAM_SIZE) {
        snapAlign = paginationParam[snapAlignIndex];
        snapToStart = static_cast<bool>(paginationParam[snapToStartIndex]);
        snapToEnd = static_cast<bool>(paginationParam[snapToEndIndex]);
        isArray = static_cast<bool>(paginationParam[isArrayIndex]);
    }
    std::pair<bool, bool> enableSnapToSide = { snapToStart, snapToEnd };

    std::vector<Dimension> snapPagination;
    CalcDimension intervalSize;
    if (isArray) {
        for (auto i = 0; i < paginationSize; i++) {
            auto pValue = paginationValue[i];
            auto pUnit = static_cast<DimensionUnit>(paginationParam[i]);
            CalcDimension dms = Dimension(pValue, pUnit);
            snapPagination.push_back(dms);
        }
        intervalSize = CalcDimension(DEFAULT_DIMENSION_VALUE);
    } else {
        auto pValue = paginationValue[SNAP_START_INDEX];
        auto pUnit = static_cast<DimensionUnit>(paginationParam[SNAP_START_INDEX]);
        intervalSize = Dimension(pValue, pUnit);
    }

    if (!CheckSnapPagination(snapPagination)) {
        std::vector<Dimension>().swap(snapPagination);
    }

    ScrollModelNG::SetScrollSnap(
        frameNode, static_cast<ScrollSnapAlign>(snapAlign), intervalSize, snapPagination, enableSnapToSide);
}

void ResetScrollScrollSnap(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);

    int32_t snapAlign = DEFAULT_SNAP_ALIGN_VALUE;
    CalcDimension intervalSize = CalcDimension(DEFAULT_DIMENSION_VALUE);
    std::vector<Dimension> snapPaginations;
    std::pair<bool, bool> enableSnapToSide = { true, true };
    ScrollModelNG::SetScrollSnap(
        frameNode, static_cast<ScrollSnapAlign>(snapAlign), intervalSize, snapPaginations, enableSnapToSide);
}

CJMP_ArkUI_Int32 GetScrollScrollBar(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_RETURN(frameNode, ERROR_INT_CODE);
    return ScrollModelNG::GetScrollBar(frameNode);
}

void SetScrollScrollBar(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 direction)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    ScrollModelNG::SetScrollBar(frameNode, static_cast<DisplayMode>(direction));
}

void ResetScrollScrollBar(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    ScrollModelNG::SetScrollBar(frameNode, DisplayMode::AUTO);
}

CJMP_ArkUI_Int32 GetScrollScrollable(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_RETURN(frameNode, ERROR_INT_CODE);
    return ScrollModelNG::GetAxis(frameNode);
}

void SetScrollScrollable(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 scrollDirection)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    ScrollModelNG::SetAxis(frameNode, static_cast<Axis>(scrollDirection));
}

void ResetScrollScrollable(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    ScrollModelNG::SetAxis(frameNode, static_cast<Axis>(DEFAULT_SCROLLABLE_AXIS_VALUE));
}

ArkUI_Uint32 GetScrollScrollBarColor(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_RETURN(frameNode, ERROR_INT_CODE);
    return ScrollModelNG::GetScrollBarColor(frameNode);
}

void SetScrollScrollBarColor(CJMP_ArkUINodeHandle node, uint32_t scrollBarColor)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    ScrollModelNG::SetScrollBarColor(frameNode, Color(scrollBarColor));
}

void ResetScrollScrollBarColor(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    auto pipeline = frameNode->GetContext();
    CHECK_NULL_VOID(pipeline);
    auto scrollBarTheme = pipeline->GetTheme<ScrollBarTheme>();
    CHECK_NULL_VOID(scrollBarTheme);
    Color foregroundColor = scrollBarTheme->GetForegroundColor();
    ScrollModelNG::SetScrollBarColor(frameNode, foregroundColor);
}

ArkUI_Float32 GetScrollScrollBarWidth(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_RETURN(frameNode, ERROR_INT_CODE);
    return ScrollModelNG::GetScrollBarWidth(frameNode);
}

void SetScrollScrollBarWidth(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    CalcDimension width = Dimension(value, static_cast<OHOS::Ace::DimensionUnit>(unit));
    ScrollModelNG::SetScrollBarWidth(frameNode, width);
}

void ResetScrollScrollBarWidth(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    CalcDimension width = CalcDimension(DEFAULT_SCROLLBARWIDTH_VALUE, DimensionUnit::VP);
    ScrollModelNG::SetScrollBarWidth(frameNode, width);
}

CJMP_ArkUI_Int32 GetScrollEdgeEffect(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 (*values)[2])
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_RETURN(frameNode, ERROR_INT_CODE);
    (*values)[SCROLL_TO_INDEX_0] = static_cast<CJMP_ArkUI_Int32>(ScrollModelNG::GetEdgeEffect(frameNode));
    (*values)[SCROLL_TO_INDEX_1] = static_cast<CJMP_ArkUI_Int32>(ScrollModelNG::GetEdgeEffectAlways(frameNode));
    return SCROLL_TO_INDEX_2;
}

void SetScrollEdgeEffect(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 edgeEffect, ArkUI_Bool alwaysEnabled)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    ScrollModelNG::SetEdgeEffect(frameNode, static_cast<EdgeEffect>(edgeEffect), alwaysEnabled);
}

void ResetScrollEdgeEffect(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    ScrollModelNG::SetEdgeEffect(frameNode, EdgeEffect::NONE, true);
}

ArkUI_Bool GetEnableScrollInteraction(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_RETURN(frameNode, ERROR_INT_CODE);
    return ScrollModelNG::GetScrollEnabled(frameNode);
}

void SetEnableScrollInteraction(CJMP_ArkUINodeHandle node, ArkUI_Bool enableScrollInteraction)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    ScrollModelNG::SetScrollEnabled(frameNode, enableScrollInteraction);
}

void ResetEnableScrollInteraction(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    ScrollModelNG::SetScrollEnabled(frameNode, true);
}

RefPtr<ScrollControllerBase> GetController(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_RETURN(frameNode, nullptr);
    if (frameNode->GetTag() == V2::SCROLL_ETS_TAG) {
        return ScrollModelNG::GetOrCreateController(frameNode);
    } else if (frameNode->GetTag() == V2::LIST_ETS_TAG) {
        return ListModelNG::GetOrCreateController(frameNode);
    } else if (frameNode->GetTag() == V2::WATERFLOW_ETS_TAG) {
        return WaterFlowModelNG::GetOrCreateController(frameNode);
    } else if (frameNode->GetTag() == V2::GRID_ETS_TAG) {
        return GridModelNG::GetOrCreateController(frameNode);
    }
    return nullptr;
}

void SetScrollTo(CJMP_ArkUINodeHandle node, const ArkUI_Float32 (*values)[8])
{
    RefPtr<ScrollControllerBase> scrollControllerBase = GetController(node);
    CHECK_NULL_VOID(scrollControllerBase);
    Dimension xOffset((*values)[0], static_cast<OHOS::Ace::DimensionUnit>((*values)[1]));
    Dimension yOffset((*values)[2], static_cast<OHOS::Ace::DimensionUnit>((*values)[3]));
    float duration = (*values)[4];
    RefPtr<Curve> curve = Curves::EASE;
    if (static_cast<int>((*values)[SCROLL_TO_INDEX_CURVE]) < static_cast<int>(CurvesVector.size())) {
        curve = CurvesVector[static_cast<int>((*values)[SCROLL_TO_INDEX_CURVE])];
    }
    auto smooth = static_cast<bool>((*values)[6]);
    // index 7 is canOverScroll
    auto canOverScroll = static_cast<bool>((*values)[7]);
    auto direction = scrollControllerBase->GetScrollDirection();
    auto position = direction == Axis::VERTICAL ? yOffset : xOffset;
    scrollControllerBase->AnimateTo(position, duration, curve, smooth, canOverScroll);
}

void SetScrollEdge(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value)
{
    RefPtr<ScrollControllerBase> scrollControllerBase = GetController(node);
    CHECK_NULL_VOID(scrollControllerBase);
    scrollControllerBase->ScrollToEdge(static_cast<ScrollEdgeType>(value), true);
}

void ResetScrollTo(CJMP_ArkUINodeHandle node)
{
    const ArkUI_Float32 values[8] = { DEFAULT_OFFSET_VALUE };
    SetScrollTo(node, &values);
}

void ResetScrollEdge(CJMP_ArkUINodeHandle node)
{
    SetScrollEdge(node, DEFAULT_SNAP_ALIGN_VALUE);
}

CJMP_ArkUI_Int32 GetScrollEnablePaging(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_RETURN(frameNode, ERROR_INT_CODE);
    return ScrollModelNG::GetEnablePaging(frameNode);
}

void SetScrollEnablePaging(CJMP_ArkUINodeHandle node, int32_t value)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);

    ScrollModelNG::SetEnablePaging(frameNode, value);
}

void ResetScrollEnablePaging(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);

    ScrollModelNG::SetEnablePaging(frameNode, false);
}

void GetScrollNestedScroll(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 (*values)[2])
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    NestedScrollOptions options = ScrollModelNG::GetNestedScroll(frameNode);
    (*values)[0] = static_cast<CJMP_ArkUI_Int32>(options.forward);
    (*values)[1] = static_cast<CJMP_ArkUI_Int32>(options.backward);
}

void GetScrollOffset(CJMP_ArkUINodeHandle node, ArkUI_Float32 (*values)[2])
{
    RefPtr<ScrollControllerBase> scrollControllerBase = GetController(node);
    CHECK_NULL_VOID(scrollControllerBase);
    Offset offset = scrollControllerBase->GetCurrentOffset();
    (*values)[0] = offset.GetX();
    (*values)[1] = offset.GetY();
}

CJMP_ArkUI_Int32 GetScrollEdge(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_RETURN(frameNode, EDGE_NONE);
    ScrollEdgeType type = ScrollModelNG::GetOnScrollEdge(frameNode);
    if (type == ScrollEdgeType::SCROLL_NONE) {
        return EDGE_NONE;
    }
    return static_cast<CJMP_ArkUI_Int32>(type);
}

void SetScrollInitialOffset(CJMP_ArkUINodeHandle node, ArkUI_Float32 xOffsetValue, CJMP_ArkUI_Int32 xOffsetUnit,
    ArkUI_Float32 yOffsetValue, CJMP_ArkUI_Int32 yOffsetUnit)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    CalcDimension xOffset = CalcDimension(xOffsetValue, static_cast<OHOS::Ace::DimensionUnit>(xOffsetUnit));
    CalcDimension yOffset = CalcDimension(yOffsetValue, static_cast<OHOS::Ace::DimensionUnit>(yOffsetUnit));
    ScrollModelNG::SetInitialOffset(frameNode, NG::OffsetT(xOffset, yOffset));
}

void ResetScrollInitialOffset(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    ScrollModelNG::SetInitialOffset(frameNode, NG::OffsetT(CalcDimension(), CalcDimension()));
}

void SetScrollFlingSpeedLimit(CJMP_ArkUINodeHandle node, ArkUI_Float32 max)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    ScrollableModelNG::SetMaxFlingSpeed(frameNode, max);
}

void ResetScrollFlingSpeedLimit(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    ScrollableModelNG::SetMaxFlingSpeed(frameNode, -1.0f);
}

void SetScrollPage(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 next, CJMP_ArkUI_Int32 animation)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    auto pattern = frameNode->GetPattern<OHOS::Ace::NG::ScrollablePattern>();
    CHECK_NULL_VOID(pattern);
    pattern->ScrollPage(next, animation);
}

void SetScrollBy(CJMP_ArkUINodeHandle node, ArkUI_Float64 x, ArkUI_Float64 y)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    auto pattern = frameNode->GetPattern<OHOS::Ace::NG::ScrollablePattern>();
    CHECK_NULL_VOID(pattern);
    RefPtr<ScrollableController> controller = pattern->GetOrCreatePositionController();
    CHECK_NULL_VOID(controller);
    controller->ScrollBy(x, y, false);
}

CJMP_ArkUINodeHandle GetScroll(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_RETURN(frameNode, nullptr);
    auto controller = ScrollModelNG::GetOrCreateController(frameNode);
    return reinterpret_cast<CJMP_ArkUINodeHandle>(AceType::RawPtr(controller));
}

void SetScrollBarProxy(CJMP_ArkUINodeHandle node, CJMP_ArkUINodeHandle proxy)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    auto scrollProxy = AceType::Claim(reinterpret_cast<ScrollProxy*>(proxy));
    CHECK_NULL_VOID(scrollProxy);
    ScrollModelNG::SetScrollBarProxy(frameNode, scrollProxy);
}

void SetScrollToIndex(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 index, CJMP_ArkUI_Int32 smooth, CJMP_ArkUI_Int32 align)
{
    RefPtr<ScrollControllerBase> scrollControllerBase = GetController(node);
    CHECK_NULL_VOID(scrollControllerBase);
    scrollControllerBase->ScrollToIndex(index, smooth, static_cast<ScrollAlign>(align));
}
} // namespace

namespace NodeModifier {
const ArkUIScrollModifier* GetScrollModifier()
{
    /* clang-format off */
        static const ArkUIScrollModifier modifier = {
        SetScrollNestedScroll, ResetScrollNestedScroll,
        GetScrollEnableScroll, SetScrollEnableScroll,
        ResetScrollEnableScroll, GetScrollFriction,
        SetScrollFriction, ResetScrollFriction,
        GetScrollScrollSnap, SetScrollScrollSnap,
        ResetScrollScrollSnap, GetScrollScrollBar,
        SetScrollScrollBar, ResetScrollScrollBar,
        GetScrollScrollable, SetScrollScrollable,
        ResetScrollScrollable, GetScrollScrollBarColor,
        SetScrollScrollBarColor, ResetScrollScrollBarColor,
        GetScrollScrollBarWidth, SetScrollScrollBarWidth,
        ResetScrollScrollBarWidth, GetScrollEdgeEffect,
        SetScrollEdgeEffect, ResetScrollEdgeEffect,
        GetEnableScrollInteraction, SetEnableScrollInteraction, ResetEnableScrollInteraction,
        SetScrollTo, SetScrollEdge,
        ResetScrollTo, ResetScrollEdge,
        GetScrollEnablePaging, SetScrollEnablePaging, ResetScrollEnablePaging,
        GetScrollNestedScroll,
        GetScrollOffset,
        GetScrollEdge,
        SetScrollInitialOffset, ResetScrollInitialOffset,
        SetScrollFlingSpeedLimit, ResetScrollFlingSpeedLimit,
        SetScrollPage,
        SetScrollBy,
        GetScroll,
        SetScrollBarProxy, SetScrollToIndex,
        SetScrollOnScrollStart, ResetScrollOnScrollStart,
        SetScrollOnScrollEnd, ResetScrollOnScrollEnd,
        SetScrollOnScrollStop, ResetScrollOnScrollStop,
        SetScrollOnScroll, ResetScrollOnScroll,
        SetScrollOnScrollEdge, ResetScrollOnScrollEdge,
        SetScrollOnDidScrollCallBack, ResetScrollOnDidScroll,
        SetScrollOnWillScrollCallBack, ResetScrollOnWillScrollCallBack,
        SetOnScrollFrameBeginCallBack, ResetOnScrollFrameBeginCallBack,
    };
    /* clang-format on */
    return &modifier;
}

const CJUIScrollModifier* GetCJUIScrollModifier()
{
    static const CJUIScrollModifier modifier = {
        SetScrollNestedScroll,
        ResetScrollNestedScroll,
        GetScrollEnableScroll,
        SetScrollEnableScroll,
        ResetScrollEnableScroll,
        GetScrollFriction,
        SetScrollFriction,
        ResetScrollFriction,
        GetScrollScrollSnap,
        SetScrollScrollSnap,
        ResetScrollScrollSnap,
        GetScrollScrollBar,
        SetScrollScrollBar,
        ResetScrollScrollBar,
        GetScrollScrollable,
        SetScrollScrollable,
        ResetScrollScrollable,
        GetScrollScrollBarColor,
        SetScrollScrollBarColor,
        ResetScrollScrollBarColor,
        GetScrollScrollBarWidth,
        SetScrollScrollBarWidth,
        ResetScrollScrollBarWidth,
        GetScrollEdgeEffect,
        SetScrollEdgeEffect,
        ResetScrollEdgeEffect,
        GetEnableScrollInteraction,
        SetEnableScrollInteraction,
        ResetEnableScrollInteraction,
        SetScrollTo,
        SetScrollEdge,
        ResetScrollTo,
        ResetScrollEdge,
        GetScrollEnablePaging,
        SetScrollEnablePaging,
        ResetScrollEnablePaging,
        GetScrollNestedScroll,
        GetScrollOffset,
        GetScrollEdge,
        SetScrollInitialOffset,
        ResetScrollInitialOffset,
        SetScrollFlingSpeedLimit,
        ResetScrollFlingSpeedLimit,
        SetScrollPage,
        SetScrollBy,
        GetScroll,
        SetScrollBarProxy,
        SetScrollToIndex,
    };
    return &modifier;
}

void SetOnScroll(CJMP_ArkUINodeHandle node, void* extraParam)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    auto onScroll = [node, extraParam](Dimension scrollX, Dimension scrollY) {
        CJMP_ArkUINodeEvent event;
        event.kind = COMPONENT_ASYNC_EVENT;
        event.extraParam = reinterpret_cast<intptr_t>(extraParam);
        event.componentAsyncEvent.subKind = ON_SCROLL;
        event.componentAsyncEvent.data[0].f32 = static_cast<float>(scrollX.Value());
        event.componentAsyncEvent.data[1].f32 = static_cast<float>(scrollY.Value());
        SendArkUIAsyncEvent(&event);
    };
    ScrollModelNG::SetOnScroll(frameNode, std::move(onScroll));
}

void SetOnScrollFrameBegin(CJMP_ArkUINodeHandle node, void* extraParam)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    int32_t nodeId = frameNode->GetId();
    auto onScrollFrameBegin = [nodeId, node, extraParam](
                                  const Dimension& offset, const ScrollState& state) -> ScrollFrameResult {
        ScrollFrameResult scrollRes { .offset = offset };
        CJMP_ArkUINodeEvent event;
        event.kind = COMPONENT_ASYNC_EVENT;
        event.extraParam = reinterpret_cast<intptr_t>(extraParam);
        event.componentAsyncEvent.subKind = ON_SCROLL_FRAME_BEGIN;
        event.componentAsyncEvent.data[0].f32 = static_cast<float>(offset.Value());
        event.componentAsyncEvent.data[1].i32 = static_cast<int>(state);
        SendArkUIAsyncEvent(&event);
        scrollRes.offset = Dimension(event.componentAsyncEvent.data[0].f32, DimensionUnit::VP);
        return scrollRes;
    };
    ScrollModelNG::SetOnScrollFrameBegin(frameNode, std::move(onScrollFrameBegin));
}

void SetScrollOnWillScroll(CJMP_ArkUINodeHandle node, void* extraParam)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    int32_t nodeId = frameNode->GetId();
    auto onWillScroll = [nodeId, node, extraParam](const Dimension& xOffset, const Dimension& yOffset,
                            const ScrollState& state, ScrollSource source) -> TwoDimensionScrollResult {
        TwoDimensionScrollResult scrollRes { .xOffset = xOffset, .yOffset = yOffset };
        CJMP_ArkUINodeEvent event;
        event.kind = COMPONENT_ASYNC_EVENT;
        event.extraParam = reinterpret_cast<intptr_t>(extraParam);
        event.componentAsyncEvent.subKind = ON_SCROLL_WILL_SCROLL;
        bool usePx = NodeModel::UsePXUnit(reinterpret_cast<CJMP_ArkUI_Node*>(extraParam));
        if (usePx) {
            event.componentAsyncEvent.data[0].f32 = static_cast<float>(xOffset.ConvertToPx());
            event.componentAsyncEvent.data[1].f32 = static_cast<float>(yOffset.ConvertToPx());
        } else {
            event.componentAsyncEvent.data[0].f32 = static_cast<float>(xOffset.Value());
            event.componentAsyncEvent.data[1].f32 = static_cast<float>(yOffset.Value());
        }
        event.componentAsyncEvent.data[2].i32 = static_cast<int>(state);
        event.componentAsyncEvent.data[3].i32 = static_cast<int>(source);
        SendArkUIAsyncEvent(&event);
        if (usePx) {
            scrollRes.xOffset = Dimension(event.componentAsyncEvent.data[0].f32, DimensionUnit::PX);
            scrollRes.yOffset = Dimension(event.componentAsyncEvent.data[1].f32, DimensionUnit::PX);
        } else {
            scrollRes.xOffset = Dimension(event.componentAsyncEvent.data[0].f32, DimensionUnit::VP);
            scrollRes.yOffset = Dimension(event.componentAsyncEvent.data[1].f32, DimensionUnit::VP);
        }

        return scrollRes;
    };
    ScrollModelNG::SetOnWillScroll(frameNode, std::move(onWillScroll));
}

void SetScrollOnDidScroll(CJMP_ArkUINodeHandle node, void* extraParam)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    int32_t nodeId = frameNode->GetId();
    auto onDidScroll = [nodeId, node, extraParam](
                           const Dimension& xOffset, const Dimension& yOffset, const ScrollState& state) -> void {
        CJMP_ArkUINodeEvent event;
        event.kind = COMPONENT_ASYNC_EVENT;
        event.extraParam = reinterpret_cast<intptr_t>(extraParam);
        event.componentAsyncEvent.subKind = ON_SCROLL_DID_SCROLL;
        bool usePx = NodeModel::UsePXUnit(reinterpret_cast<CJMP_ArkUI_Node*>(extraParam));
        if (usePx) {
            event.componentAsyncEvent.data[0].f32 = static_cast<float>(xOffset.ConvertToPx());
            event.componentAsyncEvent.data[1].f32 = static_cast<float>(yOffset.ConvertToPx());
        } else {
            event.componentAsyncEvent.data[0].f32 = static_cast<float>(xOffset.Value());
            event.componentAsyncEvent.data[1].f32 = static_cast<float>(yOffset.Value());
        }
        event.componentAsyncEvent.data[2].i32 = static_cast<int>(state);
        SendArkUIAsyncEvent(&event);
    };
    ScrollModelNG::SetOnDidScroll(frameNode, std::move(onDidScroll));
}

void SetOnScrollStart(CJMP_ArkUINodeHandle node, void* extraParam)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    int32_t nodeId = frameNode->GetId();
    auto onScrollStart = [nodeId, node, extraParam]() -> void {
        CJMP_ArkUINodeEvent event;
        event.kind = COMPONENT_ASYNC_EVENT;
        event.extraParam = reinterpret_cast<intptr_t>(extraParam);
        event.componentAsyncEvent.subKind = ON_SCROLL_START;
        SendArkUIAsyncEvent(&event);
    };
    ScrollModelNG::SetOnScrollStart(frameNode, std::move(onScrollStart));
}

void SetOnScrollStop(CJMP_ArkUINodeHandle node, void* extraParam)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    int32_t nodeId = frameNode->GetId();
    auto onScrollStop = [nodeId, node, extraParam]() -> void {
        CJMP_ArkUINodeEvent event;
        event.kind = COMPONENT_ASYNC_EVENT;
        event.extraParam = reinterpret_cast<intptr_t>(extraParam);
        event.componentAsyncEvent.subKind = ON_SCROLL_STOP;
        SendArkUIAsyncEvent(&event);
    };
    ScrollModelNG::SetOnScrollStop(frameNode, std::move(onScrollStop));
}

void SetOnScrollEdge(CJMP_ArkUINodeHandle node, void* extraParam)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    auto onScroll = [node, extraParam](ScrollEdge edge) {
        CJMP_ArkUINodeEvent event;
        event.kind = COMPONENT_ASYNC_EVENT;
        event.extraParam = reinterpret_cast<intptr_t>(extraParam);
        event.componentAsyncEvent.data[0].i32 = static_cast<int>(edge);
        event.componentAsyncEvent.subKind = ON_SCROLL_EDGE;
        SendArkUIAsyncEvent(&event);
    };
    ScrollModelNG::SetOnScrollEdge(frameNode, std::move(onScroll));
}

void SetOnScrollReachStart(CJMP_ArkUINodeHandle node, void* extraParam)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    auto onReachStart = [node, extraParam]() -> void {
        CJMP_ArkUINodeEvent event;
        event.kind = COMPONENT_ASYNC_EVENT;
        event.extraParam = reinterpret_cast<intptr_t>(extraParam);
        event.componentAsyncEvent.subKind = ON_SCROLL_REACH_START;
        SendArkUIAsyncEvent(&event);
    };
    ScrollModelNG::SetOnReachStart(frameNode, std::move(onReachStart));
}

void SetOnScrollReachEnd(CJMP_ArkUINodeHandle node, void* extraParam)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    auto onReachEnd = [node, extraParam]() -> void {
        CJMP_ArkUINodeEvent event;
        event.kind = COMPONENT_ASYNC_EVENT;
        event.extraParam = reinterpret_cast<intptr_t>(extraParam);
        event.componentAsyncEvent.subKind = ON_SCROLL_REACH_END;
        SendArkUIAsyncEvent(&event);
    };
    ScrollModelNG::SetOnReachEnd(frameNode, std::move(onReachEnd));
}

void ResetOnScroll(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    ScrollModelNG::SetOnScroll(frameNode, nullptr);
}
void ResetOnScrollFrameBegin(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    ScrollModelNG::SetOnScrollFrameBegin(frameNode, nullptr);
}
void ResetScrollOnWillScroll(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    ScrollModelNG::SetOnWillScroll(frameNode, nullptr);
}
void ResetScrollOnDidScroll(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    ScrollModelNG::SetOnDidScroll(frameNode, nullptr);
}
void ResetOnScrollStart(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    ScrollModelNG::SetOnScrollStart(frameNode, nullptr);
}
void ResetOnScrollStop(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    ScrollModelNG::SetOnScrollStop(frameNode, nullptr);
}
void ResetOnScrollEdge(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    ScrollModelNG::SetOnScrollEdge(frameNode, nullptr);
}
void ResetOnScrollReachStart(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    ScrollModelNG::SetOnReachStart(frameNode, nullptr);
}
void ResetOnScrollReachEnd(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    ScrollModelNG::SetOnReachEnd(frameNode, nullptr);
}

void SetScrollOnScrollStart(CJMP_ArkUINodeHandle node, void* callback)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    if (callback) {
        auto onStart = reinterpret_cast<std::function<void()>*>(callback);
        ScrollModelNG::SetOnScrollStart(frameNode, std::move(*onStart));
    } else {
        ScrollModelNG::SetOnScrollStart(frameNode, nullptr);
    }
}

void ResetScrollOnScrollStart(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    ScrollModelNG::SetOnScrollStart(frameNode, nullptr);
}

void SetScrollOnScrollEnd(CJMP_ArkUINodeHandle node, void* callback)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    if (callback) {
        auto onEnd = reinterpret_cast<std::function<void()>*>(callback);
        ScrollModelNG::SetOnScrollStop(frameNode, std::move(*onEnd));
    } else {
        ScrollModelNG::SetOnScrollStop(frameNode, nullptr);
    }
}

void ResetScrollOnScrollEnd(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    ScrollModelNG::SetOnScrollStop(frameNode, nullptr);
}

void SetScrollOnScrollStop(CJMP_ArkUINodeHandle node, void* callback)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    if (callback) {
        auto onEnd = reinterpret_cast<std::function<void()>*>(callback);
        ScrollModelNG::SetOnScrollStop(frameNode, std::move(*onEnd));
    } else {
        ScrollModelNG::SetOnScrollStop(frameNode, nullptr);
    }
}

void ResetScrollOnScrollStop(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    ScrollModelNG::SetOnScrollStop(frameNode, nullptr);
}

void SetScrollOnScroll(CJMP_ArkUINodeHandle node, void* callback)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    if (callback) {
        auto onScroll = reinterpret_cast<std::function<void(OHOS::Ace::Dimension, OHOS::Ace::Dimension)>*>(callback);
        ScrollModelNG::SetOnScroll(frameNode, std::move(*onScroll));
    } else {
        ScrollModelNG::SetOnScroll(frameNode, nullptr);
    }
}

void ResetScrollOnScroll(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    ScrollModelNG::SetOnScroll(frameNode, nullptr);
}

void SetScrollOnScrollEdge(CJMP_ArkUINodeHandle node, void* callback)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    if (callback) {
        auto onScrollEdge = reinterpret_cast<std::function<void(OHOS::Ace::NG::ScrollEdge)>*>(callback);
        ScrollModelNG::SetOnScrollEdge(frameNode, std::move(*onScrollEdge));
    } else {
        ScrollModelNG::SetOnScrollEdge(frameNode, nullptr);
    }
}

void ResetScrollOnScrollEdge(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    ScrollModelNG::SetOnScrollEdge(frameNode, nullptr);
}

void SetScrollOnDidScrollCallBack(CJMP_ArkUINodeHandle node, void* callback)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    if (callback) {
        auto onDidScroll = reinterpret_cast<std::function<void(Dimension, Dimension, ScrollState)>*>(callback);
        ScrollModelNG::SetOnDidScroll(frameNode, std::move(*onDidScroll));
    } else {
        ScrollModelNG::SetOnDidScroll(frameNode, nullptr);
    }
}
void SetScrollOnWillScrollCallBack(CJMP_ArkUINodeHandle node, void* callback)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    if (callback) {
        auto onWillScroll = reinterpret_cast<ScrollEventWithReturn*>(callback);
        ScrollModelNG::SetOnWillScroll(frameNode, std::move(*onWillScroll));
    } else {
        ScrollModelNG::SetOnWillScroll(frameNode, nullptr);
    }
}

void ResetScrollOnWillScrollCallBack(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    ScrollModelNG::SetOnWillScroll(frameNode, nullptr);
}

void SetOnScrollFrameBeginCallBack(CJMP_ArkUINodeHandle node, void* callback)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    if (callback) {
        auto onScrollFrameBegin = reinterpret_cast<OnScrollFrameBeginEvent*>(callback);
        ScrollModelNG::SetOnScrollFrameBegin(frameNode, std::move(*onScrollFrameBegin));
    } else {
        ScrollModelNG::SetOnScrollFrameBegin(frameNode, nullptr);
    }
}

void ResetOnScrollFrameBeginCallBack(CJMP_ArkUINodeHandle node)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    ScrollModelNG::SetOnScrollFrameBegin(frameNode, nullptr);
}
} // namespace NodeModifier
} // namespace OHOS::Ace::NG