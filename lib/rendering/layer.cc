#include "layer.h"
#include "flutter/lib/scheduler/binding.h"

namespace keels {

int64_t Layer::nextCallbackId_ = 0;

bool Layer::getSubtreeHasCompositionCallbacks() const {
    return compositionCallbackCount_ > 0;
}


void Layer::updateSubtreeCompositionObserverCount(int64_t delta) {
    assert(delta != 0);
    compositionCallbackCount_ += delta;
    assert(compositionCallbackCount_ >= 0);
    if (getParent()) {
        getParent()->updateSubtreeCompositionObserverCount(delta);
    }
}


void Layer::fireCompositionCallbacks(bool includeChildren) {
    if (callbacks_.empty()) {
        return;
    }

    for (auto& callback : callbacks_) {
        callback.second(); // Execute the callback
    }
}

bool Layer::supportsRasterization() {
    return true;
}


std::optional<Rect> Layer::describeClipBounds() {
    return std::nullopt;  // Default behavior (no clipping bounds)
}

VoidCallback Layer::addCompositionCallback(CompositionCallback callback) {
    updateSubtreeCompositionObserverCount(1);
    int64_t callbackId = ++nextCallbackId_;  // Increment and use as ID
    callbacks_[callbackId] = [callback, this]() {
        // TODO assert(lambda function)
        assert([this]() {
            debugMutationsLocked_ = true;
            return true;
        }());
        callback(shared_from_this());  // Call the callback
        assert([this]() {
            debugMutationsLocked_ = false;
            return true;
        }());
        // TODO assert(lambda function)
    };
    
    // Return a VoidCallback that removes this specific callback when called
    return [this, callbackId]() {
        assert(debugDisposed_ || callbacks_.find(callbackId) != callbacks_.end());
        callbacks_.erase(callbackId);  // Erase the callback using the ID
        updateSubtreeCompositionObserverCount(-1);
    };
}

bool Layer::getDebugDisposed() {
    bool disposed = false;
    // TODO assert(lambda function)
    assert([&]() {
        disposed = debugDisposed_;
        return true;
    }());
    return disposed;
}

void Layer::unref() {
    assert(!debugMutationsLocked_);
    assert(refCount_ > 0);
    refCount_ -= 1;
    if (refCount_ == 0) {
      dispose();
    }
}

int64_t Layer::getDebugHandleCount() {
    int64_t count = 0;
    // TODO assert(lambda function)
    assert([&]() {
        count = refCount_;
        return true;
    }());
    return count;
}

void Layer::dispose() {
    assert(!debugMutationsLocked_);
    assert(!debugDisposed_);
    // TODO assert(lambda function)
    assert([this]() {
        assert(refCount_ == 0);
        debugDisposed_ = true;
        return true;
    }());

    // TODO depend on kFlutterMemoryAllocationsEnabled

    if (engineLayer_) {
        engineLayer_->dispose();
        engineLayer_ = nullptr;
    }
}

std::shared_ptr<ContainerLayer> Layer::getParent() {
    return parent_;
}

void Layer::markNeedsAddToScene() {
    assert(!debugMutationsLocked_);
    assert(!getAlwaysNeedsAddToScene());
    assert(!debugDisposed_);
    if (needsAddToScene_) {
        return;
    }
    needsAddToScene_ = true;
}

void Layer::debugMarkClean() {
    // TODO assert(lambda function)
    assert(!debugMutationsLocked_);
    assert([this]() {
        needsAddToScene_ = false;
        return true;
    }());
}

bool Layer::getAlwaysNeedsAddToScene() const {
    return false;
}

std::optional<bool> Layer::getDebugSubtreeNeedsAddToScene() const {
    std::optional<bool> result;
    // TODO assert(lambda function)
    assert([&]() {
        result = needsAddToScene_;
        return true;
    }());
    return result;
}

fml::RefPtr<flutter::EngineLayer> Layer::getEngineLayer() const {
    return engineLayer_;
}

void Layer::setEngineLayer(fml::RefPtr<flutter::EngineLayer> value) {
    assert(!debugMutationsLocked_);
    assert(!debugDisposed_);
    if (engineLayer_) {
        engineLayer_->dispose();
    }
    engineLayer_ = value;

    if (!getAlwaysNeedsAddToScene()) {
        if(getParent() != nullptr && !getParent()->getAlwaysNeedsAddToScene()) {
            getParent()->markNeedsAddToScene();
        }
    }
}

void Layer::updateSubtreeNeedsAddToScene() {
    assert(!debugMutationsLocked_);
    needsAddToScene_ = needsAddToScene_ || getAlwaysNeedsAddToScene();
}

std::optional<void*> Layer::getOwner() const {
    return owner_;
}

bool Layer::getAttached() const {
    return owner_ != std::nullopt;
}

void Layer::attach(void* owner) {
    assert(owner_ == std::nullopt);
    owner_ = owner;
}

void Layer::detach() {
    assert(owner_ != std::nullopt);
    owner_ = std::nullopt;
    assert(getParent() == nullptr || getAttached() == getParent()->getAttached());
}

int64_t Layer::getDepth() const {
    return depth_;
}

void Layer::redepthChildren() {
}

std::shared_ptr<Layer> Layer::getNextSibling() const {
    return nextSibling_;
}

std::shared_ptr<Layer> Layer::getPreviousSibling() const {
    return previousSibling_;
}

void Layer::remove() {
    assert(!debugMutationsLocked_);
    if (getParent()) {
        getParent()->removeChild(shared_from_this());
    }
}

void Layer::addToSceneWithRetainedRendering(SceneBuilder& builder) {
    assert(!debugMutationsLocked_);
    if (!needsAddToScene_ && engineLayer_) {
      builder.addRetained(engineLayer_);
      return;
    }
    addToScene(builder);
    needsAddToScene_ = false;
}

std::string Layer::toStringShort() {
    return "Layer" + std::string(getAttached() ? " DETACHED" : "");
}

// TODO: depend on DiagnosticPropertiesBuilder DiagnosticsProperty
void Layer::debugFillProperties() const {
}

std::string Layer::toString() {
    return toStringShort();
}

PictureLayer::PictureLayer(const Rect& canvasBounds): canvasBounds_(canvasBounds) {}


std::optional<std::shared_ptr<flutter::Picture>> PictureLayer::getPicture() const {
    return picture_;
}

void PictureLayer::setPicture(std::optional<std::shared_ptr<flutter::Picture>> picture) {
    assert(!debugDisposed_);
    markNeedsAddToScene();
    if (picture) {
        picture_.value()->dispose();
    }
    picture_= picture;
}

bool PictureLayer::getIsComplexHint() const { 
    return isComplexHint_; 
}

void PictureLayer::setIsComplexHint(bool value) {
    if (value != isComplexHint_) {
        isComplexHint_ = value;
        markNeedsAddToScene();
    }
}

bool PictureLayer::getWillChangeHint() const {
    return willChangeHint_;
}

void PictureLayer::setWillChangeHint(bool value) {
    if (value != willChangeHint_) {
        willChangeHint_ = value;
        markNeedsAddToScene();
    }
}

void PictureLayer::dispose() {
    setPicture(std::nullopt); // Will dispose picture_
    Layer::dispose();    // Call base class dispose
}

void PictureLayer::addToScene(SceneBuilder& builder) {
    assert(picture_ != std::nullopt);
    // [TODO] use ui.picture
    // builder.addPicture2(Offset::zero, picture_.value().get(), getIsComplexHint(), getWillChangeHint());
}

// TODO depend on DiagnosticPropertiesBuilder
void PictureLayer::debugFillProperties() const {
}

std::string PictureLayer::toString() {
    return "PictureLayer()";
}

TextureLayer::TextureLayer(Rect rect, int64_t textureId, bool freeze, FilterQuality filterQuality)
    : rect_(rect), textureId_(textureId), freeze_(freeze), filterQuality_(filterQuality) {}

// TODO depend on SceneBuilder.addTexture
void TextureLayer::addToScene(SceneBuilder& builder) {
}

std::string TextureLayer::toString() {
    return "TextureLayer()";
}

PlatformViewLayer::PlatformViewLayer(Rect rect, int64_t viewId) : rect_(rect), viewId_(viewId) {}

bool PlatformViewLayer::supportsRasterization() {
    return false;
}

// TODO depend on SceneBuilder.addPlatformView
void PlatformViewLayer::addToScene(SceneBuilder& builder) {

}
std::string PlatformViewLayer::toString() {
    return "PlatformViewLayer()";
}

PerformanceOverlayLayer::PerformanceOverlayLayer(
    Rect overlayRect,
    int64_t optionsMask,
    int64_t rasterizerThreshold,
    bool checkerboardRasterCacheImages,
    bool checkerboardOffscreenLayers
    ) : overlayRect_(overlayRect), optionsMask_(optionsMask),
        rasterizerThreshold_(rasterizerThreshold), checkerboardRasterCacheImages_(checkerboardRasterCacheImages),
        checkerboardOffscreenLayers_(checkerboardOffscreenLayers) {}

Rect PerformanceOverlayLayer::getOverlayRect() {
    return overlayRect_;
}

void PerformanceOverlayLayer::setOverlayRect(Rect value) {
    if (!(overlayRect_ == value)) {
        overlayRect_ = value;
        markNeedsAddToScene();
    }
}

// TODO depend on four functions of SceneBuilder : 
// addPerformanceOverlay/setRasterizerTracingThreshold/setCheckerboardRasterCacheImages/setCheckerboardOffscreenLayers
void PerformanceOverlayLayer::addToScene(SceneBuilder& builder){

}
std::string PerformanceOverlayLayer::toString() {
    return "PerformanceOverlayLayer()";
}

void ContainerLayer::fireCompositionCallbacks(bool includeChildren) {
    Layer::fireCompositionCallbacks(includeChildren);
    if (!includeChildren) {
        return;
    }
    std::shared_ptr<Layer> child = getFirstChild();
    while (child != nullptr) {
        child->fireCompositionCallbacks(includeChildren);
        child = child->getNextSibling();
    }
}

std::shared_ptr<Layer> ContainerLayer::getFirstChild() const {
    return firstChild_;
}

std::shared_ptr<Layer> ContainerLayer::getLastChild() const {
    return lastChild_;
}

bool ContainerLayer::hasChildren() const {
    return firstChild_ != nullptr;
}

bool ContainerLayer::supportsRasterization() {
    for (
        std::optional<std::shared_ptr<Layer>> child = getLastChild();
        child != std::nullopt && child.value() != nullptr;
        child = child.value()->getPreviousSibling()) {
      if (!child.value()->supportsRasterization()) {
        return false;
      }
    }
    return true;
}

fml::RefPtr<Scene> ContainerLayer::buildScene(SceneBuilder& builder) {
    updateSubtreeNeedsAddToScene();
    addToScene(builder);
    if (getSubtreeHasCompositionCallbacks()) {
        fireCompositionCallbacks(true);
    }
    needsAddToScene_ = false;
    return builder.build2();
}

bool ContainerLayer::debugUltimatePreviousSiblingOf(std::shared_ptr<Layer> child, std::optional<std::shared_ptr<Layer>> equals) {
    assert(child->getAttached() == getAttached());
    while(child->getPreviousSibling() != nullptr) {
        assert(child->getPreviousSibling() != child);
        child = child->getPreviousSibling(); // cunyi
        assert(child->getAttached() == getAttached());
    }
    if(equals == std::nullopt) {
        return false;
    }
    return child == equals.value();
}

bool ContainerLayer::debugUltimateNextSiblingOf(std::shared_ptr<Layer> child, std::optional<std::shared_ptr<Layer>> equals) {
    assert(child->getAttached() == getAttached());
    while(child->getNextSibling() != nullptr && child->getNextSibling() != nullptr) {
        assert(child->getNextSibling() != child);
        child = child->getNextSibling();
        assert(child->getAttached() == getAttached());
    }
    if(equals == std::nullopt) {
        return false;
    }
    return child == equals.value();
}

void ContainerLayer::dispose() {
    removeAllChildren();
    callbacks_.clear();
    Layer::dispose();    // Call base class dispose
}

void ContainerLayer::updateSubtreeNeedsAddToScene() {
    Layer::updateSubtreeNeedsAddToScene();
    std::shared_ptr<Layer> child = getFirstChild();
    while (child != nullptr) {
        child->updateSubtreeNeedsAddToScene();
        needsAddToScene_ = needsAddToScene_ || child->needsAddToScene_;
        child = child->getNextSibling();
    }
}

void ContainerLayer::attach(void* owner) {
    assert(!debugMutationsLocked_);
    Layer::attach(owner);
    std::shared_ptr<Layer> child = getFirstChild();
    while (child != nullptr) {
        child->attach(owner);
        child = child->getNextSibling();
    }
}

void ContainerLayer::detach() {
    assert(!debugMutationsLocked_);
    Layer::detach();
    std::shared_ptr<Layer> child = getFirstChild();
    while (child != nullptr) {
        child->detach();
        child = child->getNextSibling();
    }
    fireCompositionCallbacks(false);
}

void ContainerLayer::append(std::shared_ptr<Layer> child) {
    assert(!debugMutationsLocked_);
    assert(child != std::static_pointer_cast<ContainerLayer>(shared_from_this()));
    assert(child != getFirstChild());
    assert(child != getLastChild());
    assert(child->getParent() == nullptr);
    assert(!child->getAttached());
    assert(child->getNextSibling() == nullptr);
    assert(child->getPreviousSibling() == nullptr);
    assert(child->parentHandle_.getLayer() == nullptr);
    // TODO assert(lambda function)
    assert([&]() {
        std::shared_ptr<Layer> node = std::static_pointer_cast<ContainerLayer>(shared_from_this());
        while (node->getParent() != nullptr) {
            node = node->getParent();
        }
        assert(node != child); // indicates we are about to create a cycle
        return true;
    }());
    adoptChild(child);
    child->previousSibling_ = getLastChild();
    if (getLastChild() != nullptr) {
        getLastChild()->nextSibling_ = child;
    }
    lastChild_ = child;
    if (firstChild_ == nullptr) {
        firstChild_ = child;
    }
    child->parentHandle_.setLayer(child);
    assert(child->getAttached() == getAttached());
}

void ContainerLayer::adoptChild(std::shared_ptr<Layer> child) {
    assert(!debugMutationsLocked_);
    if (!getAlwaysNeedsAddToScene()) {
        markNeedsAddToScene();
    }
    if (child->compositionCallbackCount_ != 0) {
        updateSubtreeCompositionObserverCount(child->compositionCallbackCount_);
    }
    assert(child->parent_ == nullptr);
    // TODO assert(lambda function)
    assert([&]() {
        std::shared_ptr<Layer> node = std::static_pointer_cast<ContainerLayer>(shared_from_this());
        while (node->getParent() != nullptr) {
            node = node->getParent();
        }
        assert(node != child); // indicates we are about to create a cycle
        return true;
    }());
    child->parent_ = std::static_pointer_cast<ContainerLayer>(shared_from_this());
    if (getAttached()) {
        child->attach(owner_.value());
    }
    redepthChild(child);
}

void ContainerLayer::redepthChildren() {
    std::shared_ptr<Layer> child = getFirstChild();
    while (child != nullptr) {
        redepthChild(child);
        child = child->getNextSibling();
    }
}

void ContainerLayer::redepthChild(std::shared_ptr<Layer> child) {
    assert(child->getOwner() == getOwner());
    if (child->depth_ <= depth_) {
      child->depth_ = depth_ + 1;
      child->redepthChildren();
    }
}

void ContainerLayer::removeChild(std::shared_ptr<Layer> child) {
    assert(child->getParent() == std::static_pointer_cast<ContainerLayer>(shared_from_this()));
    assert(child->getAttached() == getAttached());
    assert(debugUltimatePreviousSiblingOf(child, getFirstChild()));
    assert(debugUltimateNextSiblingOf(child, getLastChild()));
    assert(child->parentHandle_.getLayer() != nullptr);
    if (child->previousSibling_ == nullptr) {
      assert(firstChild_ == child);
      firstChild_ = child->nextSibling_;
    } else {
      child->previousSibling_->nextSibling_ = child->getNextSibling();
    }
    if (child->nextSibling_ == nullptr) {
      assert(getLastChild() == child);
      lastChild_ = child->getPreviousSibling();
    } else {
      child->getNextSibling()->previousSibling_ = child->getPreviousSibling();
    }
    assert((getFirstChild() == nullptr) == (getLastChild() == nullptr));
    assert(getFirstChild() == nullptr || getFirstChild()->getAttached() == getAttached());
    assert(getLastChild() == nullptr || getLastChild()->getAttached() == getAttached());
    assert(getFirstChild() == nullptr || debugUltimateNextSiblingOf(getFirstChild(), getLastChild()));
    assert(getLastChild() == nullptr || debugUltimatePreviousSiblingOf(getLastChild(), getFirstChild()));
    child->previousSibling_ = nullptr;
    child->nextSibling_ = nullptr;
    dropChild(child);
    child->parentHandle_.setLayer(nullptr);
    assert(!child->getAttached());
}

void ContainerLayer::dropChild(std::shared_ptr<Layer> child) {
    assert(!debugMutationsLocked_);
    if (!getAlwaysNeedsAddToScene()) {
        markNeedsAddToScene();
    }
    if (child->compositionCallbackCount_ != 0) {
        updateSubtreeCompositionObserverCount(-child->compositionCallbackCount_);
    }
    assert(child->parent_ == std::static_pointer_cast<ContainerLayer>(shared_from_this()));
    assert(child->getAttached() == getAttached());
    child->parent_ = nullptr;
    if (getAttached()) {
        child->detach();
    }
}

void ContainerLayer::removeAllChildren() {
    assert(!debugMutationsLocked_);
    std::optional<std::shared_ptr<Layer>> child = getFirstChild();
    while (child && child.value() != nullptr) {
        std::optional<std::shared_ptr<Layer>> next = child.value()->getNextSibling();
        child.value()->previousSibling_ = nullptr;
        child.value()->nextSibling_ = nullptr;
        assert(child.value()->getAttached() == getAttached());
        dropChild(child.value());
        child.value()->parentHandle_.setLayer(nullptr);
        child = next;
    }
    firstChild_ = nullptr;
    lastChild_ = nullptr;
}

void ContainerLayer::addToScene(SceneBuilder& builder) {
    addChildrenToScene(builder);
}

void ContainerLayer::addChildrenToScene(SceneBuilder& builder) {
    std::optional<std::shared_ptr<Layer>> child = getFirstChild();
    while (child && child.value() != nullptr) {
        child.value()->addToSceneWithRetainedRendering(builder);
        child = child.value()->getNextSibling();
    }
}

void ContainerLayer::applyTransform(std::shared_ptr<Layer> child, Matrix4 transform) {
    assert(child != nullptr);
}

std::vector<std::shared_ptr<Layer>> ContainerLayer::depthFirstIterateChildren() {
    if (getFirstChild() == nullptr) {
        return {};
    }
    std::vector<std::shared_ptr<Layer>> children;
    std::shared_ptr<Layer> child = getFirstChild();
    while (child) {
        children.push_back(child);
    if (child->identifyClass() == ClassType::containerLayer) {
        auto containerLayerChild = std::static_pointer_cast<ContainerLayer>(child);
        auto containerLayerChildren = containerLayerChild->depthFirstIterateChildren();
        children.insert(children.end(), containerLayerChildren.begin(), containerLayerChildren.end());
    }
        child = child->getNextSibling();
    }
    return children;
}

std::string ContainerLayer::toString() {
    return "ContainerLayer()";
}

OffsetLayer::OffsetLayer(Offset offset) : offset_(offset) {}

Offset OffsetLayer::getOffset() const {
    return offset_;
}

void OffsetLayer::setOffset(Offset value) {
    if (!(value == offset_)) {
        markNeedsAddToScene();
    }
    offset_ = value;
}

void OffsetLayer::applyTransform(std::shared_ptr<Layer> child, Matrix4 transform) {
    assert(child != nullptr);
    transform.translate(getOffset().dx(), getOffset().dy(), 0.0);
}


void OffsetLayer::addToScene(SceneBuilder& builder) {
    // TODO depend on SceneBuilder.pushOffset
}

// TODO depend on DiagnosticPropertiesBuilder
void OffsetLayer::debugFillProperties() const {
}

fml::RefPtr<Scene> OffsetLayer::createSceneForImage(Rect bounds, double pixelRatio) {
    auto builder = SceneBuilder::Create2();
    Matrix4 transform = Matrix4::diagonal3Values(pixelRatio, pixelRatio, 1);
    transform.translate(-(bounds.left + getOffset().dx()), -(bounds.top + getOffset().dy()));
    // [TODO]: argument not match
    // builder->pushTransform2(transform.getStorage(), nullptr);
    // [TODO]: make it refptr
    return buildScene(*builder);
}

std::string OffsetLayer::toString() {
    return "OffsetLayer()";
}

ClipRectLayer::ClipRectLayer(std::optional<Rect> clipRect, Clip clipBehavior) : clipRect_(clipRect), clipBehavior_(clipBehavior) {
    assert(clipBehavior != Clip::NONE);
}

std::optional<Rect> ClipRectLayer::getClipRect() const {
    return clipRect_;
}

void ClipRectLayer::setClipRect(std::optional<Rect> value) {
    if (!(value == clipRect_)) {
      clipRect_ = value;
      markNeedsAddToScene();
    }
}

std::optional<Rect> ClipRectLayer::describeClipBounds() {
    return getClipRect();  // Default behavior (no clipping bounds)
}

Clip ClipRectLayer::getClipBehavior() const {
    return clipBehavior_;
}

void ClipRectLayer::setClipBehavior(Clip value) {
    assert(value != Clip::NONE);
    if (value != clipBehavior_) {
        clipBehavior_ = value;
        markNeedsAddToScene();
    }
}

// TODO depend on SceneBuilder.pushClipRect and ui.ClipRectEngineLayer
void ClipRectLayer::addToScene(SceneBuilder& builder) {
}

// TODO depend on DiagnosticPropertiesBuilder
void ClipRectLayer::debugFillProperties() const{
}

std::string ClipRectLayer::toString() {
    return "ClipRectLayer()";
}

ClipRRectLayer::ClipRRectLayer(std::optional<RRect> clipRRect, Clip clipBehavior) : clipRRect_(clipRRect), clipBehavior_ (clipBehavior) {
    assert(clipBehavior != Clip::NONE);
}

std::optional<RRect> ClipRRectLayer::getClipRRect() const {
    return clipRRect_;
}

void ClipRRectLayer::setClipRRect(std::optional<RRect> value) {
    if (!(value == clipRRect_)) {
      clipRRect_ = value;
      markNeedsAddToScene();
    }
}

std::optional<Rect> ClipRRectLayer::describeClipBounds() {
    if (getClipRRect()) {
        return getClipRRect()->outerRect();
    } else {
        return std::nullopt;
    }
}

Clip ClipRRectLayer::getClipBehavior() const {
    return clipBehavior_;
}

void ClipRRectLayer::setClipBehavior(Clip value) {
    assert(value != Clip::NONE);
    if (value != clipBehavior_) {
        clipBehavior_ = value;
        markNeedsAddToScene();
    }
}

// TODO depend on SceneBuilder.pushClipRRect and ui.ClipRRectEngineLayer
void ClipRRectLayer::addToScene(SceneBuilder& builder) {
}

// TODO depend on DiagnosticPropertiesBuilder
void ClipRRectLayer::debugFillProperties() const{
}

std::string ClipRRectLayer::toString() {
    return "ClipRRectLayer()";
}

ClipPathLayer::ClipPathLayer(fml::RefPtr<Path> clipPath, Clip clipBehavior) : clipPath_(clipPath), clipBehavior_(clipBehavior) {
    assert(clipBehavior != Clip::NONE);
}

fml::RefPtr<Path> ClipPathLayer::getClipPath() const {
    return clipPath_;
}

void ClipPathLayer::setClipPath(fml::RefPtr<Path> value) {
    if (!(value == clipPath_)) {
      clipPath_ = value;
      Layer::markNeedsAddToScene();
    }
}

std::optional<Rect> ClipPathLayer::describeClipBounds() {
    if (getClipPath()) {
        return getClipPath()->getBounds2();
    } else {
        return std::nullopt;
    }
}

Clip ClipPathLayer::getClipBehavior() const {
    return clipBehavior_;
}

void ClipPathLayer::setClipBehavior(Clip value) {
    assert(value != Clip::NONE);
    if (value != clipBehavior_) {
        clipBehavior_ = value;
        Layer::markNeedsAddToScene();
    }
}

// TODO depend on SceneBuilder.pushClipPath and ui.ClipPathEngineLayer
void ClipPathLayer::addToScene(SceneBuilder& builder) {
}

// TODO depend on DiagnosticPropertiesBuilder
void ClipPathLayer::debugFillProperties() const{
}

std::string ClipPathLayer::toString() {
    return "ClipPathLayer()";
}

ColorFilterLayer::ColorFilterLayer(std::shared_ptr<ColorFilter> colorFilter) : colorFilter_(std::move(colorFilter)) {}

std::shared_ptr<ColorFilter> ColorFilterLayer::getColorFilter() const {
    return colorFilter_;
}

void ColorFilterLayer::setColorFilter(std::shared_ptr<ColorFilter> value) {
    assert(value != nullptr);
    if (!(value == colorFilter_)) {
        colorFilter_ = std::move(value);
        Layer::markNeedsAddToScene();
    }
}

// TODO depend on SceneBuilder.pushColorFilter and ui.ColorFilterEngineLayer
void ColorFilterLayer::addToScene(SceneBuilder& builder) {
}

// TODO depend on DiagnosticPropertiesBuilder
void ColorFilterLayer::debugFillProperties() const{
}

std::string ColorFilterLayer::toString() {
    return "ColorFilterLayer()";
}

ImageFilterLayer::ImageFilterLayer(
    std::shared_ptr<flutter::ImageFilter> imageFilter, const Offset& offset
) : OffsetLayer(offset), imageFilter_(std::move(imageFilter)) {}

std::shared_ptr<flutter::ImageFilter> ImageFilterLayer::getImageFilter() const {
    return imageFilter_;
}

void ImageFilterLayer::setImageFilter(std::shared_ptr<flutter::ImageFilter> value) {
    assert(value != nullptr);
    if (value != imageFilter_) {
        imageFilter_ = std::move(value);
        markNeedsAddToScene();
    }
}

// TODO depend on SceneBuilder.pushImageFilter and ui.ImageFilterEngineLayer
void ImageFilterLayer::addToScene(SceneBuilder& builder){
}

//TODO depend on DiagnosticPropertiesBuilder
void ImageFilterLayer::debugFillProperties() const {
}

std::string ImageFilterLayer::toString() {
    return "ImageFilterLayer()";
}

TransformLayer::TransformLayer(
    std::optional<Matrix4> transform, Offset offset): OffsetLayer(offset), transform_(transform) {}

std::optional<Matrix4> TransformLayer::getTransform() const {
    return transform_;
}

void TransformLayer::setTransform(std::optional<Matrix4> value) {
    assert(value != std::nullopt);
    // assert(value.storage.every((double component) => component.isFinite)); TODO
    if (value == transform_) {
      return;
    }
    transform_ = value;
    inverseDirty_ = true;
    Layer::markNeedsAddToScene();
}

// TODO depend on SceneBuilder Matrix4.translationValues and SceneBuilder.pushTransform and ui.TransformEngineLayer
void TransformLayer::addToScene(SceneBuilder& builder) {
}

void TransformLayer::applyTransform(std::shared_ptr<Layer> child, Matrix4 transform) {
    assert(child != nullptr);
    assert(lastEffectiveTransform_ != std::nullopt || getTransform() != std::nullopt);
    if (lastEffectiveTransform_ == std::nullopt) {
      transform.multiply(getTransform().value());
    } else {
      transform.multiply(lastEffectiveTransform_.value());
    }
}

// TODO depend on DiagnosticPropertiesBuilder
void TransformLayer::debugFillProperties() const{
}

std::string TransformLayer::toString() {
    return "TransformLayer()";
}

OpacityLayer::OpacityLayer(std::optional<int64_t> alpha, Offset offset) : OffsetLayer(offset), alpha_(alpha) {}

std::optional<int64_t> OpacityLayer::getAlpha() const {
    return alpha_;
}

void OpacityLayer::setAlpha(std::optional<int64_t> value) {
    assert(value != std::nullopt);
    if (value != alpha_) {
        if (value == 255 || alpha_ == 255) {
            setEngineLayer(nullptr);
        }
        alpha_ = value;
        Layer::markNeedsAddToScene();
    }
}

// TODO depend on SceneBuilder.pushOpacity and ui.OpacityEngineLayer
void OpacityLayer::addToScene(SceneBuilder& builder) {
}

// TODO depend on DiagnosticPropertiesBuilder
void OpacityLayer::debugFillProperties() const {
}

std::string OpacityLayer::toString() {
    return "OpacityLayer()";
}

ShaderMaskLayer::ShaderMaskLayer(
    std::shared_ptr<flutter::Shader> shader,
    std::shared_ptr<Rect> maskRect,
    std::optional<BlendMode> blendMode
) : shader_(std::move(shader)), maskRect_(std::move(maskRect)), blendMode_(blendMode) {}

std::shared_ptr<flutter::Shader> ShaderMaskLayer::shader() const {
    return shader_;
}

void ShaderMaskLayer::setShader(std::shared_ptr<flutter::Shader> value) {
    if (value != shader_) {
        shader_ = std::move(value);
        markNeedsAddToScene();
    }
}

std::shared_ptr<Rect> ShaderMaskLayer::maskRect() const {
    return maskRect_;
}

void ShaderMaskLayer::setMaskRect(std::shared_ptr<Rect> value) {
    if (value != maskRect_) {
        maskRect_ = std::move(value);
        markNeedsAddToScene();
    }
}

std::optional<BlendMode> ShaderMaskLayer::blendMode() const {
    return blendMode_;
}

void ShaderMaskLayer::setBlendMode(std::optional<BlendMode> value) {
    if (value != blendMode_) {
        blendMode_ = value;
        markNeedsAddToScene();
    }
}

// TODO SceneBuilder.pushShaderMask
void ShaderMaskLayer::addToScene(SceneBuilder& builder) {
}

// TODO DiagnosticPropertiesBuilder
void ShaderMaskLayer::debugFillProperties() const {
}

std::string ShaderMaskLayer::toString() {
    return "ShaderMaskLayer()";
}

BackdropFilterLayer::BackdropFilterLayer(
    std::shared_ptr<flutter::ImageFilter> filter,
    BlendMode blendMode
) : filter_(std::move(filter)), blendMode_(blendMode) {}

std::shared_ptr<flutter::ImageFilter> BackdropFilterLayer::filter() const {
    return filter_;
}

void BackdropFilterLayer::setFilter(std::shared_ptr<flutter::ImageFilter> value) {
    if (value != filter_) {
        filter_ = std::move(value);
        markNeedsAddToScene();
    }
}

BlendMode BackdropFilterLayer::blendMode() const {
    return blendMode_;
}

void BackdropFilterLayer::setBlendMode(BlendMode value) {
    if (value != blendMode_) {
        blendMode_ = value;
        markNeedsAddToScene();
    }
}

// TODO SceneBuilder.pushBackdropFilter and ui.BackdropFilterEngineLayer
void BackdropFilterLayer::addToScene(SceneBuilder& builder) {
}

// TODO DiagnosticPropertiesBuilder
void BackdropFilterLayer::debugFillProperties() const {
}

std::string BackdropFilterLayer::toString() {
    return "BackdropFilterLayer()";
}

LayerLink::LayerLink() = default;

std::shared_ptr<LeaderLayer> LayerLink::getLeader() const {
    return leader_;
}

void LayerLink::registerLeader(std::shared_ptr<LeaderLayer> leader) {
    assert(leader_ != leader);
    // TODO assert(lambda function) simple implementation:
    assert([this](){
        if (leader_ != nullptr) {
            debugScheduleLeadersCleanUpCheck();
            debugPreviousLeaders_.insert(leader_);
            return true;
        }
        return true;
    }());
    leader_ = std::move(leader);
}

void LayerLink::unregisterLeader(std::shared_ptr<LeaderLayer> leader) {
    if (leader_ == leader) {
        leader_ = nullptr;
    } else {
        assert(debugPreviousLeaders_.erase(leader) > 0);
    }
}

void LayerLink::debugScheduleLeadersCleanUpCheck() {
    assert(!debugPreviousLeaders_.empty());
    // TODO assert(lambda function) simple implementation:
    assert([this]() {
        if (debugLeaderCheckScheduled_) {
            return true;
        }
        debugLeaderCheckScheduled_ = true;
        SchedulerBinding instance;
        instance.addPostFrameCallback([&](Duration timeStamp) {
            debugLeaderCheckScheduled_ = false;
            assert(debugPreviousLeaders_.empty());
        }, "LayerLink.leadersCleanUpCheck");
        return true;
    }());
}

std::string LayerLink::toString(DiagnosticLevel minLevel) const {
    return "LayerLink(" + std::string((leader_ ? "<linked>" : "<dangling>")) + ")";
}

LeaderLayer::LeaderLayer(std::shared_ptr<LayerLink> link, const Offset& offset)
    : link_(std::move(link)), offset_(offset) {
    assert(link_ != nullptr);
}

std::shared_ptr<LayerLink> LeaderLayer::getLink() const {
    return link_;
}

void LeaderLayer::setLink(std::shared_ptr<LayerLink> value) {
    if (link_ == value) {
        return;
    }
    if (getAttached()) {
        link_->unregisterLeader(std::static_pointer_cast<LeaderLayer>(shared_from_this()));
        value->registerLeader(std::static_pointer_cast<LeaderLayer>(shared_from_this()));
    }
    link_ = std::move(value);
}

Offset LeaderLayer::getOffset() const {
    return offset_;
}

void LeaderLayer::setOffset(const Offset& value) {
    if (value == offset_) {
        return;
    }
    offset_ = value;
    if (!getAlwaysNeedsAddToScene()) {
        markNeedsAddToScene();
    }
}

void LeaderLayer::attach(void* owner) {
    ContainerLayer::attach(owner);
    link_->registerLeader(std::static_pointer_cast<LeaderLayer>(shared_from_this()));
}

void LeaderLayer::detach() {
    link_->unregisterLeader(std::static_pointer_cast<LeaderLayer>(shared_from_this()));
    ContainerLayer::detach();
}

// TODO depend on SceneBuilder.pushTransform and ui.TransformEngineLayer
void LeaderLayer::addToScene(SceneBuilder& builder) {
}

void LeaderLayer::applyTransform(std::shared_ptr<Layer> child, Matrix4 transform) {
    if (!(offset_ == Offset::zero)) {
        transform.translate(offset_.dx(), offset_.dy());
    }
}

// TODO depend on DiagnosticPropertiesBuilder
void LeaderLayer::debugFillProperties() const {
}

std::string LeaderLayer::toString() {
    return "LeaderLayer()";
}

FollowerLayer::FollowerLayer(
    std::shared_ptr<LayerLink> link,
    bool showWhenUnlinked,
    const Offset& unlinkedOffset,
    const Offset& linkedOffset
) : link(std::move(link)), showWhenUnlinked(showWhenUnlinked), unlinkedOffset(unlinkedOffset),
      linkedOffset(linkedOffset) {}

// TODO depend on SceneBuilder.pushTransform and ui.TransformEngineLayer
void FollowerLayer::addToScene(SceneBuilder& builder) {
}

void FollowerLayer::applyTransform(std::shared_ptr<Layer> child, Matrix4 transform) {
    assert(child != nullptr);
    if (lastTransform_) {
        transform.multiply(*lastTransform_);
    } else {
        transform.translate(unlinkedOffset.value().dx(), unlinkedOffset.value().dy());
    }
}

// TODO depend on DiagnosticPropertiesBuilder
void FollowerLayer::debugFillProperties() const {
}

bool FollowerLayer::getAlwaysNeedsAddToScene() const {
    return true;
}

// TODO depend on Matrix4::tryInvert and Vector4
std::optional<Offset> FollowerLayer::transformOffset(const Offset& localPosition) {
    if (inverseDirty_) {
        // invertedTransform_ = Matrix4::tryInvert(*getLastTransform());
        inverseDirty_ = false;
    }
    if (!invertedTransform_) {
        return std::nullopt;
    }
    // auto vector = Vector4(localPosition.dx(), localPosition.dy(), 0.0, 1.0);
    // auto result = invertedTransform_->transform(vector);
    // return Offset(result[0] - linkedOffset.value().dx(), result[1] - linkedOffset.value().dy());
    return std::nullopt;
}

void FollowerLayer::establishTransform() {
    lastTransform_ = nullptr;
    auto leader = link->getLeader();
    if (!leader) {
        return;
    }
    assert(leader->getOwner() == getOwner());

    std::vector<std::shared_ptr<ContainerLayer>> forwardLayers = { leader };
    std::vector<std::shared_ptr<ContainerLayer>> inverseLayers = { std::static_pointer_cast<FollowerLayer>(shared_from_this()) };

    auto ancestor = pathsToCommonAncestor(leader, std::static_pointer_cast<FollowerLayer>(shared_from_this()), forwardLayers, inverseLayers);
    assert(ancestor != nullptr);
    assert(debugCheckLeaderBeforeFollower(forwardLayers, inverseLayers));

    auto forwardTransform = collectTransformForLayerChain(forwardLayers);
    leader->applyTransform(nullptr, *forwardTransform);
    forwardTransform->translate(linkedOffset.value().dx(), linkedOffset.value().dy());

    auto inverseTransform = collectTransformForLayerChain(inverseLayers);
    if (inverseTransform->invert() == 0.0) {
        return;
    }
    inverseTransform->multiply(*forwardTransform);
    lastTransform_ = inverseTransform;
    inverseDirty_ = true;
}

std::shared_ptr<Matrix4> FollowerLayer::getLastTransform() {
    if (!lastTransform_) {
        return nullptr;
    }
    auto result = Matrix4::translationValues(-lastOffset_.value().dx(), -lastOffset_.value().dy(), 0.0);
    result.multiply(*lastTransform_);
    return std::make_shared<Matrix4>(result);
}

std::shared_ptr<Matrix4> FollowerLayer::collectTransformForLayerChain(const std::vector<std::shared_ptr<ContainerLayer>>& layers) {
    auto result = Matrix4::identity();
    for (int i = layers.size() - 1; i > 0; --i) {
        if(layers[i]) {
            layers[i]->applyTransform(layers[i - 1], result);
        }
    }
    return std::make_shared<Matrix4>(result);
}

std::shared_ptr<Layer> FollowerLayer::pathsToCommonAncestor(
    std::shared_ptr<Layer> a,
    std::shared_ptr<Layer> b,
    std::vector<std::shared_ptr<ContainerLayer>>& ancestorsA,
    std::vector<std::shared_ptr<ContainerLayer>>& ancestorsB
) {
    if (!a || !b) {
        return nullptr;
    }
    if (a == b) {
        return a;
    }
    if (a->getDepth() < b->getDepth()) {
        ancestorsB.push_back(b->getParent());
        return pathsToCommonAncestor(a, b->getParent(), ancestorsA, ancestorsB);
    } else if (a->getDepth() > b->getDepth()) {
        ancestorsA.push_back(a->getParent());
        return pathsToCommonAncestor(a->getParent(), b, ancestorsA, ancestorsB);
    }
    ancestorsA.push_back(a->getParent());
    ancestorsB.push_back(b->getParent());
    return pathsToCommonAncestor(a->getParent(), b->getParent(), ancestorsA, ancestorsB);
}

bool FollowerLayer::debugCheckLeaderBeforeFollower(
    const std::vector<std::shared_ptr<ContainerLayer>>& leaderToCommonAncestor,
    const std::vector<std::shared_ptr<ContainerLayer>>& followerToCommonAncestor
) {
    if (followerToCommonAncestor.size() <= 1) {
        return false;
    }
    if (leaderToCommonAncestor.size() <= 1) {
        return true;
    }
    auto leaderSubtreeBelowAncestor = leaderToCommonAncestor[leaderToCommonAncestor.size() - 2];
    auto followerSubtreeBelowAncestor = followerToCommonAncestor[followerToCommonAncestor.size() - 2];
    auto sibling = leaderSubtreeBelowAncestor;
    while (sibling) {
        if (sibling == followerSubtreeBelowAncestor) {
            return true;
        }
        sibling = std::static_pointer_cast<ContainerLayer>(sibling->getNextSibling());
    }
    return false;
}

std::string FollowerLayer::toString() {
    return "FollowerLayer()";
}
} // namespace keels