#ifndef FLUTTER_LIB_RENDERING_VIEW_H
#define FLUTTER_LIB_RENDERING_VIEW_H

#include <string>
#include "box.h"
#include "layer.h"
#include "flutter/lib/base/geometry.h"
#include "flutter/lib/ui/compositing/scene.h"
#include "flutter/lib/ui/compositing/scene_builder.h"
#include "flutter/lib/ui/compositing.h"
#include "flutter/lib/ui/window.h"
#include "flutter/lib/ui/platform_dispatcher.h"

namespace keels {

class RenderView;

/// A callback for painting a debug overlay on top of the provided [RenderView].
///
/// Used by [RenderView.debugAddPaintCallback] and
/// [RenderView.debugRemovePaintCallback].
using DebugPaintCallback = std::function<void(PaintingContext& context, Offset& offset, RenderView& renderView)>;

/// The layout constraints for the root render object.
class ViewConfiguration {
public:
    /// Creates a view configuration.
    ///
    /// By default, the view has [logicalConstraints] and [physicalConstraints]
    /// with all dimensions set to zero (i.e. the view is forced to [Size.zero])
    /// and a [devicePixelRatio] of 1.0.
    ///
    /// [ViewConfiguration.fromView] is a more convenient way for deriving a
    /// [ViewConfiguration] from a given [FlutterView].
    ViewConfiguration(
        std::shared_ptr<const BoxConstraints> physicalConstraints,
        std::shared_ptr<const BoxConstraints> logicalConstraints,
        double devicePixelRatio = 1.0);

    /// Creates a view configuration for the provided [FlutterView].
    static std::shared_ptr<ViewConfiguration> fromView(const FlutterView& view);

    std::shared_ptr<const BoxConstraints> physicalConstraints() const { return physicalConstraints_; };
    std::shared_ptr<const BoxConstraints> logicalConstraints() const { return logicalConstraints_; }
    double devicePixelRatio() const { return devicePixelRatio_; }

    /// Creates a transformation matrix that applies the [devicePixelRatio].
    ///
    /// The matrix translates points from the local coordinate system of the
    /// app (in logical pixels) to the global coordinate system of the
    /// [FlutterView] (in physical pixels).
    Matrix4 toMatrix() const;

    /// Transforms the provided [Size] in logical pixels to physical pixels.
    ///
    /// The [FlutterView.render] method accepts only sizes in physical pixels, but
    /// the framework operates in logical pixels. This method is used to transform
    /// the logical size calculated for a [RenderView] back to a physical size
    /// suitable to be passed to [FlutterView.render].
    ///
    /// By default, this method just multiplies the provided [Size] with the
    /// [devicePixelRatio] and constraints the results to the
    /// [physicalConstraints].
    Size toPhysicalSize(const Size& logicalSize) const;

    bool operator ==(const ViewConfiguration& other) const;

    std::string toString() const;

private:
    /// The constraints of the output surface in physical pixel.
    ///
    /// These constraints are enforced in [toPhysicalSize] when translating
    /// the logical size of the root render object back to physical pixels for
    /// the [FlutterView.render] method.
    std::shared_ptr<const BoxConstraints> physicalConstraints_;

    /// The constraints of the output surface in logical pixel.
    ///
    /// The constraints are passed to the child of the root render object.
    std::shared_ptr<const BoxConstraints> logicalConstraints_;

    /// The pixel density of the output surface.
    const double devicePixelRatio_;
};

/// The root of the render tree.
///
/// The view represents the total output surface of the render tree and handles
/// bootstrapping the rendering pipeline. The view has a unique child
/// [RenderBox], which is required to fill the entire output surface.
class RenderView : public RenderObjectWithChildMixin<RenderObject, RenderBox> {
public:
    /// Creates the root of the render tree.
    ///
    /// Typically created by the binding (e.g., [RendererBinding]).
    ///
    /// Providing a [configuration] is optional, but a configuration must be set
    /// before calling [prepareInitialFrame]. This decouples creating the
    /// [RenderView] object from configuring it. Typically, the object is created
    /// by the [View] widget and configured by the [RendererBinding] when the
    /// [RenderView] is registered with it by the [View] widget.
    RenderView(
        std::shared_ptr<RenderBox> childArg,
        std::shared_ptr<ViewConfiguration> configurationArg,
        std::shared_ptr<FlutterView> view
    );

    /// The current layout size of the view.
    const Size& getSize() const { return _size; }

    /// The constraints used for the root layout.
    ///
    /// Typically, this configuration is set by the [RendererBinding], when the
    /// [RenderView] is registered with it. It will also update the configuration
    /// if necessary. Therefore, if used in conjunction with the [RendererBinding]
    /// this property must not be set manually as the [RendererBinding] will just
    /// override it.
    ///
    /// For tests that want to change the size of the view, set
    /// [TestFlutterView.physicalSize] on the appropriate [TestFlutterView]
    /// (typically [WidgetTester.view]) instead of setting a configuration
    /// directly on the [RenderView].
    const ViewConfiguration& getConfiguration() const { return *_configuration; }

    void setConfiguration(std::shared_ptr<ViewConfiguration> value);

    /// Whether a [configuration] has been set.
    bool hasConfiguration();

    std::shared_ptr<const Constraints> constraints() const override;

    /// The [FlutterView] into which this [RenderView] will render.
    std::shared_ptr<FlutterView>& getFlutterView() {
        if (_view == nullptr) {
            _view = std::make_shared<FlutterView>(0, PlatformDispatcher::instance(), std::make_shared<_ViewConfiguration>());
        }
        return _view;
    }

    /// Whether Flutter should automatically compute the desired system UI.
    ///
    /// When this setting is enabled, Flutter will hit-test the layer tree at the
    /// top and bottom of the screen on each frame looking for an
    /// [AnnotatedRegionLayer] with an instance of a [SystemUiOverlayStyle]. The
    /// hit-test result from the top of the screen provides the status bar settings
    /// and the hit-test result from the bottom of the screen provides the system
    /// nav bar settings.
    ///
    /// If there is no [AnnotatedRegionLayer] on the bottom, the hit-test result
    /// from the top provides the system nav bar settings. If there is no
    /// [AnnotatedRegionLayer] on the top, the hit-test result from the bottom
    /// provides the system status bar settings.
    ///
    /// Setting this to false does not cause previous automatic adjustments to be
    /// reset, nor does setting it to true cause the app to update immediately.
    ///
    /// If you want to imperatively set the system ui style instead, it is
    /// recommended that [automaticSystemUiAdjustment] is set to false.
    ///
    /// See also:
    ///
    ///  * [AnnotatedRegion], for placing [SystemUiOverlayStyle] in the layer tree.
    ///  * [SystemChrome.setSystemUIOverlayStyle], for imperatively setting the system ui style.
    bool automaticSystemUiAdjustment = true;

    /// Bootstrap the rendering pipeline by preparing the first frame.
    ///
    /// This should only be called once, and must be called before changing
    /// [configuration]. It is typically called immediately after calling the
    /// constructor.
    ///
    /// This does not actually schedule the first frame. Call
    /// [PipelineOwner.requestVisualUpdate] on [owner] to do that.
    void prepareInitialFrame();

    std::shared_ptr<TransformLayer> _updateMatricesAndCreateNewRootLayer();

    // We never call layout() on this class, so this should never get
    // checked. (This class is laid out using scheduleInitialLayout().)
    void debugAssertDoesMeetConstraints() const override;

    void performResize() override;

    void performLayout() override;

    /// Determines the set of render objects located at the given position.
    ///
    /// Returns true if the given point is contained in this render object or one
    /// of its descendants. Adds any render objects that contain the point to the
    /// given hit test result.
    ///
    /// The [position] argument is in the coordinate system of the render view,
    /// which is to say, in logical pixels. This is not necessarily the same
    /// coordinate system as that expected by the root [Layer], which will
    /// normally be in physical (device) pixels.
    bool hitTest(HitTestResult& result, const Offset& position);

    bool isRepaintBoundary() const override;

    void paint(PaintingContext& context, const Offset& offset) override;

    void applyPaintTransform(const RenderObject& patintChild, Matrix4& transform) override;

    /// Uploads the composited layer tree to the engine.
    ///
    /// Actually causes the output of the rendering pipeline to appear on screen.
    void compositeFrame();

    /// Sends the provided [SemanticsUpdate] to the [FlutterView] associated with
    /// this [RenderView].
    ///
    /// A [SemanticsUpdate] is produced by a [SemanticsOwner] during the
    /// [EnginePhase.flushSemantics] phase.
    void updateSemantics(flutter::SemanticsUpdate& update);

    // [TODO]: Layer::find
    // void _updateSystemChrome();

    Rect getPaintBounds() const override;

    Rect getSemanticBounds() const override;

    // [TODO] debug preoperties
    // void debugFillProperties(DiagnosticPropertiesBuilder& properties) const override;

    /// Registers a [DebugPaintCallback] that is called every time a [RenderView]
    /// repaints in debug mode.
    ///
    /// The callback may paint a debug overlay on top of the content of the
    /// [RenderView] provided to the callback. Callbacks are invoked in the
    /// order they were registered in.
    ///
    /// Neither registering a callback nor the continued presence of a callback
    /// changes how often [RenderView]s are repainted. It is up to the owner of
    /// the callback to call [markNeedsPaint] on any [RenderView] for which it
    /// wants to update the painted overlay.
    ///
    /// Does nothing in release mode.
    static void debugAddPaintCallback(DebugPaintCallback& callback);

    /// Removes a callback registered with [debugAddPaintCallback].
    ///
    /// It does not schedule a frame to repaint the [RenderView]s without the
    /// overlay painted by the removed callback. It is up to the owner of the
    /// callback to call [markNeedsPaint] on the relevant [RenderView]s to
    /// repaint them without the overlay.
    ///
    /// Does nothing in release mode.
    static void debugRemovePaintCallback(DebugPaintCallback& callback);
private:
    Size _size = Size::zero;
    std::shared_ptr<ViewConfiguration> _configuration;
    std::shared_ptr<FlutterView> _view;
    std::optional<Matrix4> _rootTransform;

    static std::vector<DebugPaintCallback> _debugPaintCallbacks;
};

} // namespace keels
#endif // FLUTTER_LIB_RENDERING_VIEW_H