#ifndef RENDERING_SHIFTED_BOX_H
#define RENDERING_SHIFTED_BOX_H

#include <memory>
#include <optional>
#include <cmath>
#include <cassert>
#include <limits>
#include "object.h"
#include "box.h"
#include "flutter/lib/ui/text_glyphinfo.h"
#include "flutter/lib/painting/edge_insets.h"
#include "flutter/lib/rendering/debug_overflow_indicator.h"

namespace keels {

using BoxConstraintsTransform = std::function<BoxConstraints(const BoxConstraints&)>;

/// Abstract class for one-child-layout render boxes that provide control over
/// the child's position.
class RenderShiftedBox : public RenderObjectWithChildMixin<RenderBox, RenderBox> {
public:
    explicit RenderShiftedBox(std::shared_ptr<RenderBox> child = nullptr) {
        setChild(std::move(child));
    }
    
    // Intrinsic dimensions
    double computeMinIntrinsicWidth(double height) override;
    double computeMaxIntrinsicWidth(double height) override;
    double computeMinIntrinsicHeight(double width) override;
    double computeMaxIntrinsicHeight(double width) override;

    // Baseline calculation
    std::optional<double> computeDistanceToActualBaseline(TextBaseline baseline) override;

    // Painting and hit testing
    void paint(PaintingContext& context, const Offset& offset) override;
    bool hitTestChildren(BoxHitTestResult& result, const Offset& position) override;

protected:
    // from RenderObjectWithChildMixin
    using RenderObjectWithChildMixin<RenderBox, RenderBox>::_child;
};

/// Insets its child by the given padding.
///
/// When passing layout constraints to its child, padding shrinks the
/// constraints by the given padding, causing the child to layout at a smaller
/// size. Padding then sizes itself to its child's size, inflated by the
/// padding, effectively creating empty space around the child.
class RenderPadding : public RenderShiftedBox {
public:
    RenderPadding(
        EdgeInsets padding,
        std::shared_ptr<RenderBox> child = nullptr,
        TextDirection textDirection = TextDirection::UNSET
    );

    ~RenderPadding() noexcept override;

    EdgeInsets getPadding() const;
    void setPadding(EdgeInsets value);

    TextDirection getTextDirection() const;
    void setTextDirection(TextDirection value);

    double computeMinIntrinsicWidth(double height) override;
    double computeMaxIntrinsicWidth(double height) override;
    double computeMinIntrinsicHeight(double width) override;
    double computeMaxIntrinsicHeight(double width) override;

    Size computeDryLayout(const Constraints& constraints) override;
    Size _computeDryLayout(const BoxConstraints& constraints);
    void performLayout() override;

    // void debugPaintSize(PaintingContext& context, const Offset& offset);
    void debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) override;

private:
    void _resolve();
    void _markNeedResolution();

    // [TODO]  EdgeInsetsGeometry is virtual
    EdgeInsets _padding;
    TextDirection _textDirection;
    std::unique_ptr<EdgeInsets> _resolvedPadding;
};

/// Abstract class for one-child-layout render boxes that use a
/// [AlignmentGeometry] to align their children.
class RenderAligningShiftedBox : public RenderShiftedBox {
public:
    RenderAligningShiftedBox(
        Alignment alignment = Alignment::center,
        TextDirection textDirection = TextDirection::UNSET,
        std::shared_ptr<RenderBox> child = nullptr
    );

    Alignment getAlignment() const;
    void setAlignment(Alignment value);

    TextDirection getTextDirection() const;
    void setTextDirection(TextDirection value);

    void alignChild();

    void debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>&) override;

protected:
    void _resolve();
    void _markNeedResolution();
    Alignment _alignment;
    TextDirection _textDirection;
    std::unique_ptr<Alignment> _resolvedAlignment;
};

/// Positions its child using an [AlignmentGeometry].
///
/// For example, to align a box at the bottom right, you would pass this box a
/// tight constraint that is bigger than the child's natural size,
/// with an alignment of [Alignment.bottomRight].
///
/// By default, sizes to be as big as possible in both axes. If either axis is
/// unconstrained, then in that direction it will be sized to fit the child's
/// dimensions. Using widthFactor and heightFactor you can force this latter
/// behavior in all cases.
class RenderPositionedBox : public RenderAligningShiftedBox {
public:
    RenderPositionedBox(
        std::shared_ptr<RenderBox> child = nullptr,
        Alignment alignment = Alignment::center,
        TextDirection textDirection = TextDirection::UNSET,
        double widthFactor = std::numeric_limits<double>::quiet_NaN(),
        double heightFactor = std::numeric_limits<double>::quiet_NaN()
    );

    double getWidthFactor() const;
    void setWidthFactor(double value);

    double getHeightFactor() const;
    void setHeightFactor(double value);

    double computeMinIntrinsicWidth(double height) override;
    double computeMaxIntrinsicWidth(double height) override;
    double computeMinIntrinsicHeight(double width) override;
    double computeMaxIntrinsicHeight(double width) override;

    Size computeDryLayout(const Constraints& constraints) override;
    Size _computeDryLayout(const BoxConstraints& constraints);
    void performLayout() override;

    void debugPaintSize(PaintingContext& context, const Offset& offset);
    void debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>&) override;

private:
    double _widthFactor;
    double _heightFactor;
    bool debugPaintSizeHelper(PaintingContext& context, const Offset& offset);
};

/// A [RenderBox] that applies an arbitrary transform to its constraints,
/// and sizes its child using the resulting [BoxConstraints], optionally
/// clipping, or treating the overflow as an error.
///
/// This [RenderBox] sizes its child using a [BoxConstraints] created by
/// applying [constraintsTransform] to this [RenderBox]'s own [constraints].
/// This box will then attempt to adopt the same size, within the limits of its
/// own constraints. If it ends up with a different size, it will align the
/// child based on [alignment]. If the box cannot expand enough to accommodate
/// the entire child, the child will be clipped if [clipBehavior] is not
/// [Clip.none].
///
/// In debug mode, if [clipBehavior] is [Clip.none] and the child overflows the
/// container, a warning will be printed on the console, and black and yellow
/// striped areas will appear where the overflow occurs.
///
/// When [child] is null, this [RenderBox] takes the smallest possible size and
/// never overflows.
///
/// This [RenderBox] can be used to ensure some of [child]'s natural dimensions
/// are honored, and get an early warning during development otherwise. For
/// instance, if [child] requires a minimum height to fully display its content,
/// [constraintsTransform] can be set to a function that removes the `maxHeight`
/// constraint from the incoming [BoxConstraints], so that if the parent
/// [RenderObject] fails to provide enough vertical space, a warning will be
/// displayed in debug mode, while still allowing [child] to grow vertically.
///
/// See also:
///
///  * [ConstraintsTransformBox], the widget that makes use of this
///    [RenderObject] and exposes the same functionality.
///  * [RenderConstrainedBox], which renders a box which imposes constraints
///    on its child.
///  * [RenderConstrainedOverflowBox], which renders a box that imposes different
///    constraints on its child than it gets from its parent, possibly allowing
///    the child to overflow the parent.
///  * [RenderConstraintsTransformBox] for a render object that applies an
///    arbitrary transform to its constraints before sizing its child using
///    the new constraints, treating any overflow as error.
class RenderConstraintsTransformBox : public DebugOverflowIndicatorMixin<RenderAligningShiftedBox> {
public:
    /// Creates a [RenderBox] that sizes itself to the child and modifies the
    /// [constraints] before passing it down to that child.
    RenderConstraintsTransformBox(
        Alignment alignment,
        TextDirection textDirection,
        BoxConstraintsTransform constraintsTransform,
        std::shared_ptr<RenderBox> child = nullptr,
        Clip clipBehavior = Clip::NONE
    );

    BoxConstraintsTransform getConstraintsTransform() const { return _constraintsTransform; }

    void setConstraintsTransform(BoxConstraintsTransform value) {
        // if (_constraintsTransform.target<BoxConstraintsTransform::result_type>() == value.target<BoxConstraintsTransform::result_type>()) {
        //     return;
        // }

        _constraintsTransform = std::move(value);

        // The RenderObject only needs layout if the new transform maps the current
        // `constraints` to a different value, or the render object has never been
        // laid out before.
        auto boxCons = std::static_pointer_cast<const BoxConstraints>(constraints());
        bool needsLayout = !_childConstraints.has_value() || _childConstraints.value() != _constraintsTransform(*boxCons);
        if (needsLayout) {
            markNeedsLayout();
        }
    }

    Clip getClipBehavior() const { return _clipBehavior; }

    void setClipBehavior(Clip value) {
        if (value != _clipBehavior) {
            _clipBehavior = value;
            markNeedsPaint();
            markNeedsSemanticsUpdate();
        }
    }

    double computeMinIntrinsicHeight(double width) override {
        return RenderShiftedBox::computeMinIntrinsicHeight(
            _constraintsTransform(BoxConstraints(0.0, width)).maxWidth
        );
    }
    double computeMaxIntrinsicHeight(double width) override {
        return RenderShiftedBox::computeMaxIntrinsicHeight(
            _constraintsTransform(BoxConstraints(0.0, width)).maxWidth
        );
    }
    double computeMinIntrinsicWidth(double height) override {
        return RenderShiftedBox::computeMinIntrinsicWidth(
            _constraintsTransform(BoxConstraints(0.0, 
            std::numeric_limits<double>::infinity(), 0.0, height)).maxHeight
        );
    }
    double computeMaxIntrinsicWidth(double height) override {
        return RenderShiftedBox::computeMaxIntrinsicWidth(
            _constraintsTransform(BoxConstraints(0.0, 
            std::numeric_limits<double>::infinity(), 0.0, height)).maxHeight
        );
    }

    void performLayout() override;
    void paint(PaintingContext& context, const Offset& offset) override;
    void dispose() override;
    std::optional<Rect> describeApproximatePaintClip(std::shared_ptr<RenderObject> child) const override;
    std::string toStringShort() const override;

protected:
    void debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& builder) override;

private:
    BoxConstraintsTransform _constraintsTransform;
    Clip _clipBehavior;
    Rect _overflowContainerRect;
    Rect _overflowChildRect;
    bool _isOverflowing = false;
    std::optional<BoxConstraints> _childConstraints;
    LayerHandle<ClipRectLayer> _clipRectLayer;

    void updateOverflow();
};

}

#endif