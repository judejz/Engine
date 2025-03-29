#include <limits>
#include "semantics.h"

namespace keels {

SemanticsTag::SemanticsTag(const std::string& name) : name_(name) {}

const std::string& SemanticsTag::getName() const {
    return name_;
}

AttributedString::AttributedString(const std::string& str, const std::vector<std::shared_ptr<StringAttribute>>& attrs)
    : string_(str), attributes_(attrs) {
    assert(!string_.empty() || attributes_.empty());
    for (size_t i = 0; i < attributes_.size(); ++i) {
        // assert(static_cast<int>(string_.length()) >= attributes_[i].getRange().getStart() &&
        //     static_cast<int>(string_.length()) >= attributes_[i].getRange().getEnd() &&
        //        "The range in attribute is outside of the string.");
    }
}


const std::string& AttributedString::getString() const {
    return string_;
}

const std::vector<std::shared_ptr<StringAttribute>>& AttributedString::getAttributes() const {
    return attributes_;
}

std::shared_ptr<SemanticsConfiguration> SemanticsNode::_kEmptyConfig = std::make_shared<SemanticsConfiguration>();

// [TODO]: 有待补充
SemanticsNode::SemanticsNode(std::shared_ptr<Key> key, std::optional<VoidCallback> showOnScreen)
    : key(key) {
    // _id = _generateNewId();
    // _showOnScreen = showOnScreen;
}

bool SemanticsNode::isMergedIntoParent() {
    return false;
}

bool SemanticsNode::isTagged(SemanticsTag tag) {
    return !tags.empty() && tags.find(tag) != tags.end();
}

void SemanticsNode::sendEvent(const SemanticsEvent& semanticsEvent) {}

void SemanticsNode::sendSemanticsEvent(const SemanticsEvent& semanticsEvent) {}

int SemanticsNode::getId() {
    return 0;
}

// TODO 有待补充
void SemanticsNode::updateWith(
    std::shared_ptr<SemanticsConfiguration> config,
    std::vector<std::shared_ptr<SemanticsNode>> childrenInInversePaintOrder) {
    if (config == nullptr) {
        config = _kEmptyConfig;
    }
    // if (_isDifferentFromCurrentSemanticAnnotation(config)) {
    //     _markDirty();
    // }

    // assert(
    //     config.platformViewId == null || childrenInInversePaintOrder == null || childrenInInversePaintOrder.isEmpty,
    //     'SemanticsNodes with children must not specify a platformViewId.',
    // );

    // final bool mergeAllDescendantsIntoThisNodeValueChanged = _mergeAllDescendantsIntoThisNode != config.isMergingSemanticsOfDescendants;

    // _identifier = config->identifier;
    // _attributedLabel = config->attributedLabel;
    // _attributedValue = config->attributedValue;
    // _attributedIncreasedValue = config->attributedIncreasedValue;
    // _attributedDecreasedValue = config->attributedDecreasedValue;
    // _attributedHint = config->attributedHint;
    // _tooltip = config->tooltip;
    // _hintOverrides = config->hintOverrides;
    // _elevation = config->elevation;
    // _thickness = config->thickness;
    // _flags = config->_flags;
    // _textDirection = config->textDirection;
    // _sortKey = config->sortKey;
    // _actions = Map<SemanticsAction, SemanticsActionHandler>->of(config->_actions);
    // _customSemanticsActions = Map<CustomSemanticsAction, VoidCallback>.of(config->_customSemanticsActions);
    // _actionsAsBits = config->_actionsAsBits;
    // _textSelection = config->_textSelection;
    // _isMultiline = config->isMultiline;
    // _scrollPosition = config->_scrollPosition;
    // _scrollExtentMax = config->_scrollExtentMax;
    // _scrollExtentMin = config->_scrollExtentMin;
    // _mergeAllDescendantsIntoThisNode = config->isMergingSemanticsOfDescendants;
    // _scrollChildCount = config->scrollChildCount;
    // _scrollIndex = config->scrollIndex;
    // indexInParent = config->indexInParent;
    // _platformViewId = config->_platformViewId;
    // _maxValueLength = config->_maxValueLength;
    // _currentValueLength = config->_currentValueLength;
    // _areUserActionsBlocked = config->isBlockingUserActions;
    // _replaceChildren(childrenInInversePaintOrder ?? const <SemanticsNode>[]);

    // if (mergeAllDescendantsIntoThisNodeValueChanged) {
    //     _updateChildrenMergeFlags();
    // }

    // assert(
    //     !_canPerformAction(SemanticsAction.increase) || (value == '') == (increasedValue == ''),
    //     'A SemanticsNode with action "increase" needs to be annotated with either both "value" and "increasedValue" or neither',
    // );
    // assert(
    //     !_canPerformAction(SemanticsAction.decrease) || (value == '') == (decreasedValue == ''),
    //     'A SemanticsNode with action "decrease" needs to be annotated with either both "value" and "decreasedValue" or neither',
    // );
}

Rect SemanticsNode::getRect() {
    return _rect;
}

void SemanticsNode::setRect(Rect value) {
    assert(value.isFinite());
    if (!(_rect == value)) {
        _rect = value;
        // _markDirty(); TODO
    }
}

void SemanticsNode::setTransform(std::optional<Matrix4> value) {
    // [TODO] support MatrixUtils and _markDirty()
    // if (!MatrixUtils::matrixEquals(
    //     _transform ? &*_transform : nullptr,
    //     value ? &*value : nullptr
    // )) {
    //     _transform = (!value.has_value() || MatrixUtils::isIdentity(*value)) 
    //         ? std::nullopt 
    //         : value;
    //     _markDirty();
    // }
}

bool SemanticsNode::hasFlag(const SemanticsFlag& flag) {
    // [TODO] invalid operands to binary expression
    // return (flag & flag.index_) != 0;
    return false;
}

void ChildSemanticsConfigurationsResultBuilder::markAsMergeUp(std::shared_ptr<SemanticsConfiguration> config) {
    _mergeUp.push_back(config);
}

void ChildSemanticsConfigurationsResultBuilder::markAsSiblingMergeGroup(std::vector<std::shared_ptr<SemanticsConfiguration>> configs) {
    _siblingMergeGroups.push_back(configs);
}

ChildSemanticsConfigurationsResult ChildSemanticsConfigurationsResultBuilder::build() {
    // TODO assert
    return ChildSemanticsConfigurationsResult::_(_mergeUp, _siblingMergeGroups);
}

ChildSemanticsConfigurationsResult::ChildSemanticsConfigurationsResult(
    std::vector<std::shared_ptr<SemanticsConfiguration>> mergeUp,
    std::vector<std::vector<std::shared_ptr<SemanticsConfiguration>>> siblingMergeGroups
) : mergeUp(mergeUp), siblingMergeGroups(siblingMergeGroups) {}

ChildSemanticsConfigurationsResult ChildSemanticsConfigurationsResult::_(
    std::vector<std::shared_ptr<SemanticsConfiguration>> mergeUp,
    std::vector<std::vector<std::shared_ptr<SemanticsConfiguration>>> siblingMergeGroups
) {
    return ChildSemanticsConfigurationsResult(mergeUp, siblingMergeGroups);
}

bool SemanticsConfiguration::isSemanticBoundary() const {
    return is_semantic_boundary_;
}

void SemanticsConfiguration::setIsSemanticBoundary(bool value) {
    is_semantic_boundary_ = value;
}

void SemanticsConfiguration::setAttributedLabel(AttributedString value) {
    _attributedLabel = value;
    _hasBeenAnnotated = true;
}

void SemanticsConfiguration::setTextDirection(TextDirection value) {
    _textDirection = value;
    _hasBeenAnnotated = true;
}

void SemanticsConfiguration::setChildConfigurationsDelegate(std::optional<ChildSemanticsConfigurationsDelegate> value) {
    assert(value != std::nullopt);
    _childConfigurationsDelegate = value;
}

bool SemanticsConfiguration::tagsChildrenWith(std::shared_ptr<SemanticsTag> tag) {
    return _tagsForChildren.find(tag) != _tagsForChildren.end();
}

std::shared_ptr<SemanticsSortKey> SemanticsConfiguration::getSortKey() {
    return _sortKey;
}

void SemanticsConfiguration::setSortKey(std::shared_ptr<SemanticsSortKey> value) {
    assert(value != nullptr);
    _sortKey = value;
    _hasBeenAnnotated = true;
}

void SemanticsConfiguration::addAction(SemanticsAction action, SemanticsActionHandler& handler) {
    assert(handler != nullptr);
    // [TODO] _actions定义为map类型报错
    // _actions[action] = handler;
    _actionsAsBits |= action.getIndex();
    _hasBeenAnnotated = true;
}

void SemanticsConfiguration::addArgumentlessAction(SemanticsAction action, std::optional<VoidCallback> handler) {
    assert(handler != nullptr);
    // [TODO] 待实现
    // addAction(action, [handler](std::any args) {
    //     assert(!args.has_value());
    //     handler();
    // });
}

void SemanticsConfiguration::setOnTap(std::optional<VoidCallback> value) {
    addArgumentlessAction(SemanticsAction::tap, value);
    _onTap = value;
}

void SemanticsConfiguration::setOnLongPress(std::optional<VoidCallback> value) {
    addArgumentlessAction(SemanticsAction::longPress, value);
    _onLongPress = value;
}

void SemanticsConfiguration::setOnScrollLeft(std::optional<VoidCallback> value) {
    addArgumentlessAction(SemanticsAction::scrollLeft, value);
    _onScrollLeft = value;
}

void SemanticsConfiguration::setOnScrollRight(std::optional<VoidCallback> value) {
    addArgumentlessAction(SemanticsAction::scrollRight, value);
    _onScrollRight = value;
}

void SemanticsConfiguration::setOnScrollUp(std::optional<VoidCallback> value) {
    addArgumentlessAction(SemanticsAction::scrollUp, value);
    _onScrollUp = value;
}

void SemanticsConfiguration::setOnScrollDown(std::optional<VoidCallback> value) {
    addArgumentlessAction(SemanticsAction::scrollDown, value);
    _onScrollDown = value;
}

void SemanticsConfiguration::setIsLink(bool value) {
    _setFlag(SemanticsFlag::isLink, value);
}

void SemanticsConfiguration::setIsHidden(bool value) {
    _setFlag(SemanticsFlag::isHidden, value);
}

void SemanticsConfiguration::setIsEnabled(bool value) {
    _setFlag(SemanticsFlag::hasEnabledState, true);
    _setFlag(SemanticsFlag::isEnabled, value);
}

void SemanticsConfiguration::setIdentifier(const std::string &identifier) {
    _identifier = identifier;
    _hasBeenAnnotated = true;
}

void SemanticsConfiguration::_setFlag(SemanticsFlag flag, bool value) {
    if (value) {
        _flags |= flag.index_;
    } else {
        _flags &= ~flag.index_;
    }
    _hasBeenAnnotated = true;
}

void SemanticsConfiguration::setHasImplicitScrolling(bool value) {
    _setFlag(SemanticsFlag::hasImplicitScrolling, value);
}

void SemanticsConfiguration::setScrollPosition(const std::optional<double> value) {
    assert(value.has_value());
    _scrollPosition = value;
    _hasBeenAnnotated = true;
}

void SemanticsConfiguration::setScrollExtentMax(const std::optional<double> value) {
    assert(value.has_value());
    _scrollExtentMax = value;
    _hasBeenAnnotated = true;
}

void SemanticsConfiguration::setScrollExtentMin(const std::optional<double> value) {
    assert(value.has_value());
    _scrollExtentMin = value;
    _hasBeenAnnotated = true;
}

void SemanticsConfiguration::setScrollChildCount(int64_t value) {
    if (value == _scrollChildCount) {
        return;
    }
    _scrollChildCount = value;
    _hasBeenAnnotated = true;
}

void SemanticsConfiguration::setScrollIndex(const std::optional<int64_t> value) {
    if (value == _scrollIndex) {
        return;
    }
    _scrollIndex = value;
    _hasBeenAnnotated = true;
}

SemanticsSortKey::SemanticsSortKey(const std::string& name) : name_(name) {}

const std::string& SemanticsSortKey::getName() const {
    return name_;
}

OrdinalSortKey::OrdinalSortKey(double order, const std::string& name)
    : SemanticsSortKey(name), order_(order) {
    assert(order > -std::numeric_limits<double>::infinity());
    assert(order < std::numeric_limits<double>::infinity());
}

double OrdinalSortKey::getOrder() const {
    return order_;
}

bool OrdinalSortKey::operator<(const SemanticsSortKey& other) const {
    const OrdinalSortKey& other_key = static_cast<const OrdinalSortKey&>(other);
    return this->order_ < other_key.order_;
}

SemanticsProperties::SemanticsProperties(
    std::optional<bool> enabled,
    std::optional<bool> checked,
    std::optional<bool> mixed,
    std::optional<bool> expanded,
    std::optional<bool> selected,
    std::optional<bool> toggled,
    std::optional<bool> button,
    std::optional<bool> link,
    std::optional<bool> header,
    std::optional<bool> textField,
    std::optional<bool> slider,
    std::optional<bool> keyboardKey,
    std::optional<bool> readOnly,
    std::optional<bool> focusable,
    std::optional<bool> focused,
    std::optional<bool> inMutuallyExclusiveGroup,
    std::optional<bool> hidden,
    std::optional<bool> obscured,
    std::optional<bool> multiline,
    std::optional<bool> scopesRoute,
    std::optional<bool> namesRoute,
    std::optional<bool> image,
    std::optional<bool> liveRegion,
    std::optional<int64_t> maxValueLength,
    std::optional<int64_t> currentValueLength,
    std::optional<std::string> identifier,
    std::optional<std::string> label,
    std::optional<AttributedString> attributedLabel,
    std::optional<std::string> value,
    std::optional<AttributedString> attributedValue,
    std::optional<std::string> increasedValue,
    std::optional<AttributedString> attributedIncreasedValue,
    std::optional<std::string> decreasedValue,
    std::optional<AttributedString> attributedDecreasedValue,
    std::optional<std::string> hint,
    std::optional<std::string> tooltip,
    std::optional<AttributedString> attributedHint,
    std::optional<SemanticsHintOverrides> hintOverrides,
    std::optional<TextDirection> textDirection,
    std::optional<std::string> sortKey,
    std::optional<std::string> tagForChildren,
    std::optional<VoidCallback> onTap,
    std::optional<VoidCallback> onLongPress,
    std::optional<VoidCallback> onScrollLeft,
    std::optional<VoidCallback> onScrollRight,
    std::optional<VoidCallback> onScrollUp,
    std::optional<VoidCallback> onScrollDown,
    std::optional<VoidCallback> onIncrease,
    std::optional<VoidCallback> onDecrease,
    std::optional<VoidCallback> onCopy,
    std::optional<VoidCallback> onCut,
    std::optional<VoidCallback> onPaste,
    std::optional<MoveCursorHandler> onMoveCursorForwardByCharacter,
    std::optional<MoveCursorHandler> onMoveCursorBackwardByCharacter,
    std::optional<MoveCursorHandler> onMoveCursorForwardByWord,
    std::optional<MoveCursorHandler> onMoveCursorBackwardByWord,
    std::optional<SetSelectionHandler> onSetSelection,
    std::optional<SetTextHandler> onSetText,
    std::optional<VoidCallback> onDidGainAccessibilityFocus,
    std::optional<VoidCallback> onDidLoseAccessibilityFocus,
    std::optional<VoidCallback> onDismiss,
    std::optional<std::vector<VoidCallback>> customSemanticsActions) : 
    enabled(enabled),
    checked(checked),
    mixed(std::move(mixed)),
    expanded(std::move(expanded)),
    selected(std::move(selected)),
    toggled(std::move(toggled)),
    button(std::move(button)),
    link(std::move(link)),
    header(std::move(header)),
    textField(std::move(textField)),
    slider(std::move(slider)),
    keyboardKey(std::move(keyboardKey)),
    readOnly(std::move(readOnly)),
    focusable(std::move(focusable)),
    focused(std::move(focused)),
    inMutuallyExclusiveGroup(std::move(inMutuallyExclusiveGroup)),
    hidden(std::move(hidden)),
    obscured(std::move(obscured)),
    multiline(std::move(multiline)),
    scopesRoute(std::move(scopesRoute)),
    namesRoute(std::move(namesRoute)),
    image(std::move(image)),
    liveRegion(std::move(liveRegion)),
    maxValueLength(std::move(maxValueLength)),
    currentValueLength(std::move(currentValueLength)),
    identifier(std::move(identifier)),
    label(std::move(label)),
    attributedLabel(std::move(attributedLabel)),
    value(std::move(value)),
    attributedValue(std::move(attributedValue)),
    increasedValue(std::move(increasedValue)),
    attributedIncreasedValue(std::move(attributedIncreasedValue)),
    decreasedValue(std::move(decreasedValue)),
    attributedDecreasedValue(std::move(attributedDecreasedValue)),
    hint(std::move(hint)),
    tooltip(std::move(tooltip)),
    attributedHint(std::move(attributedHint)),
    hintOverrides(std::move(hintOverrides)),
    textDirection(std::move(textDirection)),
    sortKey(std::move(sortKey)),
    tagForChildren(std::move(tagForChildren)),
    onTap(std::move(onTap)),
    onLongPress(std::move(onLongPress)),
    onScrollLeft(std::move(onScrollLeft)),
    onScrollRight(std::move(onScrollRight)),
    onScrollUp(std::move(onScrollUp)),
    onScrollDown(std::move(onScrollDown)),
    onIncrease(std::move(onIncrease)),
    onDecrease(std::move(onDecrease)),
    onCopy(std::move(onCopy)),
    onCut(std::move(onCut)),
    onPaste(std::move(onPaste)),
    onMoveCursorForwardByCharacter(std::move(onMoveCursorForwardByCharacter)),
    onMoveCursorBackwardByCharacter(std::move(onMoveCursorBackwardByCharacter)),
    onMoveCursorForwardByWord(std::move(onMoveCursorForwardByWord)),
    onMoveCursorBackwardByWord(std::move(onMoveCursorBackwardByWord)),
    onSetSelection(std::move(onSetSelection)),
    onSetText(std::move(onSetText)),
    onDidGainAccessibilityFocus(std::move(onDidGainAccessibilityFocus)),
    onDidLoseAccessibilityFocus(std::move(onDidLoseAccessibilityFocus)),
    onDismiss(std::move(onDismiss)),
    customSemanticsActions(std::move(customSemanticsActions))
{
    assert(label == std::nullopt || attributedLabel == std::nullopt && "Only one of label or attributedLabel should be provided"),
    assert(value == std::nullopt || attributedValue == std::nullopt && "Only one of value or attributedValue should be provided"),
    assert(increasedValue == std::nullopt || attributedIncreasedValue == std::nullopt && "Only one of increasedValue or attributedIncreasedValue should be provided"),
    assert(decreasedValue == std::nullopt || attributedDecreasedValue == std::nullopt && "Only one of decreasedValue or attributedDecreasedValue should be provided"),
    assert(hint == std::nullopt || attributedHint == std::nullopt && "Only one of hint or attributedHint should be provided");
}

}
