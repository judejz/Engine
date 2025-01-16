#ifndef HIT_TEST_H
#define HIT_TEST_H

#include <memory>
#include <vector>
#include <cassert>
#include "matrix4.h"
#include "offset.h"
#include "pointer_event.h"

namespace flutter {

class HitTestEntry;
class HitTestTarget {
public:
    virtual ~HitTestTarget() = default;
    virtual void handleEvent(const PointerEvent& event, const HitTestEntry& entry) = 0;
};

class DummyHitTestTarget : public HitTestTarget {
public:
    void handleEvent(const PointerEvent& event, const HitTestEntry& entry) override;
};

class HitTestEntry {
public:
    HitTestEntry(std::shared_ptr<HitTestTarget> target, const Matrix4& transform = Matrix4::identity());
    std::shared_ptr<HitTestTarget> target() const;
    Matrix4 transform() const;
    friend class HitTestResult;
private:
    std::shared_ptr<HitTestTarget> target_;
    Matrix4 transform_;
};

class TransformPart {
public:
    virtual ~TransformPart() = default;
    virtual Matrix4 multiply(const Matrix4& rhs) const = 0;
    virtual std::unique_ptr<TransformPart> clone() const = 0; // 声明 clone 方法
};

class MatrixTransformPart : public TransformPart {
public:
    MatrixTransformPart(const Matrix4& matrix);
    Matrix4 multiply(const Matrix4& rhs) const override;
    std::unique_ptr<TransformPart> clone() const override {
        return std::make_unique<MatrixTransformPart>(*this);
    }
private:
    Matrix4 matrix_;
};

class OffsetTransformPart : public TransformPart {
public:
    OffsetTransformPart(const Offset& offset);
    Matrix4 multiply(const Matrix4& rhs) const override;
    std::unique_ptr<TransformPart> clone() const override {
        return std::make_unique<OffsetTransformPart>(*this);
    }
private:
    Offset offset_;
};

class HitTestResult {
public:
    HitTestResult();
    HitTestResult(const HitTestResult& other); // Declare copy constructor
    void add(const HitTestEntry& entry);
    const std::vector<HitTestEntry>& path() const;
    void pushTransform(const Matrix4& transform);
    void pushOffset(const Offset& offset);
    void popTransform();
    Matrix4 lastTransform();
private:
    void globalizeTransforms();
    std::vector<HitTestEntry> path_;
    std::vector<Matrix4> transforms_;
    std::vector<std::unique_ptr<TransformPart>> localTransforms_;
};

class HitTestable {
public:
    virtual ~HitTestable() = default;
    virtual void hitTest(HitTestResult& result, const Offset& position) = 0;
    virtual void hitTestInView(HitTestResult& result, const Offset& position, int viewId) = 0;
};

class HitTestDispatcher {
public:
    virtual ~HitTestDispatcher() = default;
    virtual void dispatchEvent(const PointerEvent& event, const HitTestResult& result) = 0;
};

} // namespace flutter
#endif