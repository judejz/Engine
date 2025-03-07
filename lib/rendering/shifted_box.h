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

namespace keels {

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

private:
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

}

#endif