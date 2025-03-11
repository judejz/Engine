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

void SemanticsConfiguration::_setFlag(SemanticsFlag flag, bool value) {
    if (value) {
        _flags |= flag.index_;
    } else {
        _flags &= ~flag.index_;
    }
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
}
