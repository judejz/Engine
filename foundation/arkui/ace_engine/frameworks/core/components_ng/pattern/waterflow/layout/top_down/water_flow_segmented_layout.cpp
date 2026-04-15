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

#include "core/components_ng/pattern/waterflow/layout/top_down/water_flow_segmented_layout.h"

#include "base/geometry/dimension.h"
#include "base/geometry/ng/offset_t.h"
#include "base/utils/utils.h"
#include "core/components/scroll/scroll_controller_base.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/layout/layout_wrapper.h"
#include "core/components_ng/pattern/waterflow/layout/top_down/water_flow_layout_info.h"
#include "core/components_ng/pattern/waterflow/layout/water_flow_layout_utils.h"
#include "core/components_ng/pattern/waterflow/water_flow_layout_property.h"
#include "core/components_ng/pattern/waterflow/water_flow_pattern.h"
#include "core/components_ng/property/templates_parser.h"

namespace Keels::Ace::NG {
namespace {
int32_t GetItemCount(const RefPtr<WaterFlowLayoutInfo>& info)
{
    CHECK_NULL_RETURN(info, 0);
    return info->ItemCnt(info->childrenCount_);
}

int32_t GetNodeIdx(const RefPtr<WaterFlowLayoutInfo>& info, int32_t idx)
{
    CHECK_NULL_RETURN(info, idx);
    if (info->footerIndex_ == info->childrenCount_ - 1) {
        return idx;
    }
    return info->NodeIdx(idx);
}
} // namespace

bool WaterFlowSegmentLayoutBase::IsSectionValid(const RefPtr<WaterFlowLayoutInfoBase>& info, int32_t childrenCnt)
{
    if (info->segmentTails_.empty()) {
        TAG_LOGW(AceLogTag::ACE_WATERFLOW, "Section is empty.");
        return false;
    }
    const int32_t expectedTail = childrenCnt - ((info->footerIndex_ >= 0) ? 2 : 1);
    int32_t actualTail = info->segmentTails_.back();
    if (info->footerIndex_ >= 0 && actualTail == childrenCnt - 1 && info->segmentTails_.size() >= 2) {
        actualTail = info->segmentTails_[info->segmentTails_.size() - 2];
    }
    if (expectedTail != actualTail) {
        TAG_LOGW(AceLogTag::ACE_WATERFLOW,
            "Children count = %{public}d and doesn't match the number provided in Sections, which is %{public}d.",
            childrenCnt, actualTail + 1);
        return false;
    }
    return true;
}

void WaterFlowSegmentedLayout::Measure(LayoutWrapper* wrapper)
{
    InitEnv(wrapper);
    footerMainSize_ = 0.0f;
    footerMainStartPos_ = 0.0f;
    auto host = wrapper_->GetHostNode();
    sections_ = host ? host->GetPattern<WaterFlowPattern>()->GetSections() : nullptr;
    const int32_t wrapperChildCount = wrapper_->GetTotalChildCount();
    const int32_t hostChildCount = host ? host->GetTotalChildCount() : 0;
    int32_t childrenCount = std::max(wrapperChildCount, hostChildCount);
    if (sections_) {
        // During scrolling the wrapper may only retain active children; keep the stable total item count instead.
        childrenCount = std::max(childrenCount, info_->childrenCount_);
    }
    info_->childrenCount_ = childrenCount;
    if (sections_ && !IsSectionValid(info_, info_->childrenCount_)) {
        info_->isDataValid_ = false;
        return;
    }

    info_->axis_ = axis_ = props_->GetAxis();
    auto [idealSize, matchChildren] = WaterFlowLayoutUtils::PreMeasureSelf(wrapper_, axis_);

    GetExpandArea(props_, info_);

    Init(idealSize);

    mainSize_ = GetMainAxisSize(idealSize, axis_);

    const bool hasJumpTarget = info_->jumpIndex_ != EMPTY_JUMP_INDEX;
    if (info_->jumpIndex_ != EMPTY_JUMP_INDEX) {
        MeasureOnJump(info_->jumpIndex_);
    } else if (info_->targetIndex_) {
        MeasureToTarget(*info_->targetIndex_, std::nullopt);
        info_->targetIndex_.reset();
    } else {
        MeasureOnOffset();
    }

    UpdateFooterState();
    if (hasJumpTarget) {
        info_->jumpIndex_ = EMPTY_JUMP_INDEX;
    }

    if (matchChildren) {
        PostMeasureSelf(idealSize);
    }
    info_->lastMainSize_ = mainSize_;

    const int32_t cacheCnt = props_->GetCachedCountValue(info_->defCachedCount_);
    wrapper_->SetCacheCount(cacheCnt);
    if (props_->GetShowCachedItemsValue(false)) {
        SyncPreloadItems(wrapper_, info_, cacheCnt);
    } else {
        PreloadItems(wrapper_, info_, cacheCnt);
    }
}

void WaterFlowSegmentedLayout::Layout(LayoutWrapper* wrapper)
{
    if (!info_->isDataValid_) {
        return;
    }

    InitEnv(wrapper);

    auto padding = props_->CreatePaddingAndBorder();
    auto initialOffset = OffsetF(padding.left.value_or(0.0f), padding.top.value_or(0.0f));

    size_t segmentCnt = itemsCrossSize_.size();
    std::vector<std::vector<float>> crossPos(segmentCnt);
    auto crossSize = wrapper_->GetGeometryNode()->GetFrameSize().CrossSize(axis_);
    auto layoutDirection = props_->GetNonAutoLayoutDirection();
    auto isRtl = layoutDirection == TextDirection::RTL && axis_ == Axis::VERTICAL;
    // prepare crossPos
    for (size_t i = 0; i < segmentCnt; ++i) {
        float pos = ((axis_ == Axis::VERTICAL) ? info_->margins_[i].left : info_->margins_[i].top).value_or(0.0f);
        for (const auto& len : itemsCrossSize_[i]) {
            crossPos[i].push_back(!isRtl ? pos : crossSize - pos - len);
            pos += len + crossGaps_[i];
        }
    }

    const bool isReverse = props_->IsReverse();
    const int32_t cacheCount = props_->GetCachedCountValue(info_->defCachedCount_);
    if (!props_->HasCachedCount()) {
        info_->UpdateDefaultCachedCount();
    }
    const int32_t maxIdx = std::min(info_->endIndex_ + cacheCount, static_cast<int32_t>(info_->itemInfos_.size() - 1));
    for (int32_t i = std::max(0, info_->startIndex_ - cacheCount); i <= maxIdx; ++i) {
        LayoutItem(i, crossPos[info_->GetSegment(i)][info_->itemInfos_[i].crossIdx], initialOffset, isReverse);
    }
    LayoutFooter(initialOffset, isReverse);
    wrapper_->SetActiveChildRange(GetNodeIdx(info_, info_->startIndex_), GetNodeIdx(info_, info_->endIndex_),
        cacheCount, cacheCount, props_->GetShowCachedItemsValue(false));

    UpdateOverlay(wrapper_);
    // for compatibility
    info_->firstIndex_ = info_->startIndex_;
}

namespace {
inline float GetMeasuredHeight(const RefPtr<LayoutWrapper>& item, Axis axis)
{
    return GetMainAxisSize(item->GetGeometryNode()->GetMarginFrameSize(), axis);
}
/**
 * @brief Prepares a jump to the current StartItem.
 *
 * @param info WaterFlowLayoutInfo
 * @param  postJumpOffset set to current StartItem's offset relative to the viewport.
 */
void PrepareJump(const RefPtr<WaterFlowLayoutInfo>& info, std::optional<float>& postJumpOffset)
{
    if (info->endIndex_ == -1 || info->jumpIndex_ != EMPTY_JUMP_INDEX) {
        // implies that LayoutInfo has already been reset, no need to jump
        return;
    }
    info->jumpIndex_ = std::min(info->startIndex_, info->ItemCnt(info->childrenCount_) - 1);
    info->align_ = ScrollAlign::START;
    float itemOffset = (info->itemInfos_.size() <= static_cast<size_t>(info->startIndex_))
                           ? info->storedOffset_
                           : info->currentOffset_ + info->itemInfos_[info->startIndex_].mainOffset;

    postJumpOffset = itemOffset;
}
} // namespace

int32_t WaterFlowSegmentedLayout::CheckDirtyItem() const
{
    for (int32_t i = info_->startIndex_; i <= info_->endIndex_; ++i) {
        if (static_cast<int32_t>(info_->itemInfos_.size()) <= i) {
            break;
        }
        float userDefHeight = WaterFlowLayoutUtils::GetUserDefHeight(sections_, info_->GetSegment(i), i);
        if (NonNegative(userDefHeight)) {
            continue;
        }
        auto child =
            MeasureItem(i, { info_->itemInfos_[i].crossIdx, info_->itemInfos_[i].mainOffset }, userDefHeight, false);
        CHECK_NULL_BREAK(child);
        if (!NearEqual(GetMeasuredHeight(child, axis_), info_->itemInfos_[i].mainSize)) {
            return i;
        }
    }
    return -1;
}

void WaterFlowSegmentedLayout::Init(const SizeF& frameSize)
{
    if (sections_) {
        const auto& sections = sections_->GetSectionInfo();
        if (info_->margins_.empty()) {
            // empty margins_ implies a segment change
            auto constraint = props_->GetLayoutConstraint();
            PrepareJump(info_, postJumpOffset_);
            info_->InitMargins(sections, constraint->scaleProperty, constraint->percentReference.Width());
            info_->PrepareSegmentStartPos();
        }
        SegmentedInit(sections, info_->margins_, frameSize);
        if (info_->footerIndex_ >= 0) {
            InitFooter(frameSize.CrossSize(axis_));
        }
    } else {
        RegularInit(frameSize);
        if (info_->footerIndex_ >= 0) {
            InitFooter(frameSize.CrossSize(axis_));
        }
    }

    int32_t updateIdx = wrapper_->GetHostNode()->GetChildrenUpdated();
    if (updateIdx != -1) {
        if (updateIdx <= info_->endIndex_) {
            PrepareJump(info_, postJumpOffset_);
        }
        info_->ClearCacheAfterIndex(updateIdx - 1);
    }

    const bool childDirty = props_->GetPropertyChangeFlag() & PROPERTY_UPDATE_BY_CHILD_REQUEST;
    if (childDirty) {
        const int32_t res = CheckDirtyItem();
        if (res != -1) {
            PrepareJump(info_, postJumpOffset_);
            info_->ClearCacheAfterIndex(res - 1);
            return;
        }
    }

    if (wrapper_->ConstraintChanged()) {
        PrepareJump(info_, postJumpOffset_);
    }
}

void WaterFlowSegmentLayoutBase::SegmentedInit(const std::vector<WaterFlowSections::Section>& options,
    const std::vector<PaddingPropertyF>& margins, const SizeF& frameSize)
{
    auto scale = props_->GetLayoutConstraint()->scaleProperty;
    size_t n = options.size();
    crossGaps_.resize(n);
    mainGaps_.resize(n);
    itemsCrossSize_.resize(n);
    for (size_t i = 0; i < n; ++i) {
        auto rowGap = options[i].rowsGap.value_or(props_->GetRowsGap().value_or(0.0_vp));
        auto columnGap = options[i].columnsGap.value_or(props_->GetColumnsGap().value_or(0.0_vp));
        mainGaps_[i] = ConvertToPx(rowGap, scale, frameSize.Height()).value_or(0.0f);
        crossGaps_[i] = ConvertToPx(columnGap, scale, frameSize.Width()).value_or(0.0f);
        if (axis_ == Axis::HORIZONTAL) {
            std::swap(crossGaps_[i], mainGaps_[i]);
        }

        const auto& margin = margins[i];
        float crossSize = frameSize.CrossSize(axis_) - (axis_ == Axis::VERTICAL ? margin.Width() : margin.Height());
        int32_t crossCnt = options[i].crossCount.value_or(1);
        itemsCrossSize_[i].resize(crossCnt);
        if (crossCnt == 0) {
            continue;
        }
        float itemSize = (crossSize + crossGaps_[i]) / crossCnt - crossGaps_[i];
        for (int32_t cross = 0; cross < crossCnt; ++cross) {
            itemsCrossSize_[i][cross] = itemSize;
        }
    }
}

void WaterFlowSegmentedLayout::RegularInit(const SizeF& frameSize)
{
    auto rowsTemplate = props_->GetRowsTemplate().value_or("1fr");
    auto columnsTemplate = props_->GetColumnsTemplate().value_or("1fr");
    auto scale = props_->GetLayoutConstraint()->scaleProperty;
    auto rowsGap = ConvertToPx(props_->GetRowsGap().value_or(0.0_vp), scale, frameSize.Height()).value_or(0);
    auto columnsGap = ConvertToPx(props_->GetColumnsGap().value_or(0.0_vp), scale, frameSize.Width()).value_or(0);
    mainGaps_ = { axis_ == Axis::HORIZONTAL ? columnsGap : rowsGap };
    crossGaps_ = { axis_ == Axis::VERTICAL ? columnsGap : rowsGap };

    auto crossSize = frameSize.CrossSize(axis_);
    std::vector<double> crossLens;
    std::pair<std::vector<double>, double> cross;
    if (axis_ == Axis::VERTICAL) {
        cross = ParseTemplateArgs(
            WaterFlowLayoutUtils::PreParseArgs(columnsTemplate), crossSize, crossGaps_[0], info_->childrenCount_);
    } else {
        cross = ParseTemplateArgs(
            WaterFlowLayoutUtils::PreParseArgs(rowsTemplate), crossSize, crossGaps_[0], info_->childrenCount_);
    }
    crossLens = cross.first;
    if (crossLens.empty()) {
        crossLens.push_back(crossSize);
    }
    crossGaps_ = { cross.second };

    itemsCrossSize_ = { {} };

    if (crossLens.size() < info_->items_[0].size()) {
        auto it = info_->items_[0].find(crossLens.size());
        info_->items_[0].erase(it, info_->items_[0].end());
    }
    int32_t index = 0;
    for (const auto& len : crossLens) {
        itemsCrossSize_[0].push_back(len);
        info_->items_[0].try_emplace(index, std::map<int32_t, std::pair<float, float>>());
        ++index;
    }
    info_->margins_.resize(1);
    info_->segmentTails_ = { (info_->footerIndex_ >= 0) ? info_->childrenCount_ - 2 : info_->childrenCount_ - 1 };
}

void WaterFlowSegmentedLayout::InitFooter(float crossSize)
{
    const bool footerSegmentExists = !info_->segmentTails_.empty() && info_->segmentTails_.back() == info_->childrenCount_ - 1;
    if (footerSegmentExists) {
        info_->segmentTails_.pop_back();
        if (info_->items_.size() > info_->segmentTails_.size()) {
            info_->items_.pop_back();
        }
        if (info_->margins_.size() > info_->segmentTails_.size()) {
            info_->margins_.pop_back();
        }
        info_->segmentCache_.clear();
    }

    if (info_->footerIndex_ != info_->childrenCount_ - 1) {
        info_->footerIndex_ = std::min(info_->footerIndex_, info_->childrenCount_ - 1);
        info_->ClearCacheAfterIndex(info_->footerIndex_ - 1);
        // re-insert at the end
        auto footer = wrapper_->GetOrCreateChildByIndex(info_->footerIndex_);
        auto waterFlow = wrapper_->GetHostNode();
        waterFlow->RemoveChildAtIndex(info_->footerIndex_);
        footer->GetHostNode()->MountToParent(waterFlow);
        footer->SetActive(false);
        info_->segmentCache_.clear();
        info_->footerIndex_ = info_->childrenCount_ - 1;
    }
}

float WaterFlowSegmentedLayout::MeasureFooter() const
{
    if (info_->footerIndex_ < 0) {
        return 0.0f;
    }
    auto footer = wrapper_->GetOrCreateChildByIndex(info_->footerIndex_);
    CHECK_NULL_RETURN(footer, 0.0f);
    auto layoutProperty = wrapper_->GetLayoutProperty();
    CHECK_NULL_RETURN(layoutProperty, 0.0f);
    auto footerConstraint = layoutProperty->CreateChildConstraint();
    footer->GetLayoutProperty()->UpdateMeasureType(MeasureType::MATCH_CONTENT);
    footer->Measure(footerConstraint);
    return GetMainAxisSize(footer->GetGeometryNode()->GetMarginFrameSize(), axis_);
}

void WaterFlowSegmentedLayout::UpdateFooterState()
{
    if (info_->footerIndex_ < 0) {
        return;
    }
    if (!info_->itemEnd_) {
        info_->offsetEnd_ = false;
        return;
    }

    footerMainStartPos_ = info_->GetMaxMainHeight();
    footerMainSize_ = MeasureFooter();
    const float maxHeight = footerMainStartPos_ + footerMainSize_;
    info_->maxHeight_ = maxHeight;
    if (info_->jumpIndex_ != EMPTY_JUMP_INDEX) {
        if (info_->extraOffset_.has_value() && Negative(info_->extraOffset_.value())) {
            info_->extraOffset_.reset();
        }
        info_->itemStart_ = false;
        info_->JumpTo({ footerMainStartPos_, footerMainSize_ });
    }

    if (mainSize_ >= maxHeight) {
        if ((NonNegative(info_->currentOffset_) && !canOverScrollStart_) ||
            (NonPositive(info_->currentOffset_) && !canOverScrollEnd_)) {
            info_->currentOffset_ = 0.0f;
        }
        info_->itemStart_ = GreatOrEqual(info_->currentOffset_, 0.0f);
        info_->offsetEnd_ = LessOrEqual(info_->currentOffset_, 0.0f);
        info_->startIndex_ = info_->FastSolveStartIndex();
        return;
    }

    if (LessOrEqualCustomPrecision(info_->currentOffset_ + maxHeight, mainSize_, 0.1f)) {
        info_->offsetEnd_ = true;
        if (!canOverScrollEnd_) {
            info_->currentOffset_ = mainSize_ - maxHeight;
        }
    } else {
        info_->offsetEnd_ = false;
    }
    info_->startIndex_ = info_->FastSolveStartIndex();
}

void WaterFlowSegmentedLayout::LayoutFooter(const OffsetF& padding, bool isReverse)
{
    if (info_->footerIndex_ < 0) {
        return;
    }
    if (info_->itemEnd_) {
        auto footer = wrapper_->GetOrCreateChildByIndex(info_->footerIndex_);
        CHECK_NULL_VOID(footer);
        auto mainOffset = footerMainStartPos_ + info_->currentOffset_;
        if (isReverse) {
            mainOffset = mainSize_ - footerMainSize_ - mainOffset;
        }
        auto footerOffset = padding + ((axis_ == Axis::VERTICAL) ? OffsetF(0.0f, mainOffset) : OffsetF(mainOffset, 0.0f));
        footer->GetGeometryNode()->SetMarginFrameOffset(footerOffset);
        footer->Layout();
        return;
    }
    auto footer = wrapper_->GetChildByIndex(info_->footerIndex_);
    CHECK_NULL_VOID(footer);
    footer->SetActive(false);
}

void WaterFlowSegmentedLayout::MeasureOnOffset()
{
    const float prevOffset = wrapper_->GetHostNode()->GetPattern<WaterFlowPattern>()->GetPrevOffset();
    const bool forward = LessOrEqual(info_->currentOffset_, prevOffset) || info_->endIndex_ == -1;
    if (forward) {
        Fill(info_->endIndex_ + 1);
        MeasureLazyChild(info_->startIndex_, info_->endIndex_);
    }

    const int32_t oldStart = info_->startIndex_;
    info_->Sync(mainSize_, canOverScrollStart_, canOverScrollEnd_);

    if (!forward) {
        // measure appearing items when scrolling upwards
        const int32_t bound = std::min(oldStart, info_->endIndex_);
        bool heightChange = false;
        for (int32_t i = info_->startIndex_; i <= bound; ++i) {
            auto item = MeasureItem(i, { info_->itemInfos_[i].crossIdx, info_->itemInfos_[i].mainOffset },
                WaterFlowLayoutUtils::GetUserDefHeight(sections_, info_->GetSegment(i), i), false);
            CHECK_NULL_BREAK(item);
            if (!NearEqual(GetMeasuredHeight(item, axis_), info_->itemInfos_[i].mainSize)) {
                // refill from [i] if height doesn't match record
                info_->ClearCacheAfterIndex(i - 1);
                Fill(i);
                info_->Sync(mainSize_, canOverScrollStart_, canOverScrollEnd_);
                heightChange = true;
                break;
            }
        }
        if (!heightChange) {
            MeasureLazyChild(bound + 1, info_->endIndex_);
        }
    }
}

void WaterFlowSegmentedLayout::MeasureOnJump(int32_t jumpIdx)
{
    if (postJumpOffset_) { // preemptively reset layout range
        info_->startIndex_ = 0;
        info_->endIndex_ = -1;
    }
    if (info_->extraOffset_) {
        postJumpOffset_ = postJumpOffset_.value_or(0.0f) + *info_->extraOffset_;
    }
    const int32_t itemCount = GetItemCount(info_);
    if (jumpIdx >= itemCount) {
        return;
    }
    if (jumpIdx == LAST_ITEM) {
        jumpIdx = itemCount - 1;
    }
    if (jumpIdx >= static_cast<int32_t>(info_->itemInfos_.size())) {
        // prepare items
        MeasureToTarget(jumpIdx, std::nullopt);
    }

    if (jumpIdx < 0 || jumpIdx >= static_cast<int32_t>(info_->itemInfos_.size())) {
        TAG_LOGW(AceLogTag::ACE_WATERFLOW, "jumpIdx %{public}d is out of range, itemInfos_.size() = %{public}zu",
            jumpIdx, info_->itemInfos_.size());
        return;
    }
    // solve offset
    const auto& item = info_->itemInfos_[jumpIdx];
    if (info_->align_ == ScrollAlign::AUTO) {
        info_->align_ = TransformAutoScroll(item);
    }
    info_->currentOffset_ = SolveJumpOffset(item) + postJumpOffset_.value_or(0.0f);

    Fill(jumpIdx);
    info_->Sync(mainSize_, false, false);

    // only if range [startIndex, jumpIdx) isn't measured (used user-defined size)
    if (!sections_) {
        return;
    }
    for (int32_t i = info_->startIndex_; i < jumpIdx; ++i) {
        auto seg = info_->GetSegment(i);
        MeasureItem(i, { info_->itemInfos_[i].crossIdx, info_->itemInfos_[i].mainOffset },
            WaterFlowLayoutUtils::GetUserDefHeight(sections_, seg, i), false);
    }
}

ScrollAlign WaterFlowSegmentedLayout::TransformAutoScroll(const WaterFlowLayoutInfo::ItemInfo& item) const
{
    const bool isAbove = Negative(info_->currentOffset_ + item.mainOffset);
    const bool isBelow = GreatNotEqual(info_->currentOffset_ + item.mainOffset + item.mainSize, mainSize_);
    if (isAbove && isBelow) {
        // possible when the item is larger than viewport
        return ScrollAlign::NONE;
    }
    if (isAbove) {
        return ScrollAlign::START;
    }
    if (isBelow) {
        return ScrollAlign::END;
    }
    return ScrollAlign::NONE;
}

float WaterFlowSegmentedLayout::SolveJumpOffset(const WaterFlowLayoutInfo::ItemInfo& item) const
{
    float offset = info_->currentOffset_;
    switch (info_->align_) {
        case ScrollAlign::START:
            offset = -item.mainOffset;
            break;

        case ScrollAlign::CENTER:
            offset = -(item.mainOffset + item.mainSize / 2.0f) + mainSize_ / 2.0f;
            break;

        case ScrollAlign::END:
            offset = -(item.mainOffset + item.mainSize) + mainSize_;
            break;
        default:
            break;
    }
    offset = std::min(0.0f, offset);
    return offset;
}

void WaterFlowSegmentedLayout::MeasureToTarget(int32_t targetIdx, std::optional<int64_t> cacheDeadline, bool force)
{
    targetIdx = std::min(targetIdx, GetItemCount(info_) - 1);
    for (int32_t i = static_cast<int32_t>(info_->itemInfos_.size()); i <= targetIdx; ++i) {
        int32_t seg = info_->GetSegment(i);
        auto position = WaterFlowLayoutUtils::GetItemPosition(info_, i, mainGaps_[seg]);
        float itemHeight = WaterFlowLayoutUtils::GetUserDefHeight(sections_, seg, i);
        if (force || Negative(itemHeight)) {
            auto item =
                MeasureItem(i, { position.crossIndex, position.startMainPos }, itemHeight, cacheDeadline.has_value());
            if (item) {
                itemHeight = GetMeasuredHeight(item, axis_);
            }
        }
        info_->RecordItem(i, position, itemHeight);
        if (cacheDeadline && GetSysTimestamp() > *cacheDeadline) {
            break;
        }
    }
}

void WaterFlowSegmentedLayout::Fill(int32_t startIdx)
{
    const float expandMainSize = mainSize_ + info_->expandHeight_;
    const int32_t itemCount = GetItemCount(info_);
    for (int32_t i = startIdx; i < itemCount; ++i) {
        auto position = WaterFlowLayoutUtils::GetItemPosition(info_, i, mainGaps_[info_->GetSegment(i)]);
        if (GreatOrEqual(position.startMainPos + info_->currentOffset_, expandMainSize)) {
            break;
        }
        float itemHeight = WaterFlowLayoutUtils::GetUserDefHeight(sections_, info_->GetSegment(i), i);
        auto item = MeasureItem(i, { position.crossIndex, position.startMainPos }, itemHeight, false);
        if (!item) {
            continue;
        }
        if (info_->itemInfos_.size() == static_cast<size_t>(i)) {
            info_->RecordItem(i, position, GetMeasuredHeight(item, axis_));
        }
        if (info_->itemInfos_.size() < static_cast<size_t>(i)) {
            TAG_LOGW(AceLogTag::ACE_WATERFLOW, "Fill index %{public}d is out of range, itemInfos_.size() = %{public}zu",
                i, info_->itemInfos_.size());
            break;
        }
        if (!NearEqual(GetMeasuredHeight(item, axis_), info_->itemInfos_[i].mainSize)) {
            // refill from [i] if height doesn't match record
            info_->ClearCacheAfterIndex(i - 1);
            Fill(i);
            break;
        }
    }
}

RefPtr<LayoutWrapper> WaterFlowSegmentedLayout::MeasureItem(
    int32_t idx, std::pair<int32_t, float> position, float userDefMainSize, bool isCache) const
{
    auto item = wrapper_->GetOrCreateChildByIndex(idx, !isCache, isCache);
    CHECK_NULL_RETURN(item, nullptr);
    // override user-defined main size
    if (NonNegative(userDefMainSize)) {
        WaterFlowLayoutUtils::UpdateItemIdealSize(item, axis_, userDefMainSize);
    }
    ViewPosReference ref {
        .viewPosStart = 0,
        .viewPosEnd = mainSize_ + info_->expandHeight_,
        .referencePos = position.second + info_->currentOffset_,
        .referenceEdge = ReferenceEdge::START,
        .axis = Axis::VERTICAL,
    };
    item->Measure(WaterFlowLayoutUtils::CreateChildConstraint(
        { itemsCrossSize_[info_->GetSegment(idx)][position.first], mainSize_, axis_, NonNegative(userDefMainSize) },
        ref, props_, item));
    if (isCache) {
        item->Layout();
        item->SetActive(false);
    }
    return item;
}

void WaterFlowSegmentedLayout::PostMeasureSelf(SizeF size)
{
    mainSize_ = info_->maxHeight_;
    size.SetMainSize(mainSize_, axis_);
    AddPaddingToSize(props_->CreatePaddingAndBorder(), size);
    wrapper_->GetGeometryNode()->SetFrameSize(size);
}

void WaterFlowSegmentedLayout::LayoutItem(int32_t idx, float crossPos, const OffsetF& padding, bool isReverse)
{
    const bool isCache = IsCache(info_, idx);
    const auto& item = info_->itemInfos_[idx];
    auto mainOffset = item.mainOffset + info_->currentOffset_;
    if (isReverse) {
        mainOffset = mainSize_ - item.mainSize - mainOffset;
    }

    OffsetF offset = (axis_ == Axis::VERTICAL) ? OffsetF(crossPos, mainOffset) : OffsetF(mainOffset, crossPos);
    auto wrapper = wrapper_->GetChildByIndex(idx, isCache);
    CHECK_NULL_VOID(wrapper);
    wrapper->GetGeometryNode()->SetMarginFrameOffset(offset + padding);
    if (CheckNeedLayout(wrapper, isCache)) {
        wrapper->Layout();
    } else {
        wrapper->GetHostNode()->ForceSyncGeometryNode();
    }

    // recode restore info
    if (idx == info_->startIndex_) {
        info_->storedOffset_ = mainOffset;
    }
}

bool WaterFlowSegmentedLayout::PreloadItem(LayoutWrapper* host, int32_t itemIdx, int64_t deadline)
{
    InitEnv(host);
    if (itemIdx < 0 || itemIdx >= GetItemCount(info_)) {
        return false;
    }
    if (itemIdx < static_cast<int32_t>(info_->itemInfos_.size())) {
        return host->GetOrCreateChildByIndex(itemIdx, false, true);
    }
    MeasureToTarget(itemIdx, deadline, true);
    return true;
}

void WaterFlowSegmentedLayout::SyncPreloadItem(LayoutWrapper* host, int32_t itemIdx)
{
    if (itemIdx < 0 || itemIdx >= GetItemCount(info_)) {
        return;
    }
    if (itemIdx >= static_cast<int32_t>(info_->itemInfos_.size())) {
        MeasureToTarget(itemIdx, std::nullopt, true);
    } else {
        int32_t seg = info_->GetSegment(itemIdx);
        MeasureItem(itemIdx, { info_->itemInfos_[itemIdx].crossIdx, info_->itemInfos_[itemIdx].mainOffset },
            WaterFlowLayoutUtils::GetUserDefHeight(sections_, seg, itemIdx), false);
    }
}

void WaterFlowSegmentedLayout::MeasureLazyChild(int32_t startIdx, int32_t endIdx) const
{
    const int32_t itemCount = GetItemCount(info_);
    const int32_t end = std::min(endIdx, itemCount - 1);
    for (int32_t idx = std::max(0, startIdx); idx <= end; idx++) {
        auto item = wrapper_->GetChildByIndex(idx);
        CHECK_NULL_CONTINUE(item);
        auto itemLayoutProperty = item->GetLayoutProperty();
        CHECK_NULL_CONTINUE(itemLayoutProperty);
        if (itemLayoutProperty->GetNeedLazyLayout()) {
            int32_t seg = info_->GetSegment(idx);
            MeasureItem(idx, { info_->itemInfos_[idx].crossIdx, info_->itemInfos_[idx].mainOffset },
                WaterFlowLayoutUtils::GetUserDefHeight(sections_, seg, idx), false);
        }
    }
}
} // namespace Keels::Ace::NG
