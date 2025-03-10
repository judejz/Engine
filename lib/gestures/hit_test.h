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

template<typename T>
class HitTestEntry;
class HitTestTarget {
public:
    virtual ~HitTestTarget() = default;
    virtual void handleEvent(std::shared_ptr<PointerEvent> event, const HitTestEntry<HitTestTarget>& entry) = 0;
};

class _DummyHitTestTarget : public HitTestTarget {
public:
    void handleEvent(std::shared_ptr<PointerEvent> event, const HitTestEntry<HitTestTarget>& entry) override;
};

template<typename T = HitTestTarget>
class HitTestEntry {
public:
    static_assert(std::is_base_of<HitTestTarget, T>::value, "T must be a subclass of HitTestTarget");
    HitTestEntry(std::shared_ptr<T> target) : target_(std::move(target)) {}
    std::shared_ptr<T> target() const {
        return target_;
    };

    Matrix4 transform() const {
        return *transform_;
    };

    void setTransform(Matrix4 transform) {
        transform_ = std::make_shared<Matrix4>(transform);
    };

    bool operator==(const HitTestEntry& other) const {
        return (target_ == other.target_) && (transform_ == other.transform_);
    };
    friend class HitTestResult;
private:
    std::shared_ptr<T> target_;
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
    void add(HitTestEntry<HitTestTarget>& entry);
    const std::vector<HitTestEntry<HitTestTarget>>& path() const;
    void pushTransform(const Matrix4& transform);
    void pushOffset(const Offset& offset);
    void popTransform();
    Matrix4 lastTransform();
private:
    void globalizeTransforms();
    std::shared_ptr<std::vector<HitTestEntry<HitTestTarget>>> path_ = std::make_shared<std::vector<HitTestEntry<HitTestTarget>>>();
    std::shared_ptr<std::vector<Matrix4>> transforms_ = std::make_shared<std::vector<Matrix4>>();
    std::shared_ptr<std::vector<std::unique_ptr<TransformPart>>> localTransforms_ = std::make_shared<std::vector<std::unique_ptr<TransformPart>>>();
};

class HitTestable {
public:
    virtual ~HitTestable() = default;
    virtual void hitTest(HitTestResult& result, const Offset& position) = 0;
    virtual void hitTestInView(HitTestResult& result, const Offset& position, int64_t viewId) {}
};

class HitTestDispatcher {
public:
    virtual ~HitTestDispatcher() = default;
    virtual void dispatchEvent(std::shared_ptr<PointerEvent> event, std::shared_ptr<HitTestResult> result) = 0;
};

} // namespace keels
#endif