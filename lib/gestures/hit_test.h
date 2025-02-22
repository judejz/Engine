#ifndef FLUTTER_LIB_GESTURES_HIT_TEST_H_
#define FLUTTER_LIB_GESTURES_HIT_TEST_H_

#include <memory>
#include <vector>
#include <cassert>
#include "flutter/lib/base/matrix4.h"
// #include "offset.h"
#include "flutter/lib/base/geometry.h"
#include "flutter/lib/gestures/events.h"

namespace keels {

class HitTestEntry;
class HitTestTarget {
public:
    virtual ~HitTestTarget() = default;
    virtual void handleEvent(std::shared_ptr<PointerEvent> event, const HitTestEntry& entry) = 0;
};

class _DummyHitTestTarget : public HitTestTarget {
public:
    void handleEvent(std::shared_ptr<PointerEvent> event, const HitTestEntry& entry) override;
};

class HitTestEntry {
public:
    HitTestEntry(std::shared_ptr<HitTestTarget> target);
    std::shared_ptr<HitTestTarget> target() const;
    Matrix4 transform() const;
    void setTransform(Matrix4 transform);
    bool operator==(const HitTestEntry& other) const;
    friend class HitTestResult;
private:
    std::shared_ptr<HitTestTarget> target_;
    std::shared_ptr<Matrix4> transform_;
};

class TransformPart {
public:
    virtual ~TransformPart() = default;
    virtual Matrix4 multiply(const Matrix4& rhs) const = 0;
    virtual std::unique_ptr<TransformPart> clone() const = 0;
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
    template<typename TestResult>
    static TestResult wrap(const HitTestResult& other) {
        TestResult newResult;
        newResult.path_ = other.path_;
        newResult.transforms_ = other.transforms_;
        newResult.localTransforms_ = other.localTransforms_;
        return newResult;
    }
    void add(HitTestEntry& entry);
    const std::vector<HitTestEntry>& path() const;
    void pushTransform(const Matrix4& transform);
    void pushOffset(const Offset& offset);
    void popTransform();
    Matrix4 lastTransform();
private:
    void globalizeTransforms();
    std::shared_ptr<std::vector<HitTestEntry>> path_ = std::make_shared<std::vector<HitTestEntry>>();
    std::shared_ptr<std::vector<Matrix4>> transforms_ = std::make_shared<std::vector<Matrix4>>();
    std::shared_ptr<std::vector<std::unique_ptr<TransformPart>>> localTransforms_ = std::make_shared<std::vector<std::unique_ptr<TransformPart>>>();
};

class HitTestable {
public:
    virtual ~HitTestable() = default;
    virtual void hitTest(HitTestResult& result, const Offset& position) = 0;
    virtual void hitTestInView(HitTestResult& result, const Offset& position, int64_t viewId) = 0;
};

class HitTestDispatcher {
public:
    virtual ~HitTestDispatcher() = default;
    virtual void dispatchEvent(std::shared_ptr<PointerEvent> event, std::shared_ptr<HitTestResult> result) = 0;
};

} // namespace keels
#endif