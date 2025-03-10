#ifndef FLUTTER_LIB_RENDERING_LAYER_H_
#define FLUTTER_LIB_RENDERING_LAYER_H_

#include <iostream>
#include <vector>
#include <memory>
#include <map>
#include <string>
#include <cassert>
#include <functional>
#include <concepts>
#include <typeindex>
#include "flutter/lib/foundation/diagnostics.h"
#include "flutter/lib/ui/painting.h"
#include "flutter/lib/ui/painting/picture.h"
#include "flutter/lib/ui/painting/image_filter.h"
#include "flutter/lib/ui/painting/shader.h"
#include "flutter/lib/ui/compositing.h"

namespace keels {
enum class ClassType {
    layer,
    pictureLayer,
    containerLayer,
    offsetLayer,
    clipRectLayer,
    clipRRectLayer,
    clipPathLayer,
    colorFilterLayer,
    transformLayer,
    opacityLayer,
    textureLayer,
    platformViewLayer,
    performanceOverlayLayer,
    imageFilterLayer,
    shaderMaskLayer,
    backdropFilterLayer,
    followerLayer,
    leaderLayer,
    annotatedRegionLayer
};

// AnnotationEntry template class
// Information collected for an annotation that is found in the layer tree.
template <typename T>
class AnnotationEntry {
public:
    // Create an entry of found annotation by providing the object and related information.
    AnnotationEntry(const T& annotation, const Offset& localPosition)
    : annotation_(annotation), localPosition_(localPosition) {
        annotation.size();
    }


    // Method to return a string representation of the object
    std::string toString() const {
    return "AnnotationEntry(annotation: " + annotation_.toString() +
            ", localPosition: " + localPosition_.toString() + ")";
}

    T annotation_;         // The annotation object that is found.
    Offset localPosition_; // The target location described by the local coordinate space of the annotation object.
};

// AnnotationResult template class
// Information collected about a list of annotations that are found in the layer tree.
template <typename T>
class AnnotationResult {
public:
    // Add a new entry to the end of the result.
    void add(const AnnotationEntry<T>& entry) {
        entries_.push_back(entry);
    }

    // An unmodifiable list of [AnnotationEntry] objects recorded.
    const std::vector<AnnotationEntry<T>>& getEntries() const {
        return entries_;
    }

    // An unmodifiable list of annotations recorded.
    // It is similar to [entries_] but does not contain other information.
    std::vector<T> getAnnotations() const {
        std::vector<T> annotations;
        for (const auto& entry : entries_) {
            annotations.push_back(entry.annotation_);
        }
        return annotations;
    }

private:
    std::vector<AnnotationEntry<T>> entries_; // Store a list of AnnotationEntry
};

// const std::string flutterRenderingLibrary_ = "package:flutter/rendering.dart";

class Layer;
class ContainerLayer;

// A handle to prevent a [Layer]'s platform graphics resources from being disposed.
template <typename T>
class LayerHandle {
public:
    // Create a new layer handle, optionally referencing a [Layer].
    LayerHandle() = default;
    LayerHandle(const std::shared_ptr<T>& layer) : layer_(layer) {
        if (layer_) {
            layer_->refCount_ += 1;
        }
    }

    // The [Layer] whose resources this object keeps alive.
    const std::shared_ptr<T>& getLayer() const {
        return layer_;
    }

    void setLayer(const std::shared_ptr<T>& layer) {
        assert(layer == nullptr || layer->getDebugDisposed() != true);
        if (layer_ == layer) return;
        if (layer_) {
            layer_->unref();
        }
        layer_ = layer;
        if (layer_) {
            layer_->refCount_ += 1;
        }
    }

    std::string toString() const {
        return "LayerHandle(" + (layer_ ? layer_.value()->toString() : "DISPPOSED") + ")";
    }

private:
    std::shared_ptr<T> layer_;
};

// Type alias for VoidCallback (a function that returns nothing)
using CompositionCallback = std::function<void(std::shared_ptr<Layer>)>;

class Layer : public std::enable_shared_from_this<Layer> {
public:
    // Creates an instance of Layer.
    Layer() {
        // TODO: depend on kFlutterMemoryAllocationsEnabled
    }

    virtual ~Layer() {}

    // Whether the subtree rooted at this layer has any composition callback observers.
    bool getSubtreeHasCompositionCallbacks() const;

    // Whether or not this layer, or any child layers, can be rasterized with [Scene.toImage] or [Scene.toImageSync].
    // If `false`, calling the above methods may yield an image which is incomplete.
    virtual bool supportsRasterization();

    // Describes the clip that would be applied to contents of this layer, if any.
    virtual std::optional<Rect> describeClipBounds();

    // Adds a callback for when the layer tree that this layer is part of gets composited,
    // or when it is detached and will not be rendered again.
    VoidCallback addCompositionCallback(CompositionCallback callback);

    // If asserts are enabled, returns whether [dispose] has been called
    // since the last time any retained resources were created.
    bool getDebugDisposed();

    // Called by [LayerHandle].
    void unref();

    // Returns the number of objects holding a [LayerHandle] to this layer.
    int64_t getDebugHandleCount();

    // Clears any retained resources that this layer holds.
    virtual void dispose();

    // Mark that this layer has changed and [addToScene] needs to be called.
    void markNeedsAddToScene();

    // Subclasses may override this to true to disable retained rendering.
    virtual bool getAlwaysNeedsAddToScene() const;

    // Stores the engine layer created for this layer in order to
    // reuse engine resources across frames for better app performance.
    fml::RefPtr<flutter::EngineLayer> getEngineLayer() const;

    // Sets the engine layer used to render this layer.
    void setEngineLayer(fml::RefPtr<flutter::EngineLayer> layer);

    // Traverses the layer subtree starting from this layer and determines whether it needs [addToScene].
    virtual void updateSubtreeNeedsAddToScene();

    // This layer's parent in the layer tree.
    std::shared_ptr<ContainerLayer> getParent();

    // Mark that this layer is in sync with engine.
    void debugMarkClean();

    // Whether this or any descendant layer in the subtree needs [addToScene].
    std::optional<bool> getDebugSubtreeNeedsAddToScene() const;

    // The owner for this layer (null if unattached).
    std::optional<void*> getOwner() const;

    // Whether the layer tree containing this layer is attached to an owner.
    bool getAttached() const;

    // Mark this layer as attached to the given owner.
    virtual void attach(void* owner);

    // Mark this layer as detached from its owner.
    virtual void detach();

    // The depth of this layer in the layer tree.
    int64_t getDepth() const;

    // Adjust the [depth_] of this node's children, if any.
    virtual void redepthChildren();

    std::shared_ptr<Layer> getNextSibling() const; // [TODO] return reference
    std::shared_ptr<Layer> getPreviousSibling() const; // [TODO] return reference

    // Removes this layer from its parent layer's child list.
    void remove();

    // TODO 虚函数且模板函数
    // template<typename S>
    // virtual bool findAnnotations(AnnotationResult<S>& result, Offset localPosition, bool onlyFirst);

    // template<typename S>
    // std::optional<S> find(Offset localPosition);

    // template<typename S>
    // AnnotationResult<S> findAllAnnotations(Offset localPosition);

    // Override this method to upload this layer to the engine.
    virtual void addToScene(SceneBuilder& builder) = 0;
    void addToSceneWithRetainedRendering(SceneBuilder& builder);
    virtual std::string toStringShort();
    virtual void debugFillProperties() const;
    virtual std::string toString();
    virtual ClassType identifyClass() {return ClassType::layer;}
    virtual void fireCompositionCallbacks(bool includeChildren);
    
    // The object responsible for creating this layer.
    std::optional<void*> debugCreator;

protected:
    void updateSubtreeCompositionObserverCount(int64_t delta);

    std::map<int64_t, VoidCallback> callbacks_;
    static int64_t nextCallbackId_;
    bool debugMutationsLocked_ = false;
    bool debugDisposed_ = false;
    fml::RefPtr<flutter::EngineLayer> engineLayer_;

    // The owner for this layer (null if unattached).
    std::optional<void*> owner_ = std::nullopt;

public:
    // Incremented by [LayerHandle].
    int64_t refCount_ = 0;
    int64_t compositionCallbackCount_ = 0;

    // Set when this layer is appended to a [ContainerLayer], and unset when it is removed.
    LayerHandle<Layer> parentHandle_;

    // This layer's parent in the layer tree.
    std::shared_ptr<ContainerLayer> parent_ = nullptr;

    // Whether this layer has any changes since its last call to [addToScene].
    bool needsAddToScene_ = true;

    // This layer's next sibling in the parent layer's child list.
    std::shared_ptr<Layer> nextSibling_;

    // This layer's previous sibling in the parent layer's child list.
    std::shared_ptr<Layer> previousSibling_;

    // The depth of this layer in the layer tree.
    int64_t depth_ = 0;
};

// A composited layer containing a [flutter::Picture].
class PictureLayer : public Layer {
public:
    // Creates a leaf layer for the layer tree.
    PictureLayer(const Rect& canvasBounds);

    // Setter and getter for the picture object
    std::optional<fml::RefPtr<flutter::Picture>> getPicture() const;

    void setPicture(std::optional<fml::RefPtr<flutter::Picture>> picture);

    // Getter and setter for isComplexHint
    bool getIsComplexHint() const;
    void setIsComplexHint(bool value);

    // Getter and setter for willChangeHint
    bool getWillChangeHint() const;
    void setWillChangeHint(bool value);

    // Override dispose to also dispose of the picture
    void dispose() override;

    // Add this layer to the scene
    void addToScene(SceneBuilder& builder) override;

    // Debug method to fill properties
    void debugFillProperties() const override;

    std::string toString() override;

    ClassType identifyClass() override {return ClassType::pictureLayer;}

protected:
    // TODO 虚函数且模板函数
    // template<typename S>
    // bool findAnnotations(AnnotationResult<S>& result, Offset localPosition, bool onlyFirst) override;

private:
    // The bounds that were used for the canvas that drew this layer's [picture_].
    Rect canvasBounds_;

    // Hints that the painting in this layer is complex and would benefit from caching.
    bool isComplexHint_ = false;

    // Hints that the painting in this layer is likely to change next frame.
    bool willChangeHint_ = false;

    // The picture recorded for this layer.
    std::optional<fml::RefPtr<flutter::Picture>> picture_;
};

// A composited layer that maps a backend texture to a rectangle.
class TextureLayer : public Layer {
public:
    // Creates a texture layer bounded by [rect_] and with backend texture
    // identified by [textureId_], if [freeze_] is true new texture frames will not be
    // populated to the texture, and use [filterQuality_] to set layer's [FilterQuality].
    TextureLayer(Rect rect, int64_t textureId, bool freeze = false, FilterQuality filterQuality = FilterQuality::LOW);
    void addToScene(SceneBuilder& builder) override;
    std::string toString() override;
    ClassType identifyClass() override {return ClassType::textureLayer;}
    // TODO 虚函数且模板函数
    // template<typename S>
    // bool findAnnotations(AnnotationResult<S>& result, Offset localPosition, bool onlyFirst) override;

    // Bounding rectangle of this layer.
    Rect rect_;

    // The identity of the backend texture.
    int64_t textureId_;

    // When true the texture will not be updated with new frames.
    bool freeze_;

    // ui.FilterQuality
    FilterQuality filterQuality_;
};

// A layer that shows an embedded [UIView](https://developer.apple.com/documentation/uikit/uiview) on iOS.
class PlatformViewLayer : public Layer {
public:
    // Creates a platform view layer.
    PlatformViewLayer(Rect rect, int64_t viewId);
    bool supportsRasterization() override;
    void addToScene(SceneBuilder& builder) override;
    std::string toString() override;
    ClassType identifyClass() override {return ClassType::platformViewLayer;}
    // TODO 虚函数且模板函数
    // template<typename S>
    // bool findAnnotations(AnnotationResult<S>& result, Offset localPosition, bool onlyFirst) override;

    // Bounding rectangle of this layer in the global coordinate space.
    Rect rect_;

    // The unique identifier of the UIView displayed on this layer.
    int64_t viewId_;
};

// A layer that indicates to the compositor that it should display certain performance statistics within it.
class PerformanceOverlayLayer : public Layer {
public:
    // Creates a layer that displays a performance overlay.
    PerformanceOverlayLayer(
        Rect overlayRect,
        int64_t optionsMask,
        int64_t rasterizerThreshold,
        bool checkerboardRasterCacheImages,
        bool checkerboardOffscreenLayers);

    Rect getOverlayRect();
    void setOverlayRect(Rect value);
    void addToScene(SceneBuilder& builder) override;
    std::string toString() override;
    ClassType identifyClass() override {return ClassType::performanceOverlayLayer;}
    // TODO 虚函数且模板函数
    // template<typename S>
    // bool findAnnotations(AnnotationResult<S>& result, Offset localPosition, bool onlyFirst) override;

protected:
    // The rectangle in this layer's coordinate system that the overlay should occupy.
    Rect overlayRect_;

    // The mask is created by shifting 1 by the index of the specific [PerformanceOverlayOption] to enable.
    int64_t optionsMask_;

    // The rasterizer threshold is an integer specifying the number of frame
    // intervals that the rasterizer must miss before it decides that the frame
    // is suitable for capturing an SkPicture trace for further analysis.
    int64_t rasterizerThreshold_;

    // Whether the raster cache should checkerboard cached entries.
    bool checkerboardRasterCacheImages_;

    // Whether the compositor should checkerboard layers that are rendered to offscreen
    // bitmaps. This can be useful for debugging rendering performance.
    bool checkerboardOffscreenLayers_;
};


// A composited layer that has a list of children.
class ContainerLayer : public Layer {
public:
    ContainerLayer() {}
    std::shared_ptr<Layer> getFirstChild() const;
    std::shared_ptr<Layer> getLastChild() const;

    // Returns whether this layer has at least one child layer.
    bool hasChildren() const;
    bool supportsRasterization() override;

    // Consider this layer as the root and build a scene (a tree of layers) in the engine.
    fml::RefPtr<Scene> buildScene(SceneBuilder& builder);
    void dispose() override;
    void updateSubtreeNeedsAddToScene() override;
    void attach(void* owner) override;
    void detach() override;

    // Adds the given layer to the end of this layer's child list.
    void append(std::shared_ptr<Layer> child);

    // Adjust the [depth] of the given [child] to be greater than this node's own [depth].
    void redepthChildren() override;

    // Implementation of [Layer.remove].
    void removeChild(std::shared_ptr<Layer> child);
    void dropChild(std::shared_ptr<Layer> child);

    // Removes all of this layer's children from its child list.
    void removeAllChildren();
    void addToScene(SceneBuilder& builder) override;

    // Uploads all of this layer's children to the engine.
    void addChildrenToScene(SceneBuilder& builder);

    // Applies the transform that would be applied when compositing the given child to the given matrix.
    virtual void applyTransform(std::shared_ptr<Layer> child, Matrix4 transform);

    // Returns the descendants of this layer in depth first order.
    std::vector<std::shared_ptr<Layer>> depthFirstIterateChildren();

    // TODO: depend on DiagnosticsNode
    // List<DiagnosticsNode> debugDescribeChildren();

    std::string toString() override;
    ClassType identifyClass() override {return ClassType::containerLayer;}

protected:
    // TODO 虚函数且模板函数
    // template<typename S>
    // bool findAnnotations(AnnotationResult<S>& result, Offset localPosition, bool onlyFirst) override;
    void redepthChild(std::shared_ptr<Layer> child);

public:
    // The first composited layer in this layer's child list.
    std::shared_ptr<Layer> firstChild_;

    // The last composited layer in this layer's child list.
    std::shared_ptr<Layer> lastChild_;
private:
    void fireCompositionCallbacks(bool includeChildren) override;
    bool debugUltimatePreviousSiblingOf(std::shared_ptr<Layer> child, std::optional<std::shared_ptr<Layer>> equals);
    bool debugUltimateNextSiblingOf(std::shared_ptr<Layer> child, std::optional<std::shared_ptr<Layer>> equals);
    void adoptChild(std::shared_ptr<Layer> child);

};

// A layer that is displayed at an offset from its parent layer.
class OffsetLayer : public ContainerLayer {
public:
    // Creates an offset layer.
    OffsetLayer(Offset offset = Offset::zero);
    const Offset& getOffset() const;
    void setOffset(Offset value);
    void applyTransform(std::shared_ptr<Layer> child, Matrix4 transform) override;
    void addToScene(SceneBuilder& builder) override;
    void debugFillProperties() const override;
    fml::RefPtr<Scene> createSceneForImage(Rect bounds, double pixelRatio = 1.0);

    // Image toImageSync(Rect bounds, double pixelRatio = 1.0);  TODO: dependon Scene.toImageSync
    // Future<ui.Image> toImage(Rect bounds, { double pixelRatio = 1.0 }) async; TODO: depend on Scene.toImage

    std::string toString() override;
    ClassType identifyClass() override {return ClassType::offsetLayer;}

protected:
    // TODO 虚函数且模板函数
    // template<typename S>
    // bool findAnnotations(AnnotationResult<S>& result, Offset localPosition, bool onlyFirst) override;

private:
    // Offset from parent in the parent's coordinate system.
    Offset offset_;
};

// A composite layer that clips its children using a rectangle.
class ClipRectLayer : public ContainerLayer {
public:
    // Creates a layer with a rectangular clip.
    ClipRectLayer() = default;
    ClipRectLayer(std::optional<Rect> clipRect, Clip clipBehavior = Clip::HARD_EDGE);
    std::optional<Rect> getClipRect() const;
    void setClipRect(std::optional<Rect> value);
    std::optional<Rect> describeClipBounds() override;
    Clip getClipBehavior() const;
    void setClipBehavior(Clip value);
    void addToScene(SceneBuilder& builder) override;
    void debugFillProperties() const override;
    std::string toString() override;
    ClassType identifyClass() override {return ClassType::clipRectLayer;}

protected:
    // // TODO 虚函数且模板函数
    // template<typename S>
    // bool findAnnotations(AnnotationResult<S>& result, Offset localPosition, bool onlyFirst) override;

private:
    // The rectangle to clip in the parent's coordinate system.
    std::optional<Rect> clipRect_;

    // Controls how to clip.
    Clip clipBehavior_;
};

// A composite layer that clips its children using a rounded rectangle.
class ClipRRectLayer : public ContainerLayer {
public:
    // Creates a layer with a rounded-rectangular clip.
    ClipRRectLayer() = default;
    ClipRRectLayer(std::optional<RRect> clipRRect, Clip clipBehavior = Clip::ANTI_ALIAS);
    std::optional<RRect> getClipRRect() const;
    void setClipRRect(std::optional<RRect> value);
    std::optional<Rect> describeClipBounds() override;
    Clip getClipBehavior() const;
    void setClipBehavior(Clip value);
    void addToScene(SceneBuilder& builder) override;
    void debugFillProperties() const override;
    std::string toString() override;
    ClassType identifyClass() override {return ClassType::clipRRectLayer;}

protected:
    // TODO 虚函数且模板函数
    // template<typename S>
    // bool findAnnotations(AnnotationResult<S>& result, Offset localPosition, bool onlyFirst) override;

private:
    // The rounded-rect to clip in the parent's coordinate system.
    std::optional<RRect> clipRRect_;
    Clip clipBehavior_;
};

// A composite layer that clips its children using a path.
class ClipPathLayer : public ContainerLayer {
public:
    // Creates a layer with a path-based clip.
    ClipPathLayer() = default;
    ClipPathLayer(fml::RefPtr<Path> clipPath, Clip clipBehavior = Clip::ANTI_ALIAS);
    fml::RefPtr<Path> getClipPath() const;
    void setClipPath(fml::RefPtr<Path> value);
    std::optional<Rect> describeClipBounds() override;
    Clip getClipBehavior() const;
    void setClipBehavior(Clip value);
    void addToScene(SceneBuilder& builder) override;
    void debugFillProperties() const override;
    std::string toString() override;
    ClassType identifyClass() override {return ClassType::clipPathLayer;}

protected:
    // TODO 虚函数且模板函数
    // template<typename S>
    // bool findAnnotations(AnnotationResult<S>& result, Offset localPosition, bool onlyFirst) override;

private:
    // The path to clip in the parent's coordinate system.
    fml::RefPtr<Path> clipPath_;
    Clip clipBehavior_;
};

// A composite layer that applies a [ColorFilter] to its children.
class ColorFilterLayer : public ContainerLayer {
public:
    // Creates a layer that applies a [ColorFilter] to its children.
    ColorFilterLayer(std::shared_ptr<ColorFilter> colorFilter = nullptr);
    std::shared_ptr<ColorFilter> getColorFilter() const;
    void setColorFilter(std::shared_ptr<ColorFilter> value);
    void addToScene(SceneBuilder& builder) override;
    void debugFillProperties() const override;
    std::string toString() override;
    ClassType identifyClass() override {return ClassType::colorFilterLayer;}

private:
    // The color filter to apply to children.
    std::shared_ptr<ColorFilter> colorFilter_;
};

class ImageFilterLayer : public OffsetLayer {
public:
    // Creates a layer that applies an [ImageFilter] to its children.
    //
    // The [imageFilter] property must be non-null before the compositing phase
    // of the pipeline.
    explicit ImageFilterLayer(
        std::shared_ptr<flutter::ImageFilter> imageFilter = nullptr,
        const Offset& offset = Offset::zero
    );

    // The image filter to apply to children.
    //
    // The scene must be explicitly recomposited after this property is changed
    // (as described at [Layer]).
    std::shared_ptr<flutter::ImageFilter> getImageFilter() const;

    void setImageFilter(std::shared_ptr<flutter::ImageFilter> value);

    // Composite the layer and its children into the scene.
    //
    // This override applies the image filter to the current scene.
    void addToScene(SceneBuilder& builder) override;

    // Debugging information for the layer.
    void debugFillProperties() const override;

    std::string toString() override;
    ClassType identifyClass() override {return ClassType::imageFilterLayer;}

private:
    std::shared_ptr<flutter::ImageFilter> imageFilter_;
};

// A composited layer that applies a given transformation matrix to its children.
class TransformLayer : public OffsetLayer {
public:
    // Creates a transform layer.
    TransformLayer(std::optional<Matrix4> transform, Offset offset);
    std::optional<Matrix4> getTransform() const;
    void setTransform(std::optional<Matrix4> value);
    void addToScene(SceneBuilder& builder) override;
    void applyTransform(std::shared_ptr<Layer> child, Matrix4 transform) override;
    void debugFillProperties() const override;
    std::string toString() override;
    ClassType identifyClass() override {return ClassType::transformLayer;}

protected:
    // // TODO 虚函数且模板函数
    // template<typename S>
    // bool findAnnotations(AnnotationResult<S>& result, Offset localPosition, bool onlyFirst) override;

private:
    std::optional<Offset> transformOffset(Offset localPosition);

    // The matrix to apply.
    std::optional<Matrix4> transform_;
    std::optional<Matrix4> lastEffectiveTransform_;
    std::optional<Matrix4> invertedTransform_;
    bool inverseDirty_ = true;

};

// A composited layer that makes its children partially transparent.
class OpacityLayer : public OffsetLayer {
public:
    // Creates an opacity layer.
    OpacityLayer() = default;
    OpacityLayer(std::optional<int64_t> alpha, Offset offset = Offset::zero);
    std::optional<int64_t> getAlpha() const;
    void setAlpha(std::optional<int64_t> value);
    void addToScene(SceneBuilder& builder) override;
    void debugFillProperties() const override;
    std::string toString() override;
    ClassType identifyClass() override {return ClassType::opacityLayer;}

private:
    // The amount to multiply into the alpha channel.
    std::optional<int64_t> alpha_;
};

// A composited layer that applies a shader to its children.
class ShaderMaskLayer : public ContainerLayer {
public:
    // Creates a shader mask layer.
    ShaderMaskLayer(
        std::shared_ptr<flutter::Shader> shader = nullptr,
        std::shared_ptr<Rect> maskRect = nullptr,
        std::optional<BlendMode> blendMode = std::nullopt
    );

    // The shader to apply to the children.
    std::shared_ptr<flutter::Shader> shader() const;
    void setShader(std::shared_ptr<flutter::Shader> value);

    /// The position and size of the shader.
    std::shared_ptr<Rect> maskRect() const;
    void setMaskRect(std::shared_ptr<Rect> value);

    /// The blend mode to apply when blending the shader with the children.
    std::optional<BlendMode> blendMode() const;
    void setBlendMode(std::optional<BlendMode> value);

    /// Adds this layer to the scene.
    void addToScene(SceneBuilder& builder) override;

    /// Fills the diagnostic properties for debugging.
    void debugFillProperties() const override;

    std::string toString() override;
    ClassType identifyClass() override {return ClassType::shaderMaskLayer;}

private:
    std::shared_ptr<flutter::Shader> shader_;
    std::shared_ptr<Rect> maskRect_;
    std::optional<BlendMode> blendMode_;
};

// A composited layer that applies a filter to the existing contents of the scene.
class BackdropFilterLayer : public ContainerLayer {
public:
    // Creates a backdrop filter layer.
    BackdropFilterLayer(
        std::shared_ptr<flutter::ImageFilter> filter = nullptr,
        BlendMode blendMode = BlendMode::SRC_OVER
    );

    // The filter to apply to the existing contents of the scene.
    std::shared_ptr<flutter::ImageFilter> filter() const;
    void setFilter(std::shared_ptr<flutter::ImageFilter> value);

    // The blend mode to use to apply the filtered background content onto the background
    // surface.
    BlendMode blendMode() const;
    void setBlendMode(BlendMode value);

    // Adds this layer to the scene.
    void addToScene(SceneBuilder& builder) override;

    // Fills the diagnostic properties for debugging.
    void debugFillProperties() const override;

    std::string toString() override;
    ClassType identifyClass() override {return ClassType::backdropFilterLayer;}

private:
    std::shared_ptr<flutter::ImageFilter> filter_;
    BlendMode blendMode_;
};

class LeaderLayer;
// An object that a [LeaderLayer] can register with.
class LayerLink {
public:
    // Creates a [LayerLink] instance.
    LayerLink();

    // The [LeaderLayer] connected to this link.
    std::shared_ptr<LeaderLayer> getLeader() const;

    // Registers a [LeaderLayer] with this link.
    void registerLeader(std::shared_ptr<LeaderLayer> leader);

    // Unregisters a [LeaderLayer] from this link.
    void unregisterLeader(std::shared_ptr<LeaderLayer> leader);

    // The total size of the content of the connected [LeaderLayer].
    std::optional<Size> leaderSize;

    // Returns a string representation of this object.
    std::string toString(DiagnosticLevel minLevel = DiagnosticLevel::INFO) const;

    bool debugLeaderCheckScheduled_ = false;

private:
    std::shared_ptr<LeaderLayer> leader_;
    std::unordered_set<std::shared_ptr<LeaderLayer>> debugPreviousLeaders_;

    // Schedules the check as post frame callback to make sure the [debugPreviousLeaders_] is empty.
    void debugScheduleLeadersCleanUpCheck();
};

// A composited layer that can be followed by a [FollowerLayer].
class LeaderLayer : public ContainerLayer {
public:
    // Creates a leader layer.
    LeaderLayer(std::shared_ptr<LayerLink> link, const Offset& offset = Offset::zero);

    // The object with which this layer should register.
    std::shared_ptr<LayerLink> getLink() const;
    void setLink(std::shared_ptr<LayerLink> value);

    // Offset from parent in the parent's coordinate system.
    Offset getOffset() const;
    void setOffset(const Offset& value);

    // Attaches this layer to the owner.
    void attach(void* owner) override;

    // Detaches this layer from the owner.
    void detach() override;

    // Finds annotations at the given local position.
    // TODO 虚函数且模板函数
    // template<typename S>
    // bool findAnnotations(AnnotationResult<S>& result, Offset localPosition, bool onlyFirst) override;

    // Adds this layer to the scene.
    void addToScene(SceneBuilder& builder) override;

    // Applies the transform that would be applied when compositing the given child to the given matrix.
    void applyTransform(std::shared_ptr<Layer> child, Matrix4 transform) override;

    // Fills the diagnostic properties for debugging.
    void debugFillProperties() const override;

    std::string toString() override;
    ClassType identifyClass() override {return ClassType::leaderLayer;}

private:
    std::shared_ptr<LayerLink> link_;
    Offset offset_;
};

// A composited layer that applies a transformation matrix to its children such
// that they are positioned to match a [LeaderLayer].
class FollowerLayer : public ContainerLayer {
public:
    // Creates a follower layer.
    FollowerLayer(
        std::shared_ptr<LayerLink> link,
        bool showWhenUnlinked = true,
        const Offset& unlinkedOffset = Offset::zero,
        const Offset& linkedOffset = Offset::zero
    );

    // The link to the [LeaderLayer].
    std::shared_ptr<LayerLink> link;

    // Whether to show the layer's contents when the [link] does not point to a [LeaderLayer].
    std::optional<bool> showWhenUnlinked;

    // Offset from parent in the parent's coordinate system, used when the layer
    // is not linked to a [LeaderLayer].
    std::optional<Offset> unlinkedOffset;

    // Offset from the origin of the leader layer to the origin of the child
    // layers, used when the layer is linked to a [LeaderLayer].
    std::optional<Offset> linkedOffset;

    // TODO 虚函数且模板函数
    // template<typename S>
    // bool findAnnotations(AnnotationResult<S>& result, Offset localPosition, bool onlyFirst) override;

    // Returns the transform that was used during the last composition phase.
    std::shared_ptr<Matrix4> getLastTransform();

    // Adds this layer to the scene.
    void addToScene(SceneBuilder& builder) override;

    // Applies the transform that would be applied when compositing the given
    // child to the given matrix.
    void applyTransform(std::shared_ptr<Layer> child, Matrix4 transform) override;

    // Fills the diagnostic properties for debugging.
    void debugFillProperties() const override;

    // Whether this layer always needs to be added to the scene.
    bool getAlwaysNeedsAddToScene() const override;

    std::string toString() override;
    ClassType identifyClass() override {return ClassType::followerLayer;}

private:
    std::optional<Offset> lastOffset_;
    std::shared_ptr<Matrix4> lastTransform_;
    std::shared_ptr<Matrix4> invertedTransform_;
    bool inverseDirty_ = true;

    // Transforms the given local position using the inverse of the current transform.
    std::optional<Offset> transformOffset(const Offset& localPosition);

    // Call [applyTransform] for each layer in the provided list.
    static std::shared_ptr<Matrix4> collectTransformForLayerChain(const std::vector<std::shared_ptr<ContainerLayer>>& layers);

    // Find the common ancestor of two layers [a] and [b].
    static std::shared_ptr<Layer> pathsToCommonAncestor(
        std::shared_ptr<Layer> a,
        std::shared_ptr<Layer> b,
        std::vector<std::shared_ptr<ContainerLayer>>& ancestorsA,
        std::vector<std::shared_ptr<ContainerLayer>>& ancestorsB
    );

    // Checks if the leader comes before the follower in paint order.
    bool debugCheckLeaderBeforeFollower(
        const std::vector<std::shared_ptr<ContainerLayer>>& leaderToCommonAncestor,
        const std::vector<std::shared_ptr<ContainerLayer>>& followerToCommonAncestor
    );

    // Populate [lastTransform_] given the current state of the tree.
    void establishTransform();
};

// A composited layer which annotates its children with a value.
template <typename T>
class AnnotatedRegionLayer : public ContainerLayer {
public:
    // Creates a new layer that annotates its children with [value].
    AnnotatedRegionLayer(
        T value,
        std::optional<Size> size = std::nullopt,
        Offset offset = Offset::zero,
        bool opaque = false
    ) : value(std::move(value)), size(std::move(size)), offset(offset), opaque(opaque) {}

    // The annotated object, which is added to the result if all restrictions are met.
    T value;

    // The size of the annotated object.
    std::optional<Size> size;

    // The position of the annotated object.
    Offset offset;

    // Whether the annotation of this layer should be opaque during an annotation
    // search of type `T`, preventing siblings visually behind it from being
    // searched.
    bool opaque;

    // Searches the subtree for annotations of type `S` at the location
    // `localPosition`, then adds the annotation [value] if applicable.
    // TODO 虚函数且模板函数
    // template<typename S>
    // bool findAnnotations(AnnotationResult<S>& result, Offset localPosition, bool onlyFirst) override;

    // Fills the diagnostic properties for debugging.
    // TODO depend on DiagnosticPropertiesBuilder
    void debugFillProperties() const override {
    }

    std::string toString() override {
        return "AnnotatedRegionLayer()";
    }

    ClassType identifyClass() override {return ClassType::annotatedRegionLayer;}
};
} // namespace keels
#endif // FLUTTER_LIB_RENDERING_LAYER_H_