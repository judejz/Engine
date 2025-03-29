#ifndef KEELS_LIB_UI_SEMANTICS_H_
#define KEELS_LIB_UI_SEMANTICS_H_

#include <cassert>
#include <locale>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
#include "flutter/lib/ui/semantics.h"
#include "flutter/lib/ui/semantics/semantics_update_builder.h"
#include "flutter/lib/ui/semantics/string_attribute.h"
#include "flutter/lib/ui/text.h"
#include "flutter/lib/ui/uilocale.h"

namespace keels {

using SemanticsUpdateBuilder = ::flutter::SemanticsUpdateBuilder;

class SemanticsAction {
 public:
  SemanticsAction(int idx, const std::string& nm) : index(idx), name(nm) {}

  static constexpr int _kTapIndex = 1 << 0;
  static constexpr int _kLongPressIndex = 1 << 1;
  static constexpr int _kScrollLeftIndex = 1 << 2;
  static constexpr int _kScrollRightIndex = 1 << 3;
  static constexpr int _kScrollUpIndex = 1 << 4;
  static constexpr int _kScrollDownIndex = 1 << 5;
  static constexpr int _kIncreaseIndex = 1 << 6;
  static constexpr int _kDecreaseIndex = 1 << 7;
  static constexpr int _kShowOnScreenIndex = 1 << 8;
  static constexpr int _kMoveCursorForwardByCharacterIndex = 1 << 9;
  static constexpr int _kMoveCursorBackwardByCharacterIndex = 1 << 10;
  static constexpr int _kSetSelectionIndex = 1 << 11;
  static constexpr int _kCopyIndex = 1 << 12;
  static constexpr int _kCutIndex = 1 << 13;
  static constexpr int _kPasteIndex = 1 << 14;
  static constexpr int _kDidGainAccessibilityFocusIndex = 1 << 15;
  static constexpr int _kDidLoseAccessibilityFocusIndex = 1 << 16;
  static constexpr int _kCustomActionIndex = 1 << 17;
  static constexpr int _kDismissIndex = 1 << 18;
  static constexpr int _kMoveCursorForwardByWordIndex = 1 << 19;
  static constexpr int _kMoveCursorBackwardByWordIndex = 1 << 20;
  static constexpr int _kSetTextIndex = 1 << 21;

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

  bool operator<(const SemanticsAction& other) const {
    if (other.getIndex() != this->getIndex()) {
      return other.getIndex() < this->getIndex();
    }
    return other.getName() < this->getName();
  }

  bool operator==(const SemanticsAction& other) const {
    return other.getName() == this->getName() && other.getIndex() == this->getIndex();
  }

 private:
  int index;
  std::string name;
};

class SemanticsFlag {
 public:
  SemanticsFlag(int index, const std::string& name)
      : index_(index), name_(name) {}

  static constexpr int kHasCheckedStateIndex = 1 << 0;
  static constexpr int kIsCheckedIndex = 1 << 1;
  static constexpr int kIsSelectedIndex = 1 << 2;
  static constexpr int kIsButtonIndex = 1 << 3;
  static constexpr int kIsTextFieldIndex = 1 << 4;
  static constexpr int kIsFocusedIndex = 1 << 5;
  static constexpr int kHasEnabledStateIndex = 1 << 6;
  static constexpr int kIsEnabledIndex = 1 << 7;
  static constexpr int kIsInMutuallyExclusiveGroupIndex = 1 << 8;
  static constexpr int kIsHeaderIndex = 1 << 9;
  static constexpr int kIsObscuredIndex = 1 << 10;
  static constexpr int kScopesRouteIndex = 1 << 11;
  static constexpr int kNamesRouteIndex = 1 << 12;
  static constexpr int kIsHiddenIndex = 1 << 13;
  static constexpr int kIsImageIndex = 1 << 14;
  static constexpr int kIsLiveRegionIndex = 1 << 15;
  static constexpr int kHasToggledStateIndex = 1 << 16;
  static constexpr int kIsToggledIndex = 1 << 17;
  static constexpr int kHasImplicitScrollingIndex = 1 << 18;
  static constexpr int kIsMultilineIndex = 1 << 19;
  static constexpr int kIsReadOnlyIndex = 1 << 20;
  static constexpr int kIsFocusableIndex = 1 << 21;
  static constexpr int kIsLinkIndex = 1 << 22;
  static constexpr int kIsSliderIndex = 1 << 23;
  static constexpr int kIsKeyboardKeyIndex = 1 << 24;
  static constexpr int kIsCheckStateMixedIndex = 1 << 25;
  static constexpr int kHasExpandedStateIndex = 1 << 26;
  static constexpr int kIsExpandedIndex = 1 << 27;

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

 public:
  int index_;
  std::string name_;
};

enum class StringAttributeType : int32_t {
  SPELL_OUT,
  LOCALE,
};

class StringAttribute : public ::flutter::NativeStringAttribute {
 public:
  explicit StringAttribute(const TextRange& range);
  virtual ~StringAttribute() = default;

  TextRange getRange() const;

  virtual std::shared_ptr<StringAttribute> copy(const TextRange& newRange) {
    return nullptr;
  }

  virtual std::string toString() { return "class StringAttribute"; }

  bool operator==(const StringAttribute& other) const {
    return range == other.range;
  }

  bool operator!=(const StringAttribute& other) const {
    return !(*this == other);
  }

  int32_t start() const { return GetAttribute()->start; }
  int32_t end() const { return GetAttribute()->end; }
  StringAttributeType type() const {
    return static_cast<StringAttributeType>(
        static_cast<int32_t>(GetAttribute()->type));
  }

 private:
  TextRange range;
};

class SpellOutStringAttribute : public StringAttribute {
 public:
  SpellOutStringAttribute(const TextRange& range);

  std::shared_ptr<StringAttribute> copy(const TextRange& range) override;
  std::string toString() override;
};

class LocaleStringAttribute : public StringAttribute {
 public:
  LocaleStringAttribute(const TextRange& range, const Locale& locale);

  // Overriding the copy method
  std::shared_ptr<StringAttribute> copy(const TextRange& newRange) override;
  std::string toString() override;
  Locale getLocale() const { return locale; }

 private:
  Locale locale;
};
}  // namespace keels
#endif