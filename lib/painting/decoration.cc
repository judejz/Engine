#include "decoration.h"

namespace keels {

std::string Decoration::toStringShort() const {
    return "Decoration";
}

bool Decoration::debugAssertIsValid() const {
    return true;
}

std::shared_ptr<EdgeInsetsGeometry> Decoration::padding() const {
    return std::make_shared<EdgeInsets>(0.0);
}

bool Decoration::isComplex() const {
    return false;
}

std::shared_ptr<Decoration> Decoration::lerp(const std::shared_ptr<Decoration>& a, const std::shared_ptr<Decoration>& b, double t) {
    if (a.get() == b.get()) {
        return a;
    }
    if (!a) {
        if (!b) return nullptr;
        auto result = b->lerpFrom(nullptr, t);
        return result ? result : b;
    }
    if (!b) {
        auto result = a->lerpTo(nullptr, t);
        return result ? result : a;
    }
    if (t == 0.0) {
        return a;
    }
    if (t == 1.0) {
        return b;
    }
    auto bFromA = b->lerpFrom(a, t);
    if (bFromA) return bFromA;
    auto aToB = a->lerpTo(b, t);
    if (aToB) return aToB;
    if (t < 0.5) {
        auto aToNull = a->lerpTo(nullptr, t * 2.0);
        return aToNull ? aToNull : a;
    } else {
        auto bFromNull = b->lerpFrom(nullptr, (t - 0.5) * 2.0);
        return bFromNull ? bFromNull : b;
    }
}

bool Decoration::hitTest(const Size& size, const Offset& position, const std::optional<TextDirection>& textDirection) const {
    return true;
}

fml::RefPtr<Path> Decoration::getClipPath(const Rect& rect, TextDirection textDirection) const {
    
    std::cerr << "This Decoration subclass does not expect to be used for clipping." << std::endl;
    return nullptr;
}

std::shared_ptr<Decoration> Decoration::lerpFrom(const std::shared_ptr<Decoration>& a, double t) const {
    return nullptr;
}

std::shared_ptr<Decoration> Decoration::lerpTo(const std::shared_ptr<Decoration>& b, double t) const {
    return nullptr;
}

BoxPainter::BoxPainter(std::function<void()> onChanged) : onChanged_(std::move(onChanged)) {}

void BoxPainter::dispose() {
    // Base implementation does nothing; subclasses can override
}

} // namespace keels
