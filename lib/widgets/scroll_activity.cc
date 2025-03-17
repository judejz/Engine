#include "flutter/lib/widgets/scroll_activity.h"

namespace keels {
void ScrollActivity::updateDelegate(ScrollActivityDelegate* value) {
    assert(_delegate != value);
    _delegate = value;
}

std::string ScrollActivity::toString() const {
    return describeIdentity(shared_from_this());
}
} // namespace keels