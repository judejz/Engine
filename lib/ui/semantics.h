#ifndef KEELS_LIB_UI_SEMANTICS_H_
#define KEELS_LIB_UI_SEMANTICS_H_

#include <cassert>
#include <locale>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
#include "semantics/string_attribute.h"

namespace keels {

class SemanticsAction {
 public:
  SemanticsAction(int idx, std::string nm) : index(idx), name(nm) {}

  static const int _kTapIndex;
  static const int _kLongPressIndex;
  static const int _kScrollLeftIndex;
  static const int _kScrollRightIndex;
  static const int _kScrollUpIndex;
  static const int _kScrollDownIndex;
  static const int _kIncreaseIndex;
  static const int _kDecreaseIndex;
  static const int _kShowOnScreenIndex;
  static const int _kMoveCursorForwardByCharacterIndex;
  static const int _kMoveCursorBackwardByCharacterIndex;
  static const int _kSetSelectionIndex;
  static const int _kCopyIndex;
  static const int _kCutIndex;
  static const int _kPasteIndex;
  static const int _kDidGainAccessibilityFocusIndex;
  static const int _kDidLoseAccessibilityFocusIndex;
  static const int _kCustomActionIndex;
  static const int _kDismissIndex;
  static const int _kMoveCursorForwardByWordIndex;
  static const int _kMoveCursorBackwardByWordIndex;
  static const int _kSetTextIndex;

  static const SemanticsAction tap;
  static const SemanticsAction longPress;
  static const SemanticsAction scrollLeft;
  static const SemanticsAction scrollRight;
  static const SemanticsAction scrollUp;
  static const SemanticsAction scrollDown;
  static const SemanticsAction increase;
  static const SemanticsAction decrease;
  static const SemanticsAction showOnScreen;
  static const SemanticsAction moveCursorForwardByCharacter;
  static const SemanticsAction moveCursorBackwardByCharacter;
  static const SemanticsAction setText;
  static const SemanticsAction setSelection;
  static const SemanticsAction copy;
  static const SemanticsAction cut;
  static const SemanticsAction paste;
  static const SemanticsAction didGainAccessibilityFocus;
  static const SemanticsAction didLoseAccessibilityFocus;
  static const SemanticsAction customAction;
  static const SemanticsAction dismiss;
  static const SemanticsAction moveCursorForwardByWord;
  static const SemanticsAction moveCursorBackwardByWord;

  static const std::map<int, SemanticsAction> _kActionById;
  static const std::map<int, SemanticsAction>& values();
  static SemanticsAction fromIndex(int index);
  std::string toString() const;

  int getIndex() const { return index; }
  std::string getName() const { return name; }

 private:
  int index;
  std::string name;
};

class SemanticsFlag {
 public:
  SemanticsFlag(int index, const std::string& name)
      : index_(index), name_(name) {}

  // Static constants for each flag's index.
  static const int kHasCheckedStateIndex;
  static const int kIsCheckedIndex;
  static const int kIsSelectedIndex;
  static const int kIsButtonIndex;
  static const int kIsTextFieldIndex;
  static const int kIsFocusedIndex;
  static const int kHasEnabledStateIndex;
  static const int kIsEnabledIndex;
  static const int kIsInMutuallyExclusiveGroupIndex;
  static const int kIsHeaderIndex;
  static const int kIsObscuredIndex;
  static const int kScopesRouteIndex;
  static const int kNamesRouteIndex;
  static const int kIsHiddenIndex;
  static const int kIsImageIndex;
  static const int kIsLiveRegionIndex;
  static const int kHasToggledStateIndex;
  static const int kIsToggledIndex;
  static const int kHasImplicitScrollingIndex;
  static const int kIsMultilineIndex;
  static const int kIsReadOnlyIndex;
  static const int kIsFocusableIndex;
  static const int kIsLinkIndex;
  static const int kIsSliderIndex;
  static const int kIsKeyboardKeyIndex;
  static const int kIsCheckStateMixedIndex;
  static const int kHasExpandedStateIndex;
  static const int kIsExpandedIndex;

  // Static flags, like the Dart `const` flags
  static const SemanticsFlag hasCheckedState;
  static const SemanticsFlag isChecked;
  static const SemanticsFlag isCheckStateMixed;
  static const SemanticsFlag isSelected;
  static const SemanticsFlag isButton;
  static const SemanticsFlag isTextField;
  static const SemanticsFlag isSlider;
  static const SemanticsFlag isKeyboardKey;
  static const SemanticsFlag isReadOnly;
  static const SemanticsFlag isLink;
  static const SemanticsFlag isFocusable;
  static const SemanticsFlag isFocused;
  static const SemanticsFlag hasEnabledState;
  static const SemanticsFlag isEnabled;
  static const SemanticsFlag isInMutuallyExclusiveGroup;
  static const SemanticsFlag isHeader;
  static const SemanticsFlag isObscured;
  static const SemanticsFlag isMultiline;
  static const SemanticsFlag scopesRoute;
  static const SemanticsFlag namesRoute;
  static const SemanticsFlag isHidden;
  static const SemanticsFlag isImage;
  static const SemanticsFlag isLiveRegion;
  static const SemanticsFlag hasToggledState;
  static const SemanticsFlag isToggled;
  static const SemanticsFlag hasImplicitScrolling;
  static const SemanticsFlag hasExpandedState;
  static const SemanticsFlag isExpanded;

  static std::map<int, SemanticsFlag> _kFlagById;
  static const std::map<int, SemanticsFlag>& values();

  static SemanticsFlag fromIndex(int index);
  std::string toString() const;

 private:
  int index_;
  std::string name_;
};

struct TextRange {
 public:
  int start;
  int end;

  TextRange(int start = 0, int end = 0) : start(start), end(end) {}

  bool operator==(const TextRange& other) const {
    return start == other.start && end == other.end;
  }

  std::string toString();
};

enum class TextDirection {
  LTR,  // Left to Right
  RTL   // Right to Left
};

class StringAttribute {
 public:
  explicit StringAttribute(const TextRange& range) : range(range) {}
  virtual ~StringAttribute() = default;

  // Get the range of the attribute
  TextRange getRange() const { return range; }

  // Pure virtual function for copy
  virtual std::shared_ptr<StringAttribute> copy(const TextRange& newRange) = 0;

  virtual std::string toString() = 0;

 private:
  TextRange range;
};

class SpellOutStringAttribute : public StringAttribute {
 public:
  SpellOutStringAttribute(const TextRange& range) : StringAttribute(range) {
    flutter::NativeStringAttribute::initSpellOutStringAttribute2(range.start,
                                                                range.end);
  }

  std::shared_ptr<StringAttribute> copy(const TextRange& range) override;
  std::string toString() override;
};

std::string toLanguageTag(const std::locale& loc) {
  std::string language = loc.name();

  std::string language_tag = "";
  if (language.size() >= 2) {
    language_tag = language.substr(0, 2);
  }

  // 假设此代码没有处理区域信息，如果需要可以增加具体区域信息的处理。
  return language_tag + "-US";  // 假设默认区域为 "US" (美国)
}

class LocaleStringAttribute : public StringAttribute {
 public:
  LocaleStringAttribute(const TextRange& range, const std::locale& locale)
      : StringAttribute(range), locale(locale) {
    flutter::NativeStringAttribute::initLocaleStringAttribute2(
        range.start, range.end, toLanguageTag(locale));
  }

  // Overriding the copy method
  std::shared_ptr<StringAttribute> copy(const TextRange& newRange) override;
  std::string toString() override;

  std::locale getLocale() const { return locale; }

 private:
  std::locale locale;
};
}  // namespace keels
#endif