#include <memory>
#include <map>
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <sstream>
#include "viewport_offset.h"
#include "flutter/lib/foundation/diagnostics.h"

namespace keels {
std::future<void> ViewportOffset::moveTo(
    double to,
    std::optional<Duration> duration,
    std::optional<Curve> curve,
    std::optional<bool> clamp) {
    if (!duration.has_value() || duration.value() == Duration::Zero()) {
        jumpTo(to);
        return std::future<void>{};
    } else {
        return animateTo(to, duration.value(), curve.value_or(Curves::ease));
    }
}

ScrollDirection flipScrollDirection(ScrollDirection direction) {
    switch (direction) {
        case ScrollDirection::IDLE:
            return ScrollDirection::IDLE;
        case ScrollDirection::FORWARD:
            return ScrollDirection::REVERSE;
        case ScrollDirection::REVERSE:
            return ScrollDirection::FORWARD;
    }
}

std::string ViewportOffset::toStringAsFixed(double number, int fractionDigits) const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(fractionDigits) << number;
    return oss.str();
}

void ViewportOffset::debugFillDescription(std::vector<std::string>& description) const {
    if (getHasPixels()) {
        std::string str = "offset: " + toStringAsFixed(getPixels(), 1);
        description.push_back(str);
    }
}

std::string ViewportOffset::toString() const {
    std::vector<std::string> description;
    debugFillDescription(description);
    // [TODO] '{describeIdentity(this)}(${description.join(", ")})'
    // std::string result = describeIdentity<std::make_shared<ViewportOffset>>(shared_from_this()) + "(";
    std::string result = "(";
    for (size_t i = 0; i < description.size(); ++i) {
        result += description[i];
        if (i < description.size() - 1) {
            result += ", ";
        }
    }
    result += ")";
    return result;
}

} // namespace keels