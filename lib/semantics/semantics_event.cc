#include "semantics_event.h"
#include <iostream>

namespace keels {
SemanticsEvent::SemanticsEvent(const std::string& type) : type_(type) {}

const std::string& SemanticsEvent::getType() const {
    return type_;
}

LongPressSemanticsEvent::LongPressSemanticsEvent() : SemanticsEvent("longPress") {}

TapSemanticEvent::TapSemanticEvent() : SemanticsEvent("tap") {}

FocusSemanticEvent::FocusSemanticEvent() : SemanticsEvent("focus") {}
}