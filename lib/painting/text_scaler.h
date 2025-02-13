#ifndef TEXT_SCALER_H
#define TEXT_SCALER_H

#include <cassert>
#include <cmath>
#include <memory>
#include <string>

namespace keels {

enum class TextScalerType {
    Linear,
    Clamped
};

class TextScaler {
public:
    virtual ~TextScaler() = default;

    virtual double scale(double fontSize) const = 0;

    virtual double getTextScaleFactor() const = 0;

    virtual std::shared_ptr<TextScaler> clamp(double minScaleFactor = 0, double maxScaleFactor = std::numeric_limits<double>::infinity()) const = 0;

    static std::shared_ptr<TextScaler> linear(double textScaleFactor);
    static const TextScaler* noScaling();

    virtual bool operator==(const TextScaler& other) const = 0;
    virtual std::string toString() const = 0;

    virtual bool isLinear() const = 0;

    virtual bool isClamped() const = 0;

    virtual TextScaler* clone() const = 0;

    static const TextScaler& noScaling;

    virtual TextScalerType getType() const = 0; // Add a virtual getType method
};

namespace {

class LinearTextScaler : public TextScaler {
public:
    LinearTextScaler(double textScaleFactor);

    double scale(double fontSize) const override;
    double getTextScaleFactor() const override;
    std::shared_ptr<TextScaler> clamp(double minScaleFactor = 0, double maxScaleFactor = std::numeric_limits<double>::infinity()) const override;

    bool operator==(const TextScaler& other) const override;
    std::string toString() const override;

    TextScalerType getType() const override { return TextScalerType::Linear; } // Return a unique type identifier

private:
    double textScaleFactor;
};

class ClampedTextScaler : public TextScaler {
public:
    ClampedTextScaler(std::shared_ptr<TextScaler> scaler, double minScale, double maxScale);

    double scale(double fontSize) const override;
    double getTextScaleFactor() const override;
    std::shared_ptr<TextScaler> clamp(double minScaleFactor = 0, double maxScaleFactor = std::numeric_limits<double>::infinity()) const override;

    bool operator==(const TextScaler& other) const override;
    std::string toString() const override;

    TextScalerType getType() const override { return TextScalerType::Clamped; } // Return a unique type identifier

    double getMinScale() const { return minScale; }
    double getMaxScale() const { return maxScale; }
    std::shared_ptr<TextScaler> getScaler() const { return scaler; }

private:
    std::shared_ptr<TextScaler> scaler;
    double minScale;
    double maxScale;
};

} // anonymous namespace

} // namespace keels
namespace std {
  template <>
struct hash<keels::TextScalerType> {
    size_t operator()(const keels::TextScalerType& type) const {
      return static_cast<size_t>(type);
    }
  };
  
  template <>
  struct hash<keels::TextScaler> {
      size_t operator()(const keels::TextScaler& scaler) const {
          size_t result = std::hash<keels::TextScalerType>()(scaler.getType());
          switch (scaler.getType()) {
          case keels::TextScalerType::Linear: {
              result ^= std::hash<double>()(scaler.getTextScaleFactor());
              break;
          }
          case keels::TextScalerType::Clamped: {
              const auto& clampedScaler = static_cast<const keels::ClampedTextScaler&>(scaler);
              result ^= std::hash<double>()(clampedScaler.getMinScale());
              result ^= std::hash<double>()(clampedScaler.getMaxScale());
              result ^= std::hash<std::shared_ptr<keels::TextScaler>>()(clampedScaler.getScaler());
              break;
          }
          }
          return result;
      }
  };
}
#endif // TEXT_SCALER_H