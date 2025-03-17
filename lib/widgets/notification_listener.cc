#include "flutter/lib/widgets/notification_listener.h"

#include <algorithm>

namespace keels {
std::string Notification::toString() const {
    std::vector<std::string> description;
    debugFillDescription(description);
    
    std::string result = getTypeName();
    result += "(";
    for (size_t i = 0; i < description.size(); ++i) {
        if (i != 0) result += ", ";
        result += description[i];
    }
    result += ")";
    return result;
}

// [TODO] support BuildContext
// void Notification::dispatch(BuildContext* target) {
//     if (target != nullptr) {
//         target->dispatchNotification(this);
//     }
// }
} // namespace keels