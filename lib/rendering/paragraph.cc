#include "paragraph.h"
#include "flutter/lib/gestures/tap.h"
#include "flutter/lib/gestures/multitap.h"
#include "flutter/lib/gestures/long_press.h"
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
        fragment->ChangeNotifier::dispose();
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

_SelectableFragment::_SelectableFragment(
    std::shared_ptr<RenderParagraph> paragraphParam,
    const std::string& fullTextParam,
    std::shared_ptr<TextRange> rangeParam
) : paragraph(paragraphParam),
    fullText(fullTextParam),
    range(rangeParam)
{
    assert(range->isValid() && !range->isCollapsed() && range->isNormalized());
    
    if (kFlutterMemoryAllocationsEnabled) {
    // [TODO]
    //   ChangeNotifier::maybeDispatchObjectCreation();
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

    std::shared_ptr<Offset> startOffset = std::make_shared<Offset>(paragraph->_getOffsetForPosition(
        TextPosition(selectionStart)
    ));

    std::shared_ptr<Offset> endOffset;

    if (selectionStart == selectionEnd) {
        endOffset = startOffset;
    } else {
        endOffset = std::make_shared<Offset>(paragraph->_getOffsetForPosition(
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
        std::make_shared<SelectionPoint>(startOffset,
                                         paragraph->_textPainter->getPreferredLineHeight(),
                                         flipHandles ? TextSelectionHandleType::RIGHT 
                                                     : TextSelectionHandleType::LEFT),
        std::make_shared<SelectionPoint>(endOffset,
                                         paragraph->_textPainter->getPreferredLineHeight(),
                                         flipHandles ? TextSelectionHandleType::LEFT 
                                                     : TextSelectionHandleType::RIGHT),
        selectionRects);
}

SelectionResult _SelectableFragment::dispatchSelectionEvent(std::shared_ptr<SelectionEvent> &event)
{
    SelectionResult result = SelectionResult::NEXT;
    auto existingSelectionStart = _textSelectionStart;
    auto existingSelectionEnd = _textSelectionEnd;

    // [TODO]
    // switch (event->type) {
    //     case SelectionEventType::STARTEDGEUPDATE:
    //     case SelectionEventType::ENDEDGEUPDATE: {
    //         std::shared_ptr<SelectionEdgeUpdateEvent> edgeEvent = std::static_pointer_cast<SelectionEdgeUpdateEvent>(event);
    //         switch (edgeEvent->granularity()) {
    //             case TextGranularity::CHARACTER:
    //                 result = _updateSelectionEdge(edgeEvent->globalPosition(0), 
    //                     event->type == SelectionEventType::ENDEDGEUPDATE);
    //                 break;
    //             case TextGranularity::Word:
    //                 // FIXME: Word boundary detection may have performance overhead
    //                 result = _updateSelectionEdgeByWord(edgeEvent->globalPosition(),
    //                     event->type == SelectionEventType::ENDEDGEUPDATE);
    //                 break;
    //             default:
    //                 assert(false && "Unsupported granularity");
    //         }
    //         break;
    //     }
    // }

    // assert(_textSelectionStart != std::nullopt && _textSelectionEnd != std::nullopt);

    // if (_textSelectionStart.value() != existingSelectionStart.value() || _textSelectionEnd.value() != existingSelectionEnd.value()) {
    //     _didChangeSelection();
    // }
    return result;
}

std::shared_ptr<SelectedContent> _SelectableFragment::getSelectedContent()
{
    if (!_textSelectionStart || !_textSelectionEnd) {
        return nullptr;
    }

    const int64_t start = std::min(_textSelectionStart->getOffset(), _textSelectionEnd->getOffset());
    const int64_t end = std::max(_textSelectionStart->getOffset(), _textSelectionEnd->getOffset());
    return std::make_shared<SelectedContent>(fullText.substr(start, end - start));
}

void _SelectableFragment::_didChangeSelection()
{
    paragraph->markNeedsPaint();
    _updateSelectionGeometry();
}

SelectionResult _SelectableFragment::_updateSelectionEdge(const Offset& globalPosition, bool isEnd) {
    // [TODO]:
    // _setSelectionPosition(nullopt, isEnd);

    // auto transform = paragraph->getTransformTo(nullptr);
    // auto invertedTransform = transform.invert();
    // const auto localPosition = MatrixUtils::transformPoint(transform, globalPosition);

    // if (_rect.isEmpty()) {
    //     return SelectionUtils::getResultBasedOnRect(_rect, localPosition);
    // }

    // const auto adjustedOffset = SelectionUtils::adjustDragOffset(_rect, localPosition, 
    //     paragraph->getTextDirection());
    
    // const auto position = _clampTextPosition(paragraph->getPositionForOffset(adjustedOffset));
    // _setSelectionPosition(position, isEnd);

    // if (position.offset == range.end) return SelectionResult::Next;
    // if (position.offset == range.start) return SelectionResult::Previous;

    // return SelectionUtils::getResultBasedOnRect(_rect, localPosition);
    return SelectionResult::NEXT;
}

TextPosition _SelectableFragment::_closestWordBoundary(
    const _WordBoundaryRecord& wordBoundary,
    const TextPosition& position) const 
{
    const auto diffStart = std::abs(position.getOffset() - wordBoundary.first.getOffset());
    const auto diffEnd = std::abs(position.getOffset() - wordBoundary.second.getOffset());
    return (diffStart < diffEnd) ? wordBoundary.first : wordBoundary.second;
}

std::shared_ptr<TextPosition> _SelectableFragment::_updateSelectionStartEdgeByWord(
    const _WordBoundaryRecord& wordBoundary,
    std::shared_ptr<TextPosition> position,
    std::shared_ptr<TextPosition> existingSelectionStart,
    std::shared_ptr<TextPosition> existingSelectionEnd)
{
    // [TODO]:
    // TextPosition* targetPosition = nullptr;
    // if (wordBoundary != nullptr) {
    //     assert(wordBoundary->wordStart.offset >= range.start && 
    //            wordBoundary->wordEnd.offset <= range.end);

    //     if (_selectableContainsOriginWord && 
    //         existingSelectionStart != nullptr && 
    //         existingSelectionEnd != nullptr) 
    //     {
    //         const bool isSamePosition = position.offset == existingSelectionEnd->offset;
    //         const bool isSelectionInverted = existingSelectionStart->offset > existingSelectionEnd->offset;
    //         const bool shouldSwapEdges = !isSamePosition && 
    //             (isSelectionInverted != (position.offset > existingSelectionEnd->offset));

    //         if (shouldSwapEdges) {
    //             if (position.offset < existingSelectionEnd->offset) {
    //                 targetPosition = &wordBoundary->wordStart;
    //             } else {
    //                 targetPosition = &wordBoundary->wordEnd;
    //             }

    //             // Original Dart注释保留
    //             const _WordBoundaryRecord localWordBoundary = 
    //                 _getWordBoundaryAtPosition(*existingSelectionEnd);
    //             assert(localWordBoundary.wordStart.offset >= range.start && 
    //                    localWordBoundary.wordEnd.offset <= range.end);
    //             _setSelectionPosition(
    //                 (existingSelectionEnd->offset == localWordBoundary.wordStart.offset) 
    //                     ? localWordBoundary.wordEnd 
    //                     : localWordBoundary.wordStart, 
    //                 true
    //             );
    //         } else {
    //             // 分支逻辑处理
    //         }
    //     }
    // }
    // return targetPosition ? *targetPosition : position;
    return std::make_shared<TextPosition>(wordBoundary.first);
}

std::shared_ptr<TextPosition> _SelectableFragment::_updateSelectionEndEdgeByWord(
    const _WordBoundaryRecord& wordBoundary,
    std::shared_ptr<TextPosition> position,
    std::shared_ptr<TextPosition> existingSelectionStart,
    std::shared_ptr<TextPosition> existingSelectionEnd)
{
    // [TODO]:
    // TextPosition* targetPosition = nullptr;
    // if (wordBoundary != nullptr) {
    //     assert(wordBoundary->wordStart.offset >= range.start && 
    //            wordBoundary->wordEnd.offset <= range.end);

    //     if (_selectableContainsOriginWord && 
    //         existingSelectionStart != nullptr && 
    //         existingSelectionEnd != nullptr) 
    //     {
    //         const bool isSamePosition = position.offset == existingSelectionEnd->offset;
    //         const bool isSelectionInverted = existingSelectionStart->offset > existingSelectionEnd->offset;
    //         const bool shouldSwapEdges = !isSamePosition && 
    //             (isSelectionInverted != (position.offset > existingSelectionEnd->offset));

    //         if (shouldSwapEdges) {
    //             if (position.offset < existingSelectionEnd->offset) {
    //                 targetPosition = &wordBoundary->wordStart;
    //             } else {
    //                 targetPosition = &wordBoundary->wordEnd;
    //             }

    //             // Original Dart注释保留
    //             const _WordBoundaryRecord localWordBoundary = 
    //                 _getWordBoundaryAtPosition(*existingSelectionEnd);
    //             assert(localWordBoundary.wordStart.offset >= range.start && 
    //                    localWordBoundary.wordEnd.offset <= range.end);
    //             _setSelectionPosition(
    //                 (existingSelectionEnd->offset == localWordBoundary.wordStart.offset) 
    //                     ? localWordBoundary.wordEnd 
    //                     : localWordBoundary.wordStart, 
    //                 true
    //             );
    //         } else {
    //             // 分支逻辑处理
    //         }
    //     }
    // }
    // return targetPosition ? *targetPosition : position;
    return std::make_shared<TextPosition>(wordBoundary.first);
}

TextPosition _SelectableFragment::_clampTextPosition(const TextPosition& position)
{
    // Affinity of range.end is upstream.
    if (position.getOffset() > range->getEnd() ||
        (position.getOffset() == range->getEnd() && position.getAffinity() == TextAffinity::DOWNSTREAM)) {
        return TextPosition{range->getEnd(), TextAffinity::UPSTREAM};
    }
    if (position.getOffset() < range->getStart()) {
        return TextPosition{range->getStart()};
    }
    return position;
}

void _SelectableFragment::_setSelectionPosition(std::optional<TextPosition>& position, bool isEnd)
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
    // [TODO]:
    // const auto localPos = paragraph->globalToLocal(globalPosition);
    // const auto position = paragraph->getPositionForOffset(localPos);

    // if (_positionIsWithinCurrentSelection(position) && 
    //     _textSelectionStart != _textSelectionEnd) 
    // {
    //     return SelectionResult::end;
    // }

    // const auto wordBoundary = _getWordBoundaryAtPosition(position);

    // if (wordBoundary.first->getOffset() < range->getStart() && 
    //     wordBoundary.second->getOffset() <= range->getStart()) 
    // {
    //     return SelectionResult::previous;
    // } else if (wordBoundary.first->getOffset() >= range->getEnd() &&
    //            wordBoundary.second->getOffset() > range->getEnd()) 
    // {
    //     return SelectionResult::NEXT;
    // }

    // assert(wordBoundary.first->getOffset() >= range->getStart() &&
    //        wordBoundary.second->getOffset() <= range->getEnd());

    // _textSelectionStart = wordBoundary.first;
    // _textSelectionEnd = wordBoundary.second;
    // _selectableContainsOriginWord = true;
    return SelectionResult::END;
}

// [TODO]
// _WordBoundaryRecord _SelectableFragment::_getWordBoundaryAtPosition(
//     const TextPosition& position) 
// {
//     const auto word = paragraph->getWordBoundary(position);
//     assert(word.isNormalized());

//     TextPosition start, end;
//     if (position.offset > word.end()) {
//         start = end = TextPosition(position.offset);
//     } else {
//         start = TextPosition(word.start());
//         end = TextPosition(word.end(), TextAffinity::upstream);
//     }
//     return {start, end};
// }

SelectionResult _SelectableFragment::_handleDirectionallyExtendSelection(
    double horizontalBaseline,
    bool isExtent,
    SelectionExtendDirection movement
)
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
        Offset(horizontalBaseline, 0)
    ).dx();
    assert(!std::isnan(baselineInParagraphCoordinates));

    // [TODO]:
    // TextPosition newPosition;
    SelectionResult result;

    switch (movement) {
        case SelectionExtendDirection::PREVIOUSLINE:
        case SelectionExtendDirection::NEXTLINE: {
            assert(_textSelectionEnd.has_value() && _textSelectionStart.has_value());
            const TextPosition& targetedEdge = isExtent ? 
                _textSelectionEnd.value() : 
                _textSelectionStart.value();
            // [TODO]:
            // auto moveResult = _handleVerticalMovement(
            //     targetedEdge,
            //     baselineInParagraphCoordinates,
            //     movement == SelectionExtendDirection::nextLine
            // );
            // newPosition = moveResult.first;
            // result = moveResult.second;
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
            
            // [TODO]:
            // const Offset baselineOffsetInParagraphCoordinates(
            //     baselineInParagraphCoordinates,
            //     edgeOffsetInParagraphCoordinates.dy - 
            //     paragraph._textPainter.preferredLineHeight / 2.0
            // );

            // newPosition = paragraph.getPositionForOffset(
            //     baselineOffsetInParagraphCoordinates
            // );
            result = SelectionResult::END;
            break;
        }
    }

    // [TODO]:
    // if (isExtent) {
    //     _textSelectionEnd = newPosition;
    // } else {
    //     _textSelectionStart = newPosition;
    // }
    // return result;
    return SelectionResult::END;
}

SelectionResult _SelectableFragment::_handleGranularlyExtendSelection(
    bool forward,
    bool isExtent,
    TextGranularity granularity
)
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

    // [TODO]:
    // SelectionResult result;
    // TextPosition newPosition;

    // switch (granularity) {
    //     case TextGranularity::character: {
    //         const std::string text = range.textInside(fullText);
    //         newPosition = _moveBeyondTextBoundaryAtDirection(
    //             targetedEdge, 
    //             forward, 
    //             CharacterBoundary(text)
    //         );
    //         result = SelectionResult::END;
    //         break;
    //     }
        
    //     case TextGranularity::word: {
    //         const TextBoundary& textBoundary = 
    //             paragraph._textPainter.wordBoundaries.moveByWordBoundary;
    //         newPosition = _moveBeyondTextBoundaryAtDirection(
    //             targetedEdge, 
    //             forward, 
    //             textBoundary
    //         );
    //         result = SelectionResult::END;
    //         break;
    //     }
        
    //     case TextGranularity::line: {
    //         newPosition = _moveToTextBoundaryAtDirection(
    //             targetedEdge, 
    //             forward, 
    //             LineBoundary(*this)
    //         );
    //         result = SelectionResult::END;
    //         break;
    //     }
        
    //     case TextGranularity::document: {
    //         const std::string text = range.textInside(fullText);
    //         newPosition = _moveBeyondTextBoundaryAtDirection(
    //             targetedEdge, 
    //             forward, 
    //             DocumentBoundary(text)
    //         );
            
    //         if (forward && (newPosition.offset == range.end)) {
    //             result = SelectionResult::NEXT;
    //         } else if (!forward && (newPosition.offset == range.start)) {
    //             result = SelectionResult::PREVIOUS;
    //         } else {
    //             result = SelectionResult::END;
    //         }
    //         break;
    //     }
    // }

    // if (isExtent) {
    //     _textSelectionEnd = newPosition;
    // } else {
    //     _textSelectionStart = newPosition;
    // }
    // return result;
    return SelectionResult::END;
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

// [TODO]:
// std::pair<TextPosition, SelectionResult> _SelectableFragment::_handleVerticalMovement(
//     TextPosition position,
//     double horizontalBaselineInParagraphCoordinates,
//     bool below
// ) {
//     const auto lines = paragraph->_textPainter->computeLineMetrics();
//     const auto offset = paragraph->getOffsetForCaret(position, Rect::zero);
    
//     int currentLine = static_cast<int>(lines.size()) - 1;
//     for (const auto& lineMetrics : lines) {
//         if (lineMetrics.baseline > offset.dy) {
//             currentLine = lineMetrics.lineNumber;
//             break;
//         }
//     }

//     TextPosition newPosition;
//     if (below && currentLine == static_cast<int>(lines.size()) - 1) {
//         newPosition = TextPosition(range.end, TextAffinity::Upstream);
//     } else if (!below && currentLine == 0) {
//         newPosition = TextPosition(range.start);
//     } else {
//         const int newLine = below ? currentLine + 1 : currentLine - 1;
//         newPosition = _clampTextPosition(
//             paragraph->getPositionForOffset(
//                 Offset(horizontalBaselineInParagraphCoordinates, lines[newLine].baseline)
//             )
//         );
//     }

//     SelectionResult result;
//     if (newPosition.offset == range.start) {
//         result = SelectionResult::Previous;
//     } else if (newPosition.offset == range.end) {
//         result = SelectionResult::Next;
//     } else {
//         result = SelectionResult::End;
//     }

//     assert(result != SelectionResult::Next || below);
//     assert(result != SelectionResult::Previous || !below);
    
//     return {newPosition, result};
// }

bool _SelectableFragment::_positionIsWithinCurrentSelection(TextPosition position)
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

int _SelectableFragment::_compareTextPositions(TextPosition position, TextPosition otherPosition)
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

std::shared_ptr<std::vector<Rect>> _SelectableFragment::getBoundingBoxes()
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

std::shared_ptr<Rect> _SelectableFragment::getRect()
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
    // [TODO]:
    // auto line = paragraph->_getLineAtOffset(position);
    // const auto start = std::clamp(line.start, range.start, range.end);
    // const auto end = std::clamp(line.end, range.start, range.end);
    // return TextSelection{start, end};
    return nullptr;
}

std::shared_ptr<TextSelection> _SelectableFragment::getTextPositionAbove(const TextPosition& position)
{
    // [TODO]:
    // return _clampTextPosition(paragraph->_getTextPositionAbove(position));
    return nullptr;
}

std::shared_ptr<TextSelection> _SelectableFragment::getTextPositionBelow(const TextPosition& position)
{
    // [TODO]:
    // return _clampTextPosition(paragraph->_getTextPositionAbove(position));
    return nullptr;
}

std::shared_ptr<TextRange> _SelectableFragment::getWordBoundary(const TextPosition& position)
{
    // [TODO]:
    // return paragraph->getWordBoundary(position);
    return nullptr;
}

} // namespace keels 