#include "eager.h"

namespace keels {

void EagerGestureRecognizer::addAllowedPointer(const PointerDownEvent& event) {
    OneSequenceGestureRecognizer::addAllowedPointer(event);
    resolve(GestureDisposition::accepted);
    stopTrackingPointer(event.getPointer());
}

std::string EagerGestureRecognizer::debugDescription() const {
    static const std::string desc = "eager";
    return desc;
}

}   // namespace keels