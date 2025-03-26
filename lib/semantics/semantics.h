#ifndef SEMANTICS_H
#define SEMANTICS_H

#include <any>
#include <map>
#include <string>
#include <vector>
#include <cassert>
#include <iostream>
#include <functional>
#include "flutter/lib/foundation/key.h"
#include "flutter/lib/semantics/semantics_event.h"
#include "flutter/lib/ui/platform_dispatcher.h"
#include "flutter/lib/foundation/key.h"
#include "flutter/lib/foundation/diagnostics.h"
#include "flutter/lib/ui/text_glyphinfo.h"
#include "flutter/lib/services/text_editing.h"
#include "flutter/lib/ui/semantics.h"
#include "flutter/lib/painting/matrix_utils.h"

namespace keels {

using SemanticsActionHandler = std::function<void(const std::any&)>;

using VoidCallback = std::function<void()>;

/// Signature for [SemanticsAction]s that move the cursor.
///
/// If `extendSelection` is set to true the cursor movement should extend the
/// current selection or (if nothing is currently selected) start a selection.
using MoveCursorHandler = std::function<void(bool extendSelection)>;

/// Signature for the [SemanticsAction.setSelection] handlers to change the
/// text selection (or re-position the cursor) to `selection`.
using SetSelectionHandler = std::function<void(const TextSelection &selection)>;

/// Signature for the [SemanticsAction.setText] handlers to replace the
/// current text with the input `text`.
using SetTextHandler = std::function<void(const std::string &text)>;

class Range {
public:
    size_t start;
    size_t end;

    Range(size_t start = 0, size_t end = 0)
        : start(start), end(end) {}

    void print() const {
        std::cout << "Range: (" << start << ", " << end << ")" << std::endl;
    }
};

class AttributedString {
public:
    AttributedString() = default;
    AttributedString(const std::string& str, const std::vector<std::shared_ptr<StringAttribute>>& attrs = {});

    const std::string& getString() const;
    const std::vector<std::shared_ptr<StringAttribute>>& getAttributes() const;

private:
    std::string string_;
    std::vector<std::shared_ptr<StringAttribute>> attributes_;
};

class SemanticsTag {
public:
    explicit SemanticsTag(const std::string& name);

    const std::string& getName() const;

    bool operator<(const SemanticsTag& other) const {
        return other.getName() < this->getName();
    }

private:
    std::string name_;
};

class SemanticsConfiguration;

class SemanticsNode {
public:
    SemanticsNode() = default;
    SemanticsNode(std::shared_ptr<Key> key, std::optional<VoidCallback> showOnScreen);
    virtual ~SemanticsNode() = default;
    bool isMergedIntoParent();

    bool isTagged(SemanticsTag tag);

    void sendEvent(const SemanticsEvent& semanticsEvent);
    void sendSemanticsEvent(const SemanticsEvent& semanticsEvent);
    int getId();

    void updateWith(
        std::shared_ptr<SemanticsConfiguration> config = nullptr,
        std::vector<std::shared_ptr<SemanticsNode>> childrenInInversePaintOrder = {});

    Rect getRect();
    void setRect(Rect value);

    std::optional<Matrix4> transform() const { return _transform; }
    void setTransform(std::optional<Matrix4> value);

    bool hasFlag(const SemanticsFlag& flag);

    std::set<SemanticsTag> tags;
    std::optional<Rect> parentPaintClipRect;
    static std::shared_ptr<SemanticsConfiguration> _kEmptyConfig;
    std::shared_ptr<Key> key;

    int64_t indexInParent = -1;

private:
    Rect _rect;

    /// The transform from this node's coordinate system to its parent's coordinate system.
    ///
    /// By default, the transform is null, which represents the identity
    /// transformation (i.e., that this node has the same coordinate system as its
    /// parent).
    std::optional<Matrix4> _transform;
};

class ChildSemanticsConfigurationsResult {
public:
    ChildSemanticsConfigurationsResult(
        std::vector<std::shared_ptr<SemanticsConfiguration>> mergeUp,
        std::vector<std::vector<std::shared_ptr<SemanticsConfiguration>>> siblingMergeGroups
    );

    static ChildSemanticsConfigurationsResult _(
        std::vector<std::shared_ptr<SemanticsConfiguration>> mergeUp,
        std::vector<std::vector<std::shared_ptr<SemanticsConfiguration>>> siblingMergeGroups
    );

    std::vector<std::shared_ptr<SemanticsConfiguration>> mergeUp;
    std::vector<std::vector<std::shared_ptr<SemanticsConfiguration>>> siblingMergeGroups;
};

using ChildSemanticsConfigurationsDelegate = std::function<ChildSemanticsConfigurationsResult(std::vector<std::shared_ptr<SemanticsConfiguration>>)>;

class ChildSemanticsConfigurationsResultBuilder {
public:
    ChildSemanticsConfigurationsResultBuilder() = default;

    /// Marks the [SemanticsConfiguration] to be merged into the parent semantics
    /// node.
    ///
    /// The [SemanticsConfiguration] will be added to the
    /// [ChildSemanticsConfigurationsResult.mergeUp] that this builder builds.
    void markAsMergeUp(std::shared_ptr<SemanticsConfiguration> config);

    /// Marks a group of [SemanticsConfiguration]s to merge together
    /// and form a sibling [SemanticsNode].
    ///
    /// The group of [SemanticsConfiguration]s will be added to the
    /// [ChildSemanticsConfigurationsResult.siblingMergeGroups] that this builder builds.
    void markAsSiblingMergeGroup(std::vector<std::shared_ptr<SemanticsConfiguration>> configs);

    /// Builds a [ChildSemanticsConfigurationsResult] contains the arrangement.
    ChildSemanticsConfigurationsResult build();
private:
    std::vector<std::shared_ptr<SemanticsConfiguration>> _mergeUp = {};
    std::vector<std::vector<std::shared_ptr<SemanticsConfiguration>>> _siblingMergeGroups = {};
};

class SemanticsSortKey;
class SemanticsHintOverrides;

class SemanticsConfiguration {
public:
    bool isSemanticBoundary() const;
    void setIsSemanticBoundary(bool value);
    // [TODO]
    bool getChildSemanticsConfigurationsDelegate() { return true; }
    
    void setAttributedLabel(AttributedString value);

    void setTextDirection(TextDirection value);

    bool explicitChildNodes = false;

    bool isBlockingUserActions = false;

    void setChildConfigurationsDelegate(std::optional<ChildSemanticsConfigurationsDelegate> value);

    bool tagsChildrenWith(std::shared_ptr<SemanticsTag> tag);

    std::shared_ptr<SemanticsSortKey> getSortKey();
    void setSortKey(std::shared_ptr<SemanticsSortKey> value);

    void setOnTap(std::optional<VoidCallback> value);

    void setOnLongPress(std::optional<VoidCallback> value);

    void setOnScrollLeft(std::optional<VoidCallback> value);

    void setOnScrollRight(std::optional<VoidCallback> value);

    void setOnScrollUp(std::optional<VoidCallback> value);

    void setOnScrollDown(std::optional<VoidCallback> value);
    
    void setIsLink(bool value);

    void setIsHidden(bool value);

    void setIsEnabled(bool value);
    // [TODO]: mock these set function
    void setIsChecked(bool value) {}
    void setIsCheckStateMixed(bool value) {}
    void setIsToggled(bool value) {}
    void setIsSelected(bool value) {}
    void setIsButton(bool value) {}
    void setIsExpanded(bool value) {}
    void setIsSlider(bool value) {}
    void setIsKeyboardKey(bool value) {}
    void setIsHeader(bool value) {}
    void setIsTextField(bool value) {}
    void setIsReadOnly(bool value) {}
    void setIsFocusable(bool value) {}
    void setIsFocused(bool value) {}
    void setIsInMutuallyExclusiveGroup(bool value) {}
    void setIsObscured(bool value) {}
    void setIsMultiline(bool value) {}
    void setIsImage(bool value) {}

    void setIdentifier(const std::string &identifier);
    // [TODO]: mock these set function
    void setAttributedValue(const AttributedString &attributedValue) {}
    void setAttributedIncreasedValue(const AttributedString &attributedIncreasedValue) {}
    void setAttributedDecreasedValue(const AttributedString &attributedDecreasedValue) {}
    void setAttributedHint(const AttributedString &attributedHint) {}
    void setTooltip(const std::string &tooltip) {}
    void setHintOverrides(const SemanticsHintOverrides &value) {}
    void setScopesRoute(bool value) {}
    void setNamesRoute(bool value) {}
    void setLiveRegion(bool value) {}
    void setMaxValueLength(int value) {}
    void setCurrentValueLength(int value) {}
    // [TODO]: SemanticsSortKey do not support now
    void setSortKey(const std::string &value) {}

    // [TODO]: mock this function
    void addTagForChildren(const SemanticsTag &tag) {}

    // [TODO]: mock these set function
    void setOnDismiss(std::optional<VoidCallback> value) {}
    void setOnIncrease(std::optional<VoidCallback> value) {}
    void setOnDecrease(std::optional<VoidCallback> value) {}
    void setOnCopy(std::optional<VoidCallback> value) {}
    void setOnCut(std::optional<VoidCallback> value) {}
    void setOnPaste(std::optional<VoidCallback> value) {}
    void setOnMoveCursorForwardByCharacter(std::optional<MoveCursorHandler> value) {}
    void setOnMoveCursorBackwardByCharacter(std::optional<MoveCursorHandler> value) {}
    void setOnMoveCursorForwardByWord(std::optional<MoveCursorHandler> value) {}
    void setOnMoveCursorBackwardByWord(std::optional<MoveCursorHandler> value) {}
    void setOnSetSelection(std::optional<SetSelectionHandler> value) {}
    void setOnSetText(std::optional<SetTextHandler> value) {}
    void setOnDidGainAccessibilityFocus(std::optional<VoidCallback> value) {}
    void setOnDidLoseAccessibilityFocus(std::optional<VoidCallback> value) {}
    void setCustomSemanticsActions(std::optional<std::vector<VoidCallback>> value) {}

    void _setFlag(SemanticsFlag flag, bool value);

    void setHasImplicitScrolling(bool value);
    void setScrollPosition(const std::optional<double> value);
    void setScrollExtentMax(const std::optional<double> value);
    void setScrollExtentMin(const std::optional<double> value);
    void setScrollChildCount(int64_t value);
    void setScrollIndex(const std::optional<int64_t> value);
    
private:
    bool is_semantic_boundary_ = false;
    AttributedString _attributedLabel;
    TextDirection _textDirection;
    std::optional<ChildSemanticsConfigurationsDelegate> _childConfigurationsDelegate;
    std::set<std::shared_ptr<SemanticsTag>> _tagsForChildren;
    std::shared_ptr<SemanticsSortKey> _sortKey;
    std::optional<VoidCallback> _onTap;
    std::optional<VoidCallback> _onLongPress;
    std::optional<VoidCallback> _onScrollLeft;
    std::optional<VoidCallback> _onScrollRight;
    std::optional<VoidCallback> _onScrollUp;
    std::optional<VoidCallback> _onScrollDown;
    std::optional<double> _scrollPosition;
    std::optional<double> _scrollExtentMax;
    std::optional<double> _scrollExtentMin;
    int64_t _scrollChildCount = -1;
    std::optional<int64_t> _scrollIndex;
    int _flags = 0;
    int _actionsAsBits = 0;
    bool _hasBeenAnnotated = false;
    // [TODO] _actions定义为map类型报错
    // std::map<SemanticsAction, SemanticsActionHandler> _actions;

    void addAction(SemanticsAction action, SemanticsActionHandler& handler);
    void addArgumentlessAction(SemanticsAction action, std::optional<VoidCallback> handler);
    std::string _identifier = "";
};

class SemanticsSortKey {
public:
    explicit SemanticsSortKey(const std::string& name = "");

    const std::string& getName() const;
    virtual bool operator<(const SemanticsSortKey& other) const = 0;

    virtual ~SemanticsSortKey() = default;

private:
    std::string name_;
};

class OrdinalSortKey : public SemanticsSortKey {
public:
    OrdinalSortKey(double order, const std::string& name = "");

    double getOrder() const;
    bool operator<(const SemanticsSortKey& other) const override;

private:
    double order_;
};

class SemanticsOwner {
    public:
    virtual ~SemanticsOwner() = default;
    void performAction(
        int64_t viewId,
        int64_t nodeId,
        std::optional<std::any> arguments=std::nullopt
    ) {}
};

// [TODO]: just mock this class now
class SemanticsHintOverrides : public DiagnosticableTree {
public:
    SemanticsHintOverrides() = default;
    virtual ~SemanticsHintOverrides() = default;
};

class SemanticsProperties : public DiagnosticableTree {
public:
    /// Creates a semantic annotation.
    SemanticsProperties(
        std::optional<bool> enabled = std::nullopt,
        std::optional<bool> checked = std::nullopt,
        std::optional<bool> mixed = std::nullopt,
        std::optional<bool> expanded = std::nullopt,
        std::optional<bool> selected = std::nullopt,
        std::optional<bool> toggled = std::nullopt,
        std::optional<bool> button = std::nullopt,
        std::optional<bool> link = std::nullopt,
        std::optional<bool> header = std::nullopt,
        std::optional<bool> textField = std::nullopt,
        std::optional<bool> slider = std::nullopt,
        std::optional<bool> keyboardKey = std::nullopt,
        std::optional<bool> readOnly = std::nullopt,
        std::optional<bool> focusable = std::nullopt,
        std::optional<bool> focused = std::nullopt,
        std::optional<bool> inMutuallyExclusiveGroup = std::nullopt,
        std::optional<bool> hidden = std::nullopt,
        std::optional<bool> obscured = std::nullopt,
        std::optional<bool> multiline = std::nullopt,
        std::optional<bool> scopesRoute = std::nullopt,
        std::optional<bool> namesRoute = std::nullopt,
        std::optional<bool> image = std::nullopt,
        std::optional<bool> liveRegion = std::nullopt,
        std::optional<int64_t> maxValueLength = std::nullopt,
        std::optional<int64_t> currentValueLength = std::nullopt,
        std::optional<std::string> identifier = std::nullopt,
        std::optional<std::string> label = std::nullopt,
        std::optional<AttributedString> attributedLabel = std::nullopt,
        std::optional<std::string> value = std::nullopt,
        std::optional<AttributedString> attributedValue = std::nullopt,
        std::optional<std::string> increasedValue = std::nullopt,
        std::optional<AttributedString> attributedIncreasedValue = std::nullopt,
        std::optional<std::string> decreasedValue = std::nullopt,
        std::optional<AttributedString> attributedDecreasedValue = std::nullopt,
        std::optional<std::string> hint = std::nullopt,
        std::optional<std::string> tooltip = std::nullopt,
        std::optional<AttributedString> attributedHint = std::nullopt,
        std::optional<SemanticsHintOverrides> hintOverrides = std::nullopt,
        std::optional<TextDirection> textDirection = std::nullopt,
        std::optional<std::string> sortKey = std::nullopt,
        std::optional<std::string> tagForChildren = std::nullopt,
        std::optional<VoidCallback> onTap = std::nullopt,
        std::optional<VoidCallback> onLongPress = std::nullopt,
        std::optional<VoidCallback> onScrollLeft = std::nullopt,
        std::optional<VoidCallback> onScrollRight = std::nullopt,
        std::optional<VoidCallback> onScrollUp = std::nullopt,
        std::optional<VoidCallback> onScrollDown = std::nullopt,
        std::optional<VoidCallback> onIncrease = std::nullopt,
        std::optional<VoidCallback> onDecrease = std::nullopt,
        std::optional<VoidCallback> onCopy = std::nullopt,
        std::optional<VoidCallback> onCut = std::nullopt,
        std::optional<VoidCallback> onPaste = std::nullopt,
        std::optional<MoveCursorHandler> onMoveCursorForwardByCharacter = std::nullopt,
        std::optional<MoveCursorHandler> onMoveCursorBackwardByCharacter = std::nullopt,
        std::optional<MoveCursorHandler> onMoveCursorForwardByWord = std::nullopt,
        std::optional<MoveCursorHandler> onMoveCursorBackwardByWord = std::nullopt,
        std::optional<SetSelectionHandler> onSetSelection = std::nullopt,
        std::optional<SetTextHandler> onSetText = std::nullopt,
        std::optional<VoidCallback> onDidGainAccessibilityFocus = std::nullopt,
        std::optional<VoidCallback> onDidLoseAccessibilityFocus = std::nullopt,
        std::optional<VoidCallback> onDismiss = std::nullopt,
        std::optional<std::vector<VoidCallback>> customSemanticsActions = std::nullopt
    );

    /// If non-null, indicates that this subtree represents something that can be
    /// in an enabled or disabled state.
    ///
    /// For example, a button that a user can currently interact with would set
    /// this field to true. A button that currently does not respond to user
    /// interactions would set this field to false.
    const std::optional<bool> enabled;

    /// If non-null, indicates that this subtree represents a checkbox
    /// or similar widget with a "checked" state, and what its current
    /// state is.
    ///
    /// When the [Checkbox.value] of a tristate Checkbox is null,
    /// indicating a mixed-state, this value shall be false, in which
    /// case, [mixed] will be true.
    ///
    /// This is mutually exclusive with [toggled] and [mixed].
    const std::optional<bool> checked;

    /// If non-null, indicates that this subtree represents a checkbox
    /// or similar widget with a "half-checked" state or similar, and
    /// whether it is currently in this half-checked state.
    ///
    /// This must be null when [Checkbox.tristate] is false, or
    /// when the widget is not a checkbox. When a tristate
    /// checkbox is fully unchecked/checked, this value shall
    /// be false.
    ///
    /// This is mutually exclusive with [checked] and [toggled].
    const std::optional<bool> mixed;

    /// If non-null, indicates that this subtree represents something
    /// that can be in an "expanded" or "collapsed" state.
    ///
    /// For example, if a [SubmenuButton] is opened, this property
    /// should be set to true; otherwise, this property should be
    /// false.
    const std::optional<bool> expanded;

    /// If non-null indicates that this subtree represents something that can be
    /// in a selected or unselected state, and what its current state is.
    ///
    /// The active tab in a tab bar for example is considered "selected", whereas
    /// all other tabs are unselected.
    const std::optional<bool> selected;

    /// If non-null, indicates that this subtree represents a toggle switch
    /// or similar widget with an "on" state, and what its current
    /// state is.
    ///
    /// This is mutually exclusive with [checked] and [mixed].
    const std::optional<bool> toggled;

    /// If non-null, indicates that this subtree represents a button.
    ///
    /// TalkBack/VoiceOver provides users with the hint "button" when a button
    /// is focused.
    const std::optional<bool> button;

    /// If non-null, indicates that this subtree represents a link.
    ///
    /// iOS's VoiceOver provides users with a unique hint when a link is focused.
    /// Android's Talkback will announce a link hint the same way it does a
    /// button.
    const std::optional<bool> link;

    /// If non-null, indicates that this subtree represents a header.
    ///
    /// A header divides into sections. For example, an address book application
    /// might define headers A, B, C, etc. to divide the list of alphabetically
    /// sorted contacts into sections.
    const std::optional<bool> header;

    /// If non-null, indicates that this subtree represents a text field.
    ///
    /// TalkBack/VoiceOver provide special affordances to enter text into a
    /// text field.
    const std::optional<bool> textField;

    /// If non-null, indicates that this subtree represents a slider.
    ///
    /// Talkback/\VoiceOver provides users with the hint "slider" when a
    /// slider is focused.
    const std::optional<bool> slider;

    /// If non-null, indicates that this subtree represents a keyboard key.
    const std::optional<bool> keyboardKey;

    /// If non-null, indicates that this subtree is read only.
    ///
    /// Only applicable when [textField] is true.
    ///
    /// TalkBack/VoiceOver will treat it as non-editable text field.
    const std::optional<bool> readOnly;

    /// If non-null, whether the node is able to hold input focus.
    ///
    /// If [focusable] is set to false, then [focused] must not be true.
    ///
    /// Input focus indicates that the node will receive keyboard events. It is not
    /// to be confused with accessibility focus. Accessibility focus is the
    /// green/black rectangular highlight that TalkBack/VoiceOver draws around the
    /// element it is reading, and is separate from input focus.
    const std::optional<bool> focusable;

    /// If non-null, whether the node currently holds input focus.
    ///
    /// At most one node in the tree should hold input focus at any point in time,
    /// and it should not be set to true if [focusable] is false.
    ///
    /// Input focus indicates that the node will receive keyboard events. It is not
    /// to be confused with accessibility focus. Accessibility focus is the
    /// green/black rectangular highlight that TalkBack/VoiceOver draws around the
    /// element it is reading, and is separate from input focus.
    const std::optional<bool> focused;

    /// If non-null, whether a semantic node is in a mutually exclusive group.
    ///
    /// For example, a radio button is in a mutually exclusive group because only
    /// one radio button in that group can be marked as [checked].
    const std::optional<bool> inMutuallyExclusiveGroup;

    /// If non-null, whether the node is considered hidden.
    ///
    /// Hidden elements are currently not visible on screen. They may be covered
    /// by other elements or positioned outside of the visible area of a viewport.
    ///
    /// Hidden elements cannot gain accessibility focus though regular touch. The
    /// only way they can be focused is by moving the focus to them via linear
    /// navigation.
    ///
    /// Platforms are free to completely ignore hidden elements and new platforms
    /// are encouraged to do so.
    ///
    /// Instead of marking an element as hidden it should usually be excluded from
    /// the semantics tree altogether. Hidden elements are only included in the
    /// semantics tree to work around platform limitations and they are mainly
    /// used to implement accessibility scrolling on iOS.
    const std::optional<bool> hidden;

    /// If non-null, whether [value] should be obscured.
    ///
    /// This option is usually set in combination with [textField] to indicate
    /// that the text field contains a password (or other sensitive information).
    /// Doing so instructs screen readers to not read out the [value].
    const std::optional<bool> obscured;

    /// Whether the [value] is coming from a field that supports multiline text
    /// editing.
    ///
    /// This option is only meaningful when [textField] is true to indicate
    /// whether it's a single-line or multiline text field.
    ///
    /// This option is null when [textField] is false.
    const std::optional<bool> multiline;

    /// If non-null, whether the node corresponds to the root of a subtree for
    /// which a route name should be announced.
    ///
    /// Generally, this is set in combination with
    /// [SemanticsConfiguration.explicitChildNodes], since nodes with this flag
    /// are not considered focusable by Android or iOS.
    ///
    /// See also:
    ///
    ///  * [SemanticsFlag.scopesRoute] for a description of how the announced
    ///    value is selected.
    const std::optional<bool> scopesRoute;

    /// If non-null, whether the node contains the semantic label for a route.
    ///
    /// See also:
    ///
    ///  * [SemanticsFlag.namesRoute] for a description of how the name is used.
    const std::optional<bool> namesRoute;

    /// If non-null, whether the node represents an image.
    ///
    /// See also:
    ///
    ///  * [SemanticsFlag.isImage], for the flag this setting controls.
    const std::optional<bool> image;

    /// If non-null, whether the node should be considered a live region.
    ///
    /// A live region indicates that updates to semantics node are important.
    /// Platforms may use this information to make polite announcements to the
    /// user to inform them of updates to this node.
    ///
    /// An example of a live region is a [SnackBar] widget. On Android and iOS,
    /// live region causes a polite announcement to be generated automatically,
    /// even if the widget does not have accessibility focus. This announcement
    /// may not be spoken if the OS accessibility services are already
    /// announcing something else, such as reading the label of a focused widget
    /// or providing a system announcement.
    ///
    /// See also:
    ///
    ///  * [SemanticsFlag.isLiveRegion], the semantics flag this setting controls.
    ///  * [SemanticsConfiguration.liveRegion], for a full description of a live region.
    const std::optional<bool> liveRegion;

    /// The maximum number of characters that can be entered into an editable
    /// text field.
    ///
    /// For the purpose of this function a character is defined as one Unicode
    /// scalar value.
    ///
    /// This should only be set when [textField] is true. Defaults to null,
    /// which means no limit is imposed on the text field.
    const std::optional<int64_t> maxValueLength;

    /// The current number of characters that have been entered into an editable
    /// text field.
    ///
    /// For the purpose of this function a character is defined as one Unicode
    /// scalar value.
    ///
    /// This should only be set when [textField] is true. Must be set when
    /// [maxValueLength] is set.
    const std::optional<int64_t> currentValueLength;

    /// {@template flutter.semantics.SemanticsProperties.identifier}
    /// Provides an identifier for the semantics node in native accessibility hierarchy.
    ///
    /// This value is not exposed to the users of the app.
    ///
    /// It's usually used for UI testing with tools that work by querying the
    /// native accessibility, like UIAutomator, XCUITest, or Appium.
    ///
    /// On Android, this is used for `AccessibilityNodeInfo.setViewIdResourceName`.
    /// It'll be appear in accessibility hierarchy as `resource-id`.
    ///
    /// On iOS, this will set `UIAccessibilityElement.accessibilityIdentifier`.
    /// {@endtemplate}
    const std::optional<std::string> identifier;

    /// Provides a textual description of the widget.
    ///
    /// If a label is provided, there must either by an ambient [Directionality]
    /// or an explicit [textDirection] should be provided.
    ///
    /// Callers must not provide both [label] and [attributedLabel]. One or both
    /// must be null.
    ///
    /// See also:
    ///
    ///  * [SemanticsConfiguration.label] for a description of how this is exposed
    ///    in TalkBack and VoiceOver.
    ///  * [attributedLabel] for an [AttributedString] version of this property.
    const std::optional<std::string> label;

    /// Provides an [AttributedString] version of textual description of the widget.
    ///
    /// If a [attributedLabel] is provided, there must either by an ambient
    /// [Directionality] or an explicit [textDirection] should be provided.
    ///
    /// Callers must not provide both [label] and [attributedLabel]. One or both
    /// must be null.
    ///
    /// See also:
    ///
    ///  * [SemanticsConfiguration.attributedLabel] for a description of how this
    ///    is exposed in TalkBack and VoiceOver.
    ///  * [label] for a plain string version of this property.
    const std::optional<AttributedString> attributedLabel;

    /// Provides a textual description of the value of the widget.
    ///
    /// If a value is provided, there must either by an ambient [Directionality]
    /// or an explicit [textDirection] should be provided.
    ///
    /// Callers must not provide both [value] and [attributedValue], One or both
    /// must be null.
    ///
    /// See also:
    ///
    ///  * [SemanticsConfiguration.value] for a description of how this is exposed
    ///    in TalkBack and VoiceOver.
    ///  * [attributedLabel] for an [AttributedString] version of this property.
    const std::optional<std::string> value;

    /// Provides an [AttributedString] version of textual description of the value
    /// of the widget.
    ///
    /// If a [attributedValue] is provided, there must either by an ambient
    /// [Directionality] or an explicit [textDirection] should be provided.
    ///
    /// Callers must not provide both [value] and [attributedValue], One or both
    /// must be null.
    ///
    /// See also:
    ///
    ///  * [SemanticsConfiguration.attributedValue] for a description of how this
    ///    is exposed in TalkBack and VoiceOver.
    ///  * [value] for a plain string version of this property.
    const std::optional<AttributedString> attributedValue;

    /// The value that [value] or [attributedValue] will become after a
    /// [SemanticsAction.increase] action has been performed on this widget.
    ///
    /// If a value is provided, [onIncrease] must also be set and there must
    /// either be an ambient [Directionality] or an explicit [textDirection]
    /// must be provided.
    ///
    /// Callers must not provide both [increasedValue] and
    /// [attributedIncreasedValue], One or both must be null.
    ///
    /// See also:
    ///
    ///  * [SemanticsConfiguration.increasedValue] for a description of how this
    ///    is exposed in TalkBack and VoiceOver.
    ///  * [attributedIncreasedValue] for an [AttributedString] version of this
    ///    property.
    const std::optional<std::string> increasedValue;

    /// The [AttributedString] that [value] or [attributedValue] will become after
    /// a [SemanticsAction.increase] action has been performed on this widget.
    ///
    /// If a [attributedIncreasedValue] is provided, [onIncrease] must also be set
    /// and there must either be an ambient [Directionality] or an explicit
    /// [textDirection] must be provided.
    ///
    /// Callers must not provide both [increasedValue] and
    /// [attributedIncreasedValue], One or both must be null.
    ///
    /// See also:
    ///
    ///  * [SemanticsConfiguration.attributedIncreasedValue] for a description of
    ///    how this is exposed in TalkBack and VoiceOver.
    ///  * [increasedValue] for a plain string version of this property.
    const std::optional<AttributedString> attributedIncreasedValue;

    /// The value that [value] or [attributedValue] will become after a
    /// [SemanticsAction.decrease] action has been performed on this widget.
    ///
    /// If a value is provided, [onDecrease] must also be set and there must
    /// either be an ambient [Directionality] or an explicit [textDirection]
    /// must be provided.
    ///
    /// Callers must not provide both [decreasedValue] and
    /// [attributedDecreasedValue], One or both must be null.
    ///
    /// See also:
    ///
    ///  * [SemanticsConfiguration.decreasedValue] for a description of how this
    ///    is exposed in TalkBack and VoiceOver.
    ///  * [attributedDecreasedValue] for an [AttributedString] version of this
    ///    property.
    const std::optional<std::string> decreasedValue;

    /// The [AttributedString] that [value] or [attributedValue] will become after
    /// a [SemanticsAction.decrease] action has been performed on this widget.
    ///
    /// If a [attributedDecreasedValue] is provided, [onDecrease] must also be set
    /// and there must either be an ambient [Directionality] or an explicit
    /// [textDirection] must be provided.
    ///
    /// Callers must not provide both [decreasedValue] and
    /// [attributedDecreasedValue], One or both must be null/// provided.
    ///
    /// See also:
    ///
    ///  * [SemanticsConfiguration.attributedDecreasedValue] for a description of
    ///    how this is exposed in TalkBack and VoiceOver.
    ///  * [decreasedValue] for a plain string version of this property.
    const std::optional<AttributedString> attributedDecreasedValue;

    /// Provides a brief textual description of the result of an action performed
    /// on the widget.
    ///
    /// If a hint is provided, there must either be an ambient [Directionality]
    /// or an explicit [textDirection] should be provided.
    ///
    /// Callers must not provide both [hint] and [attributedHint], One or both
    /// must be null.
    ///
    /// See also:
    ///
    ///  * [SemanticsConfiguration.hint] for a description of how this is exposed
    ///    in TalkBack and VoiceOver.
    ///  * [attributedHint] for an [AttributedString] version of this property.
    const std::optional<std::string> hint;

    /// Provides a textual description of the widget's tooltip.
    ///
    /// In Android, this property sets the `AccessibilityNodeInfo.setTooltipText`.
    /// In iOS, this property is appended to the end of the
    /// `UIAccessibilityElement.accessibilityLabel`.
    ///
    /// If a [tooltip] is provided, there must either by an ambient
    /// [Directionality] or an explicit [textDirection] should be provided.
    const std::optional<std::string> tooltip;

    /// Provides an [AttributedString] version of brief textual description of the
    /// result of an action performed on the widget.
    ///
    /// If a [attributedHint] is provided, there must either by an ambient
    /// [Directionality] or an explicit [textDirection] should be provided.
    ///
    /// Callers must not provide both [hint] and [attributedHint], One or both
    /// must be null.
    ///
    /// See also:
    ///
    ///  * [SemanticsConfiguration.attributedHint] for a description of how this
    ///    is exposed in TalkBack and VoiceOver.
    ///  * [hint] for a plain string version of this property.
    const std::optional<AttributedString> attributedHint;

    /// Provides hint values which override the default hints on supported
    /// platforms.
    ///
    /// On Android, If no hint overrides are used then default [hint] will be
    /// combined with the [label]. Otherwise, the [hint] will be ignored as long
    /// as there as at least one non-null hint override.
    ///
    /// On iOS, these are always ignored and the default [hint] is used instead.
    // [TODO]: final SemanticsHintOverrides? hintOverrides; SemanticsHintOverrides do not support now
    const std::optional<SemanticsHintOverrides> hintOverrides;

    /// The reading direction of the [label], [value], [increasedValue],
    /// [decreasedValue], and [hint].
    ///
    /// Defaults to the ambient [Directionality].
    const std::optional<TextDirection> textDirection;

    /// Determines the position of this node among its siblings in the traversal
    /// sort order.
    ///
    /// This is used to describe the order in which the semantic node should be
    /// traversed by the accessibility services on the platform (e.g. VoiceOver
    /// on iOS and TalkBack on Android).

    // [TODO]: final SemanticsSortKey? sortKey;
    const std::optional<std::string> sortKey;

    /// A tag to be applied to the child [SemanticsNode]s of this widget.
    ///
    /// The tag is added to all child [SemanticsNode]s that pass through the
    /// [RenderObject] corresponding to this widget while looking to be attached
    /// to a parent SemanticsNode.
    ///
    /// Tags are used to communicate to a parent SemanticsNode that a child
    /// SemanticsNode was passed through a particular RenderObject. The parent can
    /// use this information to determine the shape of the semantics tree.
    ///
    /// See also:
    ///
    ///  * [SemanticsConfiguration.addTagForChildren], to which the tags provided
    ///    here will be passed.
    const std::optional<SemanticsTag> tagForChildren;

    /// The handler for [SemanticsAction.tap].
    ///
    /// This is the semantic equivalent of a user briefly tapping the screen with
    /// the finger without moving it. For example, a button should implement this
    /// action.
    ///
    /// VoiceOver users on iOS and TalkBack users on Android *may* trigger this
    /// action by double-tapping the screen while an element is focused.
    ///
    /// Note: different OSes or assistive technologies may decide to interpret
    /// user inputs differently. Some may simulate real screen taps, while others
    /// may call semantics tap. One way to handle taps properly is to provide the
    /// same handler to both gesture tap and semantics tap.
    const std::optional<VoidCallback> onTap;

    /// The handler for [SemanticsAction.longPress].
    ///
    /// This is the semantic equivalent of a user pressing and holding the screen
    /// with the finger for a few seconds without moving it.
    ///
    /// VoiceOver users on iOS and TalkBack users on Android *may* trigger this
    /// action by double-tapping the screen without lifting the finger after the
    /// second tap.
    ///
    /// Note: different OSes or assistive technologies may decide to interpret
    /// user inputs differently. Some may simulate real long presses, while others
    /// may call semantics long press. One way to handle long press properly is to
    /// provide the same handler to both gesture long press and semantics long
    /// press.
    const std::optional<VoidCallback> onLongPress;

    /// The handler for [SemanticsAction.scrollLeft].
    ///
    /// This is the semantic equivalent of a user moving their finger across the
    /// screen from right to left. It should be recognized by controls that are
    /// horizontally scrollable.
    ///
    /// VoiceOver users on iOS can trigger this action by swiping left with three
    /// fingers. TalkBack users on Android can trigger this action by swiping
    /// right and then left in one motion path. On Android, [onScrollUp] and
    /// [onScrollLeft] share the same gesture. Therefore, only on of them should
    /// be provided.
    const std::optional<VoidCallback> onScrollLeft;

    /// The handler for [SemanticsAction.scrollRight].
    ///
    /// This is the semantic equivalent of a user moving their finger across the
    /// screen from left to right. It should be recognized by controls that are
    /// horizontally scrollable.
    ///
    /// VoiceOver users on iOS can trigger this action by swiping right with three
    /// fingers. TalkBack users on Android can trigger this action by swiping
    /// left and then right in one motion path. On Android, [onScrollDown] and
    /// [onScrollRight] share the same gesture. Therefore, only on of them should
    /// be provided.
    const std::optional<VoidCallback> onScrollRight;

    /// The handler for [SemanticsAction.scrollUp].
    ///
    /// This is the semantic equivalent of a user moving their finger across the
    /// screen from bottom to top. It should be recognized by controls that are
    /// vertically scrollable.
    ///
    /// VoiceOver users on iOS can trigger this action by swiping up with three
    /// fingers. TalkBack users on Android can trigger this action by swiping
    /// right and then left in one motion path. On Android, [onScrollUp] and
    /// [onScrollLeft] share the same gesture. Therefore, only on of them should
    /// be provided.
    const std::optional<VoidCallback> onScrollUp;

    /// The handler for [SemanticsAction.scrollDown].
    ///
    /// This is the semantic equivalent of a user moving their finger across the
    /// screen from top to bottom. It should be recognized by controls that are
    /// vertically scrollable.
    ///
    /// VoiceOver users on iOS can trigger this action by swiping down with three
    /// fingers. TalkBack users on Android can trigger this action by swiping
    /// left and then right in one motion path. On Android, [onScrollDown] and
    /// [onScrollRight] share the same gesture. Therefore, only on of them should
    /// be provided.
    const std::optional<VoidCallback> onScrollDown;

    /// The handler for [SemanticsAction.increase].
    ///
    /// This is a request to increase the value represented by the widget. For
    /// example, this action might be recognized by a slider control.
    ///
    /// If a [value] is set, [increasedValue] must also be provided and
    /// [onIncrease] must ensure that [value] will be set to [increasedValue].
    ///
    /// VoiceOver users on iOS can trigger this action by swiping up with one
    /// finger. TalkBack users on Android can trigger this action by pressing the
    /// volume up button.
    const std::optional<VoidCallback> onIncrease;

    /// The handler for [SemanticsAction.decrease].
    ///
    /// This is a request to decrease the value represented by the widget. For
    /// example, this action might be recognized by a slider control.
    ///
    /// If a [value] is set, [decreasedValue] must also be provided and
    /// [onDecrease] must ensure that [value] will be set to [decreasedValue].
    ///
    /// VoiceOver users on iOS can trigger this action by swiping down with one
    /// finger. TalkBack users on Android can trigger this action by pressing the
    /// volume down button.
    const std::optional<VoidCallback> onDecrease;

    /// The handler for [SemanticsAction.copy].
    ///
    /// This is a request to copy the current selection to the clipboard.
    ///
    /// TalkBack users on Android can trigger this action from the local context
    /// menu of a text field, for example.
    const std::optional<VoidCallback> onCopy;

    /// The handler for [SemanticsAction.cut].
    ///
    /// This is a request to cut the current selection and place it in the
    /// clipboard.
    ///
    /// TalkBack users on Android can trigger this action from the local context
    /// menu of a text field, for example.
    const std::optional<VoidCallback> onCut;

    /// The handler for [SemanticsAction.paste].
    ///
    /// This is a request to paste the current content of the clipboard.
    ///
    /// TalkBack users on Android can trigger this action from the local context
    /// menu of a text field, for example.
    const std::optional<VoidCallback> onPaste;

    /// The handler for [SemanticsAction.moveCursorForwardByCharacter].
    ///
    /// This handler is invoked when the user wants to move the cursor in a
    /// text field forward by one character.
    ///
    /// TalkBack users can trigger this by pressing the volume up key while the
    /// input focus is in a text field.
    const std::optional<MoveCursorHandler> onMoveCursorForwardByCharacter;

    /// The handler for [SemanticsAction.moveCursorBackwardByCharacter].
    ///
    /// This handler is invoked when the user wants to move the cursor in a
    /// text field backward by one character.
    ///
    /// TalkBack users can trigger this by pressing the volume down key while the
    /// input focus is in a text field.
    const std::optional<MoveCursorHandler> onMoveCursorBackwardByCharacter;

    /// The handler for [SemanticsAction.moveCursorForwardByWord].
    ///
    /// This handler is invoked when the user wants to move the cursor in a
    /// text field backward by one word.
    ///
    /// TalkBack users can trigger this by pressing the volume down key while the
    /// input focus is in a text field.
    const std::optional<MoveCursorHandler> onMoveCursorForwardByWord;

    /// The handler for [SemanticsAction.moveCursorBackwardByWord].
    ///
    /// This handler is invoked when the user wants to move the cursor in a
    /// text field backward by one word.
    ///
    /// TalkBack users can trigger this by pressing the volume down key while the
    /// input focus is in a text field.
    const std::optional<MoveCursorHandler> onMoveCursorBackwardByWord;

    /// The handler for [SemanticsAction.setSelection].
    ///
    /// This handler is invoked when the user either wants to change the currently
    /// selected text in a text field or change the position of the cursor.
    ///
    /// TalkBack users can trigger this handler by selecting "Move cursor to
    /// beginning/end" or "Select all" from the local context menu.
    const std::optional<SetSelectionHandler> onSetSelection;

    /// The handler for [SemanticsAction.setText].
    ///
    /// This handler is invoked when the user wants to replace the current text in
    /// the text field with a new text.
    ///
    /// Voice access users can trigger this handler by speaking "type <text>" to
    /// their Android devices.
    const std::optional<SetTextHandler> onSetText;

    /// The handler for [SemanticsAction.didGainAccessibilityFocus].
    ///
    /// This handler is invoked when the node annotated with this handler gains
    /// the accessibility focus. The accessibility focus is the
    /// green (on Android with TalkBack) or black (on iOS with VoiceOver)
    /// rectangle shown on screen to indicate what element an accessibility
    /// user is currently interacting with.
    ///
    /// The accessibility focus is different from the input focus. The input focus
    /// is usually held by the element that currently responds to keyboard inputs.
    /// Accessibility focus and input focus can be held by two different nodes!
    ///
    /// See also:
    ///
    ///  * [onDidLoseAccessibilityFocus], which is invoked when the accessibility
    ///    focus is removed from the node.
    ///  * [FocusNode], [FocusScope], [FocusManager], which manage the input focus.
    const std::optional<VoidCallback> onDidGainAccessibilityFocus;

    /// The handler for [SemanticsAction.didLoseAccessibilityFocus].
    ///
    /// This handler is invoked when the node annotated with this handler
    /// loses the accessibility focus. The accessibility focus is
    /// the green (on Android with TalkBack) or black (on iOS with VoiceOver)
    /// rectangle shown on screen to indicate what element an accessibility
    /// user is currently interacting with.
    ///
    /// The accessibility focus is different from the input focus. The input focus
    /// is usually held by the element that currently responds to keyboard inputs.
    /// Accessibility focus and input focus can be held by two different nodes!
    ///
    /// See also:
    ///
    ///  * [onDidGainAccessibilityFocus], which is invoked when the node gains
    ///    accessibility focus.
    ///  * [FocusNode], [FocusScope], [FocusManager], which manage the input focus.
    const std::optional<VoidCallback> onDidLoseAccessibilityFocus;

    /// The handler for [SemanticsAction.dismiss].
    ///
    /// This is a request to dismiss the currently focused node.
    ///
    /// TalkBack users on Android can trigger this action in the local context
    /// menu, and VoiceOver users on iOS can trigger this action with a standard
    /// gesture or menu option.
    const std::optional<VoidCallback> onDismiss;

    /// A map from each supported [CustomSemanticsAction] to a provided handler.
    ///
    /// The handler associated with each custom action is called whenever a
    /// semantics action of type [SemanticsAction.customAction] is received. The
    /// provided argument will be an identifier used to retrieve an instance of
    /// a custom action which can then retrieve the correct handler from this map.
    ///
    /// See also:
    ///
    ///  * [CustomSemanticsAction], for an explanation of custom actions.
    // [TODO]: final Map<CustomSemanticsAction, VoidCallback>? customSemanticsActions;
    const std::optional<std::vector<VoidCallback>> customSemanticsActions;

    // [TODO]: debug do not support now
    // void debugFillProperties(DiagnosticPropertiesBuilder properties);

    // [TODO]: debug do not support now
    // String toStringShort();

private:
};

}

#endif  // SEMANTICS_H
