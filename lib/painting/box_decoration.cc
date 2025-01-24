#include "box_decoration.h"
namespace keels {
BoxDecoration::BoxDecoration(const std::string& color, const std::string& image, const std::string& border,
                             const std::string& borderRadius, const std::vector<std::string>& boxShadow,
                             const std::string& gradient, const std::string& backgroundBlendMode,
                             const std::string& shape)
    : color_(color), image_(image), border_(border), borderRadius_(borderRadius),
      boxShadow_(boxShadow), gradient_(gradient), backgroundBlendMode_(backgroundBlendMode),
      shape_(shape) {}

std::string BoxDecoration::toStringShort() const {
    return "BoxDecoration";
}

bool BoxDecoration::debugAssertIsValid() const {
    return shape_ != "Circle" || borderRadius_.empty();
}

std::string BoxDecoration::getPadding() const {
    return border_.empty() ? "0" : border_;
}

bool BoxDecoration::isComplex() const {
    return !boxShadow_.empty();
}

Decoration* BoxDecoration::lerpFrom(Decoration* a, double t) {
    if (a == nullptr) {
        return this; // Simple implementation for demonstration
    }
    // Implement interpolation logic here
    return nullptr;
}

Decoration* BoxDecoration::lerpTo(Decoration* b, double t) {
    if (b == nullptr) {
        return this; // Simple implementation for demonstration
    }
    // Implement interpolation logic here
    return nullptr;
}

bool BoxDecoration::hitTest(const std::string& size, const std::string& position, const std::string& textDirection) const {
    // Implement hit test logic here
    return true;
}

BoxPainter* BoxDecoration::createBoxPainter(void (*onChanged)()) const {
    return new BoxDecorationPainter(this, onChanged);
}

std::string BoxDecoration::getClipPath(const std::string& rect, const std::string& textDirection) const {
    if (shape_ == "Circle") {
        return "CirclePath";
    } else if (!borderRadius_.empty()) {
        return "RoundedRectPath";
    } else {
        return "RectPath";
    }
}

BoxDecorationPainter::BoxDecorationPainter(const BoxDecoration* decoration, void (*onChanged)())
    : BoxPainter(onChanged), decoration_(decoration) {}

void BoxDecorationPainter::paint(const std::string& canvas, const std::string& offset, const std::string& configuration) const {
    // TODO Implement painting logic here
}
} // namespace keels