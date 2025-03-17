#ifndef FLUTTER_LIB_WIDGETS_FRAMEWORK_H
#define FLUTTER_LIB_WIDGETS_FRAMEWORK_H

#include <memory>
#include "flutter/lib/foundation/diagnostics.h"
#include "flutter/lib/foundation/key.h"
#include "flutter/lib/foundation/object.h"

namespace keels {
/// Describes the configuration for an [Element].
///
/// Widgets are the central class hierarchy in the Flutter framework. A widget
/// is an immutable description of part of a user interface. Widgets can be
/// inflated into elements, which manage the underlying render tree.
///
/// Widgets themselves have no mutable state (all their fields must be final).
/// If you wish to associate mutable state with a widget, consider using a
/// [StatefulWidget], which creates a [State] object (via
/// [StatefulWidget.createState]) whenever it is inflated into an element and
/// incorporated into the tree.
///
/// A given widget can be included in the tree zero or more times. In particular
/// a given widget can be placed in the tree multiple times. Each time a widget
/// is placed in the tree, it is inflated into an [Element], which means a
/// widget that is incorporated into the tree multiple times will be inflated
/// multiple times.
///
/// The [key] property controls how one widget replaces another widget in the
/// tree. If the [runtimeType] and [key] properties of the two widgets are
/// [operator==], respectively, then the new widget replaces the old widget by
/// updating the underlying element (i.e., by calling [Element.update] with the
/// new widget). Otherwise, the old element is removed from the tree, the new
/// widget is inflated into an element, and the new element is inserted into the
/// tree.
///
/// See also:
///
///  * [StatefulWidget] and [State], for widgets that can build differently
///    several times over their lifetime.
///  * [InheritedWidget], for widgets that introduce ambient state that can
///    be read by descendant widgets.
///  * [StatelessWidget], for widgets that always build the same way given a
///    particular configuration and ambient state.
class Widget : public DiagnosticableTree {
public:
    /// Initializes [key] for subclasses.
    explicit Widget(std::shared_ptr<Key> key = nullptr) : key_(std::move(key)) {}

    enum WidgetType {
        BASE_WIDGET,
        STATEFUL_WIDGET,
        STATELESS_WIDGET
    };

    /// Controls how one widget replaces another widget in the tree.
    ///
    /// If the [runtimeType] and [key] properties of the two widgets are
    /// [operator==], respectively, then the new widget replaces the old widget by
    /// updating the underlying element (i.e., by calling [Element.update] with the
    /// new widget). Otherwise, the old element is removed from the tree, the new
    /// widget is inflated into an element, and the new element is inserted into the
    /// tree.
    ///
    /// In addition, using a [GlobalKey] as the widget's [key] allows the element
    /// to be moved around the tree (changing parent) without losing state. When a
    /// new widget is found (its key and type do not match a previous widget in
    /// the same location), but there was a widget with that same global key
    /// elsewhere in the tree in the previous frame, then that widget's element is
    /// moved to the new location.
    ///
    /// Generally, a widget that is the only child of another widget does not need
    /// an explicit key.
    ///
    /// See also:
    ///
    ///  * The discussions at [Key] and [GlobalKey].
    std::shared_ptr<Key> key() const { return key_; }

    /// Inflates this configuration to a concrete instance.
    ///
    /// A given widget can be included in the tree zero or more times. In particular
    /// a given widget can be placed in the tree multiple times. Each time a widget
    /// is placed in the tree, it is inflated into an [Element], which means a
    /// widget that is incorporated into the tree multiple times will be inflated
    /// multiple times.
    // [TODO] support Element
    //virtual std::unique_ptr<Element> createElement() = 0;

    /// A short, textual description of this widget.
    std::string toStringShort() const {
        const std::string type = objectRuntimeType(shared_from_this(), "Widget");
        return key_ ? type + "-" + key_->ToString() : type;
    }

    void debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) override {
        DiagnosticableTree::debugFillProperties(properties);
        properties->defaultDiagnosticsTreeStyle = DiagnosticsTreeStyle::DENSE;
    }

    bool operator==(const Widget& other) const {
        return this == &other;
    }

    size_t hashCode() const {
        return reinterpret_cast<size_t>(this);
    }

    /// Whether the `newWidget` can be used to update an [Element] that currently
    /// has the `oldWidget` as its configuration.
    ///
    /// An element that uses a given widget as its configuration can be updated to
    /// use another widget as its configuration if, and only if, the two widgets
    /// have [runtimeType] and [key] properties that are [operator==].
    ///
    /// If the widgets have no key (their key is null), then they are considered a
    /// match if they have the same type, even if their children are completely
    /// different.
    static bool canUpdate(const std::shared_ptr<Widget>& oldWidget, const std::shared_ptr<Widget>& newWidget) {
        return oldWidget->widgetType() == newWidget->widgetType() && oldWidget->key() == newWidget->key();
    }

    virtual WidgetType widgetType() const { 
        return BASE_WIDGET; 
    }

protected:
    // Return a numeric encoding of the specific `Widget` concrete subtype.
    // This is used in `Element.updateChild` to determine if a hot reload modified the
    // superclass of a mounted element's configuration. The encoding of each `Widget`
    // must match the corresponding `Element` encoding in `Element._debugConcreteSubtype`.
    static int _debugConcreteSubtype(const std::shared_ptr<Widget>& widget) {
        auto type = widget->widgetType();
        return type == STATEFUL_WIDGET ? 1 :
               type == STATELESS_WIDGET ? 2 : 0;
    }

private:
    std::shared_ptr<Key> key_;
};

/// A widget that does not require mutable state.
///
/// A stateless widget is a widget that describes part of the user interface by
/// building a constellation of other widgets that describe the user interface
/// more concretely. The building process continues recursively until the
/// description of the user interface is fully concrete (e.g., consists
/// entirely of [RenderObjectWidget]s, which describe concrete [RenderObject]s).
///
/// {@youtube 560 315 https://www.youtube.com/watch?v=wE7khGHVkYY}
///
/// Stateless widget are useful when the part of the user interface you are
/// describing does not depend on anything other than the configuration
/// information in the object itself and the [BuildContext] in which the widget
/// is inflated. For compositions that can change dynamically, e.g. due to
/// having an internal clock-driven state, or depending on some system state,
/// consider using [StatefulWidget].
///
/// ## Performance considerations
///
/// The [build] method of a stateless widget is typically only called in three
/// situations: the first time the widget is inserted in the tree, when the
/// widget's parent changes its configuration (see [Element.rebuild]), and when
/// an [InheritedWidget] it depends on changes.
///
/// If a widget's parent will regularly change the widget's configuration, or if
/// it depends on inherited widgets that frequently change, then it is important
/// to optimize the performance of the [build] method to maintain a fluid
/// rendering performance.
///
/// There are several techniques one can use to minimize the impact of
/// rebuilding a stateless widget:
///
///  * Minimize the number of nodes transitively created by the build method and
///    any widgets it creates. For example, instead of an elaborate arrangement
///    of [Row]s, [Column]s, [Padding]s, and [SizedBox]es to position a single
///    child in a particularly fancy manner, consider using just an [Align] or a
///    [CustomSingleChildLayout]. Instead of an intricate layering of multiple
///    [Container]s and with [Decoration]s to draw just the right graphical
///    effect, consider a single [CustomPaint] widget.
///
///  * Use `const` widgets where possible, and provide a `const` constructor for
///    the widget so that users of the widget can also do so.
///
///  * Consider refactoring the stateless widget into a stateful widget so that
///    it can use some of the techniques described at [StatefulWidget], such as
///    caching common parts of subtrees and using [GlobalKey]s when changing the
///    tree structure.
///
///  * If the widget is likely to get rebuilt frequently due to the use of
///    [InheritedWidget]s, consider refactoring the stateless widget into
///    multiple widgets, with the parts of the tree that change being pushed to
///    the leaves. For example instead of building a tree with four widgets, the
///    inner-most widget depending on the [Theme], consider factoring out the
///    part of the build function that builds the inner-most widget into its own
///    widget, so that only the inner-most widget needs to be rebuilt when the
///    theme changes.
/// {@template flutter.flutter.widgets.framework.prefer_const_over_helper}
///  * When trying to create a reusable piece of UI, prefer using a widget
///    rather than a helper method. For example, if there was a function used to
///    build a widget, a [State.setState] call would require Flutter to entirely
///    rebuild the returned wrapping widget. If a [Widget] was used instead,
///    Flutter would be able to efficiently re-render only those parts that
///    really need to be updated. Even better, if the created widget is `const`,
///    Flutter would short-circuit most of the rebuild work.
/// {@endtemplate}
///
/// This video gives more explanations on why `const` constructors are important
/// and why a [Widget] is better than a helper method.
///
/// {@youtube 560 315 https://www.youtube.com/watch?v=IOyq-eTRhvo}
///
/// {@tool snippet}
///
/// The following is a skeleton of a stateless widget subclass called `GreenFrog`.
///
/// Normally, widgets have more constructor arguments, each of which corresponds
/// to a `final` property.
///
/// ```dart
/// class GreenFrog extends StatelessWidget {
///   const GreenFrog({ super.key });
///
///   @override
///   Widget build(BuildContext context) {
///     return Container(color: const Color(0xFF2DBD3A));
///   }
/// }
/// ```
/// {@end-tool}
///
/// {@tool snippet}
///
/// This next example shows the more generic widget `Frog` which can be given
/// a color and a child:
///
/// ```dart
/// class Frog extends StatelessWidget {
///   const Frog({
///     super.key,
///     this.color = const Color(0xFF2DBD3A),
///     this.child,
///   });
///
///   final Color color;
///   final Widget? child;
///
///   @override
///   Widget build(BuildContext context) {
///     return ColoredBox(color: color, child: child);
///   }
/// }
/// ```
/// {@end-tool}
///
/// By convention, widget constructors only use named arguments. Also by
/// convention, the first argument is [key], and the last argument is `child`,
/// `children`, or the equivalent.
///
/// See also:
///
///  * [StatefulWidget] and [State], for widgets that can build differently
///    several times over their lifetime.
///  * [InheritedWidget], for widgets that introduce ambient state that can
///    be read by descendant widgets.
class StatelessWidget : public Widget, public std::enable_shared_from_this<StatelessWidget> {
public:
    /// Initializes [key] for subclasses.
    explicit StatelessWidget(std::shared_ptr<Key> key = nullptr) : Widget(std::move(key)) {}

    /// Creates a [StatelessElement] to manage this widget's location in the tree.
    ///
    /// It is uncommon for subclasses to override this method.
    // [TODO] support Element
    // final std::unique_ptr<Element> createElement() override {
    //     return std::make_unique<StatelessElement>(shared_from_this());
    // }

    WidgetType widgetType() const override { return STATELESS_WIDGET; }

protected:
    /// Describes the part of the user interface represented by this widget.
    ///
    /// The framework calls this method when this widget is inserted into the tree
    /// in a given [BuildContext] and when the dependencies of this widget change
    /// (e.g., an [InheritedWidget] referenced by this widget changes). This
    /// method can potentially be called in every frame and should not have any side
    /// effects beyond building a widget.
    ///
    /// The framework replaces the subtree below this widget with the widget
    /// returned by this method, either by updating the existing subtree or by
    /// removing the subtree and inflating a new subtree, depending on whether the
    /// widget returned by this method can update the root of the existing
    /// subtree, as determined by calling [Widget.canUpdate].
    ///
    /// Typically implementations return a newly created constellation of widgets
    /// that are configured with information from this widget's constructor and
    /// from the given [BuildContext].
    ///
    /// The given [BuildContext] contains information about the location in the
    /// tree at which this widget is being built. For example, the context
    /// provides the set of inherited widgets for this location in the tree. A
    /// given widget might be built with multiple different [BuildContext]
    /// arguments over time if the widget is moved around the tree or if the
    /// widget is inserted into the tree in multiple places at once.
    ///
    /// The implementation of this method must only depend on:
    ///
    /// * the fields of the widget, which themselves must not change over time,
    ///   and
    /// * any ambient state obtained from the `context` using
    ///   [BuildContext.dependOnInheritedWidgetOfExactType].
    ///
    /// If a widget's [build] method is to depend on anything else, use a
    /// [StatefulWidget] instead.
    ///
    /// See also:
    ///
    ///  * [StatelessWidget], which contains the discussion on performance considerations.
    // virtual std::shared_ptr<Widget> build(std::shared_ptr<BuildContext>) = 0;

private:
    virtual void abstract_guard() = 0;
};
} // namespace keels
#endif // FLUTTER_LIB_WIDGETS_FRAMEWORK_HDiagnosticableTree