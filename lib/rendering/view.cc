#include "flutter/lib/painting/matrix_utils.h"
#include "flutter/lib/rendering/view.h"

namespace keels {

    ViewConfiguration::ViewConfiguration(
        std::shared_ptr<const BoxConstraints> physicalConstraints,
        std::shared_ptr<const BoxConstraints> logicalConstraints,
        double devicePixelRatio) : 
            physicalConstraints_(physicalConstraints),
            logicalConstraints_(logicalConstraints),
            devicePixelRatio_(devicePixelRatio) {}

    std::shared_ptr<ViewConfiguration> ViewConfiguration::fromView(const FlutterView& view) {
        std::shared_ptr<const BoxConstraints> physicalConstraints =
            std::make_shared<BoxConstraints>(BoxConstraints::fromViewConstraints(view.physicalConstraints()));
        double devicePixelRatio = view.devicePixelRatio();
        std::shared_ptr<const BoxConstraints> logicalConstraints =
            std::make_shared<BoxConstraints>((*physicalConstraints) / devicePixelRatio);
        return std::make_shared<ViewConfiguration>(
            physicalConstraints,
            logicalConstraints,
            devicePixelRatio
        );
    }

    Matrix4 ViewConfiguration::toMatrix() const {
        return Matrix4::diagonal3Values(devicePixelRatio_, devicePixelRatio_, 1.0);
    }

    Size ViewConfiguration::toPhysicalSize(const Size& logicalSize) const {
        return physicalConstraints_->constrain(logicalSize * devicePixelRatio_);
    }

    bool ViewConfiguration::operator ==(const ViewConfiguration& other) const {
      return other.logicalConstraints_ == logicalConstraints_
          && other.physicalConstraints_ == physicalConstraints_
          && other.devicePixelRatio_ == devicePixelRatio_;
    }

    std::string ViewConfiguration::toString() const {
        return logicalConstraints_->toString() + " at " + std::to_string(devicePixelRatio_);
    }

    std::vector<DebugPaintCallback> RenderView::_debugPaintCallbacks;

    RenderView::RenderView(
      std::shared_ptr<RenderBox> childArg,
      std::shared_ptr<ViewConfiguration> configurationArg,
      std::shared_ptr<FlutterView> view) : _view(view) {
        if (configurationArg) {
            _configuration = configurationArg;
        }
        _child = childArg;
    }

    void RenderView::setConfiguration(std::shared_ptr<ViewConfiguration> value) {
        if (_configuration == value) {
            return;
        }
        std::shared_ptr<ViewConfiguration> oldConfiguration = _configuration;
        _configuration = value;
        if (!_rootTransform) {
            // [prepareInitialFrame] has not been called yet, nothing to do for now.
            return;
        }
        if (oldConfiguration && oldConfiguration->toMatrix() != getConfiguration().toMatrix()) {
            RenderObject::replaceRootLayer(_updateMatricesAndCreateNewRootLayer());
        }
        assert(_rootTransform);
        markNeedsLayout();
    }

    bool RenderView::hasConfiguration() { return _configuration != nullptr; }

    std::shared_ptr<const Constraints> RenderView::constraints() const {
        // [TODO]: debug info
        // if (!hasConfiguration()) {
        //     throw StateError('Constraints are not available because RenderView has not been given a configuration yet.');
        // }
        return getConfiguration().logicalConstraints();
    }

    const FlutterView& RenderView::getFlutterView() {
        if (_view == nullptr) {
            int a = 0;
            int b = 0;
        }
        return *_view;
    }

    void RenderView::prepareInitialFrame() {
        assert(_owner);
        assert(!_rootTransform);
        scheduleInitialLayout();
        scheduleInitialPaint(_updateMatricesAndCreateNewRootLayer());
        assert(_rootTransform);
    }

    std::shared_ptr<TransformLayer> RenderView::_updateMatricesAndCreateNewRootLayer() {
        _rootTransform = getConfiguration().toMatrix();
        auto rootLayer = std::make_shared<TransformLayer>(_rootTransform, Offset::zero);
        rootLayer->attach(this);
        return rootLayer;
    }

    void RenderView::debugAssertDoesMeetConstraints() const { assert(false); }

    void RenderView::performResize() {
        assert(false);
    }

    void RenderView::performLayout() {
        assert(_rootTransform);
        auto curConstraint = std::static_pointer_cast<const BoxConstraints>(constraints());
        bool sizedByChild = !curConstraint->isTight();
        if (_child) {
            _child->layout(curConstraint, sizedByChild);
        }
        _size = (sizedByChild && _child != nullptr) ? _child->getSize() : curConstraint->smallest();
        assert(getSize().isFinite());
        assert(std::static_pointer_cast<const BoxConstraints>(constraints())->isSatisfiedBy(getSize()));
    }

    bool RenderView::hitTest(HitTestResult& result, const Offset& position) {
        // [TODO]: hitTest need fix
        // if (_child) {
        //   child->hitTest(BoxHitTestResult::wrap(result), position);
        // }
        // result.add(HitTestEntry<HitTestTarget>(this));
        return true;
    }

    bool RenderView::isRepaintBoundary() const { return true; }

    void RenderView::paint(PaintingContext& context, const Offset& offset) {
        if (_child) {
          context.paintChild(*_child, offset);
        }
        // [TODO]: debug info
        // assert(() {
        //   final List<DebugPaintCallback> localCallbacks = _debugPaintCallbacks.toList();
        //   for (final DebugPaintCallback paintCallback in localCallbacks) {
        //     if (_debugPaintCallbacks.contains(paintCallback)) {
        //       paintCallback(context, offset, this);
        //     }
        //   }
        //   return true;
        // }());
    }

    void RenderView::applyPaintTransform(const RenderObject& patintChild, Matrix4& transform) {
        assert(_rootTransform);
        assert(isRenderBox(patintChild.getRenderObjectKind()));
        transform.multiply(*_rootTransform);
        RenderObject::applyPaintTransform(patintChild, transform);
    }

    void RenderView::compositeFrame() {
      assert(_view);
      // [TODO] release mode
      // if (!kReleaseMode) {
      //   FlutterTimeline.startSync('COMPOSITING');
      // }
      // [TODO] exception
      // try {
      fml::RefPtr<SceneBuilder> builder = SceneBuilder::Create();
      fml::RefPtr<Scene> scene = getLayer()->buildScene(*builder);
      // [TODO]: _updateSystemChrome()
      // if (automaticSystemUiAdjustment) {
      //   _updateSystemChrome();
      // }
      assert(getConfiguration().logicalConstraints()->isSatisfiedBy(getSize()));
      // [FIXME]: RefPtr to pointer
      _view->render(scene.get(), getConfiguration().toPhysicalSize(getSize()));
      scene->dispose();
      // [TODO] debug info
      // assert(() {
      //   if (debugRepaintRainbowEnabled || debugRepaintTextRainbowEnabled) {
      //     debugCurrentRepaintColor = debugCurrentRepaintColor.withHue((debugCurrentRepaintColor.hue + 2.0) % 360.0);
      //   }
      //   return true;
      // }());
      // [TODO] exception
      // } finally {
      //   if (!kReleaseMode) {
      //     FlutterTimeline.finishSync();
      //   }
      // }
    }

    void RenderView::updateSemantics(flutter::SemanticsUpdate& update) {
        assert(_view);
        _view->updateSemantics(&update);
    }

    Rect RenderView::getPaintBounds() const {
        return Offset::zero & (getSize() * getConfiguration().devicePixelRatio());
    }

    Rect RenderView::getSemanticBounds() const {
        assert(_rootTransform);
        return MatrixUtils::transformRect(*_rootTransform, Offset::zero & getSize());
    }

    // [TODO] debug preoperties
    // void RenderView::debugFillProperties(DiagnosticPropertiesBuilder& properties) const {
    //   // call to ${super.debugFillProperties(description)} is omitted because the
    //   // root superclasses don't include any interesting information for this
    //   // class
    //   assert(() {
    //     properties.add(DiagnosticsNode.message('debug mode enabled - ${kIsWeb ? 'Web' :  Platform.operatingSystem}'));
    //     return true;
    //   }());
    //   properties.add(DiagnosticsProperty<Size>('view size', _view.physicalSize, tooltip: 'in physical pixels'));
    //   properties.add(DoubleProperty('device pixel ratio', _view.devicePixelRatio, tooltip: 'physical pixels per logical pixel'));
    //   properties.add(DiagnosticsProperty<ViewConfiguration>('configuration', getConfiguration(), tooltip: 'in logical pixels'));
    //   if (_view.platformDispatcher.semanticsEnabled) {
    //     properties.add(DiagnosticsNode.message('semantics enabled'));
    //   }
    // }

    void RenderView::debugAddPaintCallback(DebugPaintCallback& callback) {
      assert([&callback]() {
        RenderView::_debugPaintCallbacks.push_back(callback);
        return true;
      }());
    }

    void RenderView::debugRemovePaintCallback(DebugPaintCallback& callback) {
      assert([]() {
        // [FIXME]: remove from vector
        // _debugPaintCallbacks.remove(callback);
        return true;
      }());
    }
}