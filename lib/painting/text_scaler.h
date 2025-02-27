#ifndef TEXT_SCALER_H
#define TEXT_SCALER_H

#include <iostream>
#include <cmath>
#include <cassert>
#include <string>
#include <limits>
#include <algorithm>
#include <functional>
namespace keels {
class TextScaler {
public:
    virtual ~TextScaler() = default;

    virtual double scale(double fontSize) const = 0;

    virtual double getTextScaleFactor() const = 0;

    virtual TextScaler* clamp(double minScaleFactor = 0, double maxScaleFactor = std::numeric_limits<double>::infinity()) const = 0;

    virtual bool operator==(const TextScaler& other) const = 0;

    virtual int getHashCode() const = 0;

    virtual std::string toString() const = 0;

    virtual bool isLinear() const = 0;

    virtual bool isClamped() const = 0;

    virtual TextScaler* clone() const = 0;

    static std::shared_ptr<TextScaler> noScaling;

    bool isNoScaling() const;
};

class LinearTextScaler : public TextScaler {
public:
    LinearTextScaler(double textScaleFactor);

    double scale(double fontSize) const override;

    double getTextScaleFactor() const override;

    TextScaler* clamp(double minScaleFactor = 0, double maxScaleFactor = std::numeric_limits<double>::infinity()) const override;

    bool operator==(const TextScaler& other) const override;

    int getHashCode() const override;

    std::string toString() const override;

    bool isLinear() const override { return true; }

    bool isClamped() const override { return false; }

    TextScaler* clone() const override { return new LinearTextScaler(*this); }

    static std::shared_ptr<TextScaler> linear(double textScaleFactor);

private:
    double textScaleFactor;
};

class ClampedTextScaler : public TextScaler {
public:
    ClampedTextScaler(const TextScaler& scaler, double minScale, double maxScale);

    double scale(double fontSize) const override;

    double getTextScaleFactor() const override;

    TextScaler* clamp(double minScaleFactor = 0, double maxScaleFactor = std::numeric_limits<double>::infinity()) const override;

    bool operator==(const TextScaler& other) const override;

    int getHashCode() const override;

    std::string toString() const override;

    bool isLinear() const override { return false; }

    bool isClamped() const override { return true; }

    TextScaler* clone() const override { return new ClampedTextScaler(*this); }

private:
    const TextScaler& scaler;
    double minScale;
    double maxScale;
};
} // namespace keels
namespace std {
    template <>
    struct hash<keels::TextScaler> {
        size_t operator()(const keels::TextScaler& scaler) const {
            return scaler.getHashCode();
        }
    };
}
#endif // TEXT_SCALER_H