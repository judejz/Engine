#ifndef FLUTTER_LIB_RENDERING_SLIVER_GRID_H
#define FLUTTER_LIB_RENDERING_SLIVER_GRID_H

#include <optional>
#include <sstream>
#include <string>
#include "flutter/lib/rendering/box.h"
#include "flutter/lib/rendering/sliver.h"
#include "flutter/lib/rendering/sliver_multi_box_adaptor.h"

namespace keels {
/// Describes the placement of a child in a [RenderSliverGrid].
///
/// This class is similar to [Rect], in that it gives a two-dimensional position
/// and a two-dimensional dimension, but is direction-agnostic.
///
/// {@tool dartpad}
/// This example shows how a custom [SliverGridLayout] uses [SliverGridGeometry]
/// to lay out the children.
///
/// ** See code in examples/api/lib/widgets/scroll_view/grid_view.0.dart **
/// {@end-tool}
///
/// See also:
///
///  * [SliverGridLayout], which represents the geometry of all the tiles in a
///    grid.
///  * [SliverGridLayout.getGeometryForChildIndex], which returns this object
///    to describe the child's placement.
///  * [RenderSliverGrid], which uses this class during its
///    [RenderSliverGrid.performLayout] method.
class SliverGridGeometry {
public:
    /// Creates an object that describes the placement of a child in a [RenderSliverGrid].
    explicit SliverGridGeometry(
        const double scrollOffset,
        const double crossAxisOffset,
        const double mainAxisExtent,
        const double crossAxisExtent)
    : scrollOffset(scrollOffset),
        crossAxisOffset(crossAxisOffset),
        mainAxisExtent(mainAxisExtent),
        crossAxisExtent(crossAxisExtent) {}

    /// The scroll offset of the leading edge of the child relative to the leading
    /// edge of the parent.
    const double scrollOffset;

    /// The offset of the child in the non-scrolling axis.
    const double crossAxisOffset;

    /// The extent of the child in the scrolling axis.
    const double mainAxisExtent;

    /// The extent of the child in the non-scrolling axis.
    const double crossAxisExtent;

    /// The scroll offset of the trailing edge of the child relative to the
    /// leading edge of the parent.
    double getTrailingScrollOffset();

    /// Returns a tight [BoxConstraints] that forces the child to have the
    /// required size, given a [SliverConstraints].
    BoxConstraints getBoxConstraints(const SliverConstraints& constraints) const;

    std::string toString() const;
};

/// The size and position of all the tiles in a [RenderSliverGrid].
///
/// Rather that providing a grid with a [SliverGridLayout] directly, the grid is
/// provided a [SliverGridDelegate], which computes a [SliverGridLayout] given a
/// set of [SliverConstraints]. This allows the algorithm to dynamically respond
/// to changes in the environment (e.g. the user rotating the device).
///
/// The tiles can be placed arbitrarily, but it is more efficient to place tiles
/// roughly in order by scroll offset because grids reify a contiguous sequence
/// of children.
///
/// {@tool dartpad}
/// This example shows how to construct a custom [SliverGridLayout] to lay tiles
/// in a grid form with some cells stretched to fit the entire width of the
/// grid (sometimes called "hero tiles").
///
/// ** See code in examples/api/lib/widgets/scroll_view/grid_view.0.dart **
/// {@end-tool}
///
/// See also:
///
///  * [SliverGridRegularTileLayout], which represents a layout that uses
///    equally sized and spaced tiles.
///  * [SliverGridGeometry], which represents the size and position of a single
///    tile in a grid.
///  * [SliverGridDelegate.getLayout], which returns this object to describe the
///    delegate's layout.
///  * [RenderSliverGrid], which uses this class during its
///    [RenderSliverGrid.performLayout] method.
class SliverGridLayout {
public:
    /// Abstract const constructor. This constructor enables subclasses to provide
    /// const constructors so that they can be used in const expressions.
    explicit SliverGridLayout() = default;
    virtual ~SliverGridLayout() = default;

    /// The minimum child index that intersects with (or is after) this scroll offset.
    virtual int getMinChildIndexForScrollOffset(double scrollOffset) const = 0;

    /// The maximum child index that intersects with (or is before) this scroll offset.
    virtual int getMaxChildIndexForScrollOffset(double scrollOffset) const = 0;

    /// The size and position of the child with the given index.
    virtual SliverGridGeometry getGeometryForChildIndex(int index) const = 0;

    /// The scroll extent needed to fully display all the tiles if there are
    /// `childCount` children in total.
    ///
    /// The child count will never be null.
    virtual double computeMaxScrollOffset(int childCount) const = 0;
};

/// Controls the layout of tiles in a grid.
///
/// Given the current constraints on the grid, a [SliverGridDelegate] computes
/// the layout for the tiles in the grid. The tiles can be placed arbitrarily,
/// but it is more efficient to place tiles roughly in order by scroll offset
/// because grids reify a contiguous sequence of children.
///
/// {@tool dartpad}
/// This example shows how a [SliverGridDelegate] returns a [SliverGridLayout]
/// configured based on the provided [SliverConstraints] in [getLayout].
///
/// ** See code in examples/api/lib/widgets/scroll_view/grid_view.0.dart **
/// {@end-tool}
///
/// See also:
///
///  * [SliverGridDelegateWithFixedCrossAxisCount], which creates a layout with
///    a fixed number of tiles in the cross axis.
///  * [SliverGridDelegateWithMaxCrossAxisExtent], which creates a layout with
///    tiles that have a maximum cross-axis extent.
///  * [GridView], which uses this delegate to control the layout of its tiles.
///  * [SliverGrid], which uses this delegate to control the layout of its
///    tiles.
///  * [RenderSliverGrid], which uses this delegate to control the layout of its
///    tiles.
class SliverGridDelegate {
public:
    /// Abstract const constructor. This constructor enables subclasses to provide
    /// const constructors so that they can be used in const expressions.
    explicit SliverGridDelegate() = default;
    virtual ~SliverGridDelegate() = default;

    /// Returns information about the size and position of the tiles in the grid.
    virtual std::unique_ptr<SliverGridLayout> getLayout(const SliverConstraints& constraints) = 0;

    /// Override this method to return true when the children need to be
    /// laid out.
    ///
    /// This should compare the fields of the current delegate and the given
    /// `oldDelegate` and return true if the fields are such that the layout would
    /// be different.
    virtual bool shouldRelayout(const SliverGridDelegate& oldDelegate) = 0;

    virtual std::string getType() const;
};

/// Parent data structure used by [RenderSliverGrid].
class SliverGridParentData : public SliverMultiBoxAdaptorParentData {
public:
    explicit SliverGridParentData() {
        parentDataKind = ParentDataKind::SLIVER_GRID;
    }

    std::string toString() const override;

    /// The offset of the child in the non-scrolling axis.
    ///
    /// If the scroll axis is vertical, this offset is from the left-most edge of
    /// the parent to the left-most edge of the child. If the scroll axis is
    /// horizontal, this offset is from the top-most edge of the parent to the
    /// top-most edge of the child.
    std::optional<double> crossAxisOffset = std::nullopt;
};

/// A sliver that places multiple box children in a two-dimensional arrangement.
///
/// RenderSliverGrid places its children in arbitrary positions determined by
/// gridDelegate. Each child is forced to have the size specified by the
/// gridDelegate.
///
/// See also:
///
///  * RenderSliverList, which places its children in a linear array.
///  * RenderSliverFixedExtentList, which places its children in a linear
///    array with a fixed extent in the main axis.
class RenderSliverGrid : public RenderSliverMultiBoxAdaptor {
public:
    /// Creates a sliver that contains multiple box children whose size and
    /// position are determined by a delegate.
    RenderSliverGrid(
        const std::shared_ptr<RenderSliverBoxChildManager>& childManager,
        const std::shared_ptr<SliverGridDelegate>& gridDelegate
    );

    /// The delegate that controls the size and position of the children.
    const std::shared_ptr<SliverGridDelegate>& getGridDelegate() const;
    void setGridDelegate(std::shared_ptr<SliverGridDelegate>& value);

    /// Override from RenderSliverMultiBoxAdaptor.
    double childCrossAxisPosition(const RenderObject &child) const override;

    /// Override from RenderObject.
    void setupParentData(RenderObject& child) override;

    /// Override from RenderSliver.
    void performLayout() override;

private:
    std::shared_ptr<SliverGridDelegate> _gridDelegate;
};
} // namespace keels
#endif // FLUTTER_LIB_RENDERING_SLIVER_GRID_H