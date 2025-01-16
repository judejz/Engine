#include "decoration.h"
namespace keels {
Decoration* Decoration::lerp(Decoration* a, Decoration* b, double t) {
    if (a == b) {
        return a;
    }
    if (a == nullptr) {
        return b->lerpFrom(nullptr, t) ? b->lerpFrom(nullptr, t) : b;
    }
    if (b == nullptr) {
        return a->lerpTo(nullptr, t) ? a->lerpTo(nullptr, t) : a;
    }
    if (t == 0.0) {
        return a;
    }
    if (t == 1.0) {
        return b;
    }
    return b->lerpFrom(a, t) ? b->lerpFrom(a, t) : (a->lerpTo(b, t) ? a->lerpTo(b, t) : (t < 0.5 ? (a->lerpTo(nullptr, t * 2.0) ? a->lerpTo(nullptr, t * 2.0) : a) : (b->lerpFrom(nullptr, (t - 0.5) * 2.0) ? b->lerpFrom(nullptr, (t - 0.5) * 2.0) : b)));
}
} // namespace keels