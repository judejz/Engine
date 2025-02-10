#ifndef LAYER_H
#define LAYER_H

#include <iostream>
#include <vector>
#include <memory>
#include <map>
#include <string>
#include <cassert>
#include <functional>
#include <concepts>
#include <typeindex>
#include "external.h"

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
    opacityLayer
};

// enum class Clip {
//     hardEdge,
//     antiAlias,
//     antiAliasWithSaveLayer,
//     none
// };

// class Picture {
// public:
//     Picture(const std::string& description) : _description(description) {
//         std::cout << "Picture created: " << _description << std::endl;
//     }

//     ~Picture() {
//         std::cout << "Picture disposed: " << _description << std::endl;
//     }

//     void dispose() {
//         std::cout << "Picture dispose(): " << _description << std::endl;
//     }

//     std::string getDescription() const {
//         return _description;
//     }

// private:
//     std::string _description;
// };

// class EngineLayer {
// public:
//     void dispose() {
//         std::cout << "Disposing EngineLayer" << std::endl;
//     }
// };

// class Scene {

// };

// class SceneBuilder {
// public:
//     void addRetained(std::shared_ptr<EngineLayer> layer) {
//         std::cout << "Adding retained EngineLayer" << std::endl;
//     }

//     void addLayer(std::shared_ptr<EngineLayer> layer) {
//         std::cout << "Adding EngineLayer to scene" << std::endl;
//     }

//     Scene build() {
//         Scene scene;
//         return scene;
//     }

//     void addPicture(
//         Offset offset, std::shared_ptr<Picture> picture, bool isComplexHint = false, bool willChangeHine = false) {}
// };

// class Path{
// public:
//     Rect getBounds() { 
//         Rect rect(0, 0, 0, 0);
//         return rect;
//     }
//     bool operator==(const Path& other) const {
//         return false;
//     }
// };
// class ColorFilter {
// public:
//     bool operator==(const ColorFilter& other) const {
//         return false;
//     }
// };
// class Image {

// };

// AnnotationEntry template class
template <typename T>
class AnnotationEntry {
public:
    // Constructor to initialize the annotation and its position
    AnnotationEntry(const T& annotation, const Offset& localPosition);

    // Method to return a string representation of the object
    std::string toString() const;

    T annotation_;         // The annotation object
    Offset localPosition_; // The target location in local coordinate space
};

// AnnotationResult template class
template <typename T>
class AnnotationResult {
public:
    // Add a new annotation entry
    void add(const AnnotationEntry<T>& entry);

    // Get the list of annotations entries (read-only)
    const std::vector<AnnotationEntry<T>> getEntries() const;

    // Get the list of annotations (without additional information)
    std::vector<T> getAnnotations() const;

private:
    std::vector<AnnotationEntry<T>> entries_; // Store a list of AnnotationEntry
};

// const std::string flutterRenderingLibrary_ = "package:flutter/rendering.dart";

class Layer;
class ContainerLayer;

template <typename T>
class LayerHandle {
public:
    LayerHandle() = default;
    LayerHandle(std::shared_ptr<T> layer) : layer_(layer) {
        if (layer_) {
            layer_->refCount_ += 1;
        }
    }

    std::shared_ptr<T>  getLayer() const {
        return layer_;
    }

    void setLayer(std::shared_ptr<T>  layer) {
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
    std::shared_ptr<T>  layer_;
};

// Type alias for VoidCallback (a function that returns nothing)
using VoidCallback = std::function<void()>;
using CompositionCallback = std::function<void(std::shared_ptr<Layer>)>;

class Layer : public std::enable_shared_from_this<Layer> {
public:
    Layer() {
        // TODO kFlutterMemoryAllocationsEnabled
    }

    virtual ~Layer() {}
    bool getSubtreeHasCompositionCallbacks() const;
    virtual bool supportsRasterization();
    virtual std::optional<Rect> describeClipBounds();
    VoidCallback addCompositionCallback(CompositionCallback callback);
    bool getDebugDisposed();
    void unref();
    int64_t getDebugHandleCount();
    virtual void dispose();
    void markNeedsAddToScene();
    virtual bool getAlwaysNeedsAddToScene() const;
    std::shared_ptr<EngineLayer> getEngineLayer() const;
    void setEngineLayer(std::shared_ptr<EngineLayer> layer);
    virtual void updateSubtreeNeedsAddToScene();
    std::shared_ptr<ContainerLayer> getParent();
    void debugMarkClean();
    std::optional<bool> getDebugSubtreeNeedsAddToScene() const;
    std::optional<void*> getOwner() const;
    bool getAttached() const;
    virtual void attach(void* owner);
    virtual void detach();
    int64_t getDepth() const;
    virtual void redepthChildren();
    std::shared_ptr<Layer> getNextSibling() const;
    std::shared_ptr<Layer> getPreviousSibling() const;
    void remove();

    // TODO 虚函数且模板函数
    // template<typename S>
    // virtual bool findAnnotations(AnnotationResult<S>& result, Offset localPosition, bool onlyFirst);

    // template<typename S>
    // std::optional<S> find(Offset localPosition);

    // template<typename S>
    // AnnotationResult<S> findAllAnnotations(Offset localPosition);
    virtual void addToScene(SceneBuilder& builder);
    void addToSceneWithRetainedRendering(SceneBuilder builder);
    virtual std::string toStringShort();
    virtual void debugFillProperties() const;
    virtual std::string toString();
    virtual ClassType identifyClass() {return ClassType::layer;}
    virtual void fireCompositionCallbacks(bool includeChildren);

protected:
    void updateSubtreeCompositionObserverCount(int64_t delta);

    std::map<int64_t, VoidCallback> callbacks_;
    static int64_t nextCallbackId_;
    bool debugMutationsLocked_ = false;
    bool debugDisposed_ = false;
    std::shared_ptr<EngineLayer> engineLayer_ = nullptr;
    std::optional<void*> owner_ = nullptr;

public:
    int64_t refCount_ = 0;
    int64_t compositionCallbackCount_ = 0;
    LayerHandle<Layer> parentHandle_;
    std::shared_ptr<ContainerLayer> parent_ = nullptr;
    bool needsAddToScene_ = true;
    std::optional<void*> debugCreator;
    std::shared_ptr<Layer> nextSibling_;
    std::shared_ptr<Layer> previousSibling_;
    int64_t depth_ = 0;
};

// PictureLayer class (inherits from Layer)
class PictureLayer : public Layer {
public:
    // Constructor that accepts the bounds for the canvas
    PictureLayer(const Rect& canvasBounds);

    // Setter and getter for the picture object
    std::optional<std::shared_ptr<Picture>> getPicture() const;

    void setPicture(std::optional<std::shared_ptr<Picture>> picture);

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
    Rect canvasBounds_;
    bool isComplexHint_ = false;
    bool willChangeHint_ = false;
    std::optional<std::shared_ptr<Picture>> picture_;
};

class ContainerLayer : public Layer {
public:
    ContainerLayer() {}
    std::shared_ptr<Layer> getFirstChild() const;
    std::shared_ptr<Layer> getLastChild() const;
    bool hasChildren() const;
    bool supportsRasterization() override;
    Scene buildScene(SceneBuilder& builder);
    void dispose() override;
    void updateSubtreeNeedsAddToScene() override;
    void attach(void* owner) override;
    void detach() override;
    void append(std::shared_ptr<Layer> child);
    void redepthChildren() override;
    void removeChild(std::shared_ptr<Layer> child);
    void dropChild(std::shared_ptr<Layer> child);
    void removeAllChildren();
    void addToScene(SceneBuilder& builder) override;
    void addChildrenToScene(SceneBuilder& builder);
    virtual void applyTransform(std::optional<std::shared_ptr<Layer>> child, Matrix4 transform);
    std::vector<std::shared_ptr<Layer>> depthFirstIterateChildren();
    // TODO
    // List<DiagnosticsNode> debugDescribeChildren();
    std::string toString() override;
    ClassType identifyClass() override {return ClassType::containerLayer;}

protected:
    // TODO 虚函数且模板函数
    // template<typename S>
    // bool findAnnotations(AnnotationResult<S>& result, Offset localPosition, bool onlyFirst) override;
    void redepthChild(std::shared_ptr<Layer> child);
    
public:
    std::shared_ptr<Layer> firstChild_;
    std::shared_ptr<Layer> lastChild_;
private:
    void fireCompositionCallbacks(bool includeChildren) override;
    bool debugUltimatePreviousSiblingOf(std::shared_ptr<Layer> child, std::optional<std::shared_ptr<Layer>> equals);
    bool debugUltimateNextSiblingOf(std::shared_ptr<Layer> child, std::optional<std::shared_ptr<Layer>> equals);
    void adoptChild(std::shared_ptr<Layer> child);

};

class OffsetLayer : public ContainerLayer {
public:
    OffsetLayer(Offset offset = Offset::zero);
    Offset getOffset() const;
    void setOffset(Offset value);
    void applyTransform(std::optional<std::shared_ptr<Layer>> child, Matrix4 transform) override;
    void addToScene(SceneBuilder& builder) override;
    void debugFillProperties() const override;
    std::shared_ptr<Scene> createSceneForImage(Rect bounds, double pixelRatio = 1.0);
    // TODO Image toImageSync(Rect bounds, double pixelRatio = 1.0);  Scene.toImageSync
    // TODO Future<ui.Image> toImage(Rect bounds, { double pixelRatio = 1.0 }) async Scene.toImage
    std::string toString() override;
    ClassType identifyClass() override {return ClassType::offsetLayer;}

protected:
    // TODO 虚函数且模板函数
    // template<typename S>
    // bool findAnnotations(AnnotationResult<S>& result, Offset localPosition, bool onlyFirst) override;

private:
   Offset offset_;
};

class ClipRectLayer : public ContainerLayer {
public:
    ClipRectLayer(std::optional<Rect> clipRect, Clip clipBehavior = Clip::hardEdge);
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
    std::optional<Rect> clipRect_;
    Clip clipBehavior_;
};


class ClipRRectLayer : public ContainerLayer {
public:
    ClipRRectLayer(std::optional<RRect> clipRRect, Clip clipBehavior = Clip::antiAlias);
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
    std::optional<RRect> clipRRect_;
    Clip clipBehavior_;
};

class ClipPathLayer : public ContainerLayer {
public:
    ClipPathLayer() = default;
    ClipPathLayer(std::optional<Path> clipPath, Clip clipBehavior = Clip::antiAlias);
    std::optional<Path> getClipPath() const;
    void setClipPath(std::optional<Path> value);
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
    std::optional<Path> clipPath_;
    Clip clipBehavior_;
};

class ColorFilterLayer : public ContainerLayer {
public:
    ColorFilterLayer(std::optional<ColorFilter> colorFilter);
    std::optional<ColorFilter> getColorFilter() const;
    void setColorFilter(std::optional<ColorFilter> value);
    void addToScene(SceneBuilder& builder) override;
    void debugFillProperties() const override;
    std::string toString() override;
    ClassType identifyClass() override {return ClassType::colorFilterLayer;}

private:
    std::optional<ColorFilter> colorFilter_;
};

class TransformLayer : public OffsetLayer {
public:
    TransformLayer(std::optional<Matrix4> transform, Offset offset);
    std::optional<Matrix4> getTransform() const;
    void setTransform(std::optional<Matrix4> value);
    void addToScene(SceneBuilder& builder) override;
    void applyTransform(std::optional<std::shared_ptr<Layer>> child, Matrix4 transform) override;
    void debugFillProperties() const override;
    std::string toString() override;
    ClassType identifyClass() override {return ClassType::transformLayer;}

protected:
    // // TODO 虚函数且模板函数
    // template<typename S>
    // bool findAnnotations(AnnotationResult<S>& result, Offset localPosition, bool onlyFirst) override;

private:
    std::optional<Offset> transformOffset(Offset localPosition);
    std::optional<Matrix4> transform_;
    std::optional<Matrix4> lastEffectiveTransform_;
    std::optional<Matrix4> invertedTransform_;
    bool inverseDirty_ = true;

};

class OpacityLayer : public OffsetLayer {
public:
    OpacityLayer() = default;
    OpacityLayer(std::optional<int64_t> alpha, Offset offset = Offset::zero);
    std::optional<int64_t> getAlpha() const;
    void setAlpha(std::optional<int64_t> value);
    void addToScene(SceneBuilder& builder) override;
    void debugFillProperties() const override;
    std::string toString() override;
    ClassType identifyClass() override {return ClassType::opacityLayer;}

private:
    std::optional<int64_t> alpha_;
};
} // namespace keels
#endif // LAYER_H