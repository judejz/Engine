#ifndef RENDERING_OBJECT_H
#define RENDERING_OBJECT_H
#include <functional>
#include <optional>
#include "external.h"
// MOCK
namespace keels {
class RenderObject {
    void markNeedsPaint() {
        // TODO
    }
    void visitChildren(std::function<void(RenderObject)> visitor) {
        // TODO
    }
    std::optional<int> child;
};

class PipelineManifold {
public:
    virtual ~PipelineManifold() = default;
    virtual void requestVisualUpdate() = 0;
    virtual bool getSemanticsEnabled() const = 0;
};

class PipelineOwner {
public:
    PipelineOwner() {}
    PipelineOwner(std::function<void()> onSemanticsUpdate) : onSemanticsUpdate_(onSemanticsUpdate) {}

    void setRootNode(RenderObject* node) {
        _rootNode = node;
    }
    void onSemanticsUpdate() {
        if (onSemanticsUpdate_) {
            onSemanticsUpdate_();
        }
    }
    void flushLayout() {
        // TODO
    }
    void flushCompositingBits() {
        // TODO
    }
    void flushPaint() {
        // TODO
    }
    void flushSemantics() {
        // TODO
    }
    void attach(PipelineManifold* manifold) {
        // TODO
        _manifold = manifold;
    }
private:
    std::function<void()> onSemanticsUpdate_;
    RenderObject* _rootNode;
    PipelineManifold* _manifold;
};
} // namespace keels
#endif // RENDERING_OBJECT_H