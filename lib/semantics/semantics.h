#ifndef SEMANTICS_H
#define SEMANTICS_H

#include <any>
#include <map>
#include <string>
#include <vector>
#include <cassert>
#include <iostream>
#include <functional>
#include "flutter/lib/ui/semantics.h"
#include "flutter/lib/semantics/semantics_event.h"
#include "flutter/lib/ui/platform_dispatcher.h"
#include "semantics_event.h"
#include "flutter/lib/foundation/key.h"
#include "flutter/lib/ui/semantics.h"

namespace keels {

using SemanticsActionHandler = std::function<void(std::any)>;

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

    std::set<SemanticsTag> tags;
    std::optional<Rect> parentPaintClipRect;
    static std::shared_ptr<SemanticsConfiguration> _kEmptyConfig;
    std::shared_ptr<Key> key;

private:
    Rect _rect;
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

class SemanticsConfiguration {
public:
    bool isSemanticBoundary() const;
    void setIsSemanticBoundary(bool value);
    // [TODO]
    bool getChildSemanticsConfigurationsDelegate() { return true; }
    
    void setAttributedLabel(AttributedString value);

    void setTextDirection(TextDirection value);

    bool explicitChildNodes = false;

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

    void _setFlag(SemanticsFlag flag, bool value);
    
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
    int _flags = 0;
    int _actionsAsBits = 0;
    bool _hasBeenAnnotated = false;
    // std::map<SemanticsAction, SemanticsActionHandler> _actions;

    void addAction(SemanticsAction action, SemanticsActionHandler handler);
    void addArgumentlessAction(SemanticsAction action, std::optional<VoidCallback> handler);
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
}

#endif  // SEMANTICS_H
