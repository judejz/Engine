#include "strut_style.h"
#include <iomanip>

namespace keels {
StrutStyle::StrutStyle(
    std::optional<std::string> fontFamily,
    std::optional<std::vector<std::string>> fontFamilyFallback,
    std::optional<double> fontSize, std::optional<double> height,
    std::optional<TextLeadingDistribution> leadingDistribution,
    std::optional<double> leading, std::optional<FontWeight> fontWeight,
    std::optional<FontStyle> fontStyle, std::optional<bool> forceStrutHeight,
    std::optional<std::string> debugLabel, std::optional<std::string> package)
    : fontFamily(!package.has_value()
                     ? fontFamily
                     : "packages/" + *package + "/" + *fontFamily),
      fontSize(fontSize), height(height),
      leadingDistribution(leadingDistribution), leading(leading),
      fontWeight(fontWeight), fontStyle(fontStyle),
      forceStrutHeight(forceStrutHeight), debugLabel(debugLabel),
      fontFamilyFallback_(fontFamilyFallback), package_(package) {
    assert(!fontSize || *fontSize > 0);
    assert(!leading || *leading >= 0);
    assert(!package || fontFamily || fontFamilyFallback);
}

StrutStyle::StrutStyle(
    const TextStyle &textStyle, std::optional<std::string> fontFamily,
    std::optional<std::vector<std::string>> fontFamilyFallback,
    std::optional<double> fontSize, std::optional<double> height,
    std::optional<TextLeadingDistribution> leadingDistribution,
    std::optional<double> leading, std::optional<FontWeight> fontWeight,
    std::optional<FontStyle> fontStyle, std::optional<bool> forceStrutHeight,
    std::optional<std::string> debugLabel, std::optional<std::string> package)
    : leading(leading), forceStrutHeight(forceStrutHeight) {
    // Assertions
    assert(!fontSize || *fontSize > 0);
    assert(!leading || *leading >= 0);
    assert(!package || fontFamily || fontFamilyFallback);

    if (!fontFamily.has_value()) {
        fontFamily = !(package.has_value())
                         ? fontFamily
                         : "packages/" + *package + "/" + *fontFamily;
    } else {
        fontFamily = textStyle.getFontFamily();
    }

    fontFamilyFallback_ = fontFamilyFallback.has_value()
                              ? textStyle.getFontFamilyFallback()
                              : fontFamilyFallback;
    this->height = height == 0.0 ? textStyle.getHeight() : height;
    this->leadingDistribution = height == 0.0
                                    ? textStyle.getLeadingDistribution()
                                    : leadingDistribution;
    this->fontSize = fontSize == 0.0 ? textStyle.getFontSize() : fontSize;
    this->fontWeight =
        fontWeight == FontWeight::w400 ? textStyle.getFontWeight() : fontWeight;
    this->fontStyle =
        fontStyle == FontStyle::NORMAL ? textStyle.getFontStyle() : fontStyle;
    this->debugLabel =
        debugLabel.has_value() ? textStyle.getDebugLabel() : debugLabel;
    package_ = package;
}

const StrutStyle StrutStyle::disabled = StrutStyle(std::nullopt,
                                                   std::nullopt,
                                                   std::nullopt,
                                                   std::optional<double>(0.0),
                                                   std::nullopt,
                                                   std::optional<double>(0.0),
                                                   std::nullopt,
                                                   std::nullopt,
                                                   std::nullopt,
                                                   std::nullopt,
                                                   std::nullopt);

std::optional<std::vector<std::string>> StrutStyle::getFontFamilyFallback() {
    if (package_.has_value() && fontFamilyFallback_.has_value()) {
        std::vector<std::string> result;
        for (const auto &family : fontFamilyFallback_.value()) {
            result.push_back("packages/" + *package_ + "/" + family);
        }
        return result;
    }
    return fontFamilyFallback_;
}

RenderComparison StrutStyle::compareTo(const StrutStyle &other) {
    if (this == &other) {
        return RenderComparison::IDENTICAL;
    }

    if (fontFamily != other.fontFamily || fontSize != other.fontSize ||
        (fontWeight.has_value() != other.fontWeight.has_value()) ||
        (fontWeight.has_value() && other.fontWeight.has_value() &&
         fontWeight.value() != other.fontWeight.value()) ||
        fontStyle != other.fontStyle || height != other.height ||
        leading != other.leading ||
        forceStrutHeight != other.forceStrutHeight ||
        !((fontFamilyFallback_.has_value() !=
           other.fontFamilyFallback_.has_value()) ||
          (fontFamilyFallback_.has_value() &&
           other.fontFamilyFallback_.has_value() &&
           std::equal(fontFamilyFallback_->begin(), fontFamilyFallback_->end(),
                      other.fontFamilyFallback_->begin(),
                      other.fontFamilyFallback_->end())))) {
        return RenderComparison::LAYOUT;
    }

    return RenderComparison::IDENTICAL;
}

StrutStyle StrutStyle::inheritFromTextStyle(std::optional<TextStyle> other) {
    if (!other.has_value()) {
        return *this;
    }
    const auto &otherTextStyle = other.value();
    return StrutStyle(
        fontFamily ? fontFamily : otherTextStyle.getFontFamily(),
        fontFamilyFallback_ ? fontFamilyFallback_
                            : otherTextStyle.getFontFamilyFallback(),
        fontSize ? fontSize : otherTextStyle.getFontSize(),
        height ? height : otherTextStyle.getHeight(),
        leadingDistribution ? leadingDistribution
                            : otherTextStyle.getLeadingDistribution(),
        leading, fontWeight ? fontWeight : otherTextStyle.getFontWeight(),
        fontStyle ? fontStyle : otherTextStyle.getFontStyle(), forceStrutHeight,
        debugLabel ? debugLabel : otherTextStyle.getDebugLabel());
}

bool StrutStyle::operator==(const StrutStyle &other) const {
    if (this == &other) {
      return true;
    }
    return fontFamily == other.fontFamily &&
           fontFamilyFallback_ == other.fontFamilyFallback_ &&
           fontSize == other.fontSize && height == other.height &&
           leading == other.leading && fontWeight.value() == other.fontWeight.value() &&
           fontStyle == other.fontStyle &&
           forceStrutHeight == other.forceStrutHeight &&
           debugLabel == other.debugLabel && package_ == other.package_;
}

bool StrutStyle::operator!=(const StrutStyle &other) const {
    return !(*this == other);
}

int64_t StrutStyle::hashCode() {
    std::size_t seed = 0;
    hash_combine(seed, fontFamily);
    hash_combine(seed, fontSize);
    // hash_combine(seed, fontWeight);
    hash_combine(seed, fontStyle);
    hash_combine(seed, height);
    hash_combine(seed, leading);
    hash_combine(seed, forceStrutHeight);
    return static_cast<int64_t>(seed);
}

std::string StrutStyle::toStringShort() {
    // TODO 待适配为 foundation/object.dart中的 objectRuntimeType
    return toString();
}

std::string StrutStyle::toString() const {
  std::string result = "StrutStyle";
  bool hasAttributes = false;

  if (fontFamily) {
      if (!hasAttributes) {
          result += "(";
          hasAttributes = true;
      }
      result += "fontFamily: " + *fontFamily + ", ";
  }
  if (fontFamilyFallback_) {
      if (!hasAttributes) {
          result += "(";
          hasAttributes = true;
      }
      result += "fontFamilyFallback_: [";
      for (const auto &family : *fontFamilyFallback_) {
          result += family + ", ";
      }
      result.pop_back();
      result.pop_back();
      result += "], ";
  }
  if (fontSize) {
      if (!hasAttributes) {
          result += "(";
          hasAttributes = true;
      }
      result += "fontSize: " + std::to_string(*fontSize) + ", ";
  }
  if (height) {
      if (!hasAttributes) {
          result += "(";
          hasAttributes = true;
      }
      result += "height: " + std::to_string(*height) + ", ";
  }
  if (leading) {
      if (!hasAttributes) {
          result += "(";
          hasAttributes = true;
      }
      result += "leading: " + std::to_string(*leading) + ", ";
  }
  if (fontWeight) {
      if (!hasAttributes) {
          result += "(";
          hasAttributes = true;
      }
      result += "fontWeight: " +
                std::to_string(fontWeight->getValue()) +
                ", ";
  }
  if (fontStyle) {
      if (!hasAttributes) {
          result += "(";
          hasAttributes = true;
      }
      result += "fontStyle: " + std::to_string(static_cast<int>(*fontStyle)) + ", ";
  }
  if (forceStrutHeight) {
      if (!hasAttributes) {
          result += "(";
          hasAttributes = true;
      }
      result += "forceStrutHeight: " + std::to_string(*forceStrutHeight) + ", ";
  }
  if (debugLabel) {
      if (!hasAttributes) {
          result += "(";
          hasAttributes = true;
      }
      result += "debugLabel: " + *debugLabel + ", ";
  }
  if (package_) {
      if (!hasAttributes) {
          result += "(";
          hasAttributes = true;
      }
      result += "package: " + *package_ + ", ";
  }
  if (hasAttributes && !result.empty()) {
      result.pop_back(); 
      result.pop_back(); 
      result += ")";
  }
  return result;
}

// [TODO] 原dart中入参prefix是可选参数,C++中重写父类虚函数，暂不加入prefix入参
void StrutStyle::debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) {}

} // namespace keels