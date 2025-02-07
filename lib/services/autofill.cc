#include "autofill.h"

namespace keels {

AutofillConfiguration AutofillConfiguration::create(const std::string& uniqueIdentifier) {
    return AutofillConfiguration(true, uniqueIdentifier); // 默认启用
}

bool AutofillConfiguration::isEnabled() const {
    return enabled_;
}

const std::string& AutofillConfiguration::getUniqueIdentifier() const {
    return uniqueIdentifier_;
}

AutofillConfiguration::AutofillConfiguration(bool enabled, const std::string& uniqueIdentifier)
    : enabled_(enabled), uniqueIdentifier_(uniqueIdentifier) {}
}