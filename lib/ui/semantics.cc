#include "semantics.h"
#include "iostream"

namespace keels {
const int SemanticsAction::_kTapIndex = 1 << 0;
const int SemanticsAction::_kLongPressIndex = 1 << 1;
const int SemanticsAction::_kScrollLeftIndex = 1 << 2;
const int SemanticsAction::_kScrollRightIndex = 1 << 3;
const int SemanticsAction::_kScrollUpIndex = 1 << 4;
const int SemanticsAction::_kScrollDownIndex = 1 << 5;
const int SemanticsAction::_kIncreaseIndex = 1 << 6;
const int SemanticsAction::_kDecreaseIndex = 1 << 7;
const int SemanticsAction::_kShowOnScreenIndex = 1 << 8;
const int SemanticsAction::_kMoveCursorForwardByCharacterIndex = 1 << 9;
const int SemanticsAction::_kMoveCursorBackwardByCharacterIndex = 1 << 10;
const int SemanticsAction::_kSetSelectionIndex = 1 << 11;
const int SemanticsAction::_kCopyIndex = 1 << 12;
const int SemanticsAction::_kCutIndex = 1 << 13;
const int SemanticsAction::_kPasteIndex = 1 << 14;
const int SemanticsAction::_kDidGainAccessibilityFocusIndex = 1 << 15;
const int SemanticsAction::_kDidLoseAccessibilityFocusIndex = 1 << 16;
const int SemanticsAction::_kCustomActionIndex = 1 << 17;
const int SemanticsAction::_kDismissIndex = 1 << 18;
const int SemanticsAction::_kMoveCursorForwardByWordIndex = 1 << 19;
const int SemanticsAction::_kMoveCursorBackwardByWordIndex = 1 << 20;
const int SemanticsAction::_kSetTextIndex = 1 << 21;

const int SemanticsFlag::kHasCheckedStateIndex = 1 << 0;
 const int SemanticsFlag::kIsCheckedIndex = 1 << 1;
 const int SemanticsFlag::kIsSelectedIndex = 1 << 2;
 const int SemanticsFlag::kIsButtonIndex = 1 << 3;
 const int SemanticsFlag::kIsTextFieldIndex = 1 << 4;
 const int SemanticsFlag::kIsFocusedIndex = 1 << 5;
 const int SemanticsFlag::kHasEnabledStateIndex = 1 << 6;
 const int SemanticsFlag::kIsEnabledIndex = 1 << 7;
 const int SemanticsFlag::kIsInMutuallyExclusiveGroupIndex = 1 << 8;
 const int SemanticsFlag::kIsHeaderIndex = 1 << 9;
 const int SemanticsFlag::kIsObscuredIndex = 1 << 10;
 const int SemanticsFlag::kScopesRouteIndex = 1 << 11;
 const int SemanticsFlag::kNamesRouteIndex = 1 << 12;
 const int SemanticsFlag::kIsHiddenIndex = 1 << 13;
 const int SemanticsFlag::kIsImageIndex = 1 << 14;
 const int SemanticsFlag::kIsLiveRegionIndex = 1 << 15;
 const int SemanticsFlag::kHasToggledStateIndex = 1 << 16;
 const int SemanticsFlag::kIsToggledIndex = 1 << 17;
 const int SemanticsFlag::kHasImplicitScrollingIndex = 1 << 18;
 const int SemanticsFlag::kIsMultilineIndex = 1 << 19;
 const int SemanticsFlag::kIsReadOnlyIndex = 1 << 20;
 const int SemanticsFlag::kIsFocusableIndex = 1 << 21;
 const int SemanticsFlag::kIsLinkIndex = 1 << 22;
 const int SemanticsFlag::kIsSliderIndex = 1 << 23;
 const int SemanticsFlag::kIsKeyboardKeyIndex = 1 << 24;
 const int SemanticsFlag::kIsCheckStateMixedIndex = 1 << 25;
 const int SemanticsFlag::kHasExpandedStateIndex = 1 << 26;
 const int SemanticsFlag::kIsExpandedIndex = 1 << 27;
// Initialize static const values
const SemanticsAction SemanticsAction::tap = SemanticsAction(_kTapIndex, "tap");
const SemanticsAction SemanticsAction::longPress =
    SemanticsAction(_kLongPressIndex, "longPress");
const SemanticsAction SemanticsAction::scrollLeft =
    SemanticsAction(_kScrollLeftIndex, "scrollLeft");
const SemanticsAction SemanticsAction::scrollRight =
    SemanticsAction(_kScrollRightIndex, "scrollRight");
const SemanticsAction SemanticsAction::scrollUp =
    SemanticsAction(_kScrollUpIndex, "scrollUp");
const SemanticsAction SemanticsAction::scrollDown =
    SemanticsAction(_kScrollDownIndex, "scrollDown");
const SemanticsAction SemanticsAction::increase =
    SemanticsAction(_kIncreaseIndex, "increase");
const SemanticsAction SemanticsAction::decrease =
    SemanticsAction(_kDecreaseIndex, "decrease");
const SemanticsAction SemanticsAction::showOnScreen =
    SemanticsAction(_kShowOnScreenIndex, "showOnScreen");
const SemanticsAction SemanticsAction::moveCursorForwardByCharacter =
    SemanticsAction(_kMoveCursorForwardByCharacterIndex,
                    "moveCursorForwardByCharacter");
const SemanticsAction SemanticsAction::moveCursorBackwardByCharacter =
    SemanticsAction(_kMoveCursorBackwardByCharacterIndex,
                    "moveCursorBackwardByCharacter");
const SemanticsAction SemanticsAction::setText =
    SemanticsAction(_kSetTextIndex, "setText");
const SemanticsAction SemanticsAction::setSelection =
    SemanticsAction(_kSetSelectionIndex, "setSelection");
const SemanticsAction SemanticsAction::copy =
    SemanticsAction(_kCopyIndex, "copy");
const SemanticsAction SemanticsAction::cut = SemanticsAction(_kCutIndex, "cut");
const SemanticsAction SemanticsAction::paste =
    SemanticsAction(_kPasteIndex, "paste");
const SemanticsAction SemanticsAction::didGainAccessibilityFocus =
    SemanticsAction(_kDidGainAccessibilityFocusIndex,
                    "didGainAccessibilityFocus");
const SemanticsAction SemanticsAction::didLoseAccessibilityFocus =
    SemanticsAction(_kDidLoseAccessibilityFocusIndex,
                    "didLoseAccessibilityFocus");
const SemanticsAction SemanticsAction::customAction =
    SemanticsAction(_kCustomActionIndex, "customAction");
const SemanticsAction SemanticsAction::dismiss =
    SemanticsAction(_kDismissIndex, "dismiss");
const SemanticsAction SemanticsAction::moveCursorForwardByWord =
    SemanticsAction(_kMoveCursorForwardByWordIndex, "moveCursorForwardByWord");
const SemanticsAction SemanticsAction::moveCursorBackwardByWord =
    SemanticsAction(_kMoveCursorBackwardByWordIndex,
                    "moveCursorBackwardByWord");

// Initialize the action map
const std::map<int, SemanticsAction> SemanticsAction::_kActionById = {
    {_kTapIndex, tap},
    {_kLongPressIndex, longPress},
    {_kScrollLeftIndex, scrollLeft},
    {_kScrollRightIndex, scrollRight},
    {_kScrollUpIndex, scrollUp},
    {_kScrollDownIndex, scrollDown},
    {_kIncreaseIndex, increase},
    {_kDecreaseIndex, decrease},
    {_kShowOnScreenIndex, showOnScreen},
    {_kMoveCursorForwardByCharacterIndex, moveCursorForwardByCharacter},
    {_kMoveCursorBackwardByCharacterIndex, moveCursorBackwardByCharacter},
    {_kSetSelectionIndex, setSelection},
    {_kCopyIndex, copy},
    {_kCutIndex, cut},
    {_kPasteIndex, paste},
    {_kDidGainAccessibilityFocusIndex, didGainAccessibilityFocus},
    {_kDidLoseAccessibilityFocusIndex, didLoseAccessibilityFocus},
    {_kCustomActionIndex, customAction},
    {_kDismissIndex, dismiss},
    {_kMoveCursorForwardByWordIndex, moveCursorForwardByWord},
    {_kMoveCursorBackwardByWordIndex, moveCursorBackwardByWord},
    {_kSetTextIndex, setText},
};

const std::map<int, SemanticsAction>& SemanticsAction::values() {
  return _kActionById;
}

SemanticsAction SemanticsAction::fromIndex(int index) {
  auto it = _kActionById.find(index);
  if (it != _kActionById.end()) {
    return it->second;
  } else {
    return SemanticsAction(-1, "invalid index");
  }
}

std::string SemanticsAction::toString() const {
  return "SemanticsAction." + name;
}

const SemanticsFlag SemanticsFlag::hasCheckedState =
    SemanticsFlag(SemanticsFlag::kHasCheckedStateIndex, "hasCheckedState");
const SemanticsFlag SemanticsFlag::isChecked =
    SemanticsFlag(SemanticsFlag::kIsCheckedIndex, "isChecked");
const SemanticsFlag SemanticsFlag::isCheckStateMixed =
    SemanticsFlag(SemanticsFlag::kIsCheckStateMixedIndex, "isCheckStateMixed");
const SemanticsFlag SemanticsFlag::isSelected =
    SemanticsFlag(SemanticsFlag::kIsSelectedIndex, "isSelected");
const SemanticsFlag SemanticsFlag::isButton =
    SemanticsFlag(SemanticsFlag::kIsButtonIndex, "isButton");
const SemanticsFlag SemanticsFlag::isTextField =
    SemanticsFlag(SemanticsFlag::kIsTextFieldIndex, "isTextField");
const SemanticsFlag SemanticsFlag::isSlider =
    SemanticsFlag(SemanticsFlag::kIsSliderIndex, "isSlider");
const SemanticsFlag SemanticsFlag::isKeyboardKey =
    SemanticsFlag(SemanticsFlag::kIsKeyboardKeyIndex, "isKeyboardKey");
const SemanticsFlag SemanticsFlag::isReadOnly =
    SemanticsFlag(SemanticsFlag::kIsReadOnlyIndex, "isReadOnly");
const SemanticsFlag SemanticsFlag::isLink =
    SemanticsFlag(SemanticsFlag::kIsLinkIndex, "isLink");
const SemanticsFlag SemanticsFlag::isFocusable =
    SemanticsFlag(SemanticsFlag::kIsFocusableIndex, "isFocusable");
const SemanticsFlag SemanticsFlag::isFocused =
    SemanticsFlag(SemanticsFlag::kIsFocusedIndex, "isFocused");
const SemanticsFlag SemanticsFlag::hasEnabledState =
    SemanticsFlag(SemanticsFlag::kHasEnabledStateIndex, "hasEnabledState");
const SemanticsFlag SemanticsFlag::isEnabled =
    SemanticsFlag(SemanticsFlag::kIsEnabledIndex, "isEnabled");
const SemanticsFlag SemanticsFlag::isInMutuallyExclusiveGroup =
    SemanticsFlag(SemanticsFlag::kIsInMutuallyExclusiveGroupIndex,
                  "isInMutuallyExclusiveGroup");
const SemanticsFlag SemanticsFlag::isHeader =
    SemanticsFlag(SemanticsFlag::kIsHeaderIndex, "isHeader");
const SemanticsFlag SemanticsFlag::isObscured =
    SemanticsFlag(SemanticsFlag::kIsObscuredIndex, "isObscured");
const SemanticsFlag SemanticsFlag::isMultiline =
    SemanticsFlag(SemanticsFlag::kIsMultilineIndex, "isMultiline");
const SemanticsFlag SemanticsFlag::scopesRoute =
    SemanticsFlag(SemanticsFlag::kScopesRouteIndex, "scopesRoute");
const SemanticsFlag SemanticsFlag::namesRoute =
    SemanticsFlag(SemanticsFlag::kNamesRouteIndex, "namesRoute");
const SemanticsFlag SemanticsFlag::isHidden =
    SemanticsFlag(SemanticsFlag::kIsHiddenIndex, "isHidden");
const SemanticsFlag SemanticsFlag::isImage =
    SemanticsFlag(SemanticsFlag::kIsImageIndex, "isImage");
const SemanticsFlag SemanticsFlag::isLiveRegion =
    SemanticsFlag(SemanticsFlag::kIsLiveRegionIndex, "isLiveRegion");
const SemanticsFlag SemanticsFlag::hasToggledState =
    SemanticsFlag(SemanticsFlag::kHasToggledStateIndex, "hasToggledState");
const SemanticsFlag SemanticsFlag::isToggled =
    SemanticsFlag(SemanticsFlag::kIsToggledIndex, "isToggled");
const SemanticsFlag SemanticsFlag::hasImplicitScrolling =
    SemanticsFlag(SemanticsFlag::kHasImplicitScrollingIndex,
                  "hasImplicitScrolling");
const SemanticsFlag SemanticsFlag::hasExpandedState =
    SemanticsFlag(SemanticsFlag::kHasExpandedStateIndex, "hasExpandedState");
const SemanticsFlag SemanticsFlag::isExpanded =
    SemanticsFlag(SemanticsFlag::kIsExpandedIndex, "isExpanded");

// Initialize the map of flags by index
std::map<int, SemanticsFlag> SemanticsFlag::_kFlagById = {
    {kHasCheckedStateIndex, hasCheckedState},
    {kIsCheckedIndex, isChecked},
    {kIsSelectedIndex, isSelected},
    {kIsButtonIndex, isButton}};

SemanticsFlag SemanticsFlag::fromIndex(int index) {
  auto it = _kFlagById.find(index);
  if (it != _kFlagById.end()) {
    return _kFlagById.at(index);
  }
  return SemanticsFlag(-1, "invalid index");
}

const std::map<int, SemanticsFlag>& SemanticsFlag::values() {
  return _kFlagById;
}

// Output the name of the flag
std::string SemanticsFlag::toString() const {
  return "SemanticsFlag." + name_;
}

std::string TextRange::toString() {
  return std::to_string(start) + ", " + std::to_string(end);
}

std::shared_ptr<StringAttribute> SpellOutStringAttribute::copy(
    const TextRange& range) {
  std::shared_ptr<SpellOutStringAttribute> spellOutStringAttribute =
      std::make_shared<SpellOutStringAttribute>(range);
  return std::static_pointer_cast<keels::StringAttribute>(
      spellOutStringAttribute);
}

std::string SpellOutStringAttribute::toString() {
  return "SpellOutStringAttribute(" + getRange().toString() + ")";
}

std::shared_ptr<StringAttribute> LocaleStringAttribute::copy(
    const TextRange& newRange) {
  std::shared_ptr<LocaleStringAttribute> localeStringAttribute =
      std::make_shared<LocaleStringAttribute>(newRange, getLocale());
  return std::static_pointer_cast<keels::StringAttribute>(
      localeStringAttribute);
}

std::string LocaleStringAttribute::toString() {
  return "LocaleStringAttribute(" + getRange().toString() + "," +
         toLanguageTag(getLocale()) + ")";
}
}  // namespace keels
