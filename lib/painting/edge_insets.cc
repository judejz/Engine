#include "edge_insets.h"

namespace keels {
EdgeInsetsGeometry* EdgeInsetsGeometry::lerp(const EdgeInsetsGeometry* a, const EdgeInsetsGeometry* b, double t) {
    if (a == b) {
        return a->clone();
    }
    if (a == nullptr) {
        return b->operator*(t);
    }
    if (b == nullptr) {
        return a->operator*(1.0 - t);
    }
    return new EdgeInsets(
        a->left() * (1.0 - t) + b->left() * t,
        a->top() * (1.0 - t) + b->top() * t,
        a->right() * (1.0 - t) + b->right() * t,
        a->bottom() * (1.0 - t) + b->bottom() * t
    );
}
} // namespace keels