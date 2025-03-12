#include <functional>
#include "flutter/lib/rendering/proxy_box.h"
#include "flutter/lib/base/geometry.h"
#include "flutter/lib/foundation/diagnostics.h"

namespace keels {

RenderSemanticsAnnotations::RenderSemanticsAnnotations(
    std::shared_ptr<RenderBox> &child,
    std::shared_ptr<SemanticsProperties> &properties,
    bool container,
    bool explicitChildNodes,
    bool excludeSemantics,
    bool blockUserActions,
    TextDirection textDirection
) : RenderProxyBox(child),
    _container(container),
    _explicitChildNodes(explicitChildNodes),
    _excludeSemantics(excludeSemantics),
    _blockUserActions(blockUserActions),
    _textDirection(textDirection),
    _properties(std::move(properties))
{
    _updateAttributedFields(*_properties);
}

void RenderSemanticsAnnotations::setProperties(std::shared_ptr<SemanticsProperties>& value) {
    if (!_properties && !value) {
        return;
    }
    if (_properties != nullptr && value != nullptr && *_properties == *value) {
        return;
    }

    _properties = value;
    assert(_properties != nullptr);
    _updateAttributedFields(*_properties);
    markNeedsSemanticsUpdate();
}

void RenderSemanticsAnnotations::setContainer(bool value) {
    if (_container == value) return;
    _container = value;
    markNeedsSemanticsUpdate();
}

void RenderSemanticsAnnotations::setExplicitChildNodes(bool value) {
    if (_explicitChildNodes == value) return;
    _explicitChildNodes = value;
    markNeedsSemanticsUpdate();
}

void RenderSemanticsAnnotations::setExcludeSemantics(bool value) {
    if (_excludeSemantics == value) return;
    _excludeSemantics = value;
    markNeedsSemanticsUpdate();
}

void RenderSemanticsAnnotations::setBlockUserActions(bool value) {
    if (_blockUserActions == value) return;
    _blockUserActions = value;
    markNeedsSemanticsUpdate();
}

void RenderSemanticsAnnotations::_updateAttributedFields(const SemanticsProperties& value) {
    _attributedLabel = _effectiveAttributedLabel(value);
    _attributedValue = _effectiveAttributedValue(value);
    _attributedIncreasedValue = _effectiveAttributedIncreasedValue(value);
    _attributedDecreasedValue = _effectiveAttributedDecreasedValue(value);
    _attributedHint = _effectiveAttributedHint(value);
}

std::shared_ptr<AttributedString> RenderSemanticsAnnotations::_effectiveAttributedLabel(const SemanticsProperties& value) {
    if (value.attributedLabel.has_value()) {
        return std::make_shared<AttributedString>(value.attributedLabel.value());
    }
    return value.label.has_value() ? std::make_shared<AttributedString>(value.label.value()) : nullptr;
}

std::shared_ptr<AttributedString> RenderSemanticsAnnotations::_effectiveAttributedValue(const SemanticsProperties& value) {
    if (value.attributedValue.has_value()) {
        return std::make_shared<AttributedString>(value.attributedValue.value());
    }
    return value.value.has_value() ? std::make_shared<AttributedString>(value.value.value()) : nullptr;
}

std::shared_ptr<AttributedString> RenderSemanticsAnnotations::_effectiveAttributedIncreasedValue(const SemanticsProperties& value) {
    if (value.attributedIncreasedValue.has_value()) {
        return std::make_shared<AttributedString>(value.attributedIncreasedValue.value());
    }
    return value.increasedValue.has_value() ? std::make_shared<AttributedString>(value.increasedValue.value()) : nullptr;
}

std::shared_ptr<AttributedString> RenderSemanticsAnnotations::_effectiveAttributedDecreasedValue(const SemanticsProperties& value) {
    if (value.attributedDecreasedValue.has_value()) {
        return std::make_shared<AttributedString>(value.attributedDecreasedValue.value());
    }
    return value.decreasedValue.has_value() ? std::make_shared<AttributedString>(value.decreasedValue.value()) : nullptr;
}

std::shared_ptr<AttributedString> RenderSemanticsAnnotations::_effectiveAttributedHint(const SemanticsProperties& value) {
    if (value.attributedHint.has_value()) {
        return std::make_shared<AttributedString>(value.attributedHint.value());
    }
    return value.hint.has_value() ? std::make_shared<AttributedString>(value.hint.value()) : nullptr;
}

void RenderSemanticsAnnotations::setTextDirection(TextDirection value) {
    assert(value != TextDirection::UNSET);
    if (_textDirection != TextDirection::UNSET && _textDirection == value) {
        return;
    }
    _textDirection = std::move(value);
    markNeedsSemanticsUpdate();
}

void RenderSemanticsAnnotations::visitChildrenForSemantics(RenderObjectVisitor visitor) {
    if (getExcludeSemantics()) {
        return;
    }
    RenderObject::visitChildrenForSemantics(visitor);
}

void RenderSemanticsAnnotations::describeSemanticsConfiguration(SemanticsConfiguration& config) {
    RenderObject::describeSemanticsConfiguration(config);
    config.setIsSemanticBoundary(_container);
    config.explicitChildNodes = _explicitChildNodes;
    config.isBlockingUserActions = _blockUserActions;

    assert(((_properties->scopesRoute.value_or(false) && _explicitChildNodes) || 
           !_properties->scopesRoute.value_or(false)) && 
           "explicitChildNodes must be set to true if scopes route is true");
    
    assert(!(_properties->toggled.value_or(false) && _properties->checked.value_or(false) && 
           "A semantics node cannot be toggled and checked at the same time"));

    if (_properties->enabled.has_value()) {
        config.setIsEnabled(_properties->enabled.value());
    }
    if (_properties->checked.has_value()) {
        config.setIsChecked(_properties->checked.value());
    }
    if (_properties->mixed.has_value()) {
        config.setIsCheckStateMixed(_properties->mixed.value());
    }
    if (_properties->toggled.has_value()) {
        config.setIsToggled(_properties->toggled.value());
    }
    if (_properties->selected.has_value()) {
        config.setIsSelected(_properties->selected.value());
    }
    if (_properties->button.has_value()) {
        config.setIsButton(_properties->button.value());
    }
    if (_properties->expanded.has_value()) {
        config.setIsExpanded(_properties->expanded.value());
    }
    if (_properties->link.has_value()) {
        config.setIsLink(_properties->link.value());
    }
    if (_properties->slider.has_value()) {
        config.setIsSlider(_properties->slider.value());
    }
    if (_properties->keyboardKey.has_value()) {
        config.setIsKeyboardKey(_properties->keyboardKey.value());
    }
    if (_properties->header.has_value()) {
        config.setIsHeader(_properties->header.value());
    }
    if (_properties->textField.has_value()) {
        config.setIsTextField(_properties->textField.value());
    }
    if (_properties->readOnly.has_value()) {
        config.setIsReadOnly(_properties->readOnly.value());
    }
    if (_properties->focusable.has_value()) {
        config.setIsFocusable(_properties->focusable.value());
    }
    if (_properties->focused.has_value()) {
        config.setIsFocused(_properties->focused.value());
    }
    if (_properties->inMutuallyExclusiveGroup.has_value()) {
        config.setIsInMutuallyExclusiveGroup(_properties->inMutuallyExclusiveGroup.value());
    }
    if (_properties->obscured.has_value()) {
        config.setIsObscured(_properties->obscured.value());
    }
    if (_properties->multiline.has_value()) {
        config.setIsMultiline(_properties->multiline.value());
    }
    if (_properties->hidden.has_value()) {
        config.setIsHidden(_properties->hidden.value());
    }
    if (_properties->image.has_value()) {
        config.setIsImage(_properties->image.value());
    }

    if (_properties->identifier.has_value()) {
        config.setIdentifier(_properties->identifier.value());
    }

    if (_attributedLabel != nullptr) {
        config.setAttributedLabel(*_attributedLabel);
    }
    if (_attributedValue != nullptr) {
        config.setAttributedValue(*_attributedValue);
    }
    if (_attributedIncreasedValue != nullptr) {
        config.setAttributedIncreasedValue(*_attributedIncreasedValue);
    }
    if (_attributedDecreasedValue != nullptr) {
        config.setAttributedDecreasedValue(*_attributedDecreasedValue);
    }
    if (_attributedHint != nullptr) {
        config.setAttributedHint(*_attributedHint);
    }
    if (_properties->tooltip.has_value()) {
        config.setTooltip(_properties->tooltip.value());
    }
    if (_properties->hintOverrides.has_value()) {
        config.setHintOverrides(_properties->hintOverrides.value());
    }
    if (_properties->scopesRoute.has_value()) {
        config.setScopesRoute(_properties->scopesRoute.value());
    }
    if (_properties->namesRoute.has_value()) {
        config.setNamesRoute(_properties->namesRoute.value());
    }
    if (_properties->liveRegion.has_value()) {
        config.setLiveRegion(_properties->liveRegion.value());
    }
    if (_properties->maxValueLength.has_value()) {
        config.setMaxValueLength(_properties->maxValueLength.value());
    }
    if (_properties->currentValueLength.has_value()) {
        config.setCurrentValueLength(_properties->currentValueLength.value());
    }
    if (getTextDirection() != TextDirection::UNSET) {
        config.setTextDirection(getTextDirection());
    }
    if (_properties->sortKey.has_value()) {
        config.setSortKey(_properties->sortKey.value());
    }
    if (_properties->tagForChildren.has_value()) {
        config.addTagForChildren(_properties->tagForChildren.value());
    }

    // Registering _perform* as action handlers instead of the user provided
    // ones to ensure that changing a user provided handler from a non-null to
    // another non-null value doesn't require a semantics update.
    if (_properties->onTap.has_value()) {
        config.setOnTap(std::make_optional<VoidCallback>([this]() { _performTap(); }));
    }

    if (_properties->onLongPress.has_value()) {
        config.setOnLongPress(std::make_optional<VoidCallback>([this]() { _performLongPress(); }));
    }
    if (_properties->onDismiss.has_value()) {
        config.setOnDismiss(std::make_optional<VoidCallback>([this]() { _performDismiss(); }));
    }
    if (_properties->onScrollLeft.has_value()) {
        config.setOnScrollLeft(std::make_optional<VoidCallback>([this]() { _performScrollLeft(); }));
    }
    if (_properties->onScrollRight.has_value()) {
        config.setOnScrollRight(std::make_optional<VoidCallback>([this]() { _performScrollRight(); }));
    }
    if (_properties->onScrollUp.has_value()) {
        config.setOnScrollUp(std::make_optional<VoidCallback>([this]() { _performScrollUp(); }));
    }
    if (_properties->onScrollDown.has_value()) {
        config.setOnScrollDown(std::make_optional<VoidCallback>([this]() { _performScrollDown(); }));
    }
    if (_properties->onIncrease.has_value()) {
        config.setOnIncrease(std::make_optional<VoidCallback>([this]() { _performIncrease(); }));
    }
    if (_properties->onDecrease.has_value()) {
        config.setOnDecrease(std::make_optional<VoidCallback>([this]() { _performDecrease(); }));
    }
    if (_properties->onCopy.has_value()) {
        config.setOnCopy(std::make_optional<VoidCallback>([this]() { _performCopy(); }));
    }
    if (_properties->onCut.has_value()) {
        config.setOnCut(std::make_optional<VoidCallback>([this]() { _performCut(); }));
    }
    if (_properties->onPaste.has_value()) {
        config.setOnPaste(std::make_optional<VoidCallback>([this]() { _performPaste(); }));
    }
    if (_properties->onMoveCursorForwardByCharacter.has_value()) {
        config.setOnMoveCursorForwardByCharacter(std::make_optional<MoveCursorHandler>(
            [this](bool extendSelection) { _performMoveCursorForwardByCharacter(extendSelection); }));
    }
    if (_properties->onMoveCursorBackwardByCharacter.has_value()) {
        config.setOnMoveCursorBackwardByCharacter(std::make_optional<MoveCursorHandler>(
            [this](bool extendSelection) { _performMoveCursorBackwardByCharacter(extendSelection); }));
    }
    if (_properties->onMoveCursorForwardByWord.has_value()) {
        config.setOnMoveCursorForwardByWord(std::make_optional<MoveCursorHandler>(
            [this](bool extendSelection) { _performMoveCursorForwardByWord(extendSelection); }));
    }
    if (_properties->onMoveCursorBackwardByWord.has_value()) {
        config.setOnMoveCursorBackwardByWord(std::make_optional<MoveCursorHandler>(
            [this](bool extendSelection) { _performMoveCursorBackwardByWord(extendSelection); }));
    }
    if (_properties->onSetSelection.has_value()) {
        config.setOnSetSelection(std::make_optional<SetSelectionHandler>(
            [this](const TextSelection &selection) { _performSetSelection(selection); }));
    }
    if (_properties->onSetText.has_value()) {
        config.setOnSetText(std::make_optional<SetTextHandler>([this](const std::string &text) { _performSetText(text); }));
    }
    if (_properties->onDidGainAccessibilityFocus.has_value()) {
        config.setOnDidGainAccessibilityFocus(
            std::make_optional<VoidCallback>([this]() { _performDidGainAccessibilityFocus(); }));
    }
    if (_properties->onDidLoseAccessibilityFocus.has_value()) {
        config.setOnDidLoseAccessibilityFocus(
            std::make_optional<VoidCallback>([this]() { _performDidLoseAccessibilityFocus(); }));
    }
    if (_properties->customSemanticsActions.has_value()) {
        config.setCustomSemanticsActions(_properties->customSemanticsActions.value());
    }
    
}

void RenderSemanticsAnnotations::_performTap() {
    if (_properties->onTap.has_value()) {
        _properties->onTap.value()();
    }
}

void RenderSemanticsAnnotations::_performLongPress() {
    if (_properties->onLongPress.has_value()) {
        _properties->onLongPress.value()();
    }
}

void RenderSemanticsAnnotations::_performDismiss() {
    if (_properties->onDismiss.has_value()) {
        _properties->onDismiss.value()();
    }
}

void RenderSemanticsAnnotations::_performScrollLeft() {
    if (_properties->onScrollLeft.has_value()) {
        _properties->onScrollLeft.value()();
    }
}

void RenderSemanticsAnnotations::_performScrollRight() {
    if (_properties->onScrollRight.has_value()) {
        _properties->onScrollRight.value()();
    }
}

void RenderSemanticsAnnotations::_performScrollUp() {
    if (_properties->onScrollUp.has_value()) {
        _properties->onScrollUp.value()();
    }
}

void RenderSemanticsAnnotations::_performScrollDown() {
    if (_properties->onScrollDown.has_value()) {
        _properties->onScrollDown.value()();
    }
}

void RenderSemanticsAnnotations::_performIncrease() {
    if (_properties->onIncrease.has_value()) {
        _properties->onIncrease.value()();
    }
}

void RenderSemanticsAnnotations::_performDecrease() {
    if (_properties->onDecrease.has_value()) {
        _properties->onDecrease.value()();
    }
}

void RenderSemanticsAnnotations::_performCopy() {
    if (_properties->onCopy.has_value()) {
        _properties->onCopy.value()();
    }
}

void RenderSemanticsAnnotations::_performCut() {
    if (_properties->onCut.has_value()) {
        _properties->onCut.value()();
    }
}

void RenderSemanticsAnnotations::_performPaste() {
    if (_properties->onPaste.has_value()) {
        _properties->onPaste.value()();
    }
}

void RenderSemanticsAnnotations::_performMoveCursorForwardByCharacter(bool extendSelection) {
    if (_properties->onMoveCursorForwardByCharacter.has_value()) {
        _properties->onMoveCursorForwardByCharacter.value()(extendSelection);
    }
}

void RenderSemanticsAnnotations::_performMoveCursorBackwardByCharacter(bool extendSelection) {
    if (_properties->onMoveCursorBackwardByCharacter.has_value()) {
        _properties->onMoveCursorBackwardByCharacter.value()(extendSelection);
    }
}

void RenderSemanticsAnnotations::_performMoveCursorForwardByWord(bool extendSelection) {
    if (_properties->onMoveCursorForwardByWord.has_value()) {
        _properties->onMoveCursorForwardByWord.value()(extendSelection);
    }
}

void RenderSemanticsAnnotations::_performMoveCursorBackwardByWord(bool extendSelection) {
    if (_properties->onMoveCursorBackwardByWord.has_value()) {
        _properties->onMoveCursorBackwardByWord.value()(extendSelection);
    }
}

void RenderSemanticsAnnotations::_performSetSelection(const TextSelection &selection) {
    if (_properties->onSetSelection.has_value()) {
        _properties->onSetSelection.value()(selection);
    }
}

void RenderSemanticsAnnotations::_performSetText(const std::string &text) {
    if (_properties->onSetText.has_value()) {
        _properties->onSetText.value()(text);
    }
}

void RenderSemanticsAnnotations::_performDidGainAccessibilityFocus() {
    if (_properties->onDidGainAccessibilityFocus.has_value()) {
        _properties->onDidGainAccessibilityFocus.value()();
    }
}

void RenderSemanticsAnnotations::_performDidLoseAccessibilityFocus() {
    if (_properties->onDidLoseAccessibilityFocus.has_value()) {
        _properties->onDidLoseAccessibilityFocus.value()();
    }
}

// Constructor
RenderDecoratedBox::RenderDecoratedBox(
    std::shared_ptr<Decoration> decoration,
    std::shared_ptr<RenderBox> child,
    DecorationPosition position,
    ImageConfiguration configuration
) : RenderProxyBox(child),
    _decoration(std::move(decoration)),
    _position(position),
    _configuration(configuration) {}

// Destructor
RenderDecoratedBox::~RenderDecoratedBox() {
    if (_painter) {
        _painter->dispose();
    }
}

// Getters and setters
Decoration* RenderDecoratedBox::getDecoration() const {
    return _decoration.get();
}

void RenderDecoratedBox::setDecoration(std::shared_ptr<Decoration> decoration) {
    if (decoration.get() == _decoration.get()) {
        return;
    }
    if (_painter) {
        _painter->dispose();
        _painter = nullptr;
    }
    _decoration = std::move(decoration);
    markNeedsPaint();
}

DecorationPosition RenderDecoratedBox::getPosition() const {
    return _position;
}

void RenderDecoratedBox::setPosition(DecorationPosition position) {
    if (position == _position) {
        return;
    }
    _position = position;
    markNeedsPaint();
}

ImageConfiguration RenderDecoratedBox::getConfiguration() const {
    return _configuration;
}

void RenderDecoratedBox::setConfiguration(ImageConfiguration configuration) {
    if (configuration == _configuration) {
        return;
    }
    _configuration = configuration;
    markNeedsPaint();
}

// Override methods from RenderBox
void RenderDecoratedBox::detach() {
    if (_painter) {
        _painter->dispose();
        _painter = nullptr;
    }
    RenderObjectWithChildMixin::detach();
    markNeedsPaint();
}

void RenderDecoratedBox::dispose() {
    if (_painter) {
        _painter->dispose();
    }
    RenderObject::dispose();
}

bool RenderDecoratedBox::hitTestSelf(const Offset& position) {
    // [TODO] textDirection
    // return _decoration->hitTest(getSize(), position, _configuration.textDirection);
    return true;
}

void RenderDecoratedBox::paint(PaintingContext& context, const Offset& offset) {
    if (!_painter) {
        _painter = _decoration->createBoxPainter([this]() { markNeedsPaint(); });
    }

    // [TODO] ImageConfiguration copywith in painting
    // ImageConfiguration filledConfiguration = _configuration.copyWith(getSize());
    ImageConfiguration filledConfiguration = _configuration;

    if (_position == DecorationPosition::background) {
        int debugSaveCount = context.getCanvas().getSaveCount();
        _painter->paint(context.getCanvas(), offset, filledConfiguration);
        if (_decoration->isComplex()) {
            context.setIsComplexHint();
        }
    }

    RenderProxyBox::paint(context, offset);

    if (_position == DecorationPosition::foreground) {
        _painter->paint(context.getCanvas(), offset, filledConfiguration);
        if (_decoration->isComplex()) {
            context.setIsComplexHint();
        }
    }
}

void RenderDecoratedBox::debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) {
    RenderProxyBox::debugFillProperties(properties);
    // [TODO] toDiagnosticsNode decoration in painting
    // properties.add(_decoration->toDiagnosticsNode("decoration"));
    properties->add(std::make_shared<DiagnosticsProperty<ImageConfiguration>>(
        "configuration", 
        _configuration
    ));
}

void RenderDecoratedBox::markNeedsPaint() {
    // [TODO]
    // Implementation of markNeedsPaint
}

RenderConstrainedBox::RenderConstrainedBox(
    std::shared_ptr<RenderBox> child,
    BoxConstraints additionalConstraints
) : RenderProxyBox(child),
    _additionalConstraints(additionalConstraints) {
    assert(additionalConstraints.debugAssertIsValid());
}

BoxConstraints RenderConstrainedBox::getAdditionalConstraints() const {
    return _additionalConstraints;
}

void RenderConstrainedBox::setAdditionalConstraints(BoxConstraints value) {
    assert(value.debugAssertIsValid());
    if (_additionalConstraints == value) {
        return;
    }
    _additionalConstraints = value;
    markNeedsLayout();
}

double RenderConstrainedBox::computeMinIntrinsicWidth(double height) {
    if (_additionalConstraints.hasBoundedWidth() && _additionalConstraints.hasTightWidth()) {
        return _additionalConstraints.minWidth;
    }
    double width = RenderProxyBox::computeMinIntrinsicWidth(height);
    assert(std::isfinite(width));
    if (!_additionalConstraints.hasInfiniteWidth()) {
        return _additionalConstraints.constrainWidth(width);
    }
    return width;
}

double RenderConstrainedBox::computeMaxIntrinsicWidth(double height) {
    if (_additionalConstraints.hasBoundedWidth() && _additionalConstraints.hasTightWidth()) {
        return _additionalConstraints.minWidth;
    }
    double width = RenderProxyBox::computeMaxIntrinsicWidth(height);
    assert(std::isfinite(width));
    if (!_additionalConstraints.hasInfiniteWidth()) {
        return _additionalConstraints.constrainWidth(width);
    }
    return width;
}

double RenderConstrainedBox::computeMinIntrinsicHeight(double width) {
    if (_additionalConstraints.hasBoundedHeight() && _additionalConstraints.hasTightHeight()) {
        return _additionalConstraints.minHeight;
    }
    double height = RenderProxyBox::computeMinIntrinsicHeight(width);
    assert(std::isfinite(height));
    if (!_additionalConstraints.hasInfiniteHeight()) {
        return _additionalConstraints.constrainHeight(height);
    }
    return height;
}

double RenderConstrainedBox::computeMaxIntrinsicHeight(double width) {
    if (_additionalConstraints.hasBoundedHeight() && _additionalConstraints.hasTightHeight()) {
        return _additionalConstraints.minHeight;
    }
    double height = RenderProxyBox::computeMaxIntrinsicHeight(width);
    assert(std::isfinite(height));
    if (!_additionalConstraints.hasInfiniteHeight()) {
        return _additionalConstraints.constrainHeight(height);
    }
    return height;
}

void RenderConstrainedBox::performLayout() {
    auto constraints = this->constraints().get();
    const BoxConstraints& boxRef = static_cast<const BoxConstraints&>(*constraints);
    if (_child != nullptr) {
        auto conPtr = std::make_shared<const Constraints>(_additionalConstraints.enforce(boxRef));
        _child->layout(conPtr, true);
        setSize(_child->getSize());
    } else {
        setSize(_additionalConstraints.enforce(boxRef).constrain(Size::zero));
    }
}

Size RenderConstrainedBox::computeDryLayout(const Constraints& constraints) {
    const BoxConstraints& boxRef = static_cast<const BoxConstraints&>(constraints);
    if (_child != nullptr) {
        return _child->getDryLayout(_additionalConstraints.enforce(boxRef));
    } else {
        return _additionalConstraints.enforce(boxRef).constrain(Size::zero);
    }
}

Size RenderConstrainedBox::_computeDryLayout(const BoxConstraints& constraints) {
    return computeDryLayout(constraints);
}

bool RenderConstrainedBox::debugPaintSizeHelper(PaintingContext& context, const Offset& offset) {
    if (_child == nullptr || _child->getSize().isEmpty()) {
            Paint paint;
            paint.setColor(std::make_shared<Color>(0x90909090));
            context.getCanvas().drawRect(Rect::fromLTWH(offset.dx(), offset.dy(), getSize().width(), getSize().height()), paint);
        }
        return true;
}

void RenderConstrainedBox::debugPaintSize(PaintingContext& context, const Offset& offset) {
    // [TODO] RenderProxyBox::debugPaintSize
    // RenderProxyBox::debugPaintSize(context, offset);
    assert(debugPaintSizeHelper(context, offset));
}

void RenderConstrainedBox::debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) {
    RenderProxyBox::debugFillProperties(properties);
    properties->add(std::make_shared<DiagnosticsProperty<BoxConstraints>>(
        "additionalConstraints", 
        _additionalConstraints
    ));
}

bool RenderProxyBoxWithHitTestBehavior::hitTest(BoxHitTestResult& result, const Offset& position) {
    bool hitTarget = false;
    if (RenderBox::getSize().contains(position)) {
        hitTarget = hitTestChildren(result, position) || hitTestSelf(position);
        if (hitTarget || behavior == HitTestBehavior::Translucent) {
            // result.add(BoxHitTestEntry(std::make_shared<RenderProxyBoxWithHitTestBehavior>(this), std::make_shared<Offset>(position)));
        }
    }
    return hitTarget;
}

bool RenderProxyBoxWithHitTestBehavior::hitTestSelf(const Offset& position) {
    return behavior == HitTestBehavior::Opaque;
}

void RenderProxyBoxWithHitTestBehavior::debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) {
    RenderProxyBox::debugFillProperties(properties);
    properties->add(std::make_shared<EnumProperty<HitTestBehavior>>("behavior", behavior, std::nullopt));
}

const std::unordered_set<std::shared_ptr<SemanticsAction>>& RenderSemanticsGestureHandler::getValidActions() const {
    return validActions;
}

void RenderSemanticsGestureHandler::setValidActions(const std::unordered_set<std::shared_ptr<SemanticsAction>>& value) {
    if (value == validActions) {
        return;
    }
    validActions = value;
    markNeedsSemanticsUpdate();
}

GestureTapCallback* RenderSemanticsGestureHandler::getOnTap() const {
    return onTap;
}

void RenderSemanticsGestureHandler::setOnTap(GestureTapCallback* value) {
    if (onTap == value) {
        return;
    }
    bool hadHandler = static_cast<bool>(onTap);
    onTap = value;
    if (static_cast<bool>(value) != hadHandler) {
        markNeedsSemanticsUpdate();
    }
}

GestureLongPressCallback* RenderSemanticsGestureHandler::getOnLongPress() const {
    return onLongPress;
}

void RenderSemanticsGestureHandler::setOnLongPress(GestureLongPressCallback* value) {
    if (onLongPress == value) {
        return;
    }
    bool hadHandler = static_cast<bool>(onLongPress);
    onLongPress = value;
    if (static_cast<bool>(value) != hadHandler) {
        markNeedsSemanticsUpdate();
    }
}

GestureDragUpdateCallback* RenderSemanticsGestureHandler::getOnHorizontalDragUpdate() const {
    return onHorizontalDragUpdate;
}

void RenderSemanticsGestureHandler::setOnHorizontalDragUpdate(GestureDragUpdateCallback* value) {
    if (onHorizontalDragUpdate == value) {
        return;
    }
    bool hadHandler = static_cast<bool>(onHorizontalDragUpdate);
    onHorizontalDragUpdate = value;
    if (static_cast<bool>(value) != hadHandler) {
        markNeedsSemanticsUpdate();
    }
}

GestureDragUpdateCallback* RenderSemanticsGestureHandler::getOnVerticalDragUpdate() const {
    return onVerticalDragUpdate;
}

void RenderSemanticsGestureHandler::setOnVerticalDragUpdate(GestureDragUpdateCallback* value) {
    if (onVerticalDragUpdate == value) {
        return;
    }
    bool hadHandler = static_cast<bool>(onVerticalDragUpdate);
    onVerticalDragUpdate = value;
    if (static_cast<bool>(value) != hadHandler) {
        markNeedsSemanticsUpdate();
    }
}

void RenderSemanticsGestureHandler::describeSemanticsConfiguration(SemanticsConfiguration& config) {
    RenderProxyBoxWithHitTestBehavior::describeSemanticsConfiguration(config);

    if (onTap && isValidAction(SemanticsAction::tap)) {
        config.setOnTap(onTap ? std::optional<VoidCallback>(*onTap) : std::nullopt);
    }
    if (onLongPress && isValidAction(SemanticsAction::longPress)) {
        config.setOnLongPress(onLongPress ? std::optional<VoidCallback>(*onLongPress) : std::nullopt);
    }
    if (onHorizontalDragUpdate) {
        if (isValidAction(SemanticsAction::scrollRight)) {
            RenderSemanticsGestureHandler handler;
            auto onScrollRight = [&handler]() { handler.performSemanticScrollRight(); };
            config.setOnScrollRight(onScrollRight);
        }
        if (isValidAction(SemanticsAction::scrollLeft)) {
            RenderSemanticsGestureHandler handler;
            auto onScrollLeft = [&handler]() { handler.performSemanticScrollLeft(); };
            config.setOnScrollLeft(onScrollLeft);
        }
    }
    if (onVerticalDragUpdate) {
        if (isValidAction(SemanticsAction::scrollUp)) {
            RenderSemanticsGestureHandler handler;
            auto onScrollUp = [&handler]() { handler.performSemanticScrollUp(); };
            config.setOnScrollUp(onScrollUp);
        }
        if (isValidAction(SemanticsAction::scrollDown)) {
            RenderSemanticsGestureHandler handler;
            auto onScrollDown = [&handler]() { handler.performSemanticScrollDown(); };
            config.setOnScrollDown(onScrollDown);
        }
    }
}

bool RenderSemanticsGestureHandler::isValidAction(SemanticsAction action) const {
    auto it = std::find(validActions.begin(), validActions.end(), std::make_shared<SemanticsAction>(action));
    return validActions.empty() || (it != validActions.end());
}

void RenderSemanticsGestureHandler::performSemanticScrollLeft() {
    if (onHorizontalDragUpdate != nullptr) {
        RenderBox renderBox;
        double width = renderBox.getSize().width();
        double height = renderBox.getSize().height();
        const double primaryDelta = width * (-scrollFactor);
        (*onHorizontalDragUpdate)(
            DragUpdateDetails(
                std::nullopt,
                Offset(primaryDelta, 0.0),
                primaryDelta,
                localToGlobal(Offset(width / 2.0, height / 2.0))
            )
        );
    }
}

void RenderSemanticsGestureHandler::performSemanticScrollRight() {
    if (onHorizontalDragUpdate) {
        RenderBox renderBox;
        double width = renderBox.getSize().width();
        double height = renderBox.getSize().height();
        const double primaryDelta = width * scrollFactor;
        (*onHorizontalDragUpdate)(
            DragUpdateDetails(
                std::nullopt,
                Offset(primaryDelta, 0.0),
                primaryDelta,
                localToGlobal(Offset(width / 2.0, height / 2.0))
            )
        );
    }
}

void RenderSemanticsGestureHandler::performSemanticScrollUp() {
    if (onVerticalDragUpdate) {
        RenderBox renderBox;
        double width = renderBox.getSize().width();
        double height = renderBox.getSize().height();
        const double primaryDelta = height * (-scrollFactor);
        (*onVerticalDragUpdate)(
            DragUpdateDetails(
                std::nullopt,
                Offset(0.0, primaryDelta),
                primaryDelta,
                localToGlobal(Offset(width / 2.0, height / 2.0))
            )
        );
    }
}

void RenderSemanticsGestureHandler::performSemanticScrollDown() {
    if (onVerticalDragUpdate) {
        RenderBox renderBox;
        double width = renderBox.getSize().width();
        double height = renderBox.getSize().height();
        const double primaryDelta = height * scrollFactor;
        (*onVerticalDragUpdate)(
            DragUpdateDetails(
                std::nullopt,
                Offset(0.0, primaryDelta),
                primaryDelta,
                localToGlobal(Offset(width / 2.0, height / 2.0))
            )
        );
    }
}

void RenderSemanticsGestureHandler::debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) {
    RenderProxyBoxWithHitTestBehavior::debugFillProperties(properties);
    std::vector<std::string> gestures;
    if (onTap) gestures.push_back("tap");
    if (onLongPress) gestures.push_back("long press");
    if (onHorizontalDragUpdate) gestures.push_back("horizontal scroll");
    if (onVerticalDragUpdate) gestures.push_back("vertical scroll");

    if (gestures.empty()) {
        gestures.push_back("<none>");
    }

    // [TODO] IterableProperty中使用std::any的地方会报错
    // properties->add(std::make_shared<IterableProperty<std::string>>("gestures", gestures));
}

void RenderPointerListener::handleEvent(std::shared_ptr<PointerEvent> event, const HitTestEntry<HitTestTarget>& entry) {
    assert(debugHandleEvent(*event, entry));
    switch (event->getType())
    {
    case PointerEventType::kPointerDown:
        if (onPointerDown) onPointerDown(static_cast<PointerDownEvent&>(*event));
        break;
    case PointerEventType::kPointerMove:
        if (onPointerMove) onPointerMove(static_cast<PointerMoveEvent&>(*event));
        break;
    case PointerEventType::kPointerUp:
        if (onPointerUp) onPointerUp(static_cast<PointerUpEvent&>(*event));
        break;
    case PointerEventType::kPointerHover:
        if (onPointerHover) onPointerHover(static_cast<PointerHoverEvent&>(*event));
        break;
    case PointerEventType::kPointerCancel:
        if (onPointerCancel) onPointerCancel(static_cast<PointerCancelEvent&>(*event));
        break;
    case PointerEventType::kPointerPanZoomStart:
        if (onPointerPanZoomStart) onPointerPanZoomStart(static_cast<PointerPanZoomStartEvent&>(*event));
        break;
    case PointerEventType::kPointerPanZoomUpdate:
        if (onPointerPanZoomUpdate) onPointerPanZoomUpdate(static_cast<PointerPanZoomUpdateEvent&>(*event));
        break;
    case PointerEventType::kPointerPanZoomEnd:
        if (onPointerPanZoomEnd) onPointerPanZoomEnd(static_cast<PointerPanZoomEndEvent&>(*event));
        break;
    case PointerEventType::kPointerSignal:
        if (onPointerSignal) onPointerSignal(static_cast<PointerSignalEvent&>(*event));
        break;
    default:
        break;
    }
}

using eventCallback = std::shared_ptr<std::function<void(const PointerEvent&)>>;
void RenderPointerListener::debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) {
    RenderProxyBoxWithHitTestBehavior::debugFillProperties(properties);
    properties->add(std::make_shared<FlagsSummary<eventCallback>>(
        "listeners",
        std::unordered_map<std::string, std::optional<eventCallback>>{
            {"down", std::nullopt}, // [TODO] onPointerDown
            {"move", std::nullopt}, // [TODO] onPointerMove
            {"up", std::nullopt}, // [TODO] onPointerUp
            {"hover", std::nullopt}, // [TODO] onPointerHover
            {"cancel", std::nullopt}, // [TODO] onPointerCancel
            {"panZoomStart", std::nullopt}, //[TODO] onPointerPanZoomStart
            {"panZoomUpdate", std::nullopt}, // [TODO] onPointerPanZoomUpdate
            {"panZoomEnd", std::nullopt}, // [TODO] onPointerPanZoomEnd
            {"signal", std::nullopt}, // [TODO] onPointerSignal
        },
        std::nullopt
    ));
}

/// Creates a render object that is invisible to hit testing.
RenderIgnorePointer::RenderIgnorePointer(
    std::shared_ptr<RenderBox> child,
    bool ignoring,
    std::optional<bool> ignoringSemantics
) : RenderProxyBox(child), _ignoring(ignoring), _ignoringSemantics(ignoringSemantics) {}

/// Whether this render object is ignored during hit testing.
bool RenderIgnorePointer::getIgnoring() const {
    return _ignoring;
}

void RenderIgnorePointer::setIgnoring(bool value) {
    if (value == _ignoring) {
        return;
    }
    _ignoring = value;
    if (!_ignoringSemantics.has_value()) {
        markNeedsSemanticsUpdate();
    }
}

/// Whether the semantics of this render object is ignored when compiling the semantics tree.
std::optional<bool> RenderIgnorePointer::getIgnoringSemantics() const {
    return _ignoringSemantics;
}

void RenderIgnorePointer::setIgnoringSemantics(std::optional<bool> value) {
    if (value == _ignoringSemantics) {
        return;
    }
    _ignoringSemantics = value;
    markNeedsSemanticsUpdate();
}

bool RenderIgnorePointer::hitTest(BoxHitTestResult& result, const Offset& position) {
    return !getIgnoring() && RenderProxyBox::hitTest(result, position);
}

void RenderIgnorePointer::visitChildrenForSemantics(RenderObjectVisitor visitor) {
    if (_ignoringSemantics.value_or(false)) {
        return;
    }
    RenderProxyBox::visitChildrenForSemantics(visitor);
}

void RenderIgnorePointer::describeSemanticsConfiguration(SemanticsConfiguration& config) {
    RenderProxyBox::describeSemanticsConfiguration(config);
    // Do not block user interactions if _ignoringSemantics is false; otherwise,
    // delegate to _ignoring
    config.isBlockingUserActions = _ignoring && _ignoringSemantics.value_or(true);
}

void RenderIgnorePointer::debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) {
    RenderProxyBox::debugFillProperties(properties);
    properties->add(std::make_shared<DiagnosticsProperty<bool>>("ignoring", _ignoring));
    std::string str = "";
    if (_ignoringSemantics.has_value()) {
        str = "implicitly ";
        str += _ignoringSemantics.value() ? "true" : "false";
    } else {
        str = "null";
    }
    properties->add(std::make_shared<DiagnosticsProperty<bool>>("ignoringSemantics", _ignoringSemantics, str));
}
} // namespace keels