#include "text_scaler.h"
#include <algorithm>
#include <limits>
#include <sstream>

namespace keels {
    
const TextScaler& TextScaler::noScaling = *new LinearTextScaler(1.0);

std::shared_ptr<TextScaler> TextScaler::linear(double textScaleFactor) {
    return std::make_shared<LinearTextScaler>(textScaleFactor);
}

const TextScaler* TextScaler::noScaling() {
    static LinearTextScaler noScalingInstance(1.0);
    return &noScalingInstance;
}

namespace {

LinearTextScaler::LinearTextScaler(double textScaleFactor)
    : textScaleFactor(textScaleFactor) {
    assert(textScaleFactor >= 0);
}

double LinearTextScaler::scale(double fontSize) const {
    assert(fontSize >= 0);
    assert(std::isfinite(fontSize));
    return fontSize * textScaleFactor;
}

double LinearTextScaler::getTextScaleFactor() const {
    return textScaleFactor;
}

std::shared_ptr<TextScaler> LinearTextScaler::clamp(double minScaleFactor, double maxScaleFactor) const {
    assert(maxScaleFactor >= minScaleFactor);
    assert(!std::isnan(maxScaleFactor));
    assert(std::isfinite(minScaleFactor));
    assert(minScaleFactor >= 0);

    double newScaleFactor = std::clamp(textScaleFactor, minScaleFactor, maxScaleFactor);
    return newScaleFactor == textScaleFactor ? std::make_shared<LinearTextScaler>(*this) : std::make_shared<LinearTextScaler>(newScaleFactor);
}

bool LinearTextScaler::operator==(const TextScaler& other) const {
    if (this == &other) {
        return true;
    }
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
    return std::clamp(scaler->getTextScaleFactor(), minScale, maxScale);
}

std::shared_ptr<TextScaler> ClampedTextScaler::clamp(double minScaleFactor, double maxScaleFactor) const {
    return minScaleFactor == maxScaleFactor
        ? std::shared_ptr<TextScaler>(std::make_shared<LinearTextScaler>(minScaleFactor))
        : std::shared_ptr<TextScaler>(std::make_shared<ClampedTextScaler>(scaler->clamp(minScaleFactor, maxScaleFactor), minScale, maxScale));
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

} // anonymous namespace

} // namespace keels