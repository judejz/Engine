#include "hit_test.h"

namespace flutter {

// Implementation of DummyHitTestTarget
void DummyHitTestTarget::handleEvent(const PointerEvent& event, const HitTestEntry& entry) {
    // Do nothing
}

// Implementation of HitTestEntry
HitTestEntry::HitTestEntry(std::shared_ptr<HitTestTarget> target, const Matrix4& transform)
    : target_(std::move(target)), transform_(transform) {}

std::shared_ptr<HitTestTarget> HitTestEntry::target() const {
    return target_;
}

Matrix4 HitTestEntry::transform() const {
    return transform_;
}

// Implementation of MatrixTransformPart
MatrixTransformPart::MatrixTransformPart(const Matrix4& matrix) : matrix_(matrix) {}

Matrix4 MatrixTransformPart::multiply(const Matrix4& rhs) const {
    return matrix_.multiply(rhs);
}

// Implementation of OffsetTransformPart
OffsetTransformPart::OffsetTransformPart(const Offset& offset) : offset_(offset) {}

Matrix4 OffsetTransformPart::multiply(const Matrix4& rhs) const {
    Matrix4 result = rhs;
    result.leftTranslate(offset_.GetX(), offset_.GetY(), 0.0);
    return result;
}

// Implementation of HitTestResult
HitTestResult::HitTestResult() : transforms_{Matrix4::identity()} {}

HitTestResult::HitTestResult(const HitTestResult& other)
    : path_(other.path_), transforms_(other.transforms_) {
    // Deep copy localTransforms_
    for (const auto& part : other.localTransforms_) {
        if (part) {
            localTransforms_.push_back(part->clone());
        } else {
            localTransforms_.push_back(nullptr);
        }
    }
}

void HitTestResult::add(const HitTestEntry& entry) {
    HitTestEntry newEntry(entry.target(), lastTransform());
    path_.push_back(newEntry);
}

const std::vector<HitTestEntry>& HitTestResult::path() const {
    return path_;
}

void HitTestResult::pushTransform(const Matrix4& transform) {
    localTransforms_.emplace_back(new MatrixTransformPart(transform));
}

void HitTestResult::pushOffset(const Offset& offset) {
    localTransforms_.emplace_back(new OffsetTransformPart(offset));
}

void HitTestResult::popTransform() {
    if (!localTransforms_.empty()) {
        localTransforms_.pop_back();
    } else {
        transforms_.pop_back();
    }
    assert(!transforms_.empty());
}

Matrix4 HitTestResult::lastTransform() {
    globalizeTransforms();
    assert(localTransforms_.empty());
    return transforms_.back();
}

void HitTestResult::globalizeTransforms() {
    if (localTransforms_.empty()) {
        return;
    }
    Matrix4 last = transforms_.back();
    for (const auto& part : localTransforms_) {
        last = part->multiply(last);
        transforms_.push_back(last);
    }
    localTransforms_.clear();
}

} // namespace flutter