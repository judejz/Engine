#ifndef FLUTTER_LIB_RENDERING_LAYOUT_HELPER_H_
#define FLUTTER_LIB_RENDERING_LAYOUT_HELPER_H_

#include "box.h"

namespace keels {

/// Signature for a function that takes a [RenderBox] and returns the [Size]
/// that the [RenderBox] would have if it were laid out with the given
/// [BoxConstraints].
///
/// The methods of [ChildLayoutHelper] adhere to this signature.
using ChildLayouter = std::function<Size(std::shared_ptr<RenderBox> child, const BoxConstraints& constraints)>;

/// A collection of static functions to layout a [RenderBox] child with the
/// given set of [BoxConstraints].
///
/// All of the functions adhere to the [ChildLayouter] signature.
class ChildLayoutHelper {
public:
    /// Returns the [Size] that the [RenderBox] would have if it were to
    /// be laid out with the given [BoxConstraints].
    ///
    /// This method calls [RenderBox.getDryLayout] on the given [RenderBox].
    ///
    /// This method should only be called by the parent of the provided
    /// [RenderBox] child as it binds parent and child together (if the child
    /// is marked as dirty, the child will also be marked as dirty).
    ///
    /// See also:
    ///
    ///  * [layoutChild], which actually lays out the child with the given
    ///    constraints.
    static Size dryLayoutChild(std::shared_ptr<RenderBox> child, const BoxConstraints& constraints);

    /// Lays out the [RenderBox] with the given constraints and returns its
    /// [Size].
    ///
    /// This method calls [RenderBox.layout] on the given [RenderBox] with
    /// `parentUsesSize` set to true to receive its [Size].
    ///
    /// This method should only be called by the parent of the provided
    /// [RenderBox] child as it binds parent and child together (if the child
    /// is marked as dirty, the child will also be marked as dirty).
    ///
    /// See also:
    ///
    ///  * [dryLayoutChild], which does not perform a real layout of the child.
    static Size layoutChild(std::shared_ptr<RenderBox> child, std::shared_ptr<BoxConstraints> constraints);
};
}  // namespace keels

#endif // FLUTTER_LIB_RENDERING_LAYOUT_HELPER_H_