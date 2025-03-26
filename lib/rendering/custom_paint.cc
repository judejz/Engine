#include "flutter/lib/rendering/custom_paint.h"

namespace keels {
CustomPainterSemantics::CustomPainterSemantics(
    std::shared_ptr<Key> key,
    const Rect& rect,
    std::shared_ptr<const SemanticsProperties> properties,
    std::shared_ptr<const Matrix4> transform,
    std::shared_ptr<const std::unordered_set<SemanticsTag>> tags
) :
    key(std::move(key)),
    rect(rect),
    transform(std::move(transform)),
    properties(std::move(properties)),
    tags(std::move(tags))
{}

void CustomPainter::addListener(const std::shared_ptr<VoidCallback>& listener) {
    if (_repaint) {
        _repaint->addListener(listener);
    }
}

void CustomPainter::removeListener(const std::shared_ptr<VoidCallback>& listener) {
    if (_repaint) {
        _repaint->removeListener(listener);
    }
}


std::optional<SemanticsBuilderCallback> CustomPainter::getSemanticsBuilder() const {
    return std::nullopt;
}

bool CustomPainter::shouldRebuildSemantics(CustomPainter* oldDelegate) {
    // FIXME: Missing dynamic type check may cause logic errors, consider Template Method pattern optimization
    return shouldRepaint(oldDelegate);
}


std::optional<bool> CustomPainter::hitTest(const Offset& position) {
    return std::nullopt;
}


std::string CustomPainter::toString() const {
    return getType();
}


std::string CustomPainter::getType() const {
    return "CustomPainter";
}

RenderCustomPaint::RenderCustomPaint(
    std::shared_ptr<RenderBox> child,
    bool isComplex,
    bool willChange,
    std::shared_ptr<CustomPainter> painter,
    std::shared_ptr<CustomPainter> foregroundPainter,
    Size preferredSize
) : RenderProxyBox(child),
    isComplex(isComplex),
    willChange(willChange),
    _painter(std::move(painter)),
    _foregroundPainter(std::move(foregroundPainter)),
    _preferredSize(preferredSize) {}

void RenderCustomPaint::setPainter(std::shared_ptr<CustomPainter> value) {
    if (_painter == value) {
        return;
    }
    auto oldPainter = _painter;
    _painter = std::move(value);
    _didUpdatePainter(_painter, oldPainter);
}

void RenderCustomPaint::setForegroundPainter(std::shared_ptr<CustomPainter> value) {
    if (_foregroundPainter == value) return;
    
    auto oldPainter = _foregroundPainter;
    _foregroundPainter = std::move(value);
    _didUpdatePainter(_foregroundPainter, oldPainter);
}

void RenderCustomPaint::setPreferredSize(Size value) {
    if (_preferredSize == value)
        return;
    _preferredSize = value;
    markNeedsLayout();
}

double RenderCustomPaint::computeMinIntrinsicWidth(double height) {
    if (!getChild()) {
        return std::isfinite(_preferredSize.width()) ? _preferredSize.width() : 0.0;
    }
    return RenderProxyBox::computeMinIntrinsicWidth(height);
}

double RenderCustomPaint::computeMaxIntrinsicWidth(double height) {
    if (!getChild()) {
        return std::isfinite(_preferredSize.width()) ? _preferredSize.width() : 0.0;
    }
    return RenderProxyBox::computeMaxIntrinsicWidth(height);
}

double RenderCustomPaint::computeMinIntrinsicHeight(double width) {
    if (!getChild()) {
        return std::isfinite(_preferredSize.height()) ? _preferredSize.height() : 0.0;
    }
    return RenderProxyBox::computeMinIntrinsicHeight(width);
}

double RenderCustomPaint::computeMaxIntrinsicHeight(double width) {
    if (!getChild()) {
        return std::isfinite(_preferredSize.height()) ? _preferredSize.height() : 0.0;
    }
    return RenderProxyBox::computeMaxIntrinsicHeight(width);
}

void RenderCustomPaint::attach(PipelineOwner* owner) {
    RenderProxyBox::attach(owner);
    if (_painter) {
        // FIXME: Shared_ptr copy may impact performance in hot paths
        _painter->addListener(
            std::make_shared<VoidCallback>([this]() { markNeedsPaint(); }));
    }
    if (_foregroundPainter) {
        _foregroundPainter->addListener(
            std::make_shared<VoidCallback>([this]() { markNeedsPaint(); }));
    }
}

void RenderCustomPaint::detach() {
    if (_painter) {
        _painter->removeListener(
            std::make_shared<VoidCallback>([this]() { markNeedsPaint(); }));
    }
    if (_foregroundPainter) {
        _foregroundPainter->removeListener(
            std::make_shared<VoidCallback>([this]() { markNeedsPaint(); }));
    }
    RenderProxyBox::detach();
}

bool RenderCustomPaint::hitTestChildren(BoxHitTestResult& result, const Offset& position) {
    if (_foregroundPainter) {
        auto test_result = _foregroundPainter->hitTest(position);
        if (test_result.has_value() && test_result.value())
            return true;
    }
    return RenderProxyBox::hitTestChildren(result, position);
}

bool RenderCustomPaint::hitTestSelf(const Offset& position) {
    return _painter && (_painter->hitTest(position).value_or(true));
}

void RenderCustomPaint::performLayout() {
    RenderProxyBox::performLayout();
    markNeedsSemanticsUpdate();
}

Size RenderCustomPaint::computeSizeForNoChild(const BoxConstraints& constraints) {
    return constraints.constrain(_preferredSize);
}

void RenderCustomPaint::paint(PaintingContext& context, const Offset& offset) {
    if (_painter) {
        _paintWithPainter(context.getCanvas(), offset, _painter);
        _setRasterCacheHints(context);
    }

    RenderProxyBox::paint(context, offset);

    if (_foregroundPainter) {
        _paintWithPainter(context.getCanvas(), offset, _foregroundPainter);
        _setRasterCacheHints(context);
    }
}

void RenderCustomPaint::describeSemanticsConfiguration(SemanticsConfiguration& config) {
    RenderProxyBox::describeSemanticsConfiguration(config);

    auto background = _painter ? _painter->getSemanticsBuilder() : std::nullopt;
    _backgroundSemanticsBuilder = background.value_or(nullptr);
    auto foreground = _foregroundPainter ? _foregroundPainter->getSemanticsBuilder() : nullptr;
    _foregroundSemanticsBuilder = foreground.value_or(nullptr);

    config.setIsSemanticBoundary(static_cast<bool>(_backgroundSemanticsBuilder) || 
        static_cast<bool>(_foregroundSemanticsBuilder));
}

void RenderCustomPaint::assembleSemanticsNode(
    SemanticsNode& node,
    SemanticsConfiguration config,
    std::vector<std::shared_ptr<SemanticsNode>> children
) {
    assert((this->getChild() != nullptr || children.empty()) &&
        "RenderCustomPaint has no child but received non-empty children list");

    // FIXME: Potential performance issue when dealing with large semantic trees.
    // Consider using spatial partitioning for semantic updates.
    std::vector<CustomPainterSemantics> backgroundSemantics;
    if (_backgroundSemanticsBuilder) {
        backgroundSemantics = _backgroundSemanticsBuilder(getSize());
    }
    _backgroundSemanticsNodes = _updateSemanticsChildren(
        _backgroundSemanticsNodes,
        backgroundSemantics
    );

    std::vector<CustomPainterSemantics> foregroundSemantics;
    if (_foregroundSemanticsBuilder) {
        foregroundSemantics = _foregroundSemanticsBuilder(getSize());
    }
    _foregroundSemanticsNodes = _updateSemanticsChildren(
        _foregroundSemanticsNodes,
        foregroundSemantics
    );

    std::vector<std::shared_ptr<SemanticsNode>> finalChildren;
    if (!_backgroundSemanticsNodes.empty()) {
        finalChildren.insert(finalChildren.end(),
            _backgroundSemanticsNodes.begin(), _backgroundSemanticsNodes.end());
    }
    finalChildren.insert(finalChildren.end(), children.begin(), children.end());
    if (!_foregroundSemanticsNodes.empty()) {
        finalChildren.insert(finalChildren.end(),
            _foregroundSemanticsNodes.begin(), _foregroundSemanticsNodes.end());
    }

    RenderProxyBox::assembleSemanticsNode(node, config, finalChildren);
}

void RenderCustomPaint::clearSemantics() {
    RenderProxyBox::clearSemantics();
    _backgroundSemanticsNodes.clear();
    _foregroundSemanticsNodes.clear();
}

void RenderCustomPaint::_didUpdatePainter(std::shared_ptr<CustomPainter> newPainter,
                                        std::shared_ptr<CustomPainter> oldPainter) {
    // Check if we need to repaint.
    if (!newPainter) {
        assert(oldPainter); // We should be called only for changes.
        markNeedsPaint();
    } else if (!oldPainter || 
              newPainter->getType() != oldPainter->getType() ||
              newPainter->shouldRepaint(oldPainter.get())) {
        markNeedsPaint();
    }

    if (attached()) {
        if (oldPainter) oldPainter->removeListener(
            std::make_shared<VoidCallback>([this]() { markNeedsPaint(); }));
        if (newPainter) newPainter->addListener(
            std::make_shared<VoidCallback>([this]() { markNeedsPaint(); })
        );
    }

    // Check if we need to rebuild semantics.
    if (!newPainter) {
        assert(oldPainter); // We should be called only for changes.
        if (attached()) {
            markNeedsSemanticsUpdate();
        }
    } else if (oldPainter && 
              (!newPainter || 
               newPainter->getType() != oldPainter->getType() ||
               newPainter->shouldRebuildSemantics(oldPainter.get()))) {
        markNeedsSemanticsUpdate();
    }
}

void RenderCustomPaint::_paintWithPainter(Canvas& canvas, const Offset& offset, const std::shared_ptr<CustomPainter>& painter) {
    int64_t debugPreviousCanvasSaveCount = 0;
    canvas.save();

    bool check = [&]() {
        debugPreviousCanvasSaveCount = canvas.getSaveCount();
        return true;
    }();
    assert(check && "Canvas save count assertion failed");

    if (offset != Offset::zero) {
        canvas.translate(offset.dx(), offset.dy());
    }

    painter->paint(canvas, getSize());

    check = [&]() {
        const int64_t debugNewCanvasSaveCount = canvas.getSaveCount();
        if (debugNewCanvasSaveCount != debugPreviousCanvasSaveCount) {
            // [TODO] support throw exception later
            // throw std::runtime_error(debugNewCanvasSaveCount > debugPreviousCanvasSaveCount 
            //     ? "Unbalanced canvas.save() calls" 
            //     : "Unbalanced canvas.restore() calls");
        }
        return true;
    }();
    // This isn't perfect. For example, we can't catch the case of
    // someone first restoring, then setting a transform or whatnot,
    // then saving.
    // If this becomes a real problem, we could add logic to the
    // Canvas class to lock the canvas at a particular save count
    // such that restore() fails if it would take the lock count
    // below that number.
    assert(check && "Canvas save/restore mismatch");

    canvas.restore();
}

void RenderCustomPaint::_setRasterCacheHints(PaintingContext& context) {
    if (isComplex) {
        context.setIsComplexHint();
    }
    if (willChange) {
        context.setWillChangeHint();
    }
}

std::vector<std::shared_ptr<SemanticsNode>> RenderCustomPaint::_updateSemanticsChildren(
    std::vector<std::shared_ptr<SemanticsNode>> oldSemantics,
    const std::vector<CustomPainterSemantics>& newChildSemantics
) {
    std::vector<std::shared_ptr<SemanticsNode>> oldSemanticsVec = 
      oldSemantics.empty() ? std::vector<std::shared_ptr<SemanticsNode>>() : std::move(oldSemantics);
    const std::vector<CustomPainterSemantics>& newSemanticsVec = newChildSemantics;

    #ifndef NDEBUG
    {
        std::unordered_map<std::shared_ptr<Key>, int64_t> keys;
        std::vector<std::string> information;
        for (size_t i = 0; i < newSemanticsVec.size(); ++i) {
            const auto& child = newSemanticsVec[i];
            if (child.key) {
                if (keys.count(child.key)) {
                    std::stringstream ss;
                    ss << "- duplicate key " << child.key->ToString() << " found at position " << i;
                    information.push_back(ss.str());
                }
                keys[child.key] = i;
            }
        }

        if (!information.empty()) {
            std::string error = "Failed to update the list of CustomPainterSemantics:\n";
            for (const auto& msg : information) {
                error += msg + "\n";
            }
            // [TODO] support throw FlutterError
            // throw std::runtime_error(error);
        }
    }
    #endif

    int64_t newChildrenTop = 0;
    int64_t oldChildrenTop = 0;
    int64_t newChildrenBottom = newSemanticsVec.size() - 1;
    int64_t oldChildrenBottom = oldSemanticsVec.size() - 1;

    std::vector<std::shared_ptr<SemanticsNode>> newChildren(newSemanticsVec.size());

    // Update the top of the list.
    while (oldChildrenTop <= oldChildrenBottom && newChildrenTop <= newChildrenBottom) {
        auto& oldChild = oldSemanticsVec[oldChildrenTop];
        const auto& newSemantics = newSemanticsVec[newChildrenTop];
        if (!_canUpdateSemanticsChild(oldChild, newSemantics)) break;
        newChildren[newChildrenTop] = _updateSemanticsChild(oldChild, newSemantics);
        ++newChildrenTop;
        ++oldChildrenTop;
    }

    // Scan the bottom of the list.
    while (oldChildrenTop <= oldChildrenBottom && newChildrenTop <= newChildrenBottom) {
        auto& oldChild = oldSemanticsVec[oldChildrenBottom];
        const auto& newChild = newSemanticsVec[newChildrenBottom];
        if (!_canUpdateSemanticsChild(oldChild, newChild)) break;
        --oldChildrenBottom;
        --newChildrenBottom;
    }

    struct KeyPointerLess {
        bool operator()(const Key* lhs, const Key* rhs) const {
            return lhs < rhs;
        }
    };

    // Scan the old children in the middle of the list.
    const bool haveOldChildren = oldChildrenTop <= oldChildrenBottom;
    std::map<const Key*, std::shared_ptr<SemanticsNode>, KeyPointerLess> oldKeyedChildren;

    if (haveOldChildren) {
        while (oldChildrenTop <= oldChildrenBottom) {
          auto& oldChild = oldSemanticsVec[oldChildrenTop];
          if (oldChild->key) {
            oldKeyedChildren[oldChild->key.get()] = oldChild;
          }
          ++oldChildrenTop;
        }
      }

    // Update the middle of the list.
    while (newChildrenTop <= newChildrenBottom) {
        std::shared_ptr<SemanticsNode> oldChild;
        const auto& newSemantics = newSemanticsVec[newChildrenTop];

        if (haveOldChildren && newSemantics.key) {
            const Key* key = newSemantics.key.get();
            auto it = oldKeyedChildren.find(key);
            if (it != oldKeyedChildren.end()) {
                oldChild = it->second;
                if (!_canUpdateSemanticsChild(oldChild, newSemantics)) {
                    // we found a match!
                    // remove it from oldKeyedChildren so we don't unsync it later
                    oldChild.reset();
                } else {
                    // Not a match, let's pretend we didn't see it for now.
                    oldKeyedChildren.erase(it);
                }
            }
        }

        auto newChild = _updateSemanticsChild(oldChild, newSemantics);
        newChildren[newChildrenTop] = std::move(newChild);
        ++newChildrenTop;
    }

    // We've scanned the whole list.
    assert(oldChildrenTop == oldChildrenBottom + 1);
    assert(newChildrenTop == newChildrenBottom + 1);
    assert(newChildSemantics.size() - newChildrenTop == oldSemantics.size() - oldChildrenTop);
    newChildrenBottom = newChildSemantics.size() - 1;
    oldChildrenBottom = oldSemantics.size() - 1;

    // Update the bottom of the list.
    while (oldChildrenTop <= oldChildrenBottom && newChildrenTop <= newChildrenBottom) {
        auto& oldChild = oldSemanticsVec[oldChildrenTop];
        const auto& newSemantics = newSemanticsVec[newChildrenTop];
        assert(_canUpdateSemanticsChild(oldChild, newSemantics));
        newChildren[newChildrenTop] = _updateSemanticsChild(oldChild, newSemantics);
        ++newChildrenTop;
        ++oldChildrenTop;
    }

    // FIXME: Potential performance issue when processing large lists due to 
    // multiple passes over the vectors. Consider optimizing with single-pass
    // algorithm for very large datasets.

    return newChildren;
}

bool RenderCustomPaint::_canUpdateSemanticsChild(
    const std::shared_ptr<SemanticsNode>& oldChild,
    const CustomPainterSemantics& newSemantics
) {
    return oldChild->key == newSemantics.key;
}

std::shared_ptr<SemanticsNode> RenderCustomPaint::_updateSemanticsChild(
    std::shared_ptr<SemanticsNode> oldChild,
    const CustomPainterSemantics& newSemantics
) {
    assert(!oldChild || _canUpdateSemanticsChild(oldChild, newSemantics));
    auto node = oldChild ? oldChild : std::make_shared<SemanticsNode>(
        newSemantics.key,
        std::nullopt
    );
    
    const auto& properties = newSemantics.properties;
    SemanticsConfiguration config;

    if (properties->sortKey.has_value()) {
        config.setSortKey(properties->sortKey.value());
    }
    if (properties->checked.has_value()) {
        config.setIsChecked(properties->checked.value());
    }
    if (properties->mixed.has_value()) {
        config.setIsCheckStateMixed(properties->mixed.value());
    }
    if (properties->selected.has_value()) {
        config.setIsSelected(properties->selected.value());
    }
    if (properties->button.has_value()) {
        config.setIsButton(properties->button.value());
    }
    if (properties->expanded.has_value()) {
        config.setIsExpanded(properties->expanded.value());
    }
    if (properties->link.has_value()) {
        config.setIsLink(properties->link.value());
    }
    if (properties->textField.has_value()) {
        config.setIsTextField(properties->textField.value());
    }
    if (properties->slider.has_value()) {
        config.setIsSlider(properties->slider.value());
    }
    if (properties->keyboardKey.has_value()) {
        config.setIsKeyboardKey(properties->keyboardKey.value());
    }
    if (properties->readOnly.has_value()) {
        config.setIsReadOnly(properties->readOnly.value());
    }
    if (properties->focusable.has_value()) {
        config.setIsFocusable(properties->focusable.value());
    }
    if (properties->focused.has_value()) {
        config.setIsFocused(properties->focused.value());
    }
    if (properties->enabled.has_value()) {
        config.setIsEnabled(properties->enabled.value());
    }
    if (properties->inMutuallyExclusiveGroup.has_value()) {
        config.setIsInMutuallyExclusiveGroup(properties->inMutuallyExclusiveGroup.value());
    }
    if (properties->obscured.has_value()) {
        config.setIsObscured(properties->obscured.value());
    }
    if (properties->multiline.has_value()) {
        config.setIsMultiline(properties->multiline.value());
    }
    if (properties->hidden.has_value()) {
        config.setIsHidden(properties->hidden.value());
    }
    if (properties->header.has_value()) {
        config.setIsHeader(properties->header.value());
    }
    if (properties->scopesRoute.has_value()) {
        config.setScopesRoute(properties->scopesRoute.value());
    }
    if (properties->namesRoute.has_value()) {
        config.setNamesRoute(properties->namesRoute.value());
    }
    if (properties->liveRegion.has_value()) {
        config.setLiveRegion(properties->liveRegion.value());
    }
    if (properties->maxValueLength.has_value()) {
        config.setMaxValueLength(properties->maxValueLength.value());
    }
    if (properties->currentValueLength.has_value()) {
        config.setCurrentValueLength(properties->currentValueLength.value());
    }
    if (properties->toggled.has_value()) {
        config.setIsToggled(properties->toggled.value());
    }
    if (properties->image.has_value()) {
        config.setIsImage(properties->image.value());
    }
    if (properties->label.has_value()) {
        config.setAttributedLabel(AttributedString(properties->label.value()));
    }
    if (properties->value.has_value()) {
        config.setAttributedValue(AttributedString(properties->value.value()));
    }
    if (properties->increasedValue.has_value()) {
        config.setAttributedIncreasedValue(AttributedString(properties->increasedValue.value()));
    }
    if (properties->decreasedValue.has_value()) {
        config.setAttributedDecreasedValue(AttributedString(properties->decreasedValue.value()));
    }
    if (properties->hint.has_value()) {
        config.setAttributedHint(AttributedString(properties->hint.value()));
    }
    if (properties->textDirection.has_value()) {
        config.setTextDirection(properties->textDirection.value());
    }
    if (properties->onTap.has_value()) {
        config.setOnTap(properties->onTap.value());
    }
    if (properties->onLongPress.has_value()) {
        config.setOnLongPress(properties->onLongPress.value());
    }
    if (properties->onScrollLeft.has_value()) {
        config.setOnScrollLeft(properties->onScrollLeft.value());
    }
    if (properties->onScrollRight.has_value()) {
        config.setOnScrollRight(properties->onScrollRight.value());
    }
    if (properties->onScrollUp.has_value()) {
        config.setOnScrollUp(properties->onScrollUp.value());
    }
    if (properties->onScrollDown.has_value()) {
        config.setOnScrollDown(properties->onScrollDown.value());
    }
    if (properties->onIncrease.has_value()) {
        config.setOnIncrease(properties->onIncrease.value());
    }
    if (properties->onDecrease.has_value()) {
        config.setOnDecrease(properties->onDecrease.value());
    }
    if (properties->onCopy.has_value()) {
        config.setOnCopy(properties->onCopy.value());
    }
    if (properties->onCut.has_value()) {
        config.setOnCut(properties->onCut.value());
    }
    if (properties->onPaste.has_value()) {
        config.setOnPaste(properties->onPaste.value());
    }
    if (properties->onMoveCursorForwardByCharacter.has_value()) {
        config.setOnMoveCursorForwardByCharacter(properties->onMoveCursorForwardByCharacter.value());
    }
    if (properties->onMoveCursorBackwardByCharacter.has_value()) {
        config.setOnMoveCursorBackwardByCharacter(properties->onMoveCursorBackwardByCharacter.value());
    }
    if (properties->onMoveCursorForwardByWord.has_value()) {
        config.setOnMoveCursorForwardByWord(properties->onMoveCursorForwardByWord.value());
    }
    if (properties->onMoveCursorBackwardByWord.has_value()) {
        config.setOnMoveCursorBackwardByWord(properties->onMoveCursorBackwardByWord.value());
    }
    if (properties->onSetSelection.has_value()) {
        config.setOnSetSelection(properties->onSetSelection.value());
    }
    if (properties->onSetText.has_value()) {
        config.setOnSetText(properties->onSetText.value());
    }
    if (properties->onDidGainAccessibilityFocus.has_value()) {
        config.setOnDidGainAccessibilityFocus(properties->onDidGainAccessibilityFocus.value());
    }
    if (properties->onDidLoseAccessibilityFocus.has_value()) {
        config.setOnDidLoseAccessibilityFocus(properties->onDidLoseAccessibilityFocus.value());
    }
    if (properties->onDismiss.has_value()) {
        config.setOnDismiss(properties->onDismiss.value());
    }

    node->updateWith(std::make_shared<SemanticsConfiguration>(config), {});
    node->setRect(newSemantics.rect);
    node->setTransform(
        newSemantics.transform ? 
            std::optional<Matrix4>(*newSemantics.transform) : 
            std::nullopt
    );
    node->tags = std::set<SemanticsTag>(
        newSemantics.tags->begin(), 
        newSemantics.tags->end()
    );
    
    return node;
}
} // namespace keels