// simultaneous.cpp
#include "simultaneous.h"

namespace flutter {

SimultaneousGestureRecognizer::SimultaneousGestureRecognizer(
    GestureArenaManager* arena_manager)
    : GestureRecognizer(arena_manager) {
}

void SimultaneousGestureRecognizer::addRecognizer(
    std::shared_ptr<GestureRecognizer> recognizer) {
  recognizers_.push_back(recognizer);
}

void SimultaneousGestureRecognizer::handlePointerEvent(const PointerData& event) {
  for (auto& recognizer : recognizers_) {
    recognizer->handlePointerEvent(event);
  }
}

void SimultaneousGestureRecognizer::accept() {
  for (auto& recognizer : recognizers_) {
    recognizer->accept();
  }
  GestureRecognizer::accept();
}

void SimultaneousGestureRecognizer::reject() {
  for (auto& recognizer : recognizers_) {
    recognizer->reject();
  }
  GestureRecognizer::reject();
}

} // namespace flutter