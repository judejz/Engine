#ifndef SEMANTICS_H
#define SEMANTICS_H

#include <string>
#include <vector>
#include <cassert>
#include <iostream>
#include "flutter/lib/ui/semantics.h"
#include "flutter/lib/semantics/semantics_event.h"

namespace keels {

/// [TODO]
/// Signature for the [SemanticsConfiguration.childConfigurationsDelegate].
///
/// The input list contains all [SemanticsConfiguration]s that rendering
/// children want to merge upward. One can tag a render child with a
/// [SemanticsTag] and look up its [SemanticsConfiguration]s through
/// [SemanticsConfiguration.tagsChildrenWith].
///
/// The return value is the arrangement of these configs, including which
/// configs continue to merge upward and which configs form sibling merge group.
///
/// Use [ChildSemanticsConfigurationsResultBuilder] to generate the return
/// value.
using ChildSemanticsConfigurationsDelegate = std::function<void()>;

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
    AttributedString(const std::string& str, const std::vector<StringAttribute*>& attrs = {});

    const std::string& getString() const;
    const std::vector<StringAttribute*>& getAttributes() const;

private:
    std::string string_;
    std::vector<StringAttribute*> attributes_;
};

class SemanticsTag {
public:
    explicit SemanticsTag(const std::string& name);

    const std::string& getName() const;

private:
    std::string name_;
};

class SemanticsConfiguration {
public:
    bool isSemanticBoundary() const;
    void setSemanticBoundary(bool value);
    // [TODO]
    bool getChildSemanticsConfigurationsDelegate() { return true; }

private:
    bool is_semantic_boundary_ = false;
};

class SemanticsSortKey {
public:
    explicit SemanticsSortKey(const std::string& name = "");

    const std::string& getName() const;
    virtual bool operator<(const SemanticsSortKey& other) const = 0;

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
};

class SemanticsNode {
    public:
    virtual ~SemanticsNode() = default;
    bool isMergedIntoParent() {
        return false;
    }
    void sendEvent(const SemanticsEvent& semanticsEvent) {}
    void sendSemanticsEvent(const SemanticsEvent& semanticsEvent) {}
    int getId() {return 0;}
};
}

#endif  // SEMANTICS_H
