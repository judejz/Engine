#include "hit_test.h"

namespace keels {

// Implementation of DummyHitTestTarget
void _DummyHitTestTarget::handleEvent(std::shared_ptr<PointerEvent> event, const HitTestEntry<HitTestTarget>& entry) {
    // Do nothing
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
    result.leftTranslate(offset_.dx(), offset_.dy(), 0.0);
    return result;
}

// Implementation of HitTestResult
HitTestResult::HitTestResult() {
    transforms_->push_back(Matrix4::identity());
}

void HitTestResult::add(HitTestEntry<HitTestTarget>& entry) {
    entry.setTransform(lastTransform());
    path_->push_back(entry);
}

const std::vector<HitTestEntry<HitTestTarget>>& HitTestResult::path() const {
    return *path_;
}

void HitTestResult::pushTransform(const Matrix4& transform) {
    auto newTransform = std::make_unique<MatrixTransformPart>(transform);
    localTransforms_->emplace_back(std::move(newTransform));
}

void HitTestResult::pushOffset(const Offset& offset) {
    auto newOffset = std::make_unique<OffsetTransformPart>(offset);
    localTransforms_->emplace_back(std::move(newOffset));
}

void HitTestResult::popTransform() {
    if (!localTransforms_->empty()) {
        localTransforms_->pop_back();
    } else if (!transforms_->empty()) {
        transforms_->pop_back();
    } else {
        std::cerr << "Warning: HitTestResult::popTransform() called on empty stack" << std::endl;
    }
}

Matrix4 HitTestResult::lastTransform() {
    globalizeTransforms();
    assert(localTransforms_->empty());
    return transforms_->back();
}

void HitTestResult::globalizeTransforms() {
    if (localTransforms_->empty()) {
        return;
    }
    Matrix4 last = transforms_->back();
    for (const auto& part : *localTransforms_) {
        last = part->multiply(last);
        transforms_->push_back(last);
    }
    localTransforms_->clear();
}

} // namespace keels