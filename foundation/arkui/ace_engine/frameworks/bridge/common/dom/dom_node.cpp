/*
 * Copyright (c) 2021-2022 Huawei Device Co., Ltd.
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

#include "frameworks/bridge/common/dom/dom_node.h"

#include <sstream>
#include <unordered_set>

#include "base/json/json_util.h"
#include "base/log/ace_trace.h"
#include "base/utils/string_utils.h"
#include "core/animation/animatable_data.h"
#include "core/common/ace_application_info.h"
#include "core/common/frontend.h"
#include "core/components/declaration/common/declaration_creator_manager.h"
#include "core/components/scroll/scroll_bar_theme.h"
#include "core/components/scroll/scroll_fade_effect.h"
#include "core/components/scroll/scroll_spring_effect.h"
#include "frameworks/bridge/common/dom/dom_document.h"
#include "frameworks/bridge/common/utils/utils.h"

namespace Keels::Ace::Framework {
namespace {

constexpr uint32_t TRANSFORM_SINGLE = 1;
constexpr uint32_t TRANSFORM_DUAL = 2;
constexpr uint32_t TRANSFORM_SIX = 6;
constexpr uint32_t TRANSFORM_SIXTEEN = 16;
constexpr uint32_t COMMON_METHOD_FOCUS_ARGS_SIZE = 1;
constexpr uint32_t THREE_VALUES = 3;
constexpr uint32_t FOUR_VALUES = 4;
constexpr int32_t MS_TO_S = 1000;
const char COMMON_METHOD_FOCUS[] = "focus";

// focusable support list, this list should be updated after the other nodes(checkbox/radio/switch/
// grid/dialog/button/input) implemented in frontend.
std::unordered_set<std::string> g_focusableNode;

// unsupported focusable list.
const std::unordered_set<std::string> UNFOCUSABLED_NODE = {
    DOM_NODE_TAG_SPAN,
};

static const std::unordered_set<std::string> TRANSITION_PROPERTIES = { DOM_WIDTH, DOM_HEIGHT, DOM_PADDING_TOP,
    DOM_PADDING_RIGHT, DOM_PADDING_BOTTOM, DOM_PADDING_LEFT, DOM_MARGIN_TOP, DOM_MARGIN_RIGHT, DOM_MARGIN_BOTTOM,
    DOM_MARGIN_LEFT, DOM_BACKGROUND_COLOR, DOM_OPACITY, DOM_BORDER_LEFT_WIDTH, DOM_BORDER_TOP_WIDTH,
    DOM_BORDER_RIGHT_WIDTH, DOM_BORDER_BOTTOM_WIDTH, DOM_BORDER_LEFT_COLOR, DOM_BORDER_TOP_COLOR,
    DOM_BORDER_RIGHT_COLOR, DOM_BORDER_BOTTOM_COLOR };

// default flex value
constexpr double DEFAULT_FLEX_GROW = 0.0;
constexpr double DEFAULT_FLEX_SHRINK = 1.0;
constexpr double DEFAULT_FLEX_BASIS = -1.0;
constexpr int32_t TRANSITION_NAME_LENGTH = 4;

// prefix id of TweenComponent, for differentiation from id of ComposedComponent
constexpr char COMPONENT_PREFIX[] = "FrontendTween";
constexpr char TRANSITION_COMPONENT_PREFIX[] = "FrontendTransition";

} // namespace

DOMNode::DOMNode(NodeId nodeId, const std::string& nodeName) : nodeId_(nodeId), tag_(nodeName)
{
    rootComponent_ = AceType::MakeRefPtr<ComposedComponent>(std::to_string(nodeId), nodeName);
    boxComponent_ = AceType::MakeRefPtr<BoxComponent>();
    boxComponent_->SetEnableDebugBoundary(true);
    CreateDeclaration(nodeName);
}

DOMNode::~DOMNode()
{
    if (declaration_) {
        auto& focusEvent = static_cast<CommonFocusEvent&>(declaration_->GetEvent(EventTag::COMMON_FOCUS_EVENT));
        if (focusEvent.IsValid()) {
            if (!focusEvent.focus.eventMarker.IsEmpty()) {
                BackEndEventManager<void()>::GetInstance().RemoveBackEndEvent(focusEvent.focus.eventMarker);
            }
            if (!focusEvent.blur.eventMarker.IsEmpty()) {
                BackEndEventManager<void()>::GetInstance().RemoveBackEndEvent(focusEvent.blur.eventMarker);
            }
        }
        auto& mouseEvent = static_cast<CommonMouseEvent&>(declaration_->GetEvent(EventTag::COMMON_MOUSE_EVENT));
        if (mouseEvent.IsValid()) {
            if (!mouseEvent.mouseHover.eventMarker.IsEmpty()) {
                BackEndEventManager<void()>::GetInstance().RemoveBackEndEvent(mouseEvent.mouseHover.eventMarker);
            }
            if (!mouseEvent.mouseHoverExit.eventMarker.IsEmpty()) {
                BackEndEventManager<void()>::GetInstance().RemoveBackEndEvent(mouseEvent.mouseHoverExit.eventMarker);
            }
        }

        for (uint32_t eventAction = 0; eventAction < EventAction::SIZE; eventAction++) {
            for (uint32_t eventStage = 0; eventStage < EventStage::SIZE; eventStage++) {
                for (uint32_t touchEventType = 0; touchEventType < EventType::SIZE; touchEventType++) {
                    const auto& eventMarker = GetTouchId(eventAction, eventStage, touchEventType);
                    if (!eventMarker.IsEmpty()) {
                        BackEndEventManager<void()>::GetInstance().RemoveBackEndEvent(eventMarker);
                    }
                }
            }
        }
    }
}

void DOMNode::Mount(int32_t slot)
{
    auto parentNode = parentNode_.Upgrade();
    if (!parentNode) {
        return;
    }
    // flex-item could be used in div, list-item, tabs
    static const std::unordered_set<std::string> flexItemParents = {
        DOM_NODE_TAG_DIV,
        DOM_NODE_TAG_GRID_COLUMN,
        DOM_NODE_TAG_LIST_ITEM,
        DOM_NODE_TAG_LIST_ITEM_GROUP,
        DOM_NODE_TAG_TABS,
        DOM_NODE_TAG_REFRESH,
        DOM_NODE_TAG_STEPPER_ITEM,
    };
    if (flexItemParents.count(parentTag_) > 0) {
        flexItemComponent_ =
            AceType::MakeRefPtr<FlexItemComponent>(DEFAULT_FLEX_GROW, DEFAULT_FLEX_SHRINK, DEFAULT_FLEX_BASIS);
        if (boxComponent_) {
            // span has no box component.
            boxComponent_->SetDeliverMinToChild(false);
        }
    }
    GenerateComponentNode();
    if (parentNode->IsRootNode()) {
        // When parent is root node, parent contains scroll component,
        // box could handle percent with viewport size.
        if (boxComponent_) {
            // span has no box component.
            boxComponent_->SetPercentFlag(PERCENT_FLAG_USE_VIEW_PORT);
        }
    }
    parentNode->AddNode(AceType::Claim(this), slot);
    OnMounted(parentNode);
}

void DOMNode::AddEvent(int32_t pageId, const std::vector<std::string>& events)
{
    std::vector<std::string> tempEvents;
    for (const auto& event : events) {
        if (!AddSpecializedEvent(pageId, event)) {
            tempEvents.emplace_back(event);
        }
        if (event == "dragstart") {
            auto onDragStartId = [](const RefPtr<DragEvent>& info, const std::string& extraParams) -> DragItemInfo {
                DragItemInfo itemInfo;
                itemInfo.pixelMap = DOMDocument::pixelMap_;
                return itemInfo;
            };
            boxComponent_->SetOnDragStartId(onDragStartId);
        }
    }
    if (declaration_) {
        declaration_->AddEvent(pageId, GetNodeIdForEvent(), tempEvents);
    }
}

void DOMNode::SetAttr(const std::vector<std::pair<std::string, std::string>>& attrs)
{
    attributesCache_ = attrs;
    SetAttrInternal(attrs);
}

void DOMNode::SetAttrInternal(const std::vector<std::pair<std::string, std::string>>& attrs)
{
    std::vector<std::pair<std::string, std::string>> tempAttrs;
    for (const auto& attr : attrs) {
        if (SetSpecializedAttr(attr)) {
            continue;
        } else {
            tempAttrs.emplace_back(attr);
        }
    }
    if (declaration_) {
        IsSubscriptEnable();
        declaration_->SetAttr(tempAttrs);
    }
}

void DOMNode::CallMethod(const std::string& method, const std::string& args)
{
    if (method == COMMON_METHOD_FOCUS) {
        if (!focusableEventComponent_) {
            return;
        }

        bool shouldFocus = true;
        std::unique_ptr<JsonValue> argsValue = JsonUtil::ParseJsonString(args);
        if (argsValue && argsValue->IsArray() && argsValue->GetArraySize() == COMMON_METHOD_FOCUS_ARGS_SIZE) {
            std::unique_ptr<JsonValue> focusValue = argsValue->GetArrayItem(0)->GetValue(COMMON_METHOD_FOCUS);
            if (focusValue && focusValue->IsBool()) {
                shouldFocus = focusValue->GetBool();
            }
        }
        OnRequestFocus(shouldFocus);
    } else if (method == DOM_LIST_METHOD_SCROLL_BY) {
        std::unique_ptr<JsonValue> argsValue = JsonUtil::ParseJsonString(args);
        if (!argsValue || !argsValue->IsArray() || argsValue->GetArraySize() != 1) {
            LOGW("Dom Node parse args error");
            return;
        }
        std::unique_ptr<JsonValue> scrollByPara = argsValue->GetArrayItem(0);
        double x = scrollByPara->GetDouble("dx", 0.0);
        double y = scrollByPara->GetDouble("dy", 0.0);
        bool isSmooth = scrollByPara->GetBool("smooth", true);
        OnScrollBy(x, y, isSmooth);
    } else {
        CallSpecializedMethod(method, args);
    }
}

void DOMNode::OnRequestFocus(bool shouldFocus)
{
    auto controller = focusableEventComponent_->GetFocusableController();
    if (!controller) {
        return;
    }
    controller->RequestFocus(shouldFocus);
}

void DOMNode::OnScrollBy(double dx, double dy, bool isSmooth)
{
    auto scrollComponent = GetScrollComponent();
    if (!scrollComponent) {
        return;
    }
    auto positionController = scrollComponent->GetScrollPositionController();
    if (!positionController) {
        return;
    }
    positionController->ScrollBy(dx, dy, isSmooth);
}

void DOMNode::SetShowAttr(const std::string& showValue)
{
    if (!declaration_) {
        return;
    }

    auto& renderAttr = declaration_->MaybeResetAttribute<CommonRenderAttribute>(AttributeTag::COMMON_RENDER_ATTR);
    if (renderAttr.IsValid()) {
        renderAttr.show = showValue;
    }
    if (showValue == "false") {
        SetDisplay(DisplayType::NONE);
    } else {
        SetDisplay(DisplayType::NO_SETTING);
    }
}

bool DOMNode::ParseTransitionPropertyStyle(const std::string& transitionProperty)
{
    if (TRANSITION_PROPERTIES.find(transitionProperty) == TRANSITION_PROPERTIES.end()) {
        return false;
    }
    transitionPropertyName_ = transitionProperty;
    CreatePropertyAnimation(transitionPropertyName_);
    return true;
}

bool DOMNode::ParseTransitionNameStyle(const std::string& transitionName)
{
    std::vector<std::string> transitions;
    StringUtils::StringSplitter(transitionName, ' ', transitions);
    if (transitions.size() != TRANSITION_NAME_LENGTH) {
        return false;
    }
    transitionPropertyName_ = transitions[0];
    transitionDuration_ = StringUtils::StringToDouble(transitions[1]) * MS_TO_S;
    transitionTimeFunction_ = transitions[2];
    transitionDelay_ = StringUtils::StringToDouble(transitions[3]) * MS_TO_S;

    CreatePropertyAnimation(transitionPropertyName_);
    return true;
}

void DOMNode::CreatePropertyAnimation(const std::string& property)
{
    propertyWidthAnimation_ = AceType::MakeRefPtr<KeyframeAnimation<float>>();
    propertyHeightAnimation_ = AceType::MakeRefPtr<KeyframeAnimation<float>>();
    propertyColorAnimation_ = AceType::MakeRefPtr<KeyframeAnimation<Color>>();
    static const std::unordered_map<std::string, void (*)(DOMNode&)> propertyAnimationMap = {
        { DOM_WIDTH,
            [](DOMNode& node) {
                float widthBegin = 0.0f;
                float widthEnd = node.GetWidth().Value();
                node.propertyWidthAnimation_ = node.SetPropertyFloatAnimationKeyframe(widthBegin, widthEnd);
            } },
        { DOM_HEIGHT,
            [](DOMNode& node) {
                float heightBegin = 0.0f;
                float heightEnd = node.GetHeight().Value();
                node.propertyHeightAnimation_ = node.SetPropertyFloatAnimationKeyframe(heightBegin, heightEnd);
            } },
        { DOM_TRANSITION_BACKGROUND_COLOR,
            [](DOMNode& node) {
                Color backgroundColorBegin = Color::TRANSPARENT;
                Color backgroundColorEnd = node.GetBackGroundColor();
                node.propertyColorAnimation_ =
                    node.SetPropertyColorAnimationKeyframe(backgroundColorBegin, backgroundColorEnd);
            } },
    };

    auto animationIter = propertyAnimationMap.find(property);
    if (animationIter != propertyAnimationMap.end()) {
        animationIter->second(*this);
    }
    if (property == "all") {
        for (auto propertyAnimation : propertyAnimationMap) {
            propertyAnimation.second(*this);
        }
    }
}

RefPtr<KeyframeAnimation<float>> DOMNode::SetPropertyFloatAnimationKeyframe(float begin, float end)
{
    auto propertyDimensionAnimation = AceType::MakeRefPtr<KeyframeAnimation<float>>();
    auto keyframeBegin = AceType::MakeRefPtr<Keyframe<float>>(0.0f, begin);
    auto keyframeEnd = AceType::MakeRefPtr<Keyframe<float>>(1.0f, end);
    propertyDimensionAnimation->AddKeyframe(keyframeBegin);
    propertyDimensionAnimation->AddKeyframe(keyframeEnd);
    return propertyDimensionAnimation;
}

RefPtr<KeyframeAnimation<Color>> DOMNode::SetPropertyColorAnimationKeyframe(const Color& begin, const Color& end)
{
    auto propertyColorAnimation = AceType::MakeRefPtr<KeyframeAnimation<Color>>();
    auto keyframeBegin = AceType::MakeRefPtr<Keyframe<Color>>(0.0f, begin);
    auto keyframeEnd = AceType::MakeRefPtr<Keyframe<Color>>(1.0f, end);
    propertyColorAnimation->AddKeyframe(keyframeBegin);
    propertyColorAnimation->AddKeyframe(keyframeEnd);
    return propertyColorAnimation;
}

void DOMNode::TransitionOptionSetKeyframes(TweenOption& transitionOption)
{
    transitionOption.SetDuration(transitionDuration_);
    transitionOption.SetFillMode(FillMode::FORWARDS);
    transitionOption.SetCurve(CreateCurve(transitionTimeFunction_));
    transitionOption.SetDelay(transitionDelay_);
    if (propertyWidthAnimation_ && !propertyWidthAnimation_->GetKeyframes().empty()) {
        transitionOption.SetPropertyAnimationFloat(PropertyAnimatableType::PROPERTY_WIDTH, propertyWidthAnimation_);
    }
    if (propertyHeightAnimation_ && !propertyHeightAnimation_->GetKeyframes().empty()) {
        transitionOption.SetPropertyAnimationFloat(PropertyAnimatableType::PROPERTY_HEIGHT, propertyHeightAnimation_);
    }
    if (propertyColorAnimation_ && !propertyColorAnimation_->GetKeyframes().empty()) {
        transitionOption.SetColorAnimation(propertyColorAnimation_);
    }
}

void DOMNode::SetStyle(const std::vector<std::pair<std::string, std::string>>& styles)
{
    std::vector<std::pair<std::string, std::string>> tempStyles;
    for (const auto& style : styles) {
        if ((style.first == DOM_TRANSITION_NAME) || (style.first == DOM_TRANSITION_PROPERTY_DURATION)) {
            transitionStyleUpdated_ = true;
        }
        if (style.first == DOM_BACKGROUND_COLOR) {
            isTransitionColor_ = true;
        }
        CachePseudoClassStyle(style);
        if (style.first.find(DOM_PSEUDO_CLASS_SYMBOL) == std::string::npos) {
            if (!SetCurrentStyle(style)) {
                tempStyles.emplace_back(style);
            }
        } else {
            tempStyles.emplace_back(style);
        }
    }
    if (declaration_) {
        declaration_->SetStyle(tempStyles);
    }
    OnSetStyleFinished();
}

bool DOMNode::SetCurrentStyle(const std::pair<std::string, std::string>& style)
{
    if (SetSpecializedStyle(style)) {
        // If the subclass consumes this property, it will no longer look in the general property.
        return true;
    }
    // Operator map for styles
    static const std::unordered_map<std::string, void (*)(const std::string&, DOMNode&)> styleOperators = {
        // Set width and height
        { DOM_TRANSFORM, &DOMNode::SetTransform },
        { DOM_TRANSITION_PROPERTY,
            [](const std::string& val, DOMNode& node) { node.ParseTransitionPropertyStyle(val); } },
        { DOM_TRANSITION_PROPERTY_DURATION,
            [](const std::string& val, DOMNode& node) {
                node.transitionDuration_ = StringUtils::StringToInt(val) * MS_TO_S;
            } },
        { DOM_TRANSITION_PROPERTY_TIMING_FUNCTION,
            [](const std::string& val, DOMNode& node) { node.transitionTimeFunction_ = val; } },
        { DOM_TRANSITION_PROPERTY_DELAY,
            [](const std::string& val, DOMNode& node) {
                node.transitionDelay_ = StringUtils::StringToInt(val) * MS_TO_S;
            } },
    };
    auto operatorIter = styleOperators.find(style.first);
    if (operatorIter != styleOperators.end()) {
        operatorIter->second(style.second, *this);
        return true;
    }
    return false;
}

void DOMNode::OnActive(bool isActive)
{
    isActive_ = isActive;
    UpdatePseudoStyle(true);
}

void DOMNode::OnFocus(bool isFocus)
{
    isFocus_ = isFocus;
    UpdatePseudoStyle(true);
}

void DOMNode::OnChecked(bool isChecked)
{
    if (declaration_) {
        declaration_->SetIsChecked(isChecked);
    }
    UpdatePseudoStyle(true);
}

void DOMNode::OnHover(bool isHover)
{
    if (declaration_) {
        declaration_->SetIsHover(isHover);
    }
    UpdatePseudoStyle(true);
}

void DOMNode::MarkNeedUpdate()
{
    auto pipelineContext = pipelineContext_.Upgrade();
    if (!pipelineContext) {
        return;
    }
    rootComponent_->MarkNeedUpdate();
    rootComponent_->SetUpdateType(UpdateType::ALL);
    pipelineContext->ScheduleUpdate(rootComponent_);
}

void DOMNode::SetOnFocusClick(const EventMarker& eventMarker)
{
    if (!focusableEventComponent_) {
        return;
    }
    focusableEventComponent_->SetOnClickId(eventMarker);
}

bool DOMNode::IsNodeDisabled() const
{
    return declaration_ ? declaration_->IsDisabled() : false;
}

void DOMNode::ResetDefaultStyles()
{
    if (declaration_) {
        declaration_->ResetDefaultStyles();
    }

    displayComponent_.Reset();
    if (transformComponent_) {
        transformComponent_->ResetTransform();
    }
}

void DOMNode::UpdatePseudoStyleByStatus(int32_t status, bool isBackendChange)
{
    std::unordered_map<std::string, std::string> matchedStyleMap;
    do {
        if (pseudoClassStyleMap_.empty()) {
            break;
        }
        // first:use status as the key, search the complete matched;
        // second:if first do not matched any, calculate the max value of key & status, select the max value one.
        auto matchedStyle = pseudoClassStyleMap_.find(status);
        if (matchedStyle != pseudoClassStyleMap_.end()) {
            matchedStyleMap = matchedStyle->second;
        } else {
            uint32_t maxAndResult = 0;
            uint32_t maxValueKey = pseudoClassStyleMap_.begin()->first;
            // status & map key, select the max result one
            for (const auto& pseudoClass : pseudoClassStyleMap_) {
                uint32_t key = pseudoClass.first;
                uint32_t andResult = key & static_cast<uint32_t>(status);
                if (andResult > maxAndResult) {
                    maxAndResult = andResult;
                    maxValueKey = key;
                }
            }
            // if matched style except none pseudo style
            auto iter = pseudoClassStyleMap_.find(maxValueKey);
            if (maxAndResult > 0 && iter != pseudoClassStyleMap_.end()) {
                matchedStyleMap = iter->second;
            }
        }
    } while (0);

    ResetDefaultStyles();
    ResetInitializedStyle();

    // if not none pseudo style, need set none pseudo style first.
    auto nonePseudoStylesIter = pseudoClassStyleMap_.find(STATE_NORMAL);
    if (status != STATE_NORMAL && nonePseudoStylesIter != pseudoClassStyleMap_.end()) {
        for (const auto& noneTypeStyle : nonePseudoStylesIter->second) {
            if (!SetCurrentStyle(noneTypeStyle)) {
                declaration_->SetCurrentStyle(noneTypeStyle);
            }
        }
    }
    for (const auto& style : matchedStyleMap) {
        if (!SetCurrentStyle(style)) {
            declaration_->SetCurrentStyle(style);
        }
    }

    // do not move this for block into the up one
    for (const auto& style : matchedStyleMap) {
        if (style.first == DOM_TRANSITION_NAME) {
            if (isTransitionNameUpdateFirst_) {
                isTransitionNameUpdateFirst_ = false;
            } else {
                ParseTransitionNameStyle(style.second);
                propTransitionOption_ = TweenOption();
                TransitionOptionSetKeyframes(propTransitionOption_);
                transitionStyleUpdated_ = true;
            }
        }
        if (style.first == DOM_TRANSITION_PROPERTY_DURATION) {
            if (isTransitionDurationUpdateFirst_) {
                isTransitionDurationUpdateFirst_ = false;
            } else {
                CreatePropertyAnimation(transitionPropertyName_);
                propTransitionOption_ = TweenOption();
                TransitionOptionSetKeyframes(propTransitionOption_);
                transitionStyleUpdated_ = true;
            }
        }
    }
    if (isBackendChange) {
        auto pipelineContext = pipelineContext_.Upgrade();
        if (!pipelineContext) {
            return;
        }
        if (GetTag() != DOM_NODE_TAG_SPAN) {
            UpdateUiComponents();
        }
        UpdateSpecializedComponentWithDeclaration();
        PrepareSpecializedComponent();
        CompositeComponents();
        rootComponent_->MarkNeedUpdate();
        rootComponent_->SetUpdateType(UpdateType::STYLE);
        pipelineContext->ScheduleUpdate(rootComponent_);
    }
}

uint32_t DOMNode::CalculatePseudoStatus() const
{
    uint32_t status = STATE_NORMAL;
    if (!declaration_) {
        return STATE_NORMAL;
    }
    if (isActive_) {
        status |= STATE_ACTIVE;
    }
    if (declaration_->IsDisabled()) {
        status |= STATE_DISABLED;
    }
    if (isFocus_) {
        status |= STATE_FOCUS;
    }
    if (declaration_->IsChecked()) {
        status |= STATE_CHECKED;
    }
    if (declaration_->IsWaiting()) {
        status |= STATE_WAITING;
    }
    if (declaration_->IsHover()) {
        status |= STATE_HOVERED;
    }
    return status;
}

void DOMNode::UpdateStyleWithChildren()
{
    auto status = CalculatePseudoStatus();
    UpdatePseudoStyleByStatus(status, true);
    SetAttrInternal(attributesCache_);

    for (const auto& child : children_) {
        if (child) {
            child->UpdateStyleWithChildren();
        }
    }
}

void DOMNode::UpdatePseudoStyle(bool isBackendChange)
{
    if (!HasPseudo()) {
        return;
    }
    auto status = CalculatePseudoStatus();
    if (!isBackendChange) {
        UpdatePseudoStyleByStatus(status, false);
        return;
    }
    // Triggered by backend, elements may processing build or layout now. So post a new task to UI thread.
    auto context = GetPipelineContext().Upgrade();
    if (!context || !context->GetTaskExecutor()) {
        return;
    }
    context->GetTaskExecutor()->PostTask(
        [weak = AceType::WeakClaim(this), status = status]() {
            auto node = weak.Upgrade();
            if (!node) {
                return;
            }
            node->UpdatePseudoStyleByStatus(status, true);
        },
        TaskExecutor::TaskType::UI, "ArkUIWebDomUpdatePseudoStyle");
}

void DOMNode::CachePseudoClassStyle(const std::pair<std::string, std::string>& pseudoClassStyle)
{
    uint32_t pseudoClassType = STATE_NORMAL;
    const auto& styleKey = pseudoClassStyle.first;

    if (styleKey.find(DOM_ACTIVE_PSEUDO_CLASS) != std::string::npos) {
        pseudoClassType |= STATE_ACTIVE;
    }

    if (styleKey.find(DOM_DISABLED_PSEUDO_CLASS) != std::string::npos) {
        pseudoClassType |= STATE_DISABLED;
    }

    if (styleKey.find(DOM_FOCUS_PSEUDO_CLASS) != std::string::npos) {
        pseudoClassType |= STATE_FOCUS;
    }

    if (styleKey.find(DOM_CHECKED_PSEUDO_CLASS) != std::string::npos) {
        pseudoClassType |= STATE_CHECKED;
    }

    if (styleKey.find(DOM_WAITING_PSEUDO_CLASS) != std::string::npos) {
        pseudoClassType |= STATE_WAITING;
    }

    if (styleKey.find(DOM_HOVER_PSEUDO_CLASS) != std::string::npos) {
        pseudoClassType |= STATE_HOVERED;
    }

    cachedPseudoType_ |= pseudoClassType;

    auto pseudoSymbolLocation = styleKey.find(DOM_PSEUDO_CLASS_SYMBOL);
    auto dealedStyleKey =
        ((pseudoSymbolLocation != std::string::npos) ? styleKey.substr(0, pseudoSymbolLocation) : styleKey);
    auto styleMapIter = pseudoClassStyleMap_.find(pseudoClassType);
    if (styleMapIter != pseudoClassStyleMap_.end()) {
        auto result = styleMapIter->second.try_emplace(dealedStyleKey, pseudoClassStyle.second);
        if (!result.second) {
            result.first->second = pseudoClassStyle.second;
        }
        return;
    }
    std::unordered_map<std::string, std::string> newPseudoMap;
    newPseudoMap.emplace(dealedStyleKey, pseudoClassStyle.second);
    pseudoClassStyleMap_.emplace(pseudoClassType, newPseudoMap);
}

void DOMNode::GenerateComponentNode()
{
    UpdatePseudoStyle(false);
    if (GetTag() != DOM_NODE_TAG_SPAN) {
        UpdateUiComponents();
        UpdateTouchEventComponent();
        UpdateGestureEventComponent();
        UpdateMouseEventComponent();
        UpdateFocusableEventComponents();
        // Prepare for fixed position
        UpdatePositionComponent();
#ifndef WEARABLE_PRODUCT
        UpdateMultimodalComponent();
        PrepareScrollComponent();
#endif
    }
    UpdateSpecializedComponentWithDeclaration();
    PrepareSpecializedComponent();
    CompositeComponents();
    // Relative and absolute position needs to update the top component props.
    UpdatePositionProps();
    auto rootChild = AceType::DynamicCast<RenderComponent>(rootComponent_->GetChild());
    if (isCustomComponent_) {
        if (rootChild) {
            rootChild->SetIsCustomComponent(isCustomComponent_);
            rootChild->SetOnLayoutReadyMarker(EventMarker(GetNodeIdForEvent(), ""));
        }
    }
    if (rootChild) {
        int32_t zIndex = 0;
        if (declaration_) {
            auto& commonStyle = static_cast<CommonStyle&>(declaration_->GetStyle(StyleTag::COMMON_STYLE));
            if (commonStyle.IsValid()) {
                zIndex = commonStyle.zIndex;
            }
        }
        rootChild->SetZIndex(zIndex);
    }
    rootComponent_->MarkNeedUpdate();
}

void DOMNode::AddNode(const RefPtr<DOMNode>& node, int32_t slot)
{
    if (!node) {
        return;
    }
    auto isExist = std::find_if(children_.begin(), children_.end(),
        [node](const RefPtr<DOMNode>& child) { return child->GetNodeId() == node->GetNodeId(); });
    if (isExist != children_.end()) {
        LOGW("the node[%{public}d] has already in the children", node->GetNodeId());
        return;
    }
    auto pos = children_.begin();
    std::advance(pos, slot);
    children_.insert(pos, node);
    if (node->GetPosition() != PositionType::PTFIXED) {
        if (!node->IsProxy() && GetDisplay() == DisplayType::NONE) {
            node->GenerateComponentNode();
        }
        OnChildNodeAdded(node, slot);
    }
}

void DOMNode::RemoveNode(const RefPtr<DOMNode>& node)
{
    if (!node) {
        return;
    }
    children_.remove_if([node](const RefPtr<DOMNode>& child) { return node->GetNodeId() == child->GetNodeId(); });
    if (node->GetPosition() != PositionType::PTFIXED) {
        OnChildNodeRemoved(node);
    }
}

void DOMNode::SetDisplayStyle()
{
    switch (GetDisplay()) {
        case DisplayType::NONE:
            visible_ = VisibleType::GONE;
            break;
        case DisplayType::GRID:
        case DisplayType::FLEX:
        default:
            VisibilityType visibility = VisibilityType::NO_SETTING;
            if (declaration_) {
                auto& visibilityStyle =
                    static_cast<CommonVisibilityStyle&>(declaration_->GetStyle(StyleTag::COMMON_VISIBILITY_STYLE));
                if (visibilityStyle.IsValid()) {
                    visibility = visibilityStyle.visibility;
                }
            }
            visible_ = (visibility == VisibilityType::HIDDEN) ? VisibleType::INVISIBLE : VisibleType::VISIBLE;
            break;
    }
}

std::string DOMNode::GetTransformType(const std::unique_ptr<JsonValue>& transformJson)
{
    if (transformJson->IsNull()) {
        return "";
    }
    return transformJson->GetKey();
}

std::string DOMNode::GetTransformTypeValue(const std::unique_ptr<JsonValue>& transformJson)
{
    if (transformJson->IsNull()) {
        return "";
    }
    std::string jsonValue = transformJson->GetString();
    if (jsonValue.empty()) {
        double jsonDouble = transformJson->GetDouble();
        return std::to_string(jsonDouble);
    }
    return jsonValue;
}

// Convert transform style to json format, such as rotate(50deg) to {"rotate":"50deg"}
std::string DOMNode::GetTransformJsonValue(const std::string& value)
{
    auto jsonValue = JsonUtil::Create(true);
    std::vector<std::string> subValues;
    StringUtils::StringSplitter(value, ' ', subValues);
    for (const auto& subValue : subValues) {
        auto rightIndex = subValue.find('(');
        auto leftIndex = subValue.find(')');

        if (rightIndex != std::string::npos && leftIndex != std::string::npos && (leftIndex - 1 - rightIndex > 0)) {
            std::string transformType = subValue.substr(0, rightIndex);
            std::string transformValue = subValue.substr(rightIndex + 1, leftIndex - 1 - rightIndex);
            jsonValue->Put(transformType.c_str(), transformValue.c_str());
        } else {
            return value;
        }
    }

    return jsonValue->ToString();
}

void DOMNode::AddKeyframe(double time, double typeValue, RefPtr<KeyframeAnimation<float>>& transformKeyframes)
{
    auto keyframe = AceType::MakeRefPtr<Keyframe<float>>(time, typeValue);
    transformKeyframes->AddKeyframe(keyframe);
}

void DOMNode::AddKeyframe(
    double time, const std::string& typeValue, RefPtr<KeyframeAnimation<float>>& transformKeyframes)
{
    DOMNode::AddKeyframe(time, StringToDouble(typeValue), transformKeyframes);
}

void DOMNode::SetSharedTransitionStyle(
    const std::vector<std::unordered_map<std::string, std::string>>& animationKeyframes)
{
    if (!declaration_) {
        return;
    }
    auto& shareTransitionStyle =
        declaration_->MaybeResetStyle<CommonShareTransitionStyle>(StyleTag::COMMON_SHARE_TRANSITION_STYLE);
    if (!shareTransitionStyle.IsValid()) {
        return;
    }
    if (!ParseAnimationStyle(animationKeyframes)) {
        return;
    }
    shareTransitionStyle.sharedTransitionOption = TweenOption();
    TweenOptionSetKeyframes(shareTransitionStyle.sharedTransitionOption);
}

bool DOMNode::ParseAnimationStyle(const std::vector<std::unordered_map<std::string, std::string>>& animationKeyframes)
{
    if (animationKeyframes.empty()) {
        return false;
    }
    animationUtil_.ParseAnimationStyle(animationKeyframes, declaration_, GetThemeConstants());
    propAnimations_ = animationUtil_.GetPropAnimationMap();
    animationName_ = animationUtil_.GetAnimationName();

    if (propAnimations_.find(AnimatableType::PROPERTY_OPACITY) != propAnimations_.end()) {
        if (declaration_) {
            declaration_->SetHasDisplayStyle(true);
        }
    }
    return true;
}

void DOMNode::SetAnimationStyle(const std::vector<std::unordered_map<std::string, std::string>>& animationKeyframes)
{
    if (!declaration_ || !ParseAnimationStyle(animationKeyframes)) {
        return;
    }
    if (isTransition_) {
        auto& pageTransitionStyle =
            declaration_->MaybeResetStyle<CommonPageTransitionStyle>(StyleTag::COMMON_PAGE_TRANSITION_STYLE);
        if (pageTransitionStyle.IsValid()) {
            if (isEnter_) {
                TweenOptionSetKeyframes(pageTransitionStyle.transitionEnterOption);
            } else {
                TweenOptionSetKeyframes(pageTransitionStyle.transitionExitOption);
            }
        }
    } else {
        auto& animationStyle = declaration_->MaybeResetStyle<CommonAnimationStyle>(StyleTag::COMMON_ANIMATION_STYLE);
        if (animationStyle.IsValid()) {
            animationStyle.tweenOption = TweenOption();
            TweenOptionSetKeyframes(animationStyle.tweenOption);
            animationStyleUpdated_ = true;
        }
    }
}

void DOMNode::UpdatePropAnimations(const PropAnimationMap& animations)
{
    if (boxComponent_ != nullptr) {
        boxComponent_->ClearAnimatables();
    }
    if (displayComponent_ != nullptr) {
        displayComponent_->ClearAnimatables();
    }
    for (const auto& [type, animation] : animations) {
        switch (type) {
            case AnimatableType::PROPERTY_WIDTH:
            case AnimatableType::PROPERTY_HEIGHT:
            case AnimatableType::PROPERTY_BG_COLOR:
            case AnimatableType::PROPERTY_MARGIN_LEFT:
            case AnimatableType::PROPERTY_MARGIN_TOP:
            case AnimatableType::PROPERTY_MARGIN_RIGHT:
            case AnimatableType::PROPERTY_MARGIN_BOTTOM:
            case AnimatableType::PROPERTY_PADDING_LEFT:
            case AnimatableType::PROPERTY_PADDING_TOP:
            case AnimatableType::PROPERTY_PADDING_RIGHT:
            case AnimatableType::PROPERTY_PADDING_BOTTOM:
            case AnimatableType::PROPERTY_BACKGROUND_POSITION:
            case AnimatableType::PROPERTY_BACKGROUND_SIZE:
            case AnimatableType::PROPERTY_BORDER_LEFT_WIDTH:
            case AnimatableType::PROPERTY_BORDER_TOP_WIDTH:
            case AnimatableType::PROPERTY_BORDER_RIGHT_WIDTH:
            case AnimatableType::PROPERTY_BORDER_BOTTOM_WIDTH:
            case AnimatableType::PROPERTY_BORDER_LEFT_COLOR:
            case AnimatableType::PROPERTY_BORDER_TOP_COLOR:
            case AnimatableType::PROPERTY_BORDER_RIGHT_COLOR:
            case AnimatableType::PROPERTY_BORDER_BOTTOM_COLOR:
            case AnimatableType::PROPERTY_BORDER_TOP_LEFT_RADIUS:
            case AnimatableType::PROPERTY_BORDER_TOP_RIGHT_RADIUS:
            case AnimatableType::PROPERTY_BORDER_BOTTOM_LEFT_RADIUS:
            case AnimatableType::PROPERTY_BORDER_BOTTOM_RIGHT_RADIUS:
            case AnimatableType::PROPERTY_BORDER_LEFT_STYLE:
            case AnimatableType::PROPERTY_BORDER_RIGHT_STYLE:
            case AnimatableType::PROPERTY_BORDER_TOP_STYLE:
            case AnimatableType::PROPERTY_BORDER_BOTTOM_STYLE:
            case AnimatableType::PROPERTY_FILTER_BLUR:
            case AnimatableType::PROPERTY_BACKDROP_FILTER_BLUR:
            case AnimatableType::PROPERTY_WINDOW_FILTER_BLUR:
            case AnimatableType::PROPERTY_BOX_SHADOW: {
                if (boxComponent_ != nullptr) {
                    boxComponent_->AddAnimatable(type, animation);
                }
                break;
            }
            case AnimatableType::PROPERTY_OPACITY: {
                if (displayComponent_ != nullptr) {
                    displayComponent_->AddAnimatable(type, animation);
                }
                break;
            }
            default:
                break;
        }
    }
}

void DOMNode::UpdatePositionAnimations(const RefPtr<Component> component)
{
    if (component != nullptr) {
        static const AnimatableType positionAnimatableType[] = {
            AnimatableType::PROPERTY_POSITION_LEFT,
            AnimatableType::PROPERTY_POSITION_TOP,
            AnimatableType::PROPERTY_POSITION_RIGHT,
            AnimatableType::PROPERTY_POSITION_BOTTOM,
        };

        for (const auto& type : positionAnimatableType) {
            const auto& animation = propAnimations_[type];
            if (animation) {
                component->AddAnimatable(type, animation);
            }
        }
    }
}

void DOMNode::TweenOptionSetKeyframes(TweenOption& tweenOption)
{
    auto pos = propAnimations_.find(AnimatableType::PROPERTY_OPACITY);
    if (pos != propAnimations_.end()) {
        auto opacityAnimation = AceType::MakeRefPtr<KeyframeAnimation<float>>();
        for (auto& item : pos->second->GetAnimatable()) {
            auto opacityAnimatable = AceType::DynamicCast<AnimatableData<float>>(item);
            if (opacityAnimatable) {
                opacityAnimation->AddKeyframe(
                    AceType::MakeRefPtr<Keyframe<float>>(item->GetTimePoint(), opacityAnimatable->GetValue()));
            }
        }
        tweenOption.SetOpacityAnimation(opacityAnimation);
        propAnimations_.erase(pos);
    }
    if (!propAnimations_.empty()) {
        tweenOption.SetAnimatables(propAnimations_);
    }
    animationUtil_.GetTransformConvertor().AddAnimationToTweenOption(tweenOption);
}

void DOMNode::SetCustomAnimationStyleUpdate(bool enable)
{
    customAnimationStyleUpdated_ = enable;
}

void DOMNode::CompositeComponents()
{
    std::vector<RefPtr<SingleChild>> components;
    if (boxComponent_) {
        components.emplace_back(boxComponent_);
    }

    auto mainComponent = GetSpecializedComponent();

    // First, composite all common components.
    for (int32_t idx = static_cast<int32_t>(components.size()) - 1; idx - 1 >= 0; --idx) {
        components[idx - 1]->SetChild(DynamicCast<Component>(components[idx]));
    }
    // Then composite specialized components.
    auto compositeComponent = CompositeSpecializedComponent(components);
    // At last add to composite component.
    rootComponent_->SetChild(compositeComponent);
    // final set disabled status.
    if (declaration_ && declaration_->IsDisabled() != rootComponent_->IsDisabledStatus()) {
        rootComponent_->SetDisabledStatus(declaration_->IsDisabled());
    }
}

void DOMNode::UpdateBoxSize(const CalcDimension& width, const CalcDimension& height)
{
    if (height.Unit() == DimensionUnit::CALC) {
        boxComponent_->SetHeight(height.CalcValue(), height.Unit());
    } else {
        boxComponent_->SetHeight(height.Value(), height.Unit());
    }
    if (width.Unit() == DimensionUnit::CALC) {
        boxComponent_->SetWidth(width.CalcValue(), width.Unit());
    } else {
        boxComponent_->SetWidth(width.Value(), width.Unit());
    }
}

void DOMNode::UpdateBoxPadding(const Edge& padding)
{
    boxComponent_->SetPadding(padding);
}

void DOMNode::UpdateBoxBorder(const Border& border)
{
    if (declaration_ && declaration_->GetBackDecoration()) {
        declaration_->GetBackDecoration()->SetBorder(border);
    }
}

bool DOMNode::IsTabbarSubNode() const
{
    if (isRootNode_) {
        return GetTag() == DOM_NODE_TAG_TAB_BAR;
    }
    RefPtr<DOMNode> parent = parentNode_.Upgrade();
    if (!parent) {
        return false;
    }

    if (parent->GetTag() == DOM_NODE_TAG_TAB_BAR) {
        return true;
    }

    while (!parent->IsRootNode()) {
        if (parent->GetTag() == DOM_NODE_TAG_TAB_BAR) {
            return true;
        }
        parent = parent->GetParentNode();
        if (!parent) {
            return false;
        }
    }
    return false;
}

void DOMNode::PrepareTouchEvent(EventMarker& eventMarker, uint32_t type)
{
    bool isTababrSubNode = IsTabbarSubNode();
    if (isTababrSubNode) {
        return;
    }

    auto weak = AceType::WeakClaim(this);
    if (eventMarker.IsEmpty()) {
        eventMarker = BackEndEventManager<void(const TouchEventInfo&)>::GetInstance().GetAvailableMarker();
        BackEndEventManager<void(const TouchEventInfo&)>::GetInstance().BindBackendEvent(
            eventMarker, [](const TouchEventInfo&) {});
    }
    eventMarker.SetPreFunction([weak, type]() {
        auto domNode = weak.Upgrade();
        if (!domNode) {
            return;
        }
        domNode->OnActive(type != EventType::TOUCH_UP && type != EventType::TOUCH_CANCEL);
    });
}

void DOMNode::PrepareMouseHoverEvent()
{
    if (!declaration_) {
        return;
    }
    auto& mouseEvent = declaration_->MaybeResetEvent<CommonMouseEvent>(EventTag::COMMON_MOUSE_EVENT);
    if (!mouseEvent.IsValid()) {
        return;
    }
    auto weak = AceType::WeakClaim(this);
    if (mouseEvent.mouseHover.eventMarker.IsEmpty()) {
        mouseEvent.mouseHover.eventMarker = BackEndEventManager<void()>::GetInstance().GetAvailableMarker();
        mouseEvent.mouseHover.isRefreshed = true;
        BackEndEventManager<void()>::GetInstance().BindBackendEvent(mouseEvent.mouseHover.eventMarker, []() {});
    }
    mouseEvent.mouseHover.eventMarker.SetPreFunction([weak]() {
        auto domNode = weak.Upgrade();
        if (!domNode) {
            return;
        }
        domNode->OnHover(true);
    });

    if (mouseEvent.mouseHoverExit.eventMarker.IsEmpty()) {
        mouseEvent.mouseHoverExit.eventMarker = BackEndEventManager<void()>::GetInstance().GetAvailableMarker();
        mouseEvent.mouseHoverExit.isRefreshed = true;
        BackEndEventManager<void()>::GetInstance().BindBackendEvent(mouseEvent.mouseHoverExit.eventMarker, []() {});
    }
    mouseEvent.mouseHoverExit.eventMarker.SetPreFunction([weak]() {
        auto domNode = weak.Upgrade();
        if (!domNode) {
            return;
        }
        domNode->OnHover(false);
    });
}

void DOMNode::PrepareFocusableEventId()
{
    if (!declaration_) {
        return;
    }
    auto& focusEvent = declaration_->MaybeResetEvent<CommonFocusEvent>(EventTag::COMMON_FOCUS_EVENT);
    if (!focusEvent.IsValid()) {
        return;
    }

    auto weak = AceType::WeakClaim(this);
    if (focusEvent.focus.eventMarker.IsEmpty()) {
        focusEvent.focus.eventMarker = BackEndEventManager<void()>::GetInstance().GetAvailableMarker();
        focusEvent.focus.isRefreshed = true;
        BackEndEventManager<void()>::GetInstance().BindBackendEvent(focusEvent.focus.eventMarker, []() {});
    }

    focusEvent.focus.eventMarker.SetPreFunction([weak]() {
        auto domNode = weak.Upgrade();
        if (!domNode) {
            return;
        }
        domNode->OnFocus(true);
    });

    if (focusEvent.blur.eventMarker.IsEmpty()) {
        focusEvent.blur.eventMarker = BackEndEventManager<void()>::GetInstance().GetAvailableMarker();
        focusEvent.blur.isRefreshed = true;
        BackEndEventManager<void()>::GetInstance().BindBackendEvent(focusEvent.blur.eventMarker, []() {});
    }

    focusEvent.blur.eventMarker.SetPreFunction([weak]() {
        auto domNode = weak.Upgrade();
        if (!domNode) {
            return;
        }
        domNode->OnFocus(false);
    });
}

RefPtr<Component> DOMNode::CompositeSpecializedComponent(const std::vector<RefPtr<SingleChild>>& components)
{
    const auto& specializedComponent = GetSpecializedComponent();
    if (specializedComponent) {
        bool touchable = true;
        if (declaration_) {
            auto& touchableAttr =
                static_cast<CommonTouchableAttribute&>(declaration_->GetAttribute(AttributeTag::COMMON_TOUCHABLE_ATTR));
            if (touchableAttr.IsValid()) {
                touchable = touchableAttr.touchable;
            }
        }
        specializedComponent->SetTouchable(touchable);
    }
    if (components.empty()) {
        return specializedComponent;
    } else {
        const auto& parent = components.back();
        if (parent) {
            parent->SetChild(specializedComponent);
        }
        return AceType::DynamicCast<Component>(components.front());
    }
}

RefPtr<ThemeConstants> DOMNode::GetThemeConstants() const
{
    auto themeManager = GetThemeManager();
    if (!themeManager) {
        return nullptr;
    }
    return themeManager->GetThemeConstants();
}

Color DOMNode::ParseColor(const std::string& value, uint32_t maskAlpha) const
{
    auto themeConstants = GetThemeConstants();
    if (!themeConstants) {
        return Color::TRANSPARENT;
    }
    auto&& noRefFunc = [&value, maskAlpha = maskAlpha]() { return Color::FromString(value, maskAlpha); };
    auto&& idRefFunc = [constants = themeConstants](uint32_t refId) { return constants->GetColor(refId); };
    return ParseThemeReference<Color>(value, noRefFunc, idRefFunc, Color::TRANSPARENT);
}

double DOMNode::ParseDouble(const std::string& value) const
{
    auto themeConstants = GetThemeConstants();
    if (!themeConstants) {
        return 0.0;
    }
    auto&& noRefFunc = [&value]() { return StringUtils::StringToDouble(value); };
    auto&& idRefFunc = [constants = themeConstants](uint32_t refId) { return constants->GetDouble(refId); };
    return ParseThemeReference<double>(value, noRefFunc, idRefFunc, 0.0);
}

CalcDimension DOMNode::ParseDimension(const std::string& value) const
{
    auto themeConstants = GetThemeConstants();
    if (!themeConstants) {
        return Dimension();
    }
    auto&& noRefFunc = [&value]() { return StringUtils::StringToDimension(value); };
    auto&& idRefFunc = [constants = themeConstants](uint32_t refId) { return constants->GetDimension(refId); };
    if (value.find("calc") != std::string::npos) {
        return CalcDimension(value, DimensionUnit::CALC);
    } else {
        return ParseThemeReference<Dimension>(value, noRefFunc, idRefFunc, Dimension());
    }
}

Dimension DOMNode::ParseLineHeight(const std::string& value) const
{
    auto themeConstants = GetThemeConstants();
    if (!themeConstants) {
        return Dimension();
    }
    const auto& parseResult = ThemeUtils::ParseThemeIdReference(value, GetThemeConstants());
    if (!parseResult.parseSuccess) {
        return StringUtils::StringToDimension(value);
    }
    auto&& noRefFunc = [&value]() { return StringUtils::StringToDouble(value); };
    auto&& idRefFunc = [constants = themeConstants](uint32_t refId) { return constants->GetDouble(refId); };
    auto lineHeightScale = ParseThemeReference<double>(value, noRefFunc, idRefFunc, 1.0);
    // If got 0.0 from ThemeConstants, use default 1.0
    lineHeightScale = NearZero(lineHeightScale) ? 1.0 : lineHeightScale;
    return Dimension(lineHeightScale, DimensionUnit::PERCENT);
}

std::vector<std::string> DOMNode::ParseFontFamilies(const std::string& value) const
{
    std::vector<std::string> fontFamilies;
    std::stringstream stream(value);
    std::string fontFamily;

    auto themeConstants = GetThemeConstants();
    if (!themeConstants) {
        return fontFamilies;
    }
    auto&& idRefFunc = [constants = themeConstants](uint32_t refId) { return constants->GetString(refId); };

    while (getline(stream, fontFamily, ',')) {
        auto&& noRefFunc = [&fontFamily]() { return fontFamily; };
        fontFamilies.emplace_back(ParseThemeReference<std::string>(fontFamily, noRefFunc, idRefFunc, fontFamily));
    }
    return fontFamilies;
}

std::vector<Dimension> DOMNode::ParsePreferFontSizes(const std::string& value) const
{
    std::vector<Dimension> prefers;
    std::stringstream stream(value);
    std::string fontSize;
    while (getline(stream, fontSize, ',')) {
        prefers.emplace_back(ParseDimension(fontSize));
    }
    std::sort(prefers.begin(), prefers.end(),
        [](const Dimension& left, const Dimension& right) { return left.Value() > right.Value(); });
    return prefers;
}

std::string DOMNode::ParseImageSrc(const std::string& imgSrc) const
{
    return ThemeUtils::ProcessImageSource(imgSrc, GetThemeConstants());
}

void DOMNode::AdjustParamInLiteMode()
{
    if (!declaration_) {
        return;
    }

    declaration_->SetUseLiteStyle(true);
    // Change default value
    if (boxComponent_) {
        boxComponent_->SetUseLiteStyle(true);
        boxComponent_->SetAlignment(Alignment::TOP_CENTER);
    }
    auto& flexStyle = declaration_->MaybeResetStyle<CommonFlexStyle>(StyleTag::COMMON_FLEX_STYLE);
    if (flexStyle.IsValid()) {
        flexStyle.flexShrink = 0.0;
    }
    AdjustSpecialParamInLiteMode();
}

void DOMNode::CreateDeclaration(const std::string& tag)
{
    declaration_ = DeclarationCreatorManager::GetInstance().CreateDeclaration(tag);
    if (!declaration_) {
        return;
    }
    declaration_->SetCachePseudoClassStyle(
        [weak = WeakClaim(this)](const std::pair<std::string, std::string>& pseudoClassStyle) {
            auto node = weak.Upgrade();
            if (node) {
                node->CachePseudoClassStyle(pseudoClassStyle);
            }
        });
    declaration_->SetOnSetStyleFinished([weak = WeakClaim(this)]() {
        auto node = weak.Upgrade();
        if (node) {
            node->OnSetStyleFinished();
        }
    });
    declaration_->SetOnSetAttribute([weakComponent = WeakPtr<ComposedComponent>(rootComponent_)]() {
        auto rootComponent = weakComponent.Upgrade();
        if (rootComponent) {
            rootComponent->SetUpdateType(UpdateType::ALL);
        }
    });
}

} // namespace Keels::Ace::Framework
