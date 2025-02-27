#include "text_scaler.h"
namespace keels {
    
std::shared_ptr<TextScaler> TextScaler::noScaling = std::make_shared<LinearTextScaler>(1.0);

bool TextScaler::isNoScaling() const {
    return this == &noScaling;
}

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

TextScaler* LinearTextScaler::clamp(double minScaleFactor, double maxScaleFactor) const {
    assert(maxScaleFactor >= minScaleFactor);
    assert(!std::isnan(maxScaleFactor));
    assert(std::isfinite(minScaleFactor));
    assert(minScaleFactor >= 0);

    double newScaleFactor = std::clamp(textScaleFactor, minScaleFactor, maxScaleFactor);
    return newScaleFactor == textScaleFactor ? clone() : new LinearTextScaler(newScaleFactor);
}

bool LinearTextScaler::operator==(const TextScaler& other) const {
    if (this == &other) {
        return true;
    }
    if (other.isLinear()) {
        const LinearTextScaler& otherScaler = static_cast<const LinearTextScaler&>(other);
        return otherScaler.textScaleFactor == textScaleFactor;
    }
    return false;
}

int LinearTextScaler::getHashCode() const {
    return static_cast<int>(textScaleFactor);
}

std::string LinearTextScaler::toString() const {
    return textScaleFactor == 1.0 ? "no scaling" : "linear (" + std::to_string(textScaleFactor) + "x)";
}

std::shared_ptr<TextScaler> LinearTextScaler::linear(double textScaleFactor) {
    return std::make_unique<LinearTextScaler>(textScaleFactor);
}

ClampedTextScaler::ClampedTextScaler(const TextScaler& scaler, double minScale, double maxScale)
    : scaler(scaler), minScale(minScale), maxScale(maxScale) {
    assert(maxScale > minScale);
}

double ClampedTextScaler::scale(double fontSize) const {
    assert(fontSize >= 0);
    assert(std::isfinite(fontSize));
    return minScale == maxScale
        ? minScale * fontSize
        : std::clamp(scaler.scale(fontSize), minScale * fontSize, maxScale * fontSize);
}

double ClampedTextScaler::getTextScaleFactor() const {
    return std::clamp(scaler.getTextScaleFactor(), minScale, maxScale);
}

TextScaler* ClampedTextScaler::clamp(double minScaleFactor, double maxScaleFactor) const {
    return minScaleFactor == maxScaleFactor
        ? (new LinearTextScaler(minScaleFactor))->clone()
        : (new ClampedTextScaler(scaler, std::max(minScaleFactor, minScale), std::min(maxScaleFactor, maxScale)))->clone();
}

bool ClampedTextScaler::operator==(const TextScaler& other) const {
    if (this == &other) {
        return true;
    }
    if (other.isClamped()) {
        const ClampedTextScaler& otherScaler = static_cast<const ClampedTextScaler&>(other);
        return minScale == otherScaler.minScale && maxScale == otherScaler.maxScale &&
               (minScale == maxScale || scaler == otherScaler.scaler);
    }
    return false;
}

int ClampedTextScaler::getHashCode() const {
    return minScale == maxScale ? static_cast<int>(minScale) : static_cast<int>(std::hash<TextScaler>{}(scaler) ^ std::hash<double>{}(minScale) ^ std::hash<double>{}(maxScale));
}

std::string ClampedTextScaler::toString() const {
    return "clamped (" + std::to_string(minScale) + "x to " + std::to_string(maxScale) + "x)";
}
} // namespace keels