#include "memory_allocations.h"

namespace keels {
bool FlutterMemoryAllocations::HasListeners() const {
    if (!kFlutterMemoryAllocationsEnabled) {
        return false;
    }
    if (listenersContainNulls_) {
        // TODO 不在覆盖范围内，暂不改写，直接返回 false
        return false;
    }
    
    return listeners_.has_value() && !listeners_->empty();
}

void FlutterMemoryAllocations::DispatchObjectEvent(const ObjectEvent& event) {
    // TODO 该方法内部实现不在覆盖范围内，暂不改写
    return;
}

void FlutterMemoryAllocations::DispatchObjectCreated(const std::string& library, const std::string& className, const std::any& object) {
    if (!HasListeners()) {
        return;
    }
    DispatchObjectEvent(ObjectCreated(library, className, object));
    return;
}
} // namespace keels