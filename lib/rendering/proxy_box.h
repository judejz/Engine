#ifndef RENDER_PROXY_BOX_H
#define RENDER_PROXY_BOX_H


#include "box.h"
#include "object.h"
#include <memory>
#include <optional>

#include "flutter/lib/painting/imageProvider.h"
#include "flutter/lib/painting/decoration.h"

namespace keels {

/// Implementation of [RenderProxyBox].
///
/// Use this mixin in situations where the proxying behavior
/// of [RenderProxyBox] is desired but inheriting from [RenderProxyBox] is
/// impractical (e.g. because you want to inherit from a different class).
///
/// If a class already inherits from [RenderProxyBox] and also uses this mixin,
/// you can safely delete the use of the mixin.
template<typename SuperClass, typename T>
class RenderProxyBoxMixin : public SuperClass {
// TODO: on RenderObjectWithChildMixin
static_assert(std::is_base_of_v<RenderBox, SuperClass>);
public:
    // using RenderBox::RenderBox;
    // using RenderObjectWithChildMixin<T>::_child;

    ~RenderProxyBoxMixin() override = default;

    void setupParentData(const std::shared_ptr<RenderObject>& child) override {
        // We don't actually use the offset argument in BoxParentData, so let's avoid allocating it at all.
        if (child->parentData == nullptr) {
            child->parentData = std::make_shared<ParentData>();
        }
    }

    double computeMinIntrinsicWidth(double height) override {
        return this->_child ? this->_child->getMinIntrinsicWidth(height) : 0.0;
    }

    double computeMaxIntrinsicWidth(double height) override {
        return this->_child ? this->_child->getMaxIntrinsicWidth(height) : 0.0;
    }

    double computeMinIntrinsicHeight(double width) override {
        return this->_child ? this->_child->getMinIntrinsicHeight(width) : 0.0;
    }

    double computeMaxIntrinsicHeight(double width) override {
        return this->_child ? this->_child->getMaxIntrinsicHeight(width) : 0.0;
    }

    std::optional<double> computeDistanceToActualBaseline(TextBaseline baseline) override {
        if (this->_child) {
            return this->_child->getDistanceToActualBaseline(baseline);
        }

        return RenderBox::computeDistanceToActualBaseline(baseline);
    }

    void paint(PaintingContext& context, const Offset& offset) override {
        if (this->_child) {
            RenderBox& ref = *(this->_child);
            context.paintChild(ref, offset);
        }
    }


protected:
    Size computeDryLayout(const Constraints& constraints) override {
        // make sure your constraints is type of BoxConstraints
        const BoxConstraints& boxRef = static_cast<const BoxConstraints&>(constraints);
        if (this->_child) {
            return this->_child->getDryLayout(boxRef);
        }
        return computeSizeForNoChild(boxRef);
    }

    Size _computeDryLayout(const BoxConstraints& constraints) {
        return computeDryLayout(constraints);
    }

    void performLayout() override {
        // [TODO] constraints ?
        // if (_child) {
        //     _child->layout(this->constraints, true); // parentUsesSize: true
        //     this->size = _child->size;
        // } else {
        //     this->size = computeSizeForNoChild(this->constraints);
        // }
    }

    virtual Size computeSizeForNoChild(const BoxConstraints& constraints) {
        return constraints.smallest();
    }

    bool hitTestChildren(BoxHitTestResult& result, const Offset& position) override {
        if (this->_child) {
            return this->_child->hitTest(result, position);
        }
        return false;
    }

    void applyPaintTransform(const RenderObject& _child, Matrix4& transform) override {
        // No-op by default
    }
};

/// A base class for render boxes that resemble their children.
///
/// A proxy box has a single child and mimics all the properties of that
/// child by calling through to the child for each function in the render box
/// protocol. For example, a proxy box determines its size by asking its child
/// to layout with the same constraints and then matching the size.
///
/// A proxy box isn't useful on its own because you might as well just replace
/// the proxy box with its child. However, RenderProxyBox is a useful base class
/// for render objects that wish to mimic most, but not all, of the properties
/// of their child.
///
/// See also:
///
///  * [RenderProxySliver], a base class for render slivers that resemble their
///    children.
class RenderProxyBox : public RenderProxyBoxMixin<RenderObjectWithChildMixin<RenderBox, RenderBox>, RenderBox> {
public:
    /// Proxy render boxes are rarely created directly because they proxy
    /// the render box protocol to [child]. Instead, consider using one of the
    /// subclasses.
    explicit RenderProxyBox(std::shared_ptr<RenderBox> child = nullptr) {
        setChild(std::move(child));
    }
};

enum class DecorationPosition : uint8_t {
  /// Paint the box decoration behind the children.
  background,

  /// Paint the box decoration in front of the children.
  foreground,
};

/// Paints a [Decoration] either before or after its child paints.
class RenderDecoratedBox : public RenderProxyBox {
public:
    // Constructor
    RenderDecoratedBox(
        std::shared_ptr<Decoration> decoration,
        DecorationPosition position = DecorationPosition::background,
        ImageConfiguration configuration = ImageConfiguration(),
        std::shared_ptr<RenderBox> child = nullptr
    );

    // Destructor
    ~RenderDecoratedBox();

    // Getters and setters
    Decoration* getDecoration() const;
    void setDecoration(std::shared_ptr<Decoration> decoration);

    DecorationPosition getPosition() const;
    void setPosition(DecorationPosition position);

    ImageConfiguration getConfiguration() const;
    void setConfiguration(ImageConfiguration configuration);

    // Override methods from RenderBox
    void detach() override;
    void dispose() override;
    bool hitTestSelf(const Offset& position) override;
    void paint(PaintingContext& context, const Offset& offset) override;
    void debugFillProperties(DiagnosticPropertiesBuilder& properties);

private:
    std::shared_ptr<Decoration> _decoration;
    DecorationPosition _position;
    ImageConfiguration _configuration;
    std::shared_ptr<BoxPainter> _painter;

    void markNeedsPaint();
};

class RenderConstrainedBox : public RenderProxyBox {
public:
    RenderConstrainedBox(
        std::shared_ptr<RenderBox> child = nullptr,
        BoxConstraints additionalConstraints = BoxConstraints()
    );

    BoxConstraints getAdditionalConstraints() const;
    void setAdditionalConstraints(BoxConstraints value);

    double computeMinIntrinsicWidth(double height) override;
    double computeMaxIntrinsicWidth(double height) override;
    double computeMinIntrinsicHeight(double width) override;
    double computeMaxIntrinsicHeight(double width) override;

    void performLayout() override;
    Size computeDryLayout(const Constraints& constraints) override;
    Size _computeDryLayout(const BoxConstraints& constraints);

    void debugPaintSize(PaintingContext& context, const Offset& offset);
    void debugFillProperties(DiagnosticPropertiesBuilder& properties);

private:
    BoxConstraints _additionalConstraints;
    bool debugPaintSizeHelper(PaintingContext& context, const Offset& offset);
};

}

#endif