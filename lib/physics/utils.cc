#include "flutter/lib/physics/utils.h"

namespace keels {
bool nearEqual(std::optional<double> a, std::optional<double> b, double epsilon) {
    assert(epsilon >= 0.0);
    if (!a.has_value() || !b.has_value()) {
        return a == b;
    }
    return ((a.value() > (b.value() - epsilon)) && (a.value() < (b.value() + epsilon))) || a.value() == b.value();
}

bool nearZero(double a, double epsilon) {
    return nearEqual(a, 0.0, epsilon);
}
} // namespace keels