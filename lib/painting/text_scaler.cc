#include <algorithm>
#include <limits>
#include <sstream>

#include "flutter/lib/base/clamp.h"
#include "flutter/lib/painting/text_scaler.h"

namespace keels {

std::shared_ptr<TextScaler> TextScaler::clamp(double minScaleFactor, double maxScaleFactor ) {
    assert(maxScaleFactor >= minScaleFactor);
    assert(!std::isnan(maxScaleFactor));
    assert(std::isfinite(minScaleFactor));
    assert(minScaleFactor >= 0);

    return minScaleFactor == maxScaleFactor
        ? TextScaler::linear(minScaleFactor)
        : std::make_shared<ClampedTextScaler>(shared_from_this(), minScaleFactor, maxScaleFactor);
}

std::shared_ptr<TextScaler> TextScaler::linear(double textScaleFactor) {
    return std::make_shared<LinearTextScaler>(textScaleFactor);
}

const std::shared_ptr<TextScaler> TextScaler::noScaling() {
    static std::shared_ptr<TextScaler> ptr = nullptr;
    if (ptr==nullptr) {
        ptr = std::make_shared<LinearTextScaler>(1.0);
    }
    return ptr;
}

LinearTextScaler::LinearTextScaler(double textScaleFactor)
    :textScaleFactor(textScaleFactor) {
    assert(textScaleFactor >= 0);
}

double LinearTextScaler::scale(double fontSize) const {
    assert(fontSize >= 0);
    assert(std::isfinite(fontSize));
    return fontSize * textScaleFactor;
}

std::shared_ptr<TextScaler> LinearTextScaler::clamp(double minScaleFactor, double maxScaleFactor) {
    assert(maxScaleFactor >= minScaleFactor);
    assert(!std::isnan(maxScaleFactor));
    assert(std::isfinite(minScaleFactor));
    assert(minScaleFactor >= 0);

    double newScaleFactor = ::keels::clampDouble(textScaleFactor, minScaleFactor, maxScaleFactor);
    return newScaleFactor == textScaleFactor ? shared_from_this() : std::make_shared<LinearTextScaler>(newScaleFactor);
}

bool LinearTextScaler::operator==(const TextScaler& other) const {    
    return other.getType() == TextScalerType::Linear && other.getTextScaleFactor() == textScaleFactor;
}

std::string LinearTextScaler::toString() const {
    return textScaleFactor == 1.0 ? "no scaling" : "linear (" + std::to_string(textScaleFactor) + "x)";
}

ClampedTextScaler::ClampedTextScaler(std::shared_ptr<TextScaler> scaler, double minScale, double maxScale)
    : scaler(std::move(scaler)), minScale(minScale), maxScale(maxScale) {
    assert(maxScale > minScale);
}

double ClampedTextScaler::scale(double fontSize) const {
    assert(fontSize >= 0);
    assert(std::isfinite(fontSize));
    return minScale == maxScale
        ? minScale * fontSize
        : std::clamp(scaler->scale(fontSize), minScale * fontSize, maxScale * fontSize);
}

double ClampedTextScaler::getTextScaleFactor() const {
    return ::keels::clampDouble(scaler->getTextScaleFactor(), minScale, maxScale);
}

std::shared_ptr<TextScaler> ClampedTextScaler::clamp(double minScaleFactor, double maxScaleFactor) {
    return minScaleFactor == maxScaleFactor
        ? std::static_pointer_cast<TextScaler>(std::make_shared<LinearTextScaler>(minScaleFactor))
        : std::static_pointer_cast<TextScaler>(std::make_shared<ClampedTextScaler>(scaler, minScale, maxScale));
}

bool ClampedTextScaler::operator==(const TextScaler& other) const {
    if (this == &other) {
        return true;
    }
    if (other.getType() != TextScalerType::Clamped) {
        return false;
    }
    const auto& otherClamped = static_cast<const ClampedTextScaler&>(other);
   return minScale == otherClamped.getMinScale() &&
          maxScale == otherClamped.getMaxScale() &&
          scaler.get() == otherClamped.getScaler().get();
}

std::string ClampedTextScaler::toString() const {
    std::ostringstream oss;
    oss << "clamped (" << minScale << "x to " << maxScale << "x)";
    return oss.str();
}

} // namespace keels