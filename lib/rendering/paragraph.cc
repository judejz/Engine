#include "paragraph.h"
#include "flutter/lib/gestures/tap.h"
#include "flutter/lib/gestures/multitap.h"
#include "flutter/lib/gestures/long_press.h"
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
// [TODO] : dynamic_pointer_cast可能没开rtti，暂时用虚函数getType()判断
void RenderInlineChildrenContainerDefaults::setupParentData(std::shared_ptr<RenderObject> child) {
    if (child->parentData->getType() != "TextParentData") {
        child->parentData = std::make_shared<TextParentData>();
    }
}

// Helper function to layout a single child.
// [TODO] : dynamic_pointer_cast可能没开rtti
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
// [TODO] : dynamic_pointer_cast rtti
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
// [TODO] : dynamic_pointer_cast rtti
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
// [TODO] : dynamic_pointer_cast rtti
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
// [TODO] : depend on BoxHitTestResult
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
    TextScaler* textScaler,
    int64_t maxLines,
    std::shared_ptr<Locale> locale,
    std::shared_ptr<StrutStyle> strutStyle,
    TextWidthBasis textWidthBasis,
    std::shared_ptr<TextHeightBehavior> textHeightBehavior,
    std::vector<std::shared_ptr<RenderBox>> children,
    std::shared_ptr<Color> selectionColor,
    std::shared_ptr<SelectionRegistrar> registrar
) {
    assert(text->debugAssertIsValid());
    assert(maxLines > 0);
    assert(textScaler == TextScaler::noScaling || textScaleFactor == 1.0);
    _softWrap = softWrap;
    _overflow = overflow;
    _selectionColor = selectionColor;
    // [TODO] : depend on TextPainter
    _textPainter = std::make_shared<TextPainter>();
    // _textPainter = std::make_shared<TextPainter>(
    //     text,
    //     textAlign,
    //     textDirection,
    //     *textScaler == TextScaler::noScaling ? std::make_shared<LinearTextScaler>(textScaleFactor) : textScaler, // [TODO] : cunyi
    //     maxLines,
    //     overflow == TextOverflow::ELLIPSIS ? _kEllipsis : "",
    //     locale,
    //     strutStyle,
    //     textWidthBasis,
    //     textHeightBehavior
    // );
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

// [TODO] : depend on _SelectableFragment
// std::vector<TextSelection> RenderParagraph::getSelections() const {
//     if (_lastSelectableFragments.empty()) {
//         return {};
//     }
//     std::vector<TextSelection> results;
//     for (const auto& fragment : _lastSelectableFragments) {
//         if (fragment->_textSelectionStart && fragment->_textSelectionEnd) {
//             results.emplace_back(
//                 {fragment->_textSelectionStart->offset,
//                 fragment->_textSelectionEnd->offset}
//             );
//         }
//     }
//     return results;
// }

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
    return !_lastSelectableFragments.empty();  // [TODO] : cunyi
}

// [TODO] : depend on _SelectableFragment
void RenderParagraph::markNeedsLayout() {
//     if (!_lastSelectableFragments.empty()) {
//         for (const auto& fragment : _lastSelectableFragments) {
//             fragment->didChangeParagraphLayout();
//         }
//     }
//     RenderBox::markNeedsLayout();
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
    return *(_textPainter->getTextDirection());
}

void RenderParagraph::setTextDirection(TextDirection value) {
    if (*(_textPainter->getTextDirection()) == value) {
        return;
    }
    _textPainter->setTextDirection(std::make_shared<TextDirection>(value));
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
    std::string els = value == TextOverflow::ELLIPSIS ? _kEllipsis : "";
    _textPainter->setEllipsis(std::make_shared<std::string>(els)); // [TODO] : cunyi
    markNeedsLayout();
}

double RenderParagraph::getTextScaleFactor() const {
    return _textPainter->getTextScaleFactor();
}

void RenderParagraph::setTextScaleFactor(double value) {
    setTextScaler(new LinearTextScaler(value));  // [TODO] : cunyi
}

TextScaler* RenderParagraph::getTextScaler() const {
    return _textPainter->getTextScaler();
}

void RenderParagraph::setTextScaler(TextScaler* value) {
    if (_textPainter->getTextScaler() == value) {
        return;
    }
    _textPainter->setTextScaler(value);
    _overflowShader = nullptr;
    markNeedsLayout();
}

std::shared_ptr<int64_t> RenderParagraph::getMaxLines() const {
    return _textPainter->getMaxLines();
}

void RenderParagraph::setMaxLines(std::shared_ptr<int64_t> value) {
    assert(value == 0 || value > 0);  // [TODO] : cunyi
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
    // [TODO] : depend on _SelectableFragment
    // if (!_lastSelectableFragments.empty() && std::any_of(_lastSelectableFragments.begin(), _lastSelectableFragments.end(), [](std::shared_ptr<_SelectableFragment> fragment) {
    //     return fragment->getValue().hasSelection();  // [TODO] : cunyi
    // })) {
    //     RenderObject::markNeedsPaint();
    // }
}

// [TODO] : depend on getOffsetForCaret()
Offset RenderParagraph::_getOffsetForPosition(TextPosition position) {
    return getOffsetForCaret(position, Rect::zero) + Offset(0, getFullHeightForCaret(position));
}

// [TODO] : depend on TextPainter minIntrinsicWidth
double RenderParagraph::computeMinIntrinsicWidth(double height) {
    // if (!_canComputeIntrinsics()) {
    //     return 0.0;
    // }
    // auto placeholderDimensions = layoutInlineChildren(
    //     std::numeric_limits<double>::infinity(),
    //     // Height and baseline is irrelevant as all text will be laid
    //     // out in a single line. Therefore, using 0.0 as a dummy for the height.
    //     [](std::shared_ptr<RenderBox> child, BoxConstraints constraints) {
    //         return Size(child->getMinIntrinsicWidth(std::numeric_limits<double>::infinity()), 0.0);
    //     }
    // );

    // // [TODO] : cunyi
    // _textIntrinsicsCache->setPlaceholderDimensions(placeholderDimensions);
    // _textIntrinsicsCache->layout();
    // return _textIntrinsicsCache->minIntrinsicWidth;
    return 0.0;
}

// [TODO] : depend on TextPainter maxIntrinsicWidth
double RenderParagraph::computeMaxIntrinsicWidth(double height) {
    // if (!_canComputeIntrinsics()) {
    //     return 0.0;
    // }
    // auto placeholderDimensions = layoutInlineChildren(
    //     std::numeric_limits<double>::infinity(),
    //     [](std::shared_ptr<RenderBox> child, BoxConstraints constraints) {
    //         return Size(child->getMaxIntrinsicWidth(std::numeric_limits<double>::infinity()), 0.0);
    //     }
    // );
    // // [TODO] : cunyi
    // _textIntrinsicsCache->setPlaceholderDimensions(placeholderDimensions);
    // return _textIntrinsicsCache->layout().maxIntrinsicWidth;
    return 0.0;
}

// [TODO] : depend on TextPainter and ChildLayoutHelper
double RenderParagraph::_computeIntrinsicHeight(double width) {
    // if (!_canComputeIntrinsics()) {
    //     return 0.0;
    // }

    // // [TODO] : cunyi
    // _textIntrinsicsCache->setPlaceholderDimensions(layoutInlineChildren(width, ChildLayoutHelper::dryLayoutChild));
    // return _textIntrinsicsCache->layout(width, _adjustMaxWidth(width)).height;
    return 0.0;
}

// [TODO] : depend on _computeIntrinsicHeight()
double RenderParagraph::computeMinIntrinsicHeight(double width) {
    // return _computeIntrinsicHeight(width);
    return 0.0;
}

// [TODO] : depend on _computeIntrinsicHeight()
double RenderParagraph::computeMaxIntrinsicHeight(double width) {
    // return _computeIntrinsicHeight(width);
    return 0.0;
}

// [TODO] : depend on TextPainter
std::optional<double> RenderParagraph::computeDistanceToActualBaseline(TextBaseline baseline) {
    // assert(!debugNeedsLayout()); // 暂时不知道定义在哪
    // assert(constraints.debugAssertIsValid());
    // Constraints curConstraint = constraints();
    // BoxConstraints& boxConstraint = static_cast<BoxConstraints&>(curConstraint);
    // _layoutTextWithConstraints(boxConstraint);
    // // [TODO] :(garyq): Since our metric for ideographic baseline is currently
    // // inaccurate and the non-alphabetic baselines are based off of the
    // // alphabetic baseline, we use the alphabetic for now to produce correct
    // // layouts. We should eventually change this back to pass the `baseline`
    // // property when the ideographic baseline is properly implemented
    // // (https://github.com/flutter/flutter/issues/22625).
    // return _textPainter->computeDistanceToActualBaseline(TextBaseline::alphabetic);
    return 0.0;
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
        return tmp;  // cunyi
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

// [TODO] : depend on class TextPainter
bool RenderParagraph::hitTestChildren(BoxHitTestResult& result, const Offset& position) {
//     auto glyph = _textPainter->getClosestGlyphForOffset(position);
//     // The hit-test can't fall through the horizontal gaps between visually
//     // adjacent characters on the same line, even with a large letter-spacing or
//     // text justification, as graphemeClusterLayoutBounds.width is the advance
//     // width to the next character, so there's no gap between their
//     // graphemeClusterLayoutBounds rects.
//     auto spanHit = glyph && glyph->graphemeClusterLayoutBounds.contains(position)
//         ? _textPainter->getText()->getSpanForPosition(TextPosition(glyph->graphemeClusterCodeUnitRange.start))
//         : nullptr;
//     if (spanHit && spanHit->isHitTestTarget()) { // [TODO] : cunyi
//         result.add(HitTestEntry(spanHit));
//         return true;
//     }
//     return hitTestInlineChildren(result, position);
    return true;
}

bool RenderParagraph::getDebugHasOverflowShader() {
    return _overflowShader != nullptr;
}

// [TODO] : RelayoutWhenSystemFontsChangeMixin and TextPainter
// void RenderParagraph::systemFontsDidChange() {
//     RelayoutWhenSystemFontsChangeMixin::systemFontsDidChange();
//     _textPainter->markNeedsLayout();
// }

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
    // Size size = _getTextIntrinsics()->getSize(); [TODO]: depend on class TextPainter
    Size size = Size();
    return boxConstraints.constrain(size);
}

// [TODO] : ChildLayoutHelper
void RenderParagraph::performLayout() {
//     auto constraints = this->constraints;
//     _placeholderDimensions = layoutInlineChildren(constraints.maxWidth, ChildLayoutHelper::layoutChild);
//     Constraints curConstraint = constraints();
//     BoxConstraints& boxConstraint = static_cast<BoxConstraints&>(curConstraint);
//     _layoutTextWithConstraints(boxConstraint);
//     positionInlineChildren(_textPainter->getInlinePlaceholderBoxes());

//     // We grab _textPainter.size and _textPainter.didExceedMaxLines here because
//     // assigning to `size` will trigger us to validate our intrinsic sizes,
//     // which will change _textPainter's layout because the intrinsic size
//     // calculations are destructive. Other _textPainter state will also be
//     // affected. See also RenderEditable which has a similar issue.
//     auto textSize = _textPainter->getSize();
//     auto textDidExceedMaxLines = _textPainter->didExceedMaxLines();
//     size = constraints.constrain(textSize);

//     bool didOverflowHeight = size.height < textSize.height || textDidExceedMaxLines;
//     bool didOverflowWidth = size.width < textSize.width;
//     // TODO(abarth): We're only measuring the sizes of the line boxes here. If
//     // the glyphs draw outside the line boxes, we might think that there isn't
//     // visual overflow when there actually is visual overflow. This can become
//     // a problem if we start having horizontal overflow and introduce a clip
//     // that affects the actual (but undetected) vertical overflow.
//     bool hasVisualOverflow = didOverflowWidth || didOverflowHeight;
//     if (hasVisualOverflow) {
//         switch (_overflow) {
//             case TextOverflow::visible:
//                 _needsClipping = false;
//                 _overflowShader = nullptr;
//                 break;
//             case TextOverflow::clip:
//             case TextOverflow::ellipsis:
//                 _needsClipping = true;
//                 _overflowShader = nullptr;
//                 break;
//             case TextOverflow::fade: {
//                 _needsClipping = true;
//                 auto fadeSizePainter = TextPainter(
//                     std::make_shared<TextSpan>(_textPainter->getText()->getStyle(), "\u2026"),
//                     _textPainter->getTextDirection(),
//                     _textPainter->getTextScaler(),
//                     _textPainter->getLocale()
//                 );
//                 fadeSizePainter->layout();
//                 if (didOverflowWidth) {
//                     auto fadeStart = _textPainter->getTextDirection() == TextDirection::rtl
//                         ? fadeSizePainter->getWidth()
//                         : size.width - fadeSizePainter->getWidth();
//                     auto fadeEnd = _textPainter->getTextDirection() == TextDirection::rtl
//                         ? 0.0
//                         : size.width;
//                     _overflowShader = ui::Gradient::linear(
//                         Offset(fadeStart, 0.0),
//                         Offset(fadeEnd, 0.0),
//                         {Color(0xFFFFFFFF), Color(0x00FFFFFF)}
//                     );
//                 } else {
//                     auto fadeEnd = size.height;
//                     auto fadeStart = fadeEnd - fadeSizePainter->getHeight() / 2.0;
//                     _overflowShader = ui::Gradient::linear(
//                         Offset(0.0, fadeStart),
//                         Offset(0.0, fadeEnd),
//                         {Color(0xFFFFFFFF), Color(0x00FFFFFF)}
//                     );
//                 }
//                 fadeSizePainter->dispose();
//                 break;
//             }
//         }
//     } else {
//         _needsClipping = false;
//         _overflowShader = nullptr;
//     }
}

// [TODO]: RenderBox虚继承RenderObject，无法使用static_cast，
// 所以把defaultApplyPaintTransform的签名也改为RenderObject*
void RenderParagraph::applyPaintTransform(RenderObject* child, Matrix4& transform) {
    defaultApplyPaintTransform(child, transform);
}

// [TODO] : depend on TextPainter
void RenderParagraph::paint(PaintingContext& context, const Offset& offset) {
//     // Text alignment only triggers repaint so it's possible the text layout has
//     // been invalidated but performLayout wasn't called at this point. Make sure
//     // the TextPainter has a valid layout.
//     Constraints curConstraint = constraints();
//     BoxConstraints& boxConstraint = static_cast<BoxConstraints&>(curConstraint);
//     _layoutTextWithConstraints(boxConstraint);
//     assert([&] {
//         if (debugRepaintTextRainbowEnabled) {
//             auto paint = Paint();
//             paint->setColor(debugCurrentRepaintColor.toColor());
//             context.canvas->drawRect(offset & getSize(), paint);
//         }
//         return true;
//     }());

//     if (_needsClipping) {
//         auto bounds = offset & getSize();
//         if (_overflowShader) {
//             // This layer limits what the shader below blends with to be just the
//             // text (as opposed to the text and its background).
//             context.getCanvas().saveLayer(bounds, Paint());
//         } else {
//             context.getCanvas().save();
//         }
//         context.getCanvas().clipRect(bounds); // [TODO] : 定义不同
//     }

//     if (!_lastSelectableFragments.empty()) {
//         for (const auto& fragment : _lastSelectableFragments) {
//             fragment->paint(context, offset);
//         }
//     }

//     _textPainter->paint(context.getCanvas(), offset);

//     paintInlineChildren(context, offset);

//     if (_needsClipping) {
//         if (_overflowShader) {
//             context.getCanvas()->translate(offset.dx(), offset.dy());
//             auto paint = Paint();
//             paint->setBlendMode(BlendMode::modulate);
//             paint->setShader(_overflowShader);
//             context.getCanvas().drawRect(Offset::zero & getSize(), paint);
//         }
//         context.getCanvas().restore();
//     }
}

// [TODO] : depend on TextPainter
Offset RenderParagraph::getOffsetForCaret(TextPosition position, Rect caretPrototype) {
//     assert(!debugNeedsLayout());
//     Constraints curConstraint = constraints();
//     BoxConstraints& boxConstraint = static_cast<BoxConstraints&>(curConstraint);
//     _layoutTextWithConstraints(boxConstraint);
//     return _textPainter->getOffsetForCaret(position, caretPrototype);
    return Offset();
}

// [TODO] : depend on TextPainter
double RenderParagraph::getFullHeightForCaret(TextPosition position) {
//     assert(!debugNeedsLayout());
//     Constraints curConstraint = constraints();
//     BoxConstraints& boxConstraint = static_cast<BoxConstraints&>(curConstraint);
//     _layoutTextWithConstraints(boxConstraint);
//     return _textPainter->getFullHeightForCaret(position, Rect::zero);
    return 0.0;
}

// [TODO] : depend on TextPainter
std::vector<TextBox> RenderParagraph::getBoxesForSelection(
    TextSelection selection,
    BoxHeightStyle boxHeightStyle,
    BoxWidthStyle boxWidthStyle
) const {
    // assert(!debugNeedsLayout());
    // Constraints curConstraint = constraints();
    // BoxConstraints& boxConstraint = static_cast<BoxConstraints&>(curConstraint);
    // _layoutTextWithConstraints(boxConstraint);
    // return _textPainter->getBoxesForSelection(selection, boxHeightStyle, boxWidthStyle);
    return {};
}

// [TODO] : depend on TextPainter
// TextPosition RenderParagraph::getPositionForOffset(Offset offset) {
//     assert(!debugNeedsLayout());
//     Constraints curConstraint = constraints();
//     BoxConstraints& boxConstraint = static_cast<BoxConstraints&>(curConstraint);
//     _layoutTextWithConstraints(boxConstraint);
//     return _textPainter->getPositionForOffset(offset);
// }

// [TODO] : depend on TextPainter
// TextRange RenderParagraph::getWordBoundary(TextPosition position) {
//     assert(!debugNeedsLayout());
//     Constraints curConstraint = constraints();
//     BoxConstraints& boxConstraint = static_cast<BoxConstraints&>(curConstraint);
//     _layoutTextWithConstraints(boxConstraint);
//     return _textPainter->getWordBoundary(position);
// }

// [TODO] : depend on TextPainter
// TextRange RenderParagraph::_getLineAtOffset(TextPosition position) {
//     return _textPainter->getLineBoundary(position);
// }

// [TODO] : depend on TextPainter
// TextPosition RenderParagraph::_getTextPositionAbove(TextPosition position) {
//     // -0.5 of preferredLineHeight points to the middle of the line above.
//     double preferredLineHeight = _textPainter->getPreferredLineHeight();
//     double verticalOffset = -0.5 * preferredLineHeight;
//     return _getTextPositionVertical(position, verticalOffset);
// }

// [TODO] : depend on TextPainter
// TextPosition RenderParagraph::_getTextPositionBelow(TextPosition position) {
//      // 1.5 of preferredLineHeight points to the middle of the line below.
//     double preferredLineHeight = _textPainter->getPreferredLineHeight();
//     double verticalOffset = 1.5 * preferredLineHeight;
//     return _getTextPositionVertical(position, verticalOffset);
// }

// [TODO] : depend on TextPainter
// TextPosition RenderParagraph::_getTextPositionVertical(TextPosition position, double verticalOffset) {
//     Offset caretOffset = _textPainter->getOffsetForCaret(position, Rect::zero);
//     Offset caretOffsetTranslated = caretOffset.translate(0.0, verticalOffset);
//     return _textPainter->getPositionForOffset(caretOffsetTranslated);
// }

// [TODO] : depend on TextPainter
// Size RenderParagraph::getTextSize() const {
//     assert(!debugNeedsLayout());
//     return _textPainter->getSize();
// }

// [TODO] : depend on TextPainter
// bool RenderParagraph::getDidExceedMaxLines() const {
//     assert(!debugNeedsLayout());
//     return _textPainter->didExceedMaxLines();
// }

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
        // [TODO] : 非静态函数不能直接给setChildConfigurationsDelegate
        // config.setChildConfigurationsDelegate(_childSemanticsConfigurationsDelegate);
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
            for (const auto& textBox : rects) {  // [TODO] :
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
            // [TODO] : 没有打开-frtti，所以给加了一个虚函数getType()来区分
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

// [TODO] : depend on InlineSpan->toDiagnosticsNode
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
        // _lastSelectableFragments = _getSelectableFragments(); [TODO] : depend on _getSelectableFragments()
    }
    for (const auto& fragment : _lastSelectableFragments) {
        _registrar->add(fragment.get());
    }
    if (!_lastSelectableFragments.empty()) {
        markNeedsCompositingBitsUpdate();
    }
}

void RenderParagraph::_removeSelectionRegistrarSubscription() {
    if (!_registrar || !_lastSelectableFragments.empty()) {
        return;
    }
    for (const auto& fragment : _lastSelectableFragments) {
        _registrar->remove(fragment.get());
    }
}

// [TODO] : depend on _SelectableFragment
// std::vector<std::shared_ptr<_SelectableFragment>> RenderParagraph::_getSelectableFragments() {
//     std::string plainText = getText()->toPlainText(false);
//     std::vector<std::shared_ptr<_SelectableFragment>> result;
//     size_t start = 0;
//     while (start < plainText.length()) {
//         size_t end = plainText.find(_placeholderCharacter, start);
//         if (start != end) {
//             if (end == std::string::npos) {
//                 end = plainText.length();
//             }
//             result.push_back(
//                 std::make_shared<_SelectableFragment>(
//                     this,
//                     TextRange(start, end),
//                     plainText
//                 )
//             );
//             start = end;
//         }
//         start++;
//     }
//     return result;
// }

void RenderParagraph::_disposeSelectableFragments() {
    if (!_lastSelectableFragments.empty()) {
        return;
    }
    for (const auto& fragment : _lastSelectableFragments) {
        fragment->dispose();
    }
    _lastSelectableFragments = {};
}

double RenderParagraph::_adjustMaxWidth(double maxWidth) const {
    return _softWrap || (_overflow == TextOverflow::ELLIPSIS ? maxWidth : std::numeric_limits<double>::infinity());
}

void RenderParagraph::_layoutTextWithConstraints(BoxConstraints& constraints) {
    std::optional<std::vector<PlaceholderDimensions>> optVec = std::make_optional(_placeholderDimensions);
    _textPainter->setPlaceholderDimensions(optVec);
    _textPainter->layout(constraints.minWidth, _adjustMaxWidth(constraints.maxWidth));
}

std::function<void()> RenderParagraph::_createShowOnScreenFor(std::shared_ptr<Key> key) {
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
} // namespace keels 