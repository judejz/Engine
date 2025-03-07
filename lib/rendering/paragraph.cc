#include "paragraph.h"
#include "flutter/lib/gestures/tap.h"
#include "flutter/lib/gestures/multitap.h"
#include "flutter/lib/gestures/long_press.h"
#include "flutter/lib/painting/text_span.h"
#include "debug.h"
#include "flutter/lib/painting/matrix_utils.h"
#include "layout_helper.h"

namespace keels {
PlaceholderSpanIndexSemanticsTag::PlaceholderSpanIndexSemanticsTag(int64_t index)
    : SemanticsTag("PlaceholderSpanIndexSemanticsTag(" + std::to_string(index) + ")"), index(index) {}

// Equality operator.
bool PlaceholderSpanIndexSemanticsTag::operator==(const PlaceholderSpanIndexSemanticsTag& other) const {
    return index == other.index;
}

// Hash function for the tag.
size_t PlaceholderSpanIndexSemanticsTag::getHashCode() const {
    return std::hash<int64_t>{}(index) ^ std::hash<std::string>{}("PlaceholderSpanIndexSemanticsTag");
}

// The offset at which to paint the child in the parent's coordinate system.
std::shared_ptr<Offset> TextParentData::getOffset() const {
    return _offset;
}

// Detaches the child from its parent.
void TextParentData::detach() {
    span = nullptr;
    _offset = nullptr;
    ParentData::detach(); // Call base class implementation
}

/// Returns a string representation of this object.
std::string TextParentData::toString() const {
    std::string result = "widget: ";
    result += (span ? "PlaceholderSpan" : "null");
    result += ", ";
    result += (_offset == nullptr ? "not laid out" : "offset: " + _offset->toString());
    return result;
}

// Sets up the parent data for the given child.
// [FIXME] : dynamic_pointer_cast可能没开rtti，暂时用虚函数getType()判断
void RenderInlineChildrenContainerDefaults::setupParentData(const std::shared_ptr<RenderObject>& child) {
    if (child->parentData->getType() != "TextParentData") {
        child->parentData = std::make_shared<TextParentData>();
    }
}

// Helper function to layout a single child.
// [FIXME] : dynamic_pointer_cast可能没开rtti
PlaceholderDimensions RenderInlineChildrenContainerDefaults::_layoutChild(std::shared_ptr<RenderBox> child, double maxWidth, ChildLayouter layoutChild) {
    auto parentData = std::static_pointer_cast<TextParentData>(child->parentData);
    auto span = parentData->span;
    assert(span != nullptr);

    if (span == nullptr) {
        return PlaceholderDimensions::empty;
    }

    Size size = layoutChild(child, BoxConstraints(0.0, maxWidth));
    return PlaceholderDimensions(
        size, span->alignment(),
        span->alignment() == PlaceholderAlignment::BASELINE
            ? child->getDistanceToBaseline(span->baseline().value()).value_or(0.0) : 0.0,
        span->baseline().value()
    );
}

// Computes the layout for every inline child using the given `layoutChild`
// function and the `maxWidth` constraint.
// firstChild在ContainerRenderObjectMixin
std::vector<PlaceholderDimensions> RenderInlineChildrenContainerDefaults::layoutInlineChildren(double maxWidth, ChildLayouter layoutChild) {
    std::vector<PlaceholderDimensions> dimensions;
    for (auto child = getFirstChild(); child != nullptr; child = childAfter(child)) {
        dimensions.push_back(_layoutChild(child, maxWidth, layoutChild));
    }
    return dimensions;
}

// Positions each inline child according to the coordinates provided in the
// `boxes` list.
// [FIXME] : dynamic_pointer_cast rtti
void RenderInlineChildrenContainerDefaults::positionInlineChildren(const std::vector<TextBox>& boxes) {
    auto child = getFirstChild();
    for (const auto& box : boxes) {
        if (child == nullptr) {
            assert(false && "The length of boxes should be less than or equal to childCount");
            return;
        }
        auto textParentData = std::static_pointer_cast<TextParentData>(child->parentData);
        // parentData->setOffset(Offset(box.left, box.top));
        textParentData->_offset = std::make_shared<Offset>(box.left, box.top);
        child = childAfter(child);
    }
    while (child != nullptr) {
        auto textParentData = std::static_pointer_cast<TextParentData>(child->parentData);
        textParentData->_offset = nullptr;
        child = childAfter(child);
    }
}

// Applies the transform that would be applied when painting the given child
// to the given matrix.
// [FIXME] : dynamic_pointer_cast rtti
void RenderInlineChildrenContainerDefaults::defaultApplyPaintTransform(RenderObject* child, Matrix4& transform) {
    auto childParentData = std::static_pointer_cast<TextParentData>(child->parentData);
    auto offset = childParentData->getOffset();
    if (offset == nullptr) {
        transform.zero();  // 原为transform.setZero();
    } else {
        transform.translate(offset->dx(), offset->dy());
    }
}

// Paints each inline child.
// [FIXME] : dynamic_pointer_cast rtti
void RenderInlineChildrenContainerDefaults::paintInlineChildren(PaintingContext& context, const Offset& offset) {
    for (auto child = getFirstChild(); child != nullptr; child = childAfter(child)) {
        auto childParentData = std::static_pointer_cast<TextParentData>(child->parentData);
        auto childOffset = childParentData->getOffset();
        if (childOffset == nullptr) {
            return;
        }
        context.paintChild(*child, *childOffset + offset);
    }
}

// Performs a hit test on each inline child.
bool RenderInlineChildrenContainerDefaults::hitTestInlineChildren(BoxHitTestResult& result, const Offset& position) {
    for (auto child = getFirstChild(); child != nullptr; child = childAfter(child)) {
        auto childParentData = std::static_pointer_cast<TextParentData>(child->parentData);
        auto childOffset = childParentData->getOffset();
        if (childOffset == nullptr) {
            return false;
        }
        bool isHit = result.addWithPaintOffset(childOffset, position,
            [child](BoxHitTestResult& result, const Offset& transformed) {
                return child->hitTest(result, transformed);
            });
        if (isHit) {
            return true;
        }
    }
    return false;
}

const std::string RenderParagraph::_placeholderCharacter = std::string(
    1, static_cast<char>(PlaceholderSpan::kPlaceholderCodeUnit));

RenderParagraph::RenderParagraph(
    std::shared_ptr<InlineSpan> text,
    TextAlign textAlign,
    TextDirection textDirection,
    bool softWrap,
    TextOverflow overflow,
    double textScaleFactor,
    const std::shared_ptr<TextScaler> &textScaler,
    int64_t maxLines,
    std::shared_ptr<Locale> locale,
    std::shared_ptr<StrutStyle> strutStyle,
    TextWidthBasis textWidthBasis,
    std::shared_ptr<TextHeightBehavior> textHeightBehavior,
    std::vector<std::shared_ptr<RenderBox>> children,
    std::shared_ptr<Color> selectionColor,
    std::shared_ptr<SelectionRegistrar> registrar
) : RelayoutWhenSystemFontsChangeMixin(this) {
    assert(text->debugAssertIsValid());
    assert(maxLines == -1 || maxLines > 0);
    assert(*textScaler == *TextScaler::noScaling() || textScaleFactor == 1.0);
    _softWrap = softWrap;
    _overflow = overflow;
    _selectionColor = selectionColor;
    _textPainter = std::make_shared<TextPainter>(
        text,
        textAlign,
        textDirection,
        1.0,
        *textScaler == *TextScaler::noScaling() ? 
                        std::static_pointer_cast<TextScaler>(std::make_shared<LinearTextScaler>(textScaleFactor)) : 
                        textScaler,
        maxLines,
        overflow == TextOverflow::ELLIPSIS ? std::make_shared<std::string>(_kEllipsis) : nullptr,
        locale,
        strutStyle,
        textWidthBasis,
        textHeightBehavior
    );
    addAll(children);
    this->setRegistrar(registrar);
}

RenderParagraph::~RenderParagraph() {
    _removeSelectionRegistrarSubscription();
    _disposeSelectableFragments();
    _textPainter->dispose();
    if (_textIntrinsicsCache) {
        _textIntrinsicsCache->dispose();
    }
}

std::shared_ptr<InlineSpan> RenderParagraph::getText() const {
    return _textPainter->getText();
}

void RenderParagraph::setText(std::shared_ptr<InlineSpan> value) {
    switch (_textPainter->getText()->compareTo(*value)) {
        case RenderComparison::IDENTICAL:
            return;
        case RenderComparison::METADATA:
            _textPainter->setText(value);
            _cachedCombinedSemanticsInfos = {};
            RenderObject::markNeedsSemanticsUpdate();  // class RenderObject
            break;
        case RenderComparison::PAINT:
            _textPainter->setText(value);
            _cachedAttributedLabels = {};
            _canComputeIntrinsicsCached = std::nullopt;
            _cachedCombinedSemanticsInfos = {};
            RenderObject::markNeedsPaint();
            RenderObject::markNeedsSemanticsUpdate();
            break;
        case RenderComparison::LAYOUT:
            _textPainter->setText(value);
            _overflowShader = nullptr;
            _cachedAttributedLabels = {};
            _cachedCombinedSemanticsInfos = {};
            _canComputeIntrinsicsCached = std::nullopt;
            markNeedsLayout();
            _removeSelectionRegistrarSubscription();
            _disposeSelectableFragments();
            _updateSelectionRegistrarSubscription();
            break;
    }
}

std::vector<TextSelection> RenderParagraph::getSelections() const {
    if (_lastSelectableFragments.empty()) {
        return {};
    }
    std::vector<TextSelection> results;
    for (const auto& fragment : _lastSelectableFragments) {
        if (fragment->_textSelectionStart != std::nullopt && fragment->_textSelectionEnd != std::nullopt) {
            results.emplace_back(
                TextSelection(fragment->_textSelectionStart.value().getOffset(),
                fragment->_textSelectionEnd.value().getOffset())
            );
        }
    }
    return results;
}

std::shared_ptr<SelectionRegistrar> RenderParagraph::getRegistrar() const {
    return _registrar;
}

void RenderParagraph::setRegistrar(std::shared_ptr<SelectionRegistrar> value) {
    if (value == _registrar) {
        return;
    }
    _removeSelectionRegistrarSubscription();
    _disposeSelectableFragments();
    _registrar = value;
    _updateSelectionRegistrarSubscription();
}

bool RenderParagraph::alwaysNeedsCompositing() const {
    return !_lastSelectableFragments.empty();
}

void RenderParagraph::markNeedsLayout() {
    if (!_lastSelectableFragments.empty()) {
        for (const auto& fragment : _lastSelectableFragments) {
            fragment->didChangeParagraphLayout();
        }
    }
    RenderBox::markNeedsLayout();
}

void RenderParagraph::dispose() {
    _removeSelectionRegistrarSubscription();
    _disposeSelectableFragments();
    _textPainter->dispose();
    if (_textIntrinsicsCache) {
        _textIntrinsicsCache->dispose();
    }
    RenderBox::dispose();
}

std::shared_ptr<TextAlign> RenderParagraph::getTextAlign() const {
    return std::make_shared<TextAlign>(_textPainter->getTextAlign());
}

void RenderParagraph::setTextAlign(TextAlign value) {
    if (_textPainter->getTextAlign() == value) {
        return;
    }
    _textPainter->setTextAlign(value);
    RenderObject::markNeedsPaint();
}

TextDirection RenderParagraph::getTextDirection() const {
    return _textPainter->getTextDirection();
}

void RenderParagraph::setTextDirection(TextDirection value) {
    if (_textPainter->getTextDirection() == value) {
        return;
    }
    _textPainter->setTextDirection(value);
    markNeedsLayout();
}

bool RenderParagraph::getSoftWrap() const {
    return _softWrap;
}

void RenderParagraph::setSoftWrap(bool value) {
    if (_softWrap == value) {
        return;
    }
    _softWrap = value;
    markNeedsLayout();
}

TextOverflow RenderParagraph::getOverflow() const {
    return _overflow;
}

void RenderParagraph::setOverflow(TextOverflow value) {
    if (_overflow == value) {
        return;
    }
    _overflow = value;
    _textPainter->setEllipsis(value == TextOverflow::ELLIPSIS ? std::make_shared<std::string>(_kEllipsis) : nullptr);
    markNeedsLayout();
}

double RenderParagraph::getTextScaleFactor() const {
    return _textPainter->getTextScaleFactor();
}

void RenderParagraph::setTextScaleFactor(double value) {
    setTextScaler(std::static_pointer_cast<TextScaler>(std::make_shared<LinearTextScaler>(value)));
}

const std::shared_ptr<TextScaler> RenderParagraph::getTextScaler() const {
    return _textPainter->getTextScaler();
}

void RenderParagraph::setTextScaler(const std::shared_ptr<TextScaler> &value) {
    _textPainter->setTextScaler(value);
    _overflowShader = nullptr;
    markNeedsLayout();
}

int64_t RenderParagraph::getMaxLines() const {
    return _textPainter->getMaxLines();
}

void RenderParagraph::setMaxLines(int64_t value) {
    assert(value == -1 || value > 0);
    if (_textPainter->getMaxLines() == value) {
        return;
    }
    _textPainter->setMaxLines(value);
    _overflowShader = nullptr;
    markNeedsLayout();
}

std::shared_ptr<Locale> RenderParagraph::getLocale() const {
    return _textPainter->getLocale();
}

void RenderParagraph::setLocale(std::shared_ptr<Locale> value) {
    if (_textPainter->getLocale() == value) {
        return;
    }
    _textPainter->setLocale(value);
    _overflowShader = nullptr;
    markNeedsLayout();
}

std::shared_ptr<StrutStyle> RenderParagraph::getStrutStyle() const {
    return _textPainter->getStrutStyle();
}

void RenderParagraph::setStrutStyle(std::shared_ptr<StrutStyle> value) {
    if (_textPainter->getStrutStyle() == value) {
        return;
    }
    _textPainter->setStrutStyle(value);
    _overflowShader = nullptr;
    markNeedsLayout();
}

std::shared_ptr<TextWidthBasis> RenderParagraph::getTextWidthBasis() const {
    return std::make_shared<TextWidthBasis>(_textPainter->getTextWidthBasis());
}

void RenderParagraph::setTextWidthBasis(std::shared_ptr<TextWidthBasis> value) {
    if (_textPainter->getTextWidthBasis() == *value) {
        return;
    }
    _textPainter->setTextWidthBasis(*value);
    _overflowShader = nullptr;
    markNeedsLayout();
}

std::shared_ptr<TextHeightBehavior> RenderParagraph::getTextHeightBehavior() const {
    return _textPainter->getTextHeightBehavior();
}

void RenderParagraph::setTextHeightBehavior(std::shared_ptr<TextHeightBehavior> value) {
    if (_textPainter->getTextHeightBehavior() == value) {
        return;
    }
    _textPainter->setTextHeightBehavior(value);
    _overflowShader = nullptr;
    markNeedsLayout();
}

std::shared_ptr<Color> RenderParagraph::getSelectionColor() const {
    return _selectionColor;
}

void RenderParagraph::setSelectionColor(std::shared_ptr<Color> value) {
    if (_selectionColor == value) {
        return;
    }
    _selectionColor = value;
    if (!_lastSelectableFragments.empty() && std::any_of(_lastSelectableFragments.begin(), _lastSelectableFragments.end(), [](std::shared_ptr<_SelectableFragment> fragment) {
        return fragment->getValue().hasSelection();
    })) {
        RenderObject::markNeedsPaint();
    }
}

Offset RenderParagraph::_getOffsetForPosition(const TextPosition& position) {
    return getOffsetForCaret(position, Rect::zero) + Offset(0, getFullHeightForCaret(position));
}

double RenderParagraph::computeMinIntrinsicWidth(double height) {
    if (!_canComputeIntrinsics()) {
        return 0.0;
    }
    auto placeholderDimensions = layoutInlineChildren(
        std::numeric_limits<double>::infinity(),
        [](std::shared_ptr<RenderBox> child, BoxConstraints constraints) {
            return Size(child->getMinIntrinsicWidth(std::numeric_limits<double>::infinity()), 0.0);
        }
    );

    _textIntrinsicsCache->setPlaceholderDimensions(placeholderDimensions);
    _textIntrinsicsCache->layout();
    return _textIntrinsicsCache->minIntrinsicWidth();
}

double RenderParagraph::computeMaxIntrinsicWidth(double height) {
    if (!_canComputeIntrinsics()) {
        return 0.0;
    }
    auto placeholderDimensions = layoutInlineChildren(
        std::numeric_limits<double>::infinity(),
        // Height and baseline is irrelevant as all text will be laid
        // out in a single line. Therefore, using 0.0 as a dummy for the height.
        [](std::shared_ptr<RenderBox> child, BoxConstraints constraints) {
            return Size(child->getMaxIntrinsicWidth(std::numeric_limits<double>::infinity()), 0.0);
        }
    );

    _textIntrinsicsCache->setPlaceholderDimensions(placeholderDimensions);
    _textIntrinsicsCache->layout();
    return _textIntrinsicsCache->maxIntrinsicWidth();
}

double RenderParagraph::_computeIntrinsicHeight(double width) {
    if (!_canComputeIntrinsics()) {
        return 0.0;
    }

    _textIntrinsicsCache->setPlaceholderDimensions(layoutInlineChildren(width, ChildLayoutHelper::dryLayoutChild));
    _textIntrinsicsCache->layout(width, _adjustMaxWidth(width));
    return _textIntrinsicsCache->height();
}

double RenderParagraph::computeMinIntrinsicHeight(double width) {
    return _computeIntrinsicHeight(width);
}

double RenderParagraph::computeMaxIntrinsicHeight(double width) {
    return _computeIntrinsicHeight(width);
}

std::optional<double> RenderParagraph::computeDistanceToActualBaseline(TextBaseline baseline) {
    assert(!debugNeedsLayout());  // RenderObject
    assert(constraints()->debugAssertIsValid());
    auto curConstraint = constraints();
    auto boxConstraint = std::static_pointer_cast<const BoxConstraints>(curConstraint);
    _layoutTextWithConstraints(*boxConstraint);
    // [TODO] :(garyq): Since our metric for ideographic baseline is currently
    // inaccurate and the non-alphabetic baselines are based off of the
    // alphabetic baseline, we use the alphabetic for now to produce correct
    // layouts. We should eventually change this back to pass the `baseline`
    // property when the ideographic baseline is properly implemented
    // (https://github.com/flutter/flutter/issues/22625).
    return _textPainter->computeDistanceToActualBaseline(TextBaseline::ALPHABETIC);
}

bool RenderParagraph::_canComputeDryLayoutForInlineWidgets() {
    // Dry layout cannot be calculated without a full layout for
    // alignments that require the baseline (baseline, aboveBaseline,
    // belowBaseline).
    return getText()->visitChildren([&](std::shared_ptr<InlineSpan> span) {
        if (span->getType() != SpanType::Placeholder) {
            return true;
        }
        bool tmp = false;
        switch (std::static_pointer_cast<PlaceholderSpan>(span)->alignment()) {
            case PlaceholderAlignment::TOP:
            case PlaceholderAlignment::MIDDLE:
            case PlaceholderAlignment::BOTTOM:
                tmp = true;
                break;
            default:
                break;
        }
        return tmp;
    });
}

bool RenderParagraph::_canComputeIntrinsics() {
    if (_canComputeIntrinsicsCached == std::nullopt) {
        _canComputeIntrinsicsCached = _canComputeDryLayoutForInlineWidgets();
    }
    bool returnValue = _canComputeIntrinsicsCached.value();
    assert(returnValue || RenderObject::debugCheckingIntrinsics);
    return returnValue;
}

bool RenderParagraph::hitTestSelf(const Offset& position) {
    return true;
}

bool RenderParagraph::hitTestChildren(BoxHitTestResult& result, const Offset& position) {
    auto glyph = _textPainter->getClosestGlyphForOffset(position);
    // The hit-test can't fall through the horizontal gaps between visually
    // adjacent characters on the same line, even with a large letter-spacing or
    // text justification, as graphemeClusterLayoutBounds.width is the advance
    // width to the next character, so there's no gap between their
    // graphemeClusterLayoutBounds rects.
    auto spanHit = glyph && glyph->graphemeClusterLayoutBounds.contains(position)
        ? _textPainter->getText()->getSpanForPosition(TextPosition(glyph->graphemeClusterCodeUnitRange.start))
        : nullptr;
    if (spanHit && spanHit->isHitTestTarget()) { // [FIXME] 暂时给InlineSpan及其子类添加了虚函数isHitTestTarget进行判断
        std::shared_ptr<HitTestTarget> span = nullptr;
        if (spanHit->getType() == SpanType::Text) {
            auto tmp = std::static_pointer_cast<TextSpan>(spanHit);
            span = std::static_pointer_cast<HitTestTarget>(tmp);
        }
        auto hitTestEntry = HitTestEntry(span);
        result.add(hitTestEntry);
        return true;
    }
    return hitTestInlineChildren(result, position);
}

bool RenderParagraph::getDebugHasOverflowShader() {
    return _overflowShader != nullptr;
}

void RenderParagraph::systemFontsDidChange() {
    RelayoutWhenSystemFontsChangeMixin::systemFontsDidChange();
    _textPainter->markNeedsLayout();
}

Size RenderParagraph::computeDryLayout(const Constraints& constraints) {
    if (!_canComputeIntrinsics()) {
        // [TODO] : RenderBox中的debugCannotComputeDryLayout暂未实现
        // assert(debugCannotComputeDryLayout(
        //     "Dry layout not available for alignments that require baseline.",
        // ));
        return Size::zero;
    }
    const BoxConstraints& boxConstraints = static_cast<const BoxConstraints&>(constraints);
    _getTextIntrinsics()->setPlaceholderDimensions(layoutInlineChildren(boxConstraints.maxWidth, ChildLayoutHelper::dryLayoutChild));
    _getTextIntrinsics()->layout(boxConstraints.minWidth, _adjustMaxWidth(boxConstraints.maxWidth));
    Size size = _getTextIntrinsics()->size();
    return boxConstraints.constrain(size);
}

// [TODO] : depend on ui.Gradient.linear()
void RenderParagraph::performLayout() {
    auto constraints = this->constraints();
    auto boxConstraint = std::static_pointer_cast<const BoxConstraints>(constraints);
    _placeholderDimensions = layoutInlineChildren(boxConstraint->maxWidth, ChildLayoutHelper::layoutChild);
    _layoutTextWithConstraints(*boxConstraint);
    positionInlineChildren(_textPainter->getInlinePlaceholderBoxes());

    // We grab _textPainter.size and _textPainter.didExceedMaxLines here because
    // assigning to `size` will trigger us to validate our intrinsic sizes,
    // which will change _textPainter's layout because the intrinsic size
    // calculations are destructive. Other _textPainter state will also be
    // affected. See also RenderEditable which has a similar issue.
    auto textSize = _textPainter->size();
    auto textDidExceedMaxLines = _textPainter->getDidExceedMaxLines();
    setSize(boxConstraint->constrain(textSize));

    bool didOverflowHeight = getSize().height() < textSize.height() || textDidExceedMaxLines;
    bool didOverflowWidth = getSize().width() < textSize.width();
    // TODO(abarth): We're only measuring the sizes of the line boxes here. If
    // the glyphs draw outside the line boxes, we might think that there isn't
    // visual overflow when there actually is visual overflow. This can become
    // a problem if we start having horizontal overflow and introduce a clip
    // that affects the actual (but undetected) vertical overflow.
    bool hasVisualOverflow = didOverflowWidth || didOverflowHeight;
    if (hasVisualOverflow) {
        switch (_overflow) {
            case TextOverflow::VISIBLE:
                _needsClipping = false;
                _overflowShader = nullptr;
                break;
            case TextOverflow::CLIP:
            case TextOverflow::ELLIPSIS:
                _needsClipping = true;
                _overflowShader = nullptr;
                break;
            case TextOverflow::FADE: {
                _needsClipping = true;
                auto fadeSizePainter = TextPainter(
                    std::make_shared<TextSpan>(
                        "\u2026",
                        std::nullopt,
                        _textPainter->getText()->style()),
                    TextAlign::START,
                    _textPainter->getTextDirection(),
                    1.0,
                    _textPainter->getTextScaler(),
                    -1,
                    nullptr,
                    _textPainter->getLocale()
                );
                fadeSizePainter.layout();
                if (didOverflowWidth) {
                    auto fadeStart = _textPainter->getTextDirection() == TextDirection::RTL
                        ? fadeSizePainter.width()
                        : getSize().width() - fadeSizePainter.width();
                    auto fadeEnd = _textPainter->getTextDirection() == TextDirection::RTL
                        ? 0.0
                        : getSize().width();
                    // [TODO] : depend on ui.Gradient.linear(UIGradient没有该静态方法)
                    // _overflowShader = Gradient::linear(
                    //     Offset(fadeStart, 0.0),
                    //     Offset(fadeEnd, 0.0),
                    //     {Color(0xFFFFFFFF), Color(0x00FFFFFF)}
                    // );
                } else {
                    auto fadeEnd = getSize().height();
                    auto fadeStart = fadeEnd - fadeSizePainter.height() / 2.0;
                    // [TODO] : depend on ui.Gradient.linear(UIGradient没有该静态方法)
                    // _overflowShader = Gradient::linear(
                    //     Offset(0.0, fadeStart),
                    //     Offset(0.0, fadeEnd),
                    //     {Color(0xFFFFFFFF), Color(0x00FFFFFF)}
                    // );
                }
                fadeSizePainter.dispose();
                break;
            }
        }
    } else {
        _needsClipping = false;
        _overflowShader = nullptr;
    }
}

// [FIXME]: RenderBox虚继承RenderObject，无法使用static_cast，
// 所以把defaultApplyPaintTransform的签名也改为RenderObject*
void RenderParagraph::applyPaintTransform(RenderObject* child, Matrix4& transform) {
    defaultApplyPaintTransform(child, transform);
}

void RenderParagraph::paint(PaintingContext& context, const Offset& offset) {
    // Text alignment only triggers repaint so it's possible the text layout has
    // been invalidated but performLayout wasn't called at this point. Make sure
    // the TextPainter has a valid layout.
    auto curConstraint = constraints();
    auto boxConstraint = std::static_pointer_cast<const BoxConstraints>(curConstraint);
    _layoutTextWithConstraints(*boxConstraint);
    assert([&] {
        if (debugRepaintTextRainbowEnabled) {
            auto paint = Paint();
            paint.setColor(std::make_shared<Color>(debugCurrentRepaintColor.toColor()));
            context.getCanvas().drawRect2(offset & getSize(), paint);
        }
        return true;
    }());

    if (_needsClipping) {
        auto bounds = offset & getSize();
        if (_overflowShader) {
            // This layer limits what the shader below blends with to be just the
            // text (as opposed to the text and its background).
            context.getCanvas().saveLayer2(bounds, Paint());
        } else {
            context.getCanvas().save();
        }
        context.getCanvas().clipRect2(bounds, 1);  // [TODO] : clipRect2函数第二个参数应该是可选
    }

    if (!_lastSelectableFragments.empty()) {
        for (const auto& fragment : _lastSelectableFragments) {
            fragment->paint(context, offset);
        }
    }

    _textPainter->paint(context.getCanvas(), offset);

    paintInlineChildren(context, offset);

    if (_needsClipping) {
        if (_overflowShader) {
            context.getCanvas().translate(offset.dx(), offset.dy());
            auto paint = Paint();
            paint.setBlendMode(BlendMode::MODULATE);
            paint.setShader(_overflowShader);
            context.getCanvas().drawRect2(Offset::zero & getSize(), paint);
        }
        context.getCanvas().restore();
    }
}

Offset RenderParagraph::getOffsetForCaret(TextPosition position, Rect caretPrototype) {
    assert(!debugNeedsLayout());
    auto curConstraint = constraints();
    auto boxConstraint = std::static_pointer_cast<const BoxConstraints>(curConstraint);
    _layoutTextWithConstraints(*boxConstraint);
    return _textPainter->getOffsetForCaret(position, caretPrototype);
}

double RenderParagraph::getFullHeightForCaret(TextPosition position) {
    assert(!debugNeedsLayout());
    auto curConstraint = constraints();
    auto boxConstraint = std::static_pointer_cast<const BoxConstraints>(curConstraint);
    _layoutTextWithConstraints(*boxConstraint);
    return _textPainter->getFullHeightForCaret(position, Rect::zero);
}

std::vector<TextBox> RenderParagraph::getBoxesForSelection(
    TextSelection selection,
    BoxHeightStyle boxHeightStyle,
    BoxWidthStyle boxWidthStyle
) {
    assert(!debugNeedsLayout());
    auto curConstraint = constraints();
    auto boxConstraint = std::static_pointer_cast<const BoxConstraints>(curConstraint);
    _layoutTextWithConstraints(*boxConstraint);
    return _textPainter->getBoxesForSelection(selection, boxHeightStyle, boxWidthStyle);
}

TextPosition RenderParagraph::getPositionForOffset(Offset offset) {
    assert(!debugNeedsLayout());
    auto curConstraint = constraints();
    auto boxConstraint = std::static_pointer_cast<const BoxConstraints>(curConstraint);
    _layoutTextWithConstraints(*boxConstraint);
    return _textPainter->getPositionForOffset(offset);
}

TextRange RenderParagraph::getWordBoundary(TextPosition position) {
    assert(!debugNeedsLayout());
    auto curConstraint = constraints();
    auto boxConstraint = std::static_pointer_cast<const BoxConstraints>(curConstraint);
    _layoutTextWithConstraints(*boxConstraint);
    return _textPainter->getWordBoundary(position);
}

TextRange RenderParagraph::_getLineAtOffset(const TextPosition& position) {
    return _textPainter->getLineBoundary(position);
}

TextPosition RenderParagraph::_getTextPositionAbove(const TextPosition& position) {
    // -0.5 of preferredLineHeight points to the middle of the line above.
    double preferredLineHeight = _textPainter->getPreferredLineHeight();
    double verticalOffset = -0.5 * preferredLineHeight;
    return _getTextPositionVertical(position, verticalOffset);
}

TextPosition RenderParagraph::_getTextPositionBelow(const TextPosition& position) {
    // 1.5 of preferredLineHeight points to the middle of the line below.
    double preferredLineHeight = _textPainter->getPreferredLineHeight();
    double verticalOffset = 1.5 * preferredLineHeight;
    return _getTextPositionVertical(position, verticalOffset);
}

TextPosition RenderParagraph::_getTextPositionVertical(TextPosition position, double verticalOffset) {
    Offset caretOffset = _textPainter->getOffsetForCaret(position, Rect::zero);
    Offset caretOffsetTranslated = caretOffset.translate(0.0, verticalOffset);
    return _textPainter->getPositionForOffset(caretOffsetTranslated);
}

Size RenderParagraph::getTextSize() {
    assert(!debugNeedsLayout());
    return _textPainter->size();
}

bool RenderParagraph::getDidExceedMaxLines() {
    assert(!debugNeedsLayout());
    return _textPainter->getDidExceedMaxLines();
}

void RenderParagraph::describeSemanticsConfiguration(SemanticsConfiguration& config) {
    RenderBox::describeSemanticsConfiguration(config);
    // 原为 _semanticsInfo = getText()->getSemanticsInformation();
    auto ResSemanticsInfo = getText()->getSemanticsInformation();
    _semanticsInfo.clear();
    for (auto& info : ResSemanticsInfo) {
        // auto tmp = std::make_shared<InlineSpanSemanticsInformation>(
        //     info.text(),
        //     info.isPlaceholder(),
        //     info.semanticsLabel(),
        //     info.stringAttributes(),
        //     info.recognizer());
        auto tmp = std::make_shared<InlineSpanSemanticsInformation>(info);
        _semanticsInfo.push_back(std::move(tmp));
    }
    bool needsAssembleSemanticsNode = false;
    bool needsChildConfigurationsDelegate = false;
    for (const auto& info : _semanticsInfo) {
        if (info->recognizer()) {
            needsAssembleSemanticsNode = true;
            break;
        }
        needsChildConfigurationsDelegate = needsChildConfigurationsDelegate || info->isPlaceholder();
    }

    if (needsAssembleSemanticsNode) {
        config.explicitChildNodes = true;
        config.setIsSemanticBoundary(true);
    } else if (needsChildConfigurationsDelegate) {
        // [FIXME] : 非静态函数不能直接给setChildConfigurationsDelegate，使用Lambda函数
        config.setChildConfigurationsDelegate([this](std::vector<std::shared_ptr<SemanticsConfiguration>> value) {
            return this->_childSemanticsConfigurationsDelegate(value);
        });
    } else {
        if (_cachedAttributedLabels.empty()) {
            std::ostringstream buffer;
            int offset = 0;
            std::vector<std::shared_ptr<StringAttribute>> attributes;
            for (const auto& info : _semanticsInfo) {
                auto label = info->semanticsLabel().has_value() ? info->semanticsLabel() : info->text();
                for (auto& infoAttribute : info->stringAttributes()) {
                    auto originalRange = infoAttribute->getRange();
                    attributes.push_back(
                        infoAttribute->copy(
                            TextRange(
                                originalRange.getStart() + offset,
                                originalRange.getEnd() + offset
                            )
                        )
                    );
                }
                buffer << label.value_or("");
                offset += label.has_value() ? label.value().length() : 0;
            }
            _cachedAttributedLabels = {std::make_shared<AttributedString>(buffer.str(), attributes)};
        }
        config.setAttributedLabel(*(_cachedAttributedLabels.front()));
        config.setTextDirection(getTextDirection());
    }
}

ChildSemanticsConfigurationsResult RenderParagraph::_childSemanticsConfigurationsDelegate(
    std::vector<std::shared_ptr<SemanticsConfiguration>> childConfigs
) {
    ChildSemanticsConfigurationsResultBuilder builder;
    int64_t placeholderIndex = 0;
    size_t childConfigsIndex = 0;
    int64_t attributedLabelCacheIndex = 0;
    std::shared_ptr<InlineSpanSemanticsInformation> seenTextInfo;

    // 如果 _cachedCombinedSemanticsInfos 为空，则生成它
    if (_cachedCombinedSemanticsInfos.empty()) {
        _cachedCombinedSemanticsInfos = combineSemanticsInfo(_semanticsInfo);
    }

    // 遍历 _cachedCombinedSemanticsInfos
    for (const auto& info : _cachedCombinedSemanticsInfos) {
        if (info->isPlaceholder()) {
            // 如果当前信息是占位符（PlaceholderSpan），则处理子部件的语义配置
            if (seenTextInfo) {
                // 如果之前有文本信息，则为其创建语义配置并标记为合并
                builder.markAsMergeUp(_createSemanticsConfigForTextInfo(seenTextInfo, attributedLabelCacheIndex));
                attributedLabelCacheIndex++;
            }

            // 将所有属于当前占位符的子配置标记为合并
            while (childConfigsIndex < childConfigs.size() &&
                   childConfigs[childConfigsIndex]->tagsChildrenWith(std::make_shared<PlaceholderSpanIndexSemanticsTag>(placeholderIndex))) {
                builder.markAsMergeUp(childConfigs[childConfigsIndex]);
                childConfigsIndex++;
            }

            placeholderIndex++;
        } else {
            // 如果当前信息是文本信息，则记录下来
            seenTextInfo = info;
        }
    }

    // 处理最后一个文本信息
    if (seenTextInfo) {
        builder.markAsMergeUp(_createSemanticsConfigForTextInfo(seenTextInfo, attributedLabelCacheIndex));
    }

    return builder.build();
}

std::shared_ptr<SemanticsConfiguration> RenderParagraph::_createSemanticsConfigForTextInfo(
    std::shared_ptr<InlineSpanSemanticsInformation> textInfo,
    size_t cacheIndex
) {
    assert(!textInfo->requiresOwnNode());

    // 如果 _cachedAttributedLabels 为空，则初始化它
    if (_cachedAttributedLabels.empty()) {
        _cachedAttributedLabels = std::vector<std::shared_ptr<AttributedString>>();
    }

    auto cachedStrings = _cachedAttributedLabels;
    assert(cacheIndex <= cachedStrings.size());

    // 检查是否有缓存的语义标签
    bool hasCache = cacheIndex < cachedStrings.size();

    std::shared_ptr<AttributedString> attributedLabel;
    if (hasCache) {
        attributedLabel = cachedStrings[cacheIndex];
    } else {
        assert(cachedStrings.size() == cacheIndex);
        // 如果没有缓存，则创建一个新的语义标签
        attributedLabel = std::make_shared<AttributedString>(
            textInfo->semanticsLabel().has_value() ? textInfo->semanticsLabel().value() : textInfo->text(),
            textInfo->stringAttributes()
        );
        cachedStrings.push_back(attributedLabel);
    }

    // 创建语义配置
    auto config = std::make_shared<SemanticsConfiguration>();
    config->setTextDirection(getTextDirection());
    config->setAttributedLabel(*attributedLabel);

    return config;
}

void RenderParagraph::assembleSemanticsNode(SemanticsNode& node, SemanticsConfiguration config, std::vector<std::shared_ptr<SemanticsNode>> children) {
    assert(!_semanticsInfo.empty());
    std::vector<std::shared_ptr<SemanticsNode>> newChildren;
    auto currentDirection = getTextDirection();
    Rect currentRect;
    double ordinal = 0.0;
    int start = 0;
    int placeholderIndex = 0;
    size_t childIndex = 0;
    auto child = getFirstChild();
    std::unordered_map<std::shared_ptr<Key>, std::shared_ptr<SemanticsNode>> newChildCache;
    if (_cachedCombinedSemanticsInfos.empty()) {
        _cachedCombinedSemanticsInfos = combineSemanticsInfo(_semanticsInfo);
    }
    for (const auto& info : _cachedCombinedSemanticsInfos) {
        auto selection = TextSelection(start, start + info->text().length());
        start += info->text().length();

        if (info->isPlaceholder()) {
            // A placeholder span may have 0 to multiple semantics nodes, we need
            // to annotate all of the semantics nodes belong to this span.
            while (children.size() > childIndex &&
                   children[childIndex]->isTagged(PlaceholderSpanIndexSemanticsTag(placeholderIndex))) {
                auto childNode = children[childIndex];
                auto parentData = std::static_pointer_cast<TextParentData>(child->parentData);
                if (parentData->getOffset()) {
                    newChildren.push_back(childNode);
                }
                childIndex++;
            }
            child = childAfter(child);
            placeholderIndex++;
        } else {
            auto initialDirection = currentDirection;
            auto rects = getBoxesForSelection(selection);
            if (rects.empty()) {
                continue;
            }
            auto rect = rects.front().toRect();
            currentDirection = rects.front().direction;
            int64_t cnt = 0;
            for (const auto& textBox : rects) {  // rects.skip(1)
                cnt++;
                if (cnt == 1) {
                    continue;
                }
                rect = rect.expandToInclude(textBox.toRect());
                currentDirection = textBox.direction;
            }
            // Any of the text boxes may have had infinite dimensions.
            // We shouldn't pass infinite dimensions up to the bridges.
            rect = Rect::fromLTWH(
                std::max(0.0, rect.left),
                std::max(0.0, rect.top),
                std::min(rect.width(), std::static_pointer_cast<const BoxConstraints>(constraints())->maxWidth),
                std::min(rect.height(), std::static_pointer_cast<const BoxConstraints>(constraints())->maxHeight)
            );
            // round the current rectangle to make this API testable and add some
            // padding so that the accessibility rects do not overlap with the text.
            currentRect = Rect::fromLTRB(
                std::floor(rect.left) - 4.0,
                std::floor(rect.top) - 4.0,
                std::ceil(rect.right) + 4.0,
                std::ceil(rect.bottom) + 4.0
            );
            auto configuration = SemanticsConfiguration();
            configuration.setSortKey(std::make_shared<OrdinalSortKey>(ordinal++));
            configuration.setTextDirection(initialDirection);
            configuration.setAttributedLabel( AttributedString(
                info->semanticsLabel() ? info->semanticsLabel().value() : info->text(), info->stringAttributes()));
            auto recognizer = info->recognizer();
            // [FIXME] : 没有打开-frtti，所以给加了一个虚函数getType()来区分
            if (recognizer) {
                if (recognizer->getType() == "TapGestureRecognizer") {
                    auto tmp = std::static_pointer_cast<TapGestureRecognizer>(recognizer);
                    if (tmp->onTap) {
                        configuration.setOnTap(tmp->onTap);
                        configuration.setIsLink(true);
                    }
                } else if (recognizer->getType() == "DoubleTapGestureRecognizer") {
                    auto tmp = std::static_pointer_cast<DoubleTapGestureRecognizer>(recognizer);
                    if (tmp->onDoubleTap) {
                        configuration.setOnTap(tmp->onDoubleTap);
                        configuration.setIsLink(true);
                    }
                } else if (recognizer->getType() == "LongPressGestureRecognizer") {
                    auto tmp = std::static_pointer_cast<LongPressGestureRecognizer>(recognizer);
                    if (tmp->onLongPress) {
                        tmp->onLongPress ? configuration.setOnLongPress(*(tmp->onLongPress)) : configuration.setOnLongPress(std::nullopt);
                    }
                } else {
                    assert(false);
                }
            }
            if (node.parentPaintClipRect) {
                auto paintRect = node.parentPaintClipRect.value().intersect(currentRect);
                configuration.setIsHidden(paintRect.isEmpty() && !currentRect.isEmpty());
            }
            std::shared_ptr<SemanticsNode> newChild;
            if (!_cachedChildNodes.empty()) {
                newChild = _cachedChildNodes.begin()->second;
                _cachedChildNodes.erase(_cachedChildNodes.begin());
            } else {
                auto key = std::make_shared<UniqueKey>();
                newChild = std::make_shared<SemanticsNode>(key, _createShowOnScreenFor(key));
            }
            newChild->updateWith(std::make_shared<SemanticsConfiguration>(configuration));
            newChild->setRect(currentRect);
            newChildCache[newChild->key] = newChild;
            newChildren.push_back(newChild);
        }
    }
    // Makes sure we annotated all of the semantics children.
    assert(childIndex == children.size());
    assert(child == nullptr);

    _cachedChildNodes = newChildCache;
    node.updateWith(std::make_shared<SemanticsConfiguration>(config), newChildren);
}

void RenderParagraph::clearSemantics() {
    RenderBox::clearSemantics();
    _cachedChildNodes = {};
}

// [TODO] : depend on InlineSpan->toDiagnosticsNode(继承DiagnosticableTree)
// std::vector<DiagnosticsNode*> RenderParagraph::debugDescribeChildren() const {
//     return {getText()->toDiagnosticsNode("text", DiagnosticsTreeStyle::transition)};
// }

// [TODO] : depend on DiagnosticPropertiesBuilder
// void RenderParagraph::debugFillProperties(DiagnosticPropertiesBuilder properties) const {
// }

void RenderParagraph::_updateSelectionRegistrarSubscription() {
    if (!_registrar) {
        return;
    }
    if (_lastSelectableFragments.empty()) {
        _lastSelectableFragments = _getSelectableFragments();
    }
    for (const auto& fragment : _lastSelectableFragments) {
        _registrar->add(fragment.get());
    }
    if (!_lastSelectableFragments.empty()) {
        markNeedsCompositingBitsUpdate();
    }
}

void RenderParagraph::_removeSelectionRegistrarSubscription() {
    if (!_registrar || _lastSelectableFragments.empty()) {
        return;
    }
    for (const auto& fragment : _lastSelectableFragments) {
        _registrar->remove(fragment.get());
    }
}

std::vector<std::shared_ptr<_SelectableFragment>> RenderParagraph::_getSelectableFragments() {
    std::string plainText = getText()->toPlainText(false);
    std::vector<std::shared_ptr<_SelectableFragment>> result;
    size_t start = 0;
    while (start < plainText.length()) {
        size_t end = plainText.find(_placeholderCharacter, start);
        if (start != end) {
            if (end == std::string::npos) {
                end = plainText.length();
            }
            auto selectableFragment = std::make_shared<_SelectableFragment>(
                this,
                plainText,
                std::make_shared<TextRange>(start, end)
            );
            result.push_back(selectableFragment);
            start = end;
        }
        start++;
    }
    return result;
}

void RenderParagraph::_disposeSelectableFragments() {
    if (_lastSelectableFragments.empty()) {
        return;
    }
    for (const auto& fragment : _lastSelectableFragments) {
        fragment->ChangeNotifier::dispose();
    }
    _lastSelectableFragments = {};
}

double RenderParagraph::_adjustMaxWidth(double maxWidth) const {
    return getSoftWrap() || (getOverflow() == TextOverflow::ELLIPSIS ? maxWidth : std::numeric_limits<double>::infinity());
}

void RenderParagraph::_layoutTextWithConstraints(const BoxConstraints& constraints) {
    std::optional<std::vector<PlaceholderDimensions>> optVec = std::make_optional(_placeholderDimensions);
    _textPainter->setPlaceholderDimensions(optVec);
    _textPainter->layout(constraints.minWidth, _adjustMaxWidth(constraints.maxWidth));
}

VoidCallback RenderParagraph::_createShowOnScreenFor(std::shared_ptr<Key> key) {
    return [this, key]() {
        auto node = _cachedChildNodes.at(key);
        showOnScreen(shared_from_this(), node->getRect());
    };
}

std::shared_ptr<TextPainter> RenderParagraph::_getTextIntrinsics() {
    if (_textIntrinsicsCache == nullptr) {
        _textIntrinsicsCache = std::make_shared<TextPainter>();
        _textIntrinsicsCache->setText(_textPainter->getText());
        _textIntrinsicsCache->setTextAlign(_textPainter->getTextAlign());
        _textIntrinsicsCache->setTextDirection(_textPainter->getTextDirection());
        _textIntrinsicsCache->setTextScaler(_textPainter->getTextScaler());
        _textIntrinsicsCache->setMaxLines(_textPainter->getMaxLines());
        _textIntrinsicsCache->setEllipsis(_textPainter->getEllipsis());
        _textIntrinsicsCache->setLocale(_textPainter->getLocale());
        _textIntrinsicsCache->setStrutStyle(_textPainter->getStrutStyle());
        _textIntrinsicsCache->setTextWidthBasis(_textPainter->getTextWidthBasis());
        _textIntrinsicsCache->setTextHeightBehavior(_textPainter->getTextHeightBehavior());
    }
    return _textIntrinsicsCache;
}

_SelectableFragment::_SelectableFragment(
    RenderParagraph* paragraphParam,
    const std::string& fullTextParam,
    std::shared_ptr<TextRange> rangeParam
) : paragraph(paragraphParam),
    fullText(fullTextParam),
    range(rangeParam)
{
    assert(range->isValid() && !range->isCollapsed() && range->isNormalized());
    
    if (kFlutterMemoryAllocationsEnabled) {
      ChangeNotifier::maybeDispatchObjectCreation(std::make_shared<_SelectableFragment>(*this));
    }
    
    _selectionGeometry = _getSelectionGeometry();
}

SelectionGeometry _SelectableFragment::getValue() const
{
    return _selectionGeometry;
}

void _SelectableFragment::_updateSelectionGeometry()
{
    const SelectionGeometry newValue = _getSelectionGeometry();
    if (_selectionGeometry == newValue) {
        return;
    }
    _selectionGeometry = newValue;
    notifyListeners();
}

SelectionGeometry _SelectableFragment::_getSelectionGeometry()
{
    if (!_textSelectionStart.has_value() || !_textSelectionEnd.has_value()) {
        return SelectionGeometry(
            SelectionStatus::NONE,
            /*hasContent=*/true
        );
    }

    const int selectionStart = _textSelectionStart->getOffset();
    const int selectionEnd = _textSelectionEnd->getOffset();
    const bool isReversed = selectionStart > selectionEnd;

    std::shared_ptr<Offset> startOffsetInParagraphCoordinates = std::make_shared<Offset>(paragraph->_getOffsetForPosition(
        TextPosition(selectionStart)
    ));

    std::shared_ptr<Offset> endOffsetInParagraphCoordinates;

    if (selectionStart == selectionEnd) {
        endOffsetInParagraphCoordinates = startOffsetInParagraphCoordinates;
    } else {
        endOffsetInParagraphCoordinates = std::make_shared<Offset>(paragraph->_getOffsetForPosition(
            TextPosition(selectionEnd)
        ));
    }

    
    const bool flipHandles = isReversed != 
        (TextDirection::RTL == paragraph->getTextDirection());
    
    const TextSelection selection(
        selectionStart,
        selectionEnd
    );

    std::shared_ptr<std::vector<Rect>> selectionRects = std::make_shared<std::vector<Rect>>();
    

    for (const auto& textBox : paragraph->getBoxesForSelection(selection)) {
        selectionRects->push_back(textBox.toRect());
    }
    
    return SelectionGeometry(
        (_textSelectionStart->getOffset() == _textSelectionEnd->getOffset())
            ? SelectionStatus::COLLAPSED
            : SelectionStatus::UNCOLLAPSED,
        /*hasContent=*/true,
        std::make_shared<SelectionPoint>(startOffsetInParagraphCoordinates,
                                         paragraph->_textPainter->getPreferredLineHeight(),
                                         flipHandles ? TextSelectionHandleType::RIGHT 
                                                     : TextSelectionHandleType::LEFT),
        std::make_shared<SelectionPoint>(endOffsetInParagraphCoordinates,
                                         paragraph->_textPainter->getPreferredLineHeight(),
                                         flipHandles ? TextSelectionHandleType::LEFT 
                                                     : TextSelectionHandleType::RIGHT),
        selectionRects);
}

SelectionResult _SelectableFragment::dispatchSelectionEvent(std::shared_ptr<SelectionEvent> &event)
{
    SelectionResult result = SelectionResult::NONE;
    auto existingSelectionStart = _textSelectionStart;
    auto existingSelectionEnd = _textSelectionEnd;

    switch (event->type) {
        case SelectionEventType::STARTEDGEUPDATE:
        case SelectionEventType::ENDEDGEUPDATE: {
            std::shared_ptr<SelectionEdgeUpdateEvent> edgeUpdate = std::static_pointer_cast<SelectionEdgeUpdateEvent>(event);
            switch (edgeUpdate->granularity()) {
                case TextGranularity::CHARACTER:
                    result = _updateSelectionEdge(*edgeUpdate->globalPosition(), 
                        event->type == SelectionEventType::ENDEDGEUPDATE);
                    break;
                case TextGranularity::WORD:
                    result = _updateSelectionEdgeByWord(*edgeUpdate->globalPosition(),
                        event->type == SelectionEventType::ENDEDGEUPDATE);
                    break;
                case TextGranularity::DOCUMENT:
                    assert(false && "Moving the selection edge by line or document is not supported.");
                    break;
                case TextGranularity::LINE:
                    assert(false && "Moving the selection edge by line or document is not supported.");
                    break;
                default:
                    assert(false && "Unsupported granularity");
            }
            break;
        }
        case SelectionEventType::CLEAR:
            result = _handleClearSelection();
            break;
        case SelectionEventType::SELECTALL:
            result = _handleSelectAll();
            break;
        case SelectionEventType::SELECTWORD: {
            std::shared_ptr<SelectWordSelectionEvent> selectWord = std::static_pointer_cast<SelectWordSelectionEvent>(event);
            result = _handleSelectWord(*selectWord->globalPosition());
            break;
        }
        case SelectionEventType::GRANULARLYEXTENDSELECTION: {
            std::shared_ptr<GranularlyExtendSelectionEvent> granularlyExtendSelection = std::static_pointer_cast<GranularlyExtendSelectionEvent>(event);
            result = _handleGranularlyExtendSelection(granularlyExtendSelection->forward(),
                                                      granularlyExtendSelection->isEnd(),
                                                      granularlyExtendSelection->granularity());
            break;
        }

        case SelectionEventType::DIRECTIONALLYEXTENDSELECTION: {
            std::shared_ptr<DirectionallyExtendSelectionEvent> directionallyExtendSelection = std::static_pointer_cast<DirectionallyExtendSelectionEvent>(event);
            result = _handleDirectionallyExtendSelection(directionallyExtendSelection->dx(),
                                                         directionallyExtendSelection->isEnd(),
                                                         directionallyExtendSelection->direction());
            break;
        }
    }

    assert(_textSelectionStart != std::nullopt && _textSelectionEnd != std::nullopt);
    assert(existingSelectionStart != std::nullopt && existingSelectionEnd != std::nullopt);

    if (_textSelectionStart.value() != existingSelectionStart.value() || _textSelectionEnd.value() != existingSelectionEnd.value()) {
        _didChangeSelection();
    }
    return result;
}

std::shared_ptr<SelectedContent> _SelectableFragment::getSelectedContent()
{
    if (!_textSelectionStart.has_value() || !_textSelectionEnd.has_value()) {
        return nullptr;
    }

    const int64_t start = std::min(_textSelectionStart.value().getOffset(), _textSelectionEnd.value().getOffset());
    const int64_t end = std::max(_textSelectionStart.value().getOffset(), _textSelectionEnd.value().getOffset());
    return std::make_shared<SelectedContent>(fullText.substr(start, end - start));
}

void _SelectableFragment::_didChangeSelection()
{
    paragraph->markNeedsPaint();
    _updateSelectionGeometry();
}

SelectionResult _SelectableFragment::_updateSelectionEdgeByWord(const Offset& globalPosition, bool isEnd)
{
    return SelectionResult::NONE;
}

SelectionResult _SelectableFragment::_updateSelectionEdge(const Offset& globalPosition, bool isEnd) {
    std::optional<TextPosition> emptyOpt;
    _setSelectionPosition(emptyOpt, isEnd);

    auto transform = paragraph->getTransformTo(nullptr);
    transform.invert();
    const auto localPosition = MatrixUtils::transformPoint(transform, globalPosition);

    if (getRect()->isEmpty()) {
        return SelectionUtils::getResultBasedOnRect(*getRect(), localPosition);
    }

    const auto adjustedOffset = SelectionUtils::adjustDragOffset(*getRect(), localPosition, 
        paragraph->getTextDirection());
    
    auto position = _clampTextPosition(paragraph->getPositionForOffset(adjustedOffset));
    _setSelectionPosition(*position, isEnd);

    if (position->getOffset() == range->getEnd()) return SelectionResult::NEXT;
    if (position->getOffset() == range->getStart()) return SelectionResult::PREVIOUS;

    return SelectionUtils::getResultBasedOnRect(*getRect(), localPosition);
}

std::shared_ptr<TextPosition>  _SelectableFragment::_closestWordBoundary(
    const _WordBoundaryRecord& wordBoundary,
    const TextPosition& position) const 
{
    const auto differenceA = std::abs(position.getOffset() - wordBoundary.first.getOffset());
    const auto differenceB = std::abs(position.getOffset() - wordBoundary.second.getOffset());
    return (differenceA < differenceB)
        ? std::make_shared<TextPosition>(wordBoundary.first)
        : std::make_shared<TextPosition>(wordBoundary.second);
}

std::shared_ptr<TextPosition> _SelectableFragment::_updateSelectionStartEdgeByWord(
    const std::optional<_WordBoundaryRecord>& wordBoundary,
    std::shared_ptr<TextPosition> position,
    std::shared_ptr<TextPosition> existingSelectionStart,
    std::shared_ptr<TextPosition> existingSelectionEnd)
{
    std::shared_ptr<TextPosition> targetPosition = nullptr;
    if (wordBoundary.has_value()) {
        assert(wordBoundary->first.getOffset() >= range->getStart() && 
               wordBoundary->second.getOffset() <= range->getEnd());

        if (_selectableContainsOriginWord && 
            existingSelectionStart != nullptr && 
            existingSelectionEnd != nullptr) {
            const bool isSamePosition = position->getOffset() == existingSelectionEnd->getOffset();
            const bool isSelectionInverted = existingSelectionStart->getOffset() > existingSelectionEnd->getOffset();
            const bool shouldSwapEdges = !isSamePosition && 
                (isSelectionInverted != (position->getOffset() > existingSelectionEnd->getOffset()));

            if (shouldSwapEdges) {
                if (position->getOffset() < existingSelectionEnd->getOffset()) {
                    targetPosition = std::make_shared<TextPosition>(wordBoundary->first);
                } else {
                    targetPosition = std::make_shared<TextPosition>(wordBoundary->second);
                }
                // When the selection is inverted by the new position it is necessary to
                // swap the start edge (moving edge) with the end edge (static edge) to
                // maintain the origin word within the selection.
                const _WordBoundaryRecord localWordBoundary = 
                    _getWordBoundaryAtPosition(*existingSelectionEnd);
                assert(localWordBoundary.first.getOffset() >= range->getStart() && 
                       localWordBoundary.second.getOffset() <= range->getEnd());
                _setSelectionPosition(
                    (existingSelectionEnd->getOffset() == localWordBoundary.first.getOffset()) 
                        ? std::make_optional<TextPosition>(localWordBoundary.second)
                        : std::make_optional<TextPosition>(localWordBoundary.first), 
                    true);
            } else {
                if (position->getOffset() < existingSelectionEnd->getOffset()) {
                    targetPosition = std::make_shared<TextPosition>(wordBoundary->first);
                } else if (position->getOffset() > existingSelectionEnd->getOffset()) {
                    targetPosition = std::make_shared<TextPosition>(wordBoundary->second);
                } else {
                    // Keep the origin word in bounds when position is at the static edge.
                    targetPosition = existingSelectionStart;
                }
            }
        } else {
            if (existingSelectionEnd != nullptr) {
                // If the end edge exists and the start edge is being moved, then the
                // start edge is moved to encompass the entire word at the new position.
                if (position->getOffset() < existingSelectionEnd->getOffset()) {
                    targetPosition = std::make_shared<TextPosition>(wordBoundary->first);
                } else {
                    targetPosition = std::make_shared<TextPosition>(wordBoundary->second);
                }
            } else {
                // Move the start edge to the closest word boundary.
                targetPosition = _closestWordBoundary(wordBoundary.value(), *position);
            }
        }
    } else {
        // The position is not contained within the current rect. The targetPosition
        // will either be at the end or beginning of the current rect. See [SelectionUtils.adjustDragOffset]
        // for a more in depth explanation on this adjustment.
        if (_selectableContainsOriginWord && existingSelectionStart != nullptr && existingSelectionEnd != nullptr) {
            // When the selection is inverted by the new position it is necessary to
            // swap the start edge (moving edge) with the end edge (static edge) to
            // maintain the origin word within the selection.
            const bool isSamePosition = position->getOffset() == existingSelectionEnd->getOffset();
            const bool isSelectionInverted = existingSelectionStart->getOffset() > existingSelectionEnd->getOffset();
            const bool shouldSwapEdges = !isSamePosition && 
                (isSelectionInverted != (position->getOffset() > existingSelectionEnd->getOffset()));
            if (shouldSwapEdges) {
                const _WordBoundaryRecord localWordBoundary = 
                    _getWordBoundaryAtPosition(*existingSelectionEnd);
                assert(localWordBoundary.first.getOffset() >= range->getStart() && 
                       localWordBoundary.second.getOffset() <= range->getEnd());
                _setSelectionPosition(
                    isSelectionInverted
                        ? std::make_optional<TextPosition>(localWordBoundary.second)
                        : std::make_optional<TextPosition>(localWordBoundary.first), 
                    true);
            }
        }
    }
    return targetPosition ? targetPosition : position;
}

std::shared_ptr<TextPosition> _SelectableFragment::_updateSelectionEndEdgeByWord(
    const std::optional<_WordBoundaryRecord>& wordBoundary,
    std::shared_ptr<TextPosition> position,
    std::shared_ptr<TextPosition> existingSelectionStart,
    std::shared_ptr<TextPosition> existingSelectionEnd)
{
    std::shared_ptr<TextPosition> targetPosition = nullptr;
    if (wordBoundary.has_value()) {
        assert(wordBoundary->first.getOffset() >= range->getStart() && 
               wordBoundary->second.getOffset() <= range->getEnd());

        if (_selectableContainsOriginWord && 
            existingSelectionStart != nullptr && 
            existingSelectionEnd != nullptr) {
            const bool isSamePosition = position->getOffset() == existingSelectionEnd->getOffset();
            const bool isSelectionInverted = existingSelectionStart->getOffset() > existingSelectionEnd->getOffset();
            const bool shouldSwapEdges = !isSamePosition && 
                (isSelectionInverted != (position->getOffset() < existingSelectionStart->getOffset()));

            if (shouldSwapEdges) {
                if (position->getOffset() < existingSelectionStart->getOffset()) {
                    targetPosition = std::make_shared<TextPosition>(wordBoundary->first);
                } else {
                    targetPosition = std::make_shared<TextPosition>(wordBoundary->second);
                }
                // When the selection is inverted by the new position it is necessary to
                // swap the start edge (moving edge) with the end edge (static edge) to
                // maintain the origin word within the selection.
                const _WordBoundaryRecord localWordBoundary = 
                    _getWordBoundaryAtPosition(*existingSelectionStart);
                assert(localWordBoundary.first.getOffset() >= range->getStart() && 
                       localWordBoundary.second.getOffset() <= range->getEnd());
                _setSelectionPosition(
                    (existingSelectionStart->getOffset() == localWordBoundary.first.getOffset()) 
                        ? std::make_optional<TextPosition>(localWordBoundary.second)
                        : std::make_optional<TextPosition>(localWordBoundary.first), 
                    false);
            } else {
                if (position->getOffset() < existingSelectionStart->getOffset()) {
                    targetPosition = std::make_shared<TextPosition>(wordBoundary->first);
                } else if (position->getOffset() > existingSelectionStart->getOffset()) {
                    targetPosition = std::make_shared<TextPosition>(wordBoundary->second);
                } else {
                    // Keep the origin word in bounds when position is at the static edge.
                    targetPosition = existingSelectionEnd;
                }
            }
        } else {
            if (existingSelectionStart != nullptr) {
                // If the end edge exists and the start edge is being moved, then the
                // start edge is moved to encompass the entire word at the new position.
                if (position->getOffset() < existingSelectionStart->getOffset()) {
                    targetPosition = std::make_shared<TextPosition>(wordBoundary->first);
                } else {
                    targetPosition = std::make_shared<TextPosition>(wordBoundary->second);
                }
            } else {
                // Move the start edge to the closest word boundary.
                targetPosition = _closestWordBoundary(wordBoundary.value(), *position);
            }
        }
    } else {
        // The position is not contained within the current rect. The targetPosition
        // will either be at the end or beginning of the current rect. See [SelectionUtils.adjustDragOffset]
        // for a more in depth explanation on this adjustment.
        if (_selectableContainsOriginWord && existingSelectionStart != nullptr && existingSelectionStart != nullptr) {
            // When the selection is inverted by the new position it is necessary to
            // swap the start edge (moving edge) with the end edge (static edge) to
            // maintain the origin word within the selection.
            const bool isSamePosition = position->getOffset() == existingSelectionStart->getOffset();
            const bool isSelectionInverted = existingSelectionStart->getOffset() > existingSelectionEnd->getOffset();
            const bool shouldSwapEdges = isSelectionInverted != (position->getOffset() < existingSelectionStart->getOffset()) || isSamePosition;
            if (shouldSwapEdges) {
                const _WordBoundaryRecord localWordBoundary = 
                    _getWordBoundaryAtPosition(*existingSelectionStart);
                assert(localWordBoundary.first.getOffset() >= range->getStart() && 
                       localWordBoundary.second.getOffset() <= range->getEnd());
                _setSelectionPosition(
                    isSelectionInverted
                        ? std::make_optional<TextPosition>(localWordBoundary.first)
                        : std::make_optional<TextPosition>(localWordBoundary.second), 
                    false);
            }
        }
    }
    return targetPosition ? targetPosition : position;
}

std::shared_ptr<TextPosition> _SelectableFragment::_clampTextPosition(const TextPosition& position)
{
    // Affinity of range.end is upstream.
    if (position.getOffset() > range->getEnd() ||
        (position.getOffset() == range->getEnd() && position.getAffinity() == TextAffinity::DOWNSTREAM)) {
        return std::make_shared<TextPosition>(range->getEnd(), TextAffinity::UPSTREAM);
    }
    if (position.getOffset() < range->getStart()) {
        return std::make_shared<TextPosition>(range->getStart());
    }
    return std::make_shared<TextPosition>(position);
}

void _SelectableFragment::_setSelectionPosition(const std::optional<TextPosition>& position, bool isEnd)
{
    if (isEnd) {
      _textSelectionEnd = position;
    } else {
      _textSelectionStart = position;
    }
}

SelectionResult _SelectableFragment::_handleClearSelection()
{
    _textSelectionStart = std::nullopt;
    _textSelectionEnd = std::nullopt;
    _selectableContainsOriginWord = false;
    return SelectionResult::NONE;
}

SelectionResult _SelectableFragment::_handleSelectAll()
{
    _textSelectionStart.emplace(range->getStart());
    _textSelectionEnd.emplace(range->getEnd(), TextAffinity::UPSTREAM);
    return SelectionResult::NONE;
}

SelectionResult _SelectableFragment::_handleSelectWord(const Offset& globalPosition) {
    const auto localPos = paragraph->globalToLocal(globalPosition);
    const auto position = paragraph->getPositionForOffset(localPos);

    assert(_textSelectionStart.has_value() && _textSelectionEnd.has_value());
    if (_positionIsWithinCurrentSelection(position) && 
        _textSelectionStart.value() != _textSelectionEnd.value())
    {
        return SelectionResult::END;
    }

    const auto wordBoundary = _getWordBoundaryAtPosition(position);

    // This fragment may not contain the word, decide what direction the target
    // fragment is located in. Because fragments are separated by placeholder
    // spans, we also check if the beginning or end of the word is touching
    // either edge of this fragment.
    if (wordBoundary.first.getOffset() < range->getStart() && 
        wordBoundary.second.getOffset() <= range->getStart()) 
    {
        return SelectionResult::PREVIOUS;
    } else if (wordBoundary.first.getOffset() >= range->getEnd() &&
               wordBoundary.second.getOffset() > range->getEnd()) 
    {
        return SelectionResult::NEXT;
    }

    // Fragments are separated by placeholder span, the word boundary shouldn't
    // expand across fragments.
    assert(wordBoundary.first.getOffset() >= range->getStart() &&
           wordBoundary.second.getOffset() <= range->getEnd());

    _textSelectionStart = wordBoundary.first;
    _textSelectionEnd = wordBoundary.second;
    _selectableContainsOriginWord = true;
    return SelectionResult::END;
}

_WordBoundaryRecord _SelectableFragment::_getWordBoundaryAtPosition(
    const TextPosition& position) 
{
    auto word = paragraph->getWordBoundary(position);
    assert(word.isNormalized());

    TextPosition start, end;
    if (position.getOffset() > word.getEnd()) {
        start = end = TextPosition(position.getOffset());
    } else {
        start = TextPosition(word.getStart());
        end = TextPosition(word.getEnd(), TextAffinity::UPSTREAM);
    }
    return {start, end};
}

SelectionResult _SelectableFragment::_handleDirectionallyExtendSelection(
    double horizontalBaseline,
    bool isExtent,
    const SelectionExtendDirection& movement)
{
    Matrix4 transform = paragraph->getTransformTo(nullptr);
    if (transform.invert() == 0.0) {
        switch (movement) {
            case SelectionExtendDirection::PREVIOUSLINE:
            case SelectionExtendDirection::BACKWARD:
                return SelectionResult::PREVIOUS;
            case SelectionExtendDirection::NEXTLINE:
            case SelectionExtendDirection::FORWARD:
                return SelectionResult::NEXT;
        }
    }

    const double baselineInParagraphCoordinates = MatrixUtils::transformPoint(
        transform, 
        Offset(horizontalBaseline, 0)).dx();
    assert(!std::isnan(baselineInParagraphCoordinates));

    TextPosition newPosition;
    SelectionResult result;

    switch (movement) {
        case SelectionExtendDirection::PREVIOUSLINE:
        case SelectionExtendDirection::NEXTLINE: {
            assert(_textSelectionEnd.has_value() && _textSelectionStart.has_value());
            const TextPosition& targetedEdge = isExtent ? 
                _textSelectionEnd.value() : 
                _textSelectionStart.value();
            auto moveResult = _handleVerticalMovement(
                targetedEdge,
                baselineInParagraphCoordinates,
                movement == SelectionExtendDirection::NEXTLINE
            );
            newPosition = moveResult.first;
            result = moveResult.second;
            break;
        }
        
        case SelectionExtendDirection::FORWARD:
        case SelectionExtendDirection::BACKWARD: {
            if (!_textSelectionEnd.has_value()) {
                _textSelectionEnd = (movement == SelectionExtendDirection::FORWARD) ?
                    TextPosition{range->getStart()} :
                    TextPosition{range->getEnd(), TextAffinity::UPSTREAM};
            }
            if (!_textSelectionStart.has_value()) {
                _textSelectionStart = _textSelectionEnd;
            }

            const TextPosition& targetedEdge = isExtent ? 
                _textSelectionEnd.value() : 
                _textSelectionStart.value();
            
            const Offset edgeOffsetInParagraphCoordinates = 
                paragraph->_getOffsetForPosition(targetedEdge);

            const Offset baselineOffsetInParagraphCoordinates(
                baselineInParagraphCoordinates,
                edgeOffsetInParagraphCoordinates.dy() - 
                paragraph->_textPainter->getPreferredLineHeight() / 2.0
            );

            newPosition = paragraph->getPositionForOffset(baselineOffsetInParagraphCoordinates);
            result = SelectionResult::END;
            break;
        }
    }

    if (isExtent) {
        _textSelectionEnd = newPosition;
    } else {
        _textSelectionStart = newPosition;
    }
    return result;
}

SelectionResult _SelectableFragment::_handleGranularlyExtendSelection(
    bool forward,
    bool isExtent,
    const TextGranularity& granularity)
{
    if (!_textSelectionEnd.has_value()) {
        _textSelectionEnd = forward ?
            TextPosition{range->getStart()} :
            TextPosition{range->getEnd(), TextAffinity::UPSTREAM};
    }
    if (!_textSelectionStart.has_value()) {
        _textSelectionStart = _textSelectionEnd;
    }

    const TextPosition& targetedEdge = isExtent ? 
        _textSelectionEnd.value() : 
        _textSelectionStart.value();

    if (forward && (targetedEdge.getOffset() == range->getEnd())) {
        return SelectionResult::NEXT;
    }
    if (!forward && (targetedEdge.getOffset() == range->getStart())) {
        return SelectionResult::PREVIOUS;
    }

    SelectionResult result;
    TextPosition newPosition;

    switch (granularity) {
        case TextGranularity::CHARACTER: {
            const std::string text = range->textInside(fullText);
            newPosition = *_moveBeyondTextBoundaryAtDirection(
                std::make_shared<TextPosition>(targetedEdge), 
                forward, 
                std::make_shared<CharacterBoundary>(CharacterBoundary(text)));
            result = SelectionResult::END;
            break;
        }
        
        case TextGranularity::WORD: {
            auto textBoundary = 
                paragraph->_textPainter->getWordBoundaries().moveByWordBoundary();
            newPosition = *_moveBeyondTextBoundaryAtDirection(
                std::make_shared<TextPosition>(targetedEdge), 
                forward, 
                textBoundary);
            result = SelectionResult::END;
            break;
        }
        
        case TextGranularity::LINE: {
            newPosition = *_moveToTextBoundaryAtDirection(
                std::make_shared<TextPosition>(targetedEdge), 
                forward, 
                std::make_shared<LineBoundary>(shared_from_this()));
            result = SelectionResult::END;
            break;
        }
        
        case TextGranularity::DOCUMENT: {
            const std::string text = range->textInside(fullText);
            newPosition = *_moveBeyondTextBoundaryAtDirection(
                std::make_shared<TextPosition>(targetedEdge), 
                forward, 
                std::make_shared<DocumentBoundary>(text)
            );
            
            if (forward && (newPosition.getOffset() == range->getEnd())) {
                result = SelectionResult::NEXT;
            } else if (!forward && (newPosition.getOffset() == range->getStart())) {
                result = SelectionResult::PREVIOUS;
            } else {
                result = SelectionResult::END;
            }
            break;
        }
    }

    if (isExtent) {
        _textSelectionEnd = newPosition;
    } else {
        _textSelectionStart = newPosition;
    }
    return result;
}

std::shared_ptr<TextPosition> _SelectableFragment::_moveBeyondTextBoundaryAtDirection(
    std::shared_ptr<TextPosition> end,
    bool forward, 
    std::shared_ptr<TextBoundary> textBoundary)
{
    const int64_t newOffset = forward
        ? textBoundary->getTrailingTextBoundaryAt(end->getOffset()).value_or(range->getEnd())
        : textBoundary->getLeadingTextBoundaryAt(end->getOffset() - 1).value_or(range->getStart());
    
    return std::make_shared<TextPosition>(newOffset);
}

std::shared_ptr<TextPosition> _SelectableFragment::_moveToTextBoundaryAtDirection(
    std::shared_ptr<TextPosition> end,
    bool forward, 
    std::shared_ptr<TextBoundary> textBoundary)
{
    assert(end->getOffset() >= 0);

    int64_t caretOffset = 0;
    switch (end->getAffinity()) {
        case TextAffinity::UPSTREAM: {
            if (end->getOffset() < 1 && !forward) {
                assert(end->getOffset() == 0);
                return std::make_shared<TextPosition>(0);
            }
            
            CharacterBoundary characterBoundary(fullText);
            
            auto leading_boundary = characterBoundary.getLeadingTextBoundaryAt(
                range->getStart() + end->getOffset());
            
            caretOffset = std::max<int64_t>(
                0, 
                leading_boundary.value_or(range->getStart())
            ) - 1;
            break;
        }
        case TextAffinity::DOWNSTREAM:
            caretOffset = end->getOffset();
            break;
    }

    const int64_t offset = forward 
        ? textBoundary->getTrailingTextBoundaryAt(caretOffset).value_or(range->getEnd())
        : textBoundary->getLeadingTextBoundaryAt(caretOffset).value_or(range->getStart());
    
    return std::make_shared<TextPosition>(offset);
    
}

std::pair<TextPosition, SelectionResult> _SelectableFragment::_handleVerticalMovement(
    TextPosition position,
    double horizontalBaselineInParagraphCoordinates,
    bool below) {
    const auto lines = paragraph->_textPainter->computeLineMetrics();
    const auto offset = paragraph->getOffsetForCaret(position, Rect::zero);
    
    int currentLine = static_cast<int>(lines.size()) - 1;
    for (const auto& lineMetrics : lines) {
        if (lineMetrics.baseline > offset.dy()) {
            currentLine = lineMetrics.lineNumber;
            break;
        }
    }

    TextPosition newPosition;
    if (below && currentLine == static_cast<int>(lines.size()) - 1) {
        newPosition = TextPosition(range->getEnd(), TextAffinity::UPSTREAM);
    } else if (!below && currentLine == 0) {
        newPosition = TextPosition(range->getStart());
    } else {
        const int newLine = below ? currentLine + 1 : currentLine - 1;
        newPosition = *_clampTextPosition(
            paragraph->getPositionForOffset(
                Offset(horizontalBaselineInParagraphCoordinates, lines[newLine].baseline)
            )
        );
    }

    SelectionResult result;
    if (newPosition.getOffset() == range->getStart()) {
        result = SelectionResult::PREVIOUS;
    } else if (newPosition.getOffset() == range->getEnd()) {
        result = SelectionResult::NEXT;
    } else {
        result = SelectionResult::END;
    }

    assert(result != SelectionResult::NEXT || below);
    assert(result != SelectionResult::PREVIOUS || !below);
    
    return {newPosition, result};
}

bool _SelectableFragment::_positionIsWithinCurrentSelection(const TextPosition& position)
{
    if (!_textSelectionStart.has_value() || !_textSelectionEnd.has_value()) {
        return false;
    }

    TextPosition currentStart, currentEnd;
    if (_compareTextPositions(_textSelectionStart.value(), _textSelectionEnd.value()) > 0) {
        currentStart = _textSelectionStart.value();
        currentEnd = _textSelectionEnd.value();
    } else {
        currentStart = _textSelectionEnd.value();
        currentEnd = _textSelectionStart.value();
    }

    return _compareTextPositions(currentStart, position) >= 0 &&
           _compareTextPositions(currentEnd, position) <= 0;
}

int _SelectableFragment::_compareTextPositions(const TextPosition& position, const TextPosition& otherPosition)
{
    if (position.getOffset() < otherPosition.getOffset()) {
        return 1;
    }
    if (position.getOffset() > otherPosition.getOffset()) {
        return -1;
    }
    if (position.getAffinity() == otherPosition.getAffinity()) {
        return 0;
    }
    return position.getAffinity() == TextAffinity::UPSTREAM ? 1 : -1;
}

std::shared_ptr<Matrix4> _SelectableFragment::getTransformTo(std::shared_ptr<RenderObject> &ancestor)
{
    return std::make_shared<Matrix4>(paragraph->getTransformTo(ancestor.get()));
}

void _SelectableFragment::pushHandleLayers(std::shared_ptr<LayerLink> &startHandle, std::shared_ptr<LayerLink> &endHandle)
{
    if (!paragraph->attached()) {
        assert(startHandle == nullptr && endHandle == nullptr && "Only clean up can be called.");
        return;
    }
    if (_startHandleLayerLink != startHandle) {
        _startHandleLayerLink = startHandle;
        paragraph->markNeedsPaint();
    }
    if (_endHandleLayerLink != endHandle) {
        _endHandleLayerLink = endHandle;
        paragraph->markNeedsPaint();
    }
}

std::shared_ptr<std::vector<Rect>>& _SelectableFragment::getBoundingBoxes()
{
    if (!_cachedBoundingBoxes) {
        TextSelection selection(range->getStart(), range->getEnd());
        auto boxes = paragraph->getBoxesForSelection(selection);
        std::shared_ptr<std::vector<Rect>> result = std::make_shared<std::vector<Rect>>();
        if (!boxes.empty()) {
            for (const auto& textBox : boxes) {
                result->push_back(textBox.toRect());
            }
            _cachedBoundingBoxes = result;
        } else {
            Offset offset = paragraph->_getOffsetForPosition(TextPosition(range->getStart()));
            double lineHeight = paragraph->_textPainter->getPreferredLineHeight();
            Rect rect = Rect::fromPoints(offset, offset.translate(0, -lineHeight));
            result->push_back(rect);
            _cachedBoundingBoxes = result;
        }
    }
    return _cachedBoundingBoxes;
}

std::shared_ptr<Rect>& _SelectableFragment::getRect()
{
    if (!_cachedRect) {
        TextSelection selection(range->getStart(), range->getEnd());
        auto boxes = paragraph->getBoxesForSelection(selection);
        if (!boxes.empty()) {
            Rect result = boxes.front().toRect();
            for (size_t i = 1; i < boxes.size(); ++i) {
                result = result.expandToInclude(boxes[i].toRect());
            }
            _cachedRect = std::make_shared<Rect>(result);
        } else {
            Offset offset = paragraph->_getOffsetForPosition(TextPosition(range->getStart()));
            double lineHeight = paragraph->_textPainter->getPreferredLineHeight();
            _cachedRect = std::make_shared<Rect>(Rect::fromPoints(offset, offset.translate(0, -lineHeight)));
        }
    }
    return _cachedRect;
}

void _SelectableFragment::didChangeParagraphLayout()
{
    _cachedRect = nullptr;
}

std::shared_ptr<Size> _SelectableFragment::getSize()
{
    return std::make_shared<Size>(getRect()->size());
}

void _SelectableFragment::paint(PaintingContext& context, 
                                const Offset& offset)
{
    if (!_textSelectionStart || !_textSelectionEnd) {
        return;
    }

    if (paragraph->getSelectionColor()) {
        TextSelection selection{
            _textSelectionStart.value().getOffset(),
            _textSelectionEnd.value().getOffset()
        };

        Paint selectionPaint;
        selectionPaint.setStyle(PaintingStyle::FILL);
        selectionPaint.setColor(paragraph->getSelectionColor());

        auto textBoxes = paragraph->getBoxesForSelection(selection);
        for (const auto& textBox : textBoxes) {
            context.getCanvas().drawRect2(
                textBox.toRect().shift(offset), 
                selectionPaint
            );
        }
    }

    if (_startHandleLayerLink && getValue().startSelectionPoint()) {
        context.pushLayer(
            std::make_shared<LeaderLayer>(
                _startHandleLayerLink,
                offset + *(getValue().startSelectionPoint()->localPosition())
            ),
            [](PaintingContext&, const Offset&) {},
            Offset::zero
        );
    }

    if (_endHandleLayerLink && getValue().endSelectionPoint()) {
        context.pushLayer(
            std::make_shared<LeaderLayer>(
                _endHandleLayerLink,
                offset + *(getValue().endSelectionPoint()->localPosition())
            ),
            [](PaintingContext&, const Offset&) {},
            Offset::zero
        );
    }
}

std::shared_ptr<TextSelection> _SelectableFragment::getLineAtOffset(const TextPosition& position)
{
    auto line = paragraph->_getLineAtOffset(position);
    const auto start = std::clamp(line.getStart(), range->getStart(), range->getEnd());
    const auto end = std::clamp(line.getEnd(), range->getStart(), range->getEnd());
    return std::make_shared<TextSelection>(start, end);
}

std::shared_ptr<TextPosition> _SelectableFragment::getTextPositionAbove(const TextPosition& position)
{
    return _clampTextPosition(paragraph->_getTextPositionAbove(position));
}

std::shared_ptr<TextPosition> _SelectableFragment::getTextPositionBelow(const TextPosition& position)
{
    return _clampTextPosition(paragraph->_getTextPositionBelow(position));
}

std::shared_ptr<TextRange> _SelectableFragment::getWordBoundary(const TextPosition& position)
{
    return std::make_shared<TextRange>(paragraph->getWordBoundary(position));
}

} // namespace keels 