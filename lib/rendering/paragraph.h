#ifndef FLUTTER_LIB_RENDERING_PARAGRAPH_H_
#define FLUTTER_LIB_RENDERING_PARAGRAPH_H_

#include <iostream>
#include <vector>
#include <memory>
#include <map>
#include <string>
#include <cassert>
#include <functional>
#include "object.h"
#include "box.h"
#include "selection.h"
#include "flutter/lib/painting/placeholder_span.h" // placeholderSpan 私有
// #include "flutter/lib/painting/text_scaler.h" // TextScale
#include "flutter/lib/services/text_editing.h" // TextSelection
#include "flutter/lib/services/text_layout_metrics.h" // TextLayoutMetrics
#include "flutter/lib/services/text_boundary.h" // TextBoundary
// #include "flutter/lib/semantics/semantics.h" // AttributedString
#include "flutter/lib/foundation/key.h" // Key
// #include "flutter/lib/painting/strut_style.h"
#include "flutter/lib/painting/inline_span.h" // InlineSpanSemanticsInformation
#include "flutter/lib/painting/text_painter.h" // PlaceholderDimensions TextBaseline PlaceholderAlignment
#include "layout_helper.h"
#include "flutter/lib/ui/text_glyphinfo.h" // LineMetrics
#include "flutter/lib/ui/painting.h" // Paint

namespace keels {
using _WordBoundaryRecord = std::pair<TextPosition, TextPosition>;

const std::string _kEllipsis = "\u2026";
// Used by the [RenderParagraph] to map its rendering children to their
// corresponding semantics nodes.
//
// The [RichText] uses this to tag the relation between its placeholder spans
// and their semantics nodes.
class PlaceholderSpanIndexSemanticsTag : public SemanticsTag {
public:
    /// Creates a semantics tag with the input `index`.
    ///
    /// Different [PlaceholderSpanIndexSemanticsTag]s with the same `index` are
    /// consider the same.
    explicit PlaceholderSpanIndexSemanticsTag(int64_t index);

    /// Equality operator.
    bool operator==(const PlaceholderSpanIndexSemanticsTag& other) const;

    /// Hash function for the tag.
    size_t getHashCode() const;

    /// The index of this tag.
    const int64_t index;
};

/// Parent data used by [RenderParagraph] and [RenderEditable] to annotate
/// inline contents (such as [WidgetSpan]s) with.
class TextParentData : public ContainerParentDataMixin<ParentData, RenderBox> {
public:
    /// The offset at which to paint the child in the parent's coordinate system.
    ///
    /// A `null` value indicates this inline widget is not laid out. For instance,
    /// when the inline widget has never been laid out, or the inline widget is
    /// ellipsized away.
    std::shared_ptr<Offset> getOffset() const;

    /// The [PlaceholderSpan] associated with this render child.
    ///
    /// This field is usually set by a [ParentDataWidget], and is typically not
    /// null when `performLayout` is called.
    std::shared_ptr<PlaceholderSpan> span;

    // Detaches the child from its parent.
    void detach() override;

    // Returns a string representation of this object.
    std::string toString() const override;

    std::string getType() override {
        return "TextParentData";
    }

    ParentDataKind getParentDataKind() override { return ParentDataKind::TEXT; }

    std::shared_ptr<Offset> _offset;
};

/// A mixin that provides useful default behaviors for text [RenderBox]es
/// ([RenderParagraph] and [RenderEditable] for example) with inline content
/// children managed by the [ContainerRenderObjectMixin] mixin.
///
/// This mixin assumes every child managed by the [ContainerRenderObjectMixin]
/// mixin corresponds to a [PlaceholderSpan], and they are organized in logical
/// order of the text (the order each [PlaceholderSpan] is encountered when the
/// user reads the text).
///
/// To use this mixin in a [RenderBox] class:
///
///  * Call [layoutInlineChildren] in the `performLayout` and `computeDryLayout`
///    implementation, and during intrinsic size calculations, to get the size
///    information of the inline widgets as a `List` of `PlaceholderDimensions`.
///    Determine the positioning of the inline widgets (which is usually done by
///    a [TextPainter] using its line break algorithm).
///
///  * Call [positionInlineChildren] with the positioning information of the
///    inline widgets.
///
///  * Implement [RenderBox.applyPaintTransform], optionally with
///    [defaultApplyPaintTransform].
///
///  * Call [paintInlineChildren] in [RenderBox.paint] to paint the inline widgets.
///
///  * Call [hitTestInlineChildren] in [RenderBox.hitTestChildren] to hit test the
///    inline widgets.
///
/// See also:
///
///  * [WidgetSpan.extractFromInlineSpan], a helper function for extracting
///    [WidgetSpan]s from an [InlineSpan] tree.
template<typename SuperClass>
class RenderInlineChildrenContainerDefaults : public ContainerRenderObjectMixin<SuperClass, RenderBox, TextParentData> {
static_assert(std::is_base_of_v<RenderBox, SuperClass>);
public:
    // Sets up the parent data for the given child.
    // [TODO] : 原签名: void setupParentData(RenderBox child)
    void setupParentData(const std::shared_ptr<RenderObject>& child) {
        if (child->parentData && child->parentData->getParentDataKind() != ParentDataKind::TEXT) {
            child->parentData = std::make_shared<TextParentData>();
        }
    }

    /// Computes the layout for every inline child using the given `layoutChild`
    /// function and the `maxWidth` constraint.
    ///
    /// Returns a list of [PlaceholderDimensions], representing the layout results
    /// for each child managed by the [ContainerRenderObjectMixin] mixin.
    ///
    /// Since this method does not impose a maximum height constraint on the
    /// inline children, some children may become taller than this [RenderBox].
    ///
    /// See also:
    ///
    ///  * [TextPainter.setPlaceholderDimensions], the method that usually takes
    ///    the layout results from this method as the input.
    std::vector<PlaceholderDimensions> layoutInlineChildren(double maxWidth, ChildLayouter layoutChild) {
        std::vector<PlaceholderDimensions> dimensions;
        for (auto child = this->getFirstChild(); child != nullptr; child = this->childAfter(child)) {
            dimensions.push_back(_layoutChild(child, maxWidth, layoutChild));
        }
        return dimensions;
    }


    /// Positions each inline child according to the coordinates provided in the
    /// `boxes` list.
    ///
    /// The `boxes` list must be in logical order, which is the order each child
    /// is encountered when the user reads the text. Usually the length of the
    /// list equals [childCount], but it can be less than that, when some children
    /// are omitted due to ellipsing. It never exceeds [childCount].
    ///
    /// See also:
    ///
    ///  * [TextPainter.inlinePlaceholderBoxes], the method that can be used to
    ///    get the input `boxes`.
    void positionInlineChildren(const std::vector<TextBox>& boxes) {
        auto child = this->getFirstChild();
        for (const auto& box : boxes) {
            if (child == nullptr) {
                assert(false && "The length of boxes should be less than or equal to childCount");
                return;
            }
            auto textParentData = std::static_pointer_cast<TextParentData>(child->parentData);
            // parentData->setOffset(Offset(box.left, box.top));
            textParentData->_offset = std::make_shared<Offset>(box.left, box.top);
            child = this->childAfter(child);
        }
        while (child != nullptr) {
            auto textParentData = std::static_pointer_cast<TextParentData>(child->parentData);
            textParentData->_offset = nullptr;
            child = this->childAfter(child);
        }
    }


    /// Applies the transform that would be applied when painting the given child
    /// to the given matrix.
    ///
    /// Render children whose [TextParentData.offset] is null zeros out the
    /// `transform` to indicate they're invisible thus should not be painted.
    void defaultApplyPaintTransform(const RenderBox& child, Matrix4& transform) {
        auto childParentData = std::static_pointer_cast<TextParentData>(child.parentData);
        auto offset = childParentData->getOffset();
        if (offset == nullptr) {
            transform.zero();  // 原为transform.setZero();
        } else {
            transform.translate(offset->dx(), offset->dy());
        }
    }


    /// Paints each inline child.
    ///
    /// Render children whose [TextParentData.offset] is null will be skipped by
    /// this method.
    void paintInlineChildren(PaintingContext& context, const Offset& offset) {
        for (auto child = this->getFirstChild(); child != nullptr; child = this->childAfter(child)) {
            auto childParentData = std::static_pointer_cast<TextParentData>(child->parentData);
            auto childOffset = childParentData->getOffset();
            if (childOffset == nullptr) {
                return;
            }
            context.paintChild(*child, *childOffset + offset);
        }
    }


    /// Performs a hit test on each inline child.
    ///
    /// Render children whose [TextParentData.offset] is null will be skipped by
    /// this method.
    bool hitTestInlineChildren(BoxHitTestResult& result, const Offset& position) {
        for (auto child = this->getFirstChild(); child != nullptr; child = this->childAfter(child)) {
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

protected:
    // Helper function to layout a single child.
    static PlaceholderDimensions _layoutChild(std::shared_ptr<RenderBox> child, double maxWidth, ChildLayouter layoutChild) {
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
};

class RenderParagraph;

/// A continuous, selectable piece of paragraph.
///
/// Since the selections in [PlaceholderSpan] are handled independently in its
/// subtree, a selection in [RenderParagraph] can't continue across a
/// [PlaceholderSpan]. The [RenderParagraph] splits itself on [PlaceholderSpan]
/// to create multiple `_SelectableFragment`s so that they can be selected
/// separately.
class _SelectableFragment : public Selectable,
                            public Diagnosticable,
                            public ChangeNotifier,
                            public TextLayoutMetrics,
                            public std::enable_shared_from_this<_SelectableFragment> {
public:
    _SelectableFragment(
        RenderParagraph* paragraphParam,
        const std::string& fullTextParam,
        std::shared_ptr<TextRange> rangeParam
    );

    virtual ~_SelectableFragment() = default;

    SelectionGeometry getValue() const override;

    RenderParagraph* paragraph;

    const std::string fullText;

    std::shared_ptr<TextRange> range;

    SelectionResult dispatchSelectionEvent(std::shared_ptr<SelectionEvent> &event) override;

    std::shared_ptr<SelectedContent> getSelectedContent() override;

    std::shared_ptr<Matrix4> getTransformTo(std::shared_ptr<RenderObject> &ancestor) override;

    void pushHandleLayers(std::shared_ptr<LayerLink> &startHandle, std::shared_ptr<LayerLink> &endHandle) override;

    std::shared_ptr<std::vector<Rect>>& getBoundingBoxes() override;

    std::shared_ptr<Rect>& getRect();

    void didChangeParagraphLayout();

    std::shared_ptr<Size> getSize() override;

    void paint(PaintingContext& context, const Offset& offset);

    std::shared_ptr<TextSelection> getLineAtOffset(const TextPosition& position) override;

    std::shared_ptr<TextPosition> getTextPositionAbove(const TextPosition& position) override;

    std::shared_ptr<TextPosition> getTextPositionBelow(const TextPosition& position) override;

    std::shared_ptr<TextRange> getWordBoundary(const TextPosition& position) override;

    // [TODO]: debug do not support now
    // void debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) override {}

    std::optional<TextPosition> _textSelectionStart;

    std::optional<TextPosition> _textSelectionEnd;


private:

    std::shared_ptr<std::vector<Rect>> _cachedBoundingBoxes;

    std::shared_ptr<Rect> _cachedRect;

    bool _selectableContainsOriginWord = false;

    std::shared_ptr<LayerLink> _startHandleLayerLink;

    std::shared_ptr<LayerLink> _endHandleLayerLink;

    SelectionGeometry _selectionGeometry;

    void _updateSelectionGeometry();

    SelectionGeometry _getSelectionGeometry();

    void _didChangeSelection();

    SelectionResult _updateSelectionEdge(const Offset& globalPosition, bool isEnd);

    std::shared_ptr<TextPosition> _closestWordBoundary(const _WordBoundaryRecord& wordBoundary, 
                                     const TextPosition& position) const;
    std::shared_ptr<TextPosition> _updateSelectionStartEdgeByWord(
        const std::optional<_WordBoundaryRecord>& wordBoundary,
        std::shared_ptr<TextPosition> position,
        std::shared_ptr<TextPosition> existingSelectionStart,
        std::shared_ptr<TextPosition> existingSelectionEnd
    );

    std::shared_ptr<TextPosition> _updateSelectionEndEdgeByWord(
        const std::optional<_WordBoundaryRecord>& wordBoundary,
        std::shared_ptr<TextPosition> position,
        std::shared_ptr<TextPosition> existingSelectionStart,
        std::shared_ptr<TextPosition> existingSelectionEnd
    );

    SelectionResult _updateSelectionEdgeByWord(const Offset& globalPosition, bool isEnd);

    std::shared_ptr<TextPosition> _clampTextPosition(const TextPosition& position);

    void _setSelectionPosition(const std::optional<TextPosition>& position, bool isEnd);

    SelectionResult _handleClearSelection();

    SelectionResult _handleSelectAll();

    SelectionResult _handleSelectWord(const Offset& globalPosition);

    _WordBoundaryRecord _getWordBoundaryAtPosition(const TextPosition& position);

    SelectionResult _handleDirectionallyExtendSelection(
        double horizontalBaseline,
        bool isExtent,
        const SelectionExtendDirection& movement
    );

    SelectionResult _handleGranularlyExtendSelection(
        bool forward,
        bool isExtent,
        const TextGranularity& granularity
    );

    // Move **beyond** the local boundary of the given type (unless range.start or
    // range.end is reached). Used for most TextGranularity types except for
    // TextGranularity.line, to ensure the selection movement doesn't get stuck at
    // a local fixed point.
    std::shared_ptr<TextPosition> _moveBeyondTextBoundaryAtDirection(
        std::shared_ptr<TextPosition> end,
        bool forward, 
        std::shared_ptr<TextBoundary> textBoundary);

    // Move **to** the local boundary of the given type. Typically used for line
    // boundaries, such that performing "move to line start" more than once never
    // moves the selection to the previous line.
    std::shared_ptr<TextPosition> _moveToTextBoundaryAtDirection(
        std::shared_ptr<TextPosition> end,
        bool forward, 
        std::shared_ptr<TextBoundary> textBoundary);

    std::pair<TextPosition, SelectionResult> _handleVerticalMovement(
        TextPosition position,
        double horizontalBaselineInParagraphCoordinates,
        bool below
    );

    /// Whether the given text position is contained in current selection
    /// range.
    ///
    /// The parameter `start` must be smaller than `end`.
    bool _positionIsWithinCurrentSelection(const TextPosition& position);

    /// Compares two text positions.
    ///
    /// Returns 1 if `position` < `otherPosition`, -1 if `position` > `otherPosition`,
    /// or 0 if they are equal.
    static int _compareTextPositions(const TextPosition& position, const TextPosition& otherPosition);
};

/// A render object that displays a paragraph of text.
class RenderParagraph : public RelayoutWhenSystemFontsChangeMixin<RenderInlineChildrenContainerDefaults<RenderBox>> {
public:
    /// Creates a paragraph render object.
    ///
    /// The [maxLines] property may be null (and indeed defaults to null), but if
    /// it is not null, it must be greater than zero.
    RenderParagraph(
        std::shared_ptr<InlineSpan> text,
        TextAlign textAlign = TextAlign::START,
        TextDirection textDirection = TextDirection::LTR,
        bool softWrap = true,
        TextOverflow overflow = TextOverflow::CLIP,
        double textScaleFactor = 1.0,
        const std::shared_ptr<TextScaler>& textScaler = TextScaler::noScaling(),
        int64_t maxLines = -1,
        std::shared_ptr<Locale> locale = nullptr,
        std::shared_ptr<StrutStyle> strutStyle = nullptr,
        TextWidthBasis textWidthBasis = TextWidthBasis::PARENT,
        std::shared_ptr<TextHeightBehavior> textHeightBehavior = nullptr,
        std::vector<std::shared_ptr<RenderBox>> children = {},
        std::shared_ptr<Color> selectionColor = nullptr,
        std::shared_ptr<SelectionRegistrar> registrar = nullptr
    );

    ~RenderParagraph() override;

    virtual RenderObjectKind getRenderObjectKind() const override { return RenderObjectKind::VIEW; }

    /// The text to display.
    std::shared_ptr<InlineSpan> getText() const;
    void setText(std::shared_ptr<InlineSpan> value);

    /// The ongoing selections in this paragraph.
    ///
    /// The selection does not include selections in [PlaceholderSpan] if there
    /// are any.
    std::vector<TextSelection> getSelections() const;

    /// The [SelectionRegistrar] this paragraph will be, or is, registered to.
    std::shared_ptr<SelectionRegistrar> getRegistrar() const;
    void setRegistrar(std::shared_ptr<SelectionRegistrar> value);

    // alwaysNeedsCompositing的get方法
    bool alwaysNeedsCompositing() const override;

    void markNeedsLayout() override;

    void dispose() override;

    /// How the text should be aligned horizontally.
    std::shared_ptr<TextAlign> getTextAlign() const;

    void setTextAlign(TextAlign value);

    /// The directionality of the text.
    ///
    /// This decides how the [TextAlign.start], [TextAlign.end], and
    /// [TextAlign.justify] values of [textAlign] are interpreted.
    ///
    /// This is also used to disambiguate how to render bidirectional text. For
    /// example, if the [text] is an English phrase followed by a Hebrew phrase,
    /// in a [TextDirection.ltr] context the English phrase will be on the left
    /// and the Hebrew phrase to its right, while in a [TextDirection.rtl]
    /// context, the English phrase will be on the right and the Hebrew phrase on
    /// its left.
    TextDirection getTextDirection() const;
    void setTextDirection(TextDirection value);

    /// Whether the text should break at soft line breaks.
    ///
    /// If false, the glyphs in the text will be positioned as if there was
    /// unlimited horizontal space.
    ///
    /// If [softWrap] is false, [overflow] and [textAlign] may have unexpected
    /// effects.
    bool getSoftWrap() const;
    void setSoftWrap(bool value);

    /// How visual overflow should be handled.
    TextOverflow getOverflow() const;
    void setOverflow(TextOverflow value);

    /// Deprecated. Will be removed in a future version of Flutter. Use
    /// [textScaler] instead.
    ///
    /// The number of font pixels for each logical pixel.
    ///
    /// For example, if the text scale factor is 1.5, text will be 50% larger than
    /// the specified font size.
    double getTextScaleFactor() const;
    void setTextScaleFactor(double value);

    /// {@macro flutter.painting.textPainter.textScaler}
    const std::shared_ptr<TextScaler> getTextScaler() const;
    void setTextScaler(const std::shared_ptr<TextScaler> &value);

    /// An optional maximum number of lines for the text to span, wrapping if
    /// necessary. If the text exceeds the given number of lines, it will be
    /// truncated according to [overflow] and [softWrap].
    int64_t getMaxLines() const;
    /// The value may be null. If it is not null, then it must be greater than
    /// zero.
    void setMaxLines(int64_t value);

    /// Used by this paragraph's internal [TextPainter] to select a
    /// locale-specific font.
    ///
    /// In some cases, the same Unicode character may be rendered differently
    /// depending on the locale. For example, the '骨' character is rendered
    /// differently in the Chinese and Japanese locales. In these cases, the
    /// [locale] may be used to select a locale-specific font.
    std::shared_ptr<Locale> getLocale() const;
    /// The value may be null.
    void setLocale(std::shared_ptr<Locale> value);

    /// {@macro flutter.painting.textPainter.strutStyle}
    std::shared_ptr<StrutStyle> getStrutStyle() const;
    /// The value may be null.
    void setStrutStyle(std::shared_ptr<StrutStyle> value);

    /// {@macro flutter.painting.textPainter.textWidthBasis}
    std::shared_ptr<TextWidthBasis> getTextWidthBasis() const;
    void setTextWidthBasis(std::shared_ptr<TextWidthBasis> value);

    /// {@macro dart.ui.textHeightBehavior}
    std::shared_ptr<TextHeightBehavior> getTextHeightBehavior() const;
    void setTextHeightBehavior(std::shared_ptr<TextHeightBehavior> value);

    /// The color to use when painting the selection.
    ///
    /// Ignored if the text is not selectable (e.g. if [registrar] is null).
    std::shared_ptr<Color> getSelectionColor() const;
    void setSelectionColor(std::shared_ptr<Color> value);

    double computeMinIntrinsicWidth(double height) override;
    double computeMaxIntrinsicWidth(double height) override;
    double computeMinIntrinsicHeight(double width) override;
    double computeMaxIntrinsicHeight(double width) override;

    // 原本是double
    std::optional<double> computeDistanceToActualBaseline(TextBaseline baseline) override;

    bool hitTestSelf(const Offset& position) override;

    bool hitTestChildren(BoxHitTestResult& result, const Offset& position) override;

    /// Whether this paragraph currently has a [dart:ui.Shader] for its overflow
    /// effect.
    ///
    /// Used to test this object. Not for use in production.
    bool getDebugHasOverflowShader();

    void systemFontsDidChange() override; // 继承RelayoutWhenSystemFontsChangeMixin

    Size computeDryLayout(const Constraints& constraints) override;

    void performLayout() override;

    void applyPaintTransform(const RenderObject& child, Matrix4& transform) override;

    void paint(PaintingContext& context, const Offset& offset) override;

    /// Returns the offset at which to paint the caret.
    ///
    /// Valid only after [layout].
    Offset getOffsetForCaret(TextPosition position, Rect caretPrototype);

    /// {@macro flutter.painting.textPainter.getFullHeightForCaret}
    ///
    /// Valid only after [layout].
    double getFullHeightForCaret(TextPosition position);
    
    /// Returns a list of rects that bound the given selection.
    ///
    /// The [boxHeightStyle] and [boxWidthStyle] arguments may be used to select
    /// the shape of the [TextBox]es. These properties default to
    /// [ui.BoxHeightStyle.tight] and [ui.BoxWidthStyle.tight] respectively.
    ///
    /// A given selection might have more than one rect if the [RenderParagraph]
    /// contains multiple [InlineSpan]s or bidirectional text, because logically
    /// contiguous text might not be visually contiguous.
    ///
    /// Valid only after [layout].
    ///
    /// See also:
    ///
    ///  * [TextPainter.getBoxesForSelection], the method in TextPainter to get
    ///    the equivalent boxes.
    std::vector<TextBox> getBoxesForSelection(
        TextSelection selection,
        BoxHeightStyle boxHeightStyle = BoxHeightStyle::TIGHT,
        BoxWidthStyle boxWidthStyle = BoxWidthStyle::TIGHT
    );

    /// Returns the position within the text for the given pixel offset.
    ///
    /// Valid only after [layout].
    TextPosition getPositionForOffset(Offset offset);
    
    /// Returns the text range of the word at the given offset. Characters not
    /// part of a word, such as spaces, symbols, and punctuation, have word breaks
    /// on both sides. In such cases, this method will return a text range that
    /// contains the given text position.
    ///
    /// Word boundaries are defined more precisely in Unicode Standard Annex #29
    /// <http://www.unicode.org/reports/tr29/#Word_Boundaries>.
    ///
    /// Valid only after [layout].
    TextRange getWordBoundary(TextPosition position);

    /// Returns the size of the text as laid out.
    ///
    /// This can differ from [size] if the text overflowed or if the [constraints]
    /// provided by the parent [RenderObject] forced the layout to be bigger than
    /// necessary for the given [text].
    ///
    /// This returns the [TextPainter.size] of the underlying [TextPainter].
    ///
    /// Valid only after [layout].
    Size getTextSize();
    
    /// Whether the text was truncated or ellipsized as laid out.
    ///
    /// This returns the [TextPainter.didExceedMaxLines] of the underlying [TextPainter].
    ///
    /// Valid only after [layout].
    bool getDidExceedMaxLines();

    void describeSemanticsConfiguration(SemanticsConfiguration& config) override;

    ChildSemanticsConfigurationsResult _childSemanticsConfigurationsDelegate(std::vector<std::shared_ptr<SemanticsConfiguration>> childConfigs);

    std::shared_ptr<SemanticsConfiguration> _createSemanticsConfigForTextInfo(std::shared_ptr<InlineSpanSemanticsInformation> textInfo, size_t cacheIndex);

    void assembleSemanticsNode(SemanticsNode& node, SemanticsConfiguration config, std::vector<std::shared_ptr<SemanticsNode>> children) override;

    void clearSemantics() override;

    Offset _getOffsetForPosition(const TextPosition& position);

    std::shared_ptr<TextPainter> _textPainter;

    TextRange _getLineAtOffset(const TextPosition& position);

    TextPosition _getTextPositionAbove(const TextPosition& position);

    TextPosition _getTextPositionBelow(const TextPosition& position);


    // std::vector<DiagnosticsNode*> debugDescribeChildren() override; // 继承ContainerRenderObjectMixin

    // void debugFillProperties(DiagnosticPropertiesBuilder properties) const override;

private:

    static const std::string _placeholderCharacter;
    
    // Currently, computing min/max intrinsic width/height will destroy state
    // inside the painter. Instead of calling _layout again to get back the correct
    // state, use a separate TextPainter for intrinsics calculation.
    //
    // TODO(abarth): Make computing the min/max intrinsic width/height a
    //  non-destructive operation.
    std::shared_ptr<TextPainter> _textIntrinsicsCache;
    std::shared_ptr<TextPainter> _getTextIntrinsics();

    std::optional<bool> _canComputeIntrinsicsCached;

    std::vector<std::shared_ptr<AttributedString>> _cachedAttributedLabels;

    std::vector<std::shared_ptr<InlineSpanSemanticsInformation>> _cachedCombinedSemanticsInfos;

    bool _softWrap;

    TextOverflow _overflow;

    std::shared_ptr<Color> _selectionColor;

    std::shared_ptr<SelectionRegistrar> _registrar;
    
    // Should be null if selection is not enabled, i.e. _registrar = null. The
    // paragraph splits on [PlaceholderSpan.placeholderCodeUnit], and stores each
    // fragment in this list.
    std::vector<std::shared_ptr<_SelectableFragment>> _lastSelectableFragments;

    double _computeIntrinsicHeight(double width);

    void _updateSelectionRegistrarSubscription();

    void _removeSelectionRegistrarSubscription();

    std::vector<std::shared_ptr<_SelectableFragment>> _getSelectableFragments();

    void _disposeSelectableFragments();

    bool _needsClipping;

    std::shared_ptr<flutter::Shader> _overflowShader;

    // Placeholder dimensions representing the sizes of child inline widgets.
    //
    // These need to be cached because the text painter's placeholder dimensions
    // will be overwritten during intrinsic width/height calculations and must be
    // restored to the original values before final layout and painting.
    std::vector<PlaceholderDimensions> _placeholderDimensions;

    // 
    double _adjustMaxWidth(double maxWidth) const;
    // 
    void _layoutTextWithConstraints(const BoxConstraints& constraints);

    // Intrinsics cannot be calculated without a full layout for
    // alignments that require the baseline (baseline, aboveBaseline,
    // belowBaseline).
    bool _canComputeIntrinsics();

    /// Whether all inline widget children of this [RenderBox] support dry layout
    /// calculation.
    bool _canComputeDryLayoutForInlineWidgets();

    /// Collected during [describeSemanticsConfiguration], used by
    /// [assembleSemanticsNode] and [_combineSemanticsInfo].
    std::vector<std::shared_ptr<InlineSpanSemanticsInformation>> _semanticsInfo;

    // Caches [SemanticsNode]s created during [assembleSemanticsNode] so they
    // can be re-used when [assembleSemanticsNode] is called again. This ensures
    // stable ids for the [SemanticsNode]s of [TextSpan]s across
    // [assembleSemanticsNode] invocations.
    std::unordered_map<std::shared_ptr<Key>, std::shared_ptr<SemanticsNode>> _cachedChildNodes;

    VoidCallback _createShowOnScreenFor(std::shared_ptr<Key> key);

    TextPosition _getTextPositionVertical(TextPosition position, double verticalOffset);
};

} // namespace keels
#endif // FLUTTER_LIB_RENDERING_PARAGRAPH_H_