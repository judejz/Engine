#ifndef SLIVER_MULTI_BOX_ADAPTOR_H
#define SLIVER_MULTI_BOX_ADAPTOR_H

#include <string>
#include <functional>
#include <cassert>
#include <cmath>
#include <type_traits>
#include <memory>
#include <stack>
#include <stdexcept>
#include "box.h"
#include "object.h"
#include "sliver.h"

namespace keels {

/// A delegate used by [RenderSliverMultiBoxAdaptor] to manage its children.
///
/// [RenderSliverMultiBoxAdaptor] objects reify their children lazily to avoid
/// spending resources on children that are not visible in the viewport. This
/// delegate lets these objects create and remove children as well as estimate
/// the total scroll offset extent occupied by the full child list.
class RenderSliverBoxChildManager {
public:
    virtual ~RenderSliverBoxChildManager() = default;

    /// Called during layout when a new child is needed. The child should be
    /// inserted into the child list in the appropriate position, after the
    /// `after` child (at the start of the list if `after` is null). Its index and
    /// scroll offsets will automatically be set appropriately.
    ///
    /// The `index` argument gives the index of the child to show. It is possible
    /// for negative indices to be requested. For example: if the user scrolls
    /// from child 0 to child 10, and then those children get much smaller, and
    /// then the user scrolls back up again, this method will eventually be asked
    /// to produce a child for index -1.
    ///
    /// If no child corresponds to `index`, then do nothing.
    ///
    /// Which child is indicated by index zero depends on the [GrowthDirection]
    /// specified in the `constraints` of the [RenderSliverMultiBoxAdaptor]. For
    /// example if the children are the alphabet, then if
    /// [SliverConstraints.growthDirection] is [GrowthDirection.forward] then
    /// index zero is A, and index 25 is Z. On the other hand if
    /// [SliverConstraints.growthDirection] is [GrowthDirection.reverse] then
    /// index zero is Z, and index 25 is A.
    ///
    /// During a call to [createChild] it is valid to remove other children from
    /// the [RenderSliverMultiBoxAdaptor] object if they were not created during
    /// this frame and have not yet been updated during this frame. It is not
    /// valid to add any other children to this render object.
    virtual void createChild(int64_t index, std::shared_ptr<RenderBox> &after) = 0;

    /// Remove the given child from the child list.
    ///
    /// Called by [RenderSliverMultiBoxAdaptor.collectGarbage], which itself is
    /// called from [RenderSliverMultiBoxAdaptor]'s `performLayout`.
    ///
    /// The index of the given child can be obtained using the
    /// [RenderSliverMultiBoxAdaptor.indexOf] method, which reads it from the
    /// [SliverMultiBoxAdaptorParentData.index] field of the child's
    /// [RenderObject.parentData].
    virtual void removeChild(std::shared_ptr<RenderBox> &child) = 0;

    /// Called to estimate the total scrollable extents of this object.
    ///
    /// Must return the total distance from the start of the child with the
    /// earliest possible index to the end of the child with the last possible
    /// index.
    virtual double estimateMaxScrollOffset(const SliverConstraints &constraints,
                                           std::optional<int64_t> &firstIndex,
                                           std::optional<int64_t> &lastIndex,
                                           std::optional<double> &leadingScrollOffset,
                                           std::optional<double> &trailingScrollOffset) = 0;

    /// Called to obtain a precise measure of the total number of children.
    ///
    /// Must return the number that is one greater than the greatest `index` for
    /// which `createChild` will actually create a child.
    ///
    /// This is used when [createChild] cannot add a child for a positive `index`,
    /// to determine the precise dimensions of the sliver. It must return an
    /// accurate and precise non-null value. It will not be called if
    /// [createChild] is always able to create a child (e.g. for an infinite
    /// list).
    virtual int64_t childCount() const = 0;

    /// The best available estimate of [childCount], or null if no estimate is available.
    ///
    /// This differs from [childCount] in that [childCount] never returns null (and must
    /// not be accessed if the child count is not yet available, meaning the [createChild]
    /// method has not been provided an index that does not create a child).
    ///
    /// See also:
    ///
    ///  * [SliverChildDelegate.estimatedChildCount], to which this getter defers.
    virtual std::optional<int64_t> estimatedChildCount() const
    {
        return std::nullopt;
    }

    /// Called during [RenderSliverMultiBoxAdaptor.adoptChild] or
    /// [RenderSliverMultiBoxAdaptor.move].
    ///
    /// Subclasses must ensure that the [SliverMultiBoxAdaptorParentData.index]
    /// field of the child's [RenderObject.parentData] accurately reflects the
    /// child's index in the child list after this function returns.
    virtual void didAdoptChild(std::shared_ptr<RenderBox> child) {}

    /// Called during layout to indicate whether this object provided insufficient
    /// children for the [RenderSliverMultiBoxAdaptor] to fill the
    /// [SliverConstraints.remainingPaintExtent].
    ///
    /// Typically called unconditionally at the start of layout with false and
    /// then later called with true when the [RenderSliverMultiBoxAdaptor]
    /// fails to create a child required to fill the
    /// [SliverConstraints.remainingPaintExtent].
    ///
    /// Useful for subclasses to determine whether newly added children could
    /// affect the visible contents of the [RenderSliverMultiBoxAdaptor].
    virtual void setDidUnderflow(bool value) = 0;

    /// Called at the beginning of layout to indicate that layout is about to occur.
    virtual void didStartLayout() {}

    /// Called at the end of layout to indicate that layout is now complete.
    virtual void didFinishLayout() {}

    /// In debug mode, asserts that this manager is not expecting any
    /// modifications to the [RenderSliverMultiBoxAdaptor]'s child list.
    ///
    /// The manager is not required to track whether it is expecting modifications
    /// to the [RenderSliverMultiBoxAdaptor]'s child list and can return
    /// true without making any assertions.
    virtual bool debugAssertChildListLocked()
    {
        return true;
    }
};

/// Parent data structure used by [RenderSliverWithKeepAliveMixin].
template<typename SuperClass>
class KeepAliveParentDataMixin : public SuperClass {
// mixin KeepAliveParentDataMixin implements ParentData
public:
    virtual ~KeepAliveParentDataMixin() = default;
    
    /// Whether to keep the child alive even when it is no longer visible.
    bool keepAlive = false;
  
    /// Whether the widget is currently being kept alive, i.e. has [keepAlive] set
    /// to true and is offscreen.
    virtual bool getKeptAlive() const = 0;
};

/// This class exists to dissociate [KeepAlive] from [RenderSliverMultiBoxAdaptor].
///
/// [RenderSliverWithKeepAliveMixin.setupParentData] must be implemented to use
/// a parentData class that uses the right mixin or whatever is appropriate.
template<typename SuperClass>
class RenderSliverWithKeepAliveMixin : public SuperClass {
// mixin RenderSliverWithKeepAliveMixin implements RenderSliver
public:
    /// Alerts the developer that the child's parentData needs to be of type
    /// [KeepAliveParentDataMixin].
    void setupParentData(const std::shared_ptr<RenderObject>& child) override {
        assert(child->parentData->getParengDataKind() == ParentDataKind::KEEP_ALIVE_PARENT_DATA_MIXIN);
    }
};


/// Parent data structure used by [RenderSliverMultiBoxAdaptor].
class SliverMultiBoxAdaptorParentData : public KeepAliveParentDataMixin<ContainerParentDataMixin<SliverLogicalParentData, RenderBox>> {
public:
    /// The index of this child according to the [RenderSliverBoxChildManager].
    SliverMultiBoxAdaptorParentData() { parentDataKind = ParentDataKind::SLIVER_MULTI_BOX_ADAPTOR; }

    int index = -1;
    
    bool getKeptAlive() const override;

    bool _keptAlive = false;
  
    std::string toString() const override;
};

/// A sliver with multiple box children.
///
/// [RenderSliverMultiBoxAdaptor] is a base class for slivers that have multiple
/// box children. The children are managed by a [RenderSliverBoxChildManager],
/// which lets subclasses create children lazily during layout. Typically
/// subclasses will create only those children that are actually needed to fill
/// the [SliverConstraints.remainingPaintExtent].
///
/// The contract for adding and removing children from this render object is
/// more strict than for normal render objects:
///
/// * Children can be removed except during a layout pass if they have already
///   been laid out during that layout pass.
/// * Children cannot be added except during a call to [childManager], and
///   then only if there is no child corresponding to that index (or the child
///   corresponding to that index was first removed).
///
/// See also:
///
///  * [RenderSliverToBoxAdapter], which has a single box child.
///  * [RenderSliverList], which places its children in a linear
///    array.
///  * [RenderSliverFixedExtentList], which places its children in a linear
///    array with a fixed extent in the main axis.
///  * [RenderSliverGrid], which places its children in arbitrary positions.
class RenderSliverMultiBoxAdaptor : 
    public RenderSliverWithKeepAliveMixin<RenderSliverHelpers<ContainerRenderObjectMixin<RenderSliver, RenderBox, SliverMultiBoxAdaptorParentData>>> {
public:
    /// Creates a sliver with multiple box children.
    explicit RenderSliverMultiBoxAdaptor(const std::shared_ptr<RenderSliverBoxChildManager>& childManager);

    void setupParentData(const std::shared_ptr<RenderObject>& child) override;

    /// The delegate that manages the children of this object.
    ///
    /// Rather than having a concrete list of children, a
    /// [RenderSliverMultiBoxAdaptor] uses a [RenderSliverBoxChildManager] to
    /// create children during layout in order to fill the
    /// [SliverConstraints.remainingPaintExtent].
    const std::shared_ptr<RenderSliverBoxChildManager>& getChildManager() const;

    /// Indicates whether integrity check is enabled.
    ///
    /// Setting this property to true will immediately perform an integrity check.
    ///
    /// The integrity check consists of:
    ///
    /// 1. Verify that the children index in childList is in ascending order.
    /// 2. Verify that there is no dangling keepalive child as the result of [move].
    bool getDebugChildIntegrityEnabled() const;
    void setDebugChildIntegrityEnabled(bool enabled);

    void adoptChild(std::shared_ptr<RenderObject> child) override;
    void insert(std::shared_ptr<RenderBox> child, std::shared_ptr<RenderBox> after = nullptr) override;
    void move(std::shared_ptr<RenderBox> child, std::shared_ptr<RenderBox> after = nullptr) override;
    void remove(std::shared_ptr<RenderBox> child) override;
    void removeAll() override;

    void attach(PipelineOwner* owner) override;
    void detach() override;
    void redepthChildren() override;
    void visitChildren(RenderObjectVisitor visitor) override;
    void visitChildrenForSemantics(RenderObjectVisitor visitor) override;

    /// Called during layout to create and add the child with the given index and
    /// scroll offset.
    ///
    /// Calls [RenderSliverBoxChildManager.createChild] to actually create and add
    /// the child if necessary. The child may instead be obtained from a cache;
    /// see [SliverMultiBoxAdaptorParentData.keepAlive].
    ///
    /// Returns false if there was no cached child and `createChild` did not add
    /// any child, otherwise returns true.
    ///
    /// Does not layout the new child.
    ///
    /// When this is called, there are no visible children, so no children can be
    /// removed during the call to `createChild`. No child should be added during
    /// that call either, except for the one that is created and returned by
    /// `createChild`.
    bool addInitialChild(int64_t index = 0, double layoutOffset = 0.0);

    /// Called during layout to create, add, and layout the child before
    /// [firstChild].
    ///
    /// Calls [RenderSliverBoxChildManager.createChild] to actually create and add
    /// the child if necessary. The child may instead be obtained from a cache;
    /// see [SliverMultiBoxAdaptorParentData.keepAlive].
    ///
    /// Returns the new child or null if no child was obtained.
    ///
    /// The child that was previously the first child, as well as any subsequent
    /// children, may be removed by this call if they have not yet been laid out
    /// during this layout pass. No child should be added during that call except
    /// for the one that is created and returned by `createChild`.
    std::shared_ptr<RenderBox> insertAndLayoutLeadingChild(
        const std::shared_ptr<BoxConstraints>& childConstraints, bool parentUsesSize = false);
    
    /// Called during layout to create, add, and layout the child after
    /// the given child.
    ///
    /// Calls [RenderSliverBoxChildManager.createChild] to actually create and add
    /// the child if necessary. The child may instead be obtained from a cache;
    /// see [SliverMultiBoxAdaptorParentData.keepAlive].
    ///
    /// Returns the new child. It is the responsibility of the caller to configure
    /// the child's scroll offset.
    ///
    /// Children after the `after` child may be removed in the process. Only the
    /// new child may be added.
    std::shared_ptr<RenderBox> insertAndLayoutChild(
        const std::shared_ptr<BoxConstraints>& childConstraints,
        std::shared_ptr<RenderBox>& after,
        bool parentUsesSize = false
    );

    /// Returns the number of children preceding the `firstIndex` that need to be
    /// garbage collected.
    ///
    /// See also:
    ///
    ///   * [collectGarbage], which takes the leading and trailing number of
    ///     children to be garbage collected.
    ///   * [calculateTrailingGarbage], which similarly returns the number of
    ///     trailing children to be garbage collected.
    int64_t calculateLeadingGarbage(int64_t firstIndex);

    /// Returns the number of children following the `lastIndex` that need to be
    /// garbage collected.
    ///
    /// See also:
    ///
    ///   * [collectGarbage], which takes the leading and trailing number of
    ///     children to be garbage collected.
    ///   * [calculateLeadingGarbage], which similarly returns the number of
    ///     leading children to be garbage collected.
    int64_t calculateTrailingGarbage(int64_t lastIndex);

    /// Called after layout with the number of children that can be garbage
    /// collected at the head and tail of the child list.
    ///
    /// Children whose [SliverMultiBoxAdaptorParentData.keepAlive] property is
    /// set to true will be removed to a cache instead of being dropped.
    ///
    /// This method also collects any children that were previously kept alive but
    /// are now no longer necessary. As such, it should be called every time
    /// [performLayout] is run, even if the arguments are both zero.
    ///
    /// See also:
    ///
    ///   * [calculateLeadingGarbage], which can be used to determine
    ///     `leadingGarbage` here.
    ///   * [calculateTrailingGarbage], which can be used to determine
    ///     `trailingGarbage` here.
    void collectGarbage(int64_t leadingGarbage, int64_t trailingGarbage);

    /// Returns the index of the given child, as given by the
    /// [SliverMultiBoxAdaptorParentData.index] field of the child's [parentData].
    int64_t indexOf(const std::shared_ptr<RenderBox>& child) const;

    /// Returns the dimension of the given child in the main axis, as given by the
    /// child's [RenderBox.size] property. This is only valid after layout.
    double paintExtentOf(const std::shared_ptr<RenderBox>& child) const;

    bool hitTestChildren(SliverHitTestResult& result, double mainAxisPosition, double crossAxisPosition) override;
    double childMainAxisPosition(const std::shared_ptr<RenderObject>& child) override;
    double childScrollOffset(const RenderObject& child) const override;
    bool paintsChild(RenderObject* child) override;
    void applyPaintTransform(const RenderObject& child, Matrix4& transform) override;
    void paint(PaintingContext& context, const Offset& offset) override;

    // [TODO] : depend on DiagnosticPropertiesBuilder
    // void debugFillProperties(DiagnosticPropertiesBuilder* properties) override;

    /// Asserts that the reified child list is not empty and has a contiguous
    /// sequence of indices.
    ///
    /// Always returns true.
    bool debugAssertChildListIsNonEmptyAndContiguous();

    // [TODO] : depend on DiagnosticsNode
    // std::vector<DiagnosticsNode*> debugDescribeChildren() override;

    std::vector<std::shared_ptr<RenderBox>> _debugDanglingKeepAlives;

private:
    bool _debugAssertChildListLocked();
    /// Verify that the child list index is in strictly increasing order.
    ///
    /// This has no effect in release builds.
    bool _debugVerifyChildOrder();

    void _createOrObtainChild(int64_t index, std::shared_ptr<RenderBox> after = nullptr);
    void _destroyOrCacheChild(std::shared_ptr<RenderBox>& child);

    std::shared_ptr<RenderSliverBoxChildManager> _childManager;

    /// The nodes being kept alive despite not being visible.
    std::map<int, std::shared_ptr<RenderBox>> _keepAliveBucket = {};
    bool _debugChildIntegrityEnabled = true;
};
} // namespace keels
#endif // SLIVER_MULTI_BOX_ADAPTOR_H