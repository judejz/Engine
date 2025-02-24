#ifndef SEMANTICS_H
#define SEMANTICS_H

#include <string>
#include <vector>
#include <cassert>
#include <iostream>
#include "flutter/lib/ui/semantics.h"

namespace keels {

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

// class StringAttribute {
// public:
//     Range range;
//     std::string style;

//     StringAttribute(const Range& range, const std::string& style)
//         : range(range), style(style) {}

//     const Range& getRange() const { return range; }
//     const std::string& getStyle() const { return style; }

//     void print() const {
//         range.print();
//         std::cout << "Style: " << style << std::endl;
//     }
// };

class AttributedString {
public:
    AttributedString(const std::string& str, const std::vector<StringAttribute>& attrs = {});

    const std::string& getString() const;
    const std::vector<StringAttribute>& getAttributes() const;

private:
    std::string string_;
    std::vector<StringAttribute> attributes_;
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
    // TODO FIXME temporaliy add this
    double getElevation() {return 0.0;};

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
}

#endif  // SEMANTICS_H
