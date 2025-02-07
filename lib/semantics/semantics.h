#ifndef SEMANTICS_H
#define SEMANTICS_H

#include <string>
#include <vector>
#include <cassert>
#include <iostream>

namespace keels {
// 用于表示字符串的范围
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

// 用于表示字符串属性的类
class StringAttribute {
public:
    Range range;
    std::string style;

    StringAttribute(const Range& range, const std::string& style)
        : range(range), style(style) {}

    const Range& getRange() const { return range; }
    const std::string& getStyle() const { return style; }

    void print() const {
        range.print();
        std::cout << "Style: " << style << std::endl;
    }
};

// 表示带有属性的字符串
class AttributedString {
public:
    AttributedString(const std::string& str, const std::vector<StringAttribute>& attrs = {});

    const std::string& getString() const;
    const std::vector<StringAttribute>& getAttributes() const;

private:
    std::string string_;
    std::vector<StringAttribute> attributes_;
};

// 用于表示语义标签的类
class SemanticsTag {
public:
    explicit SemanticsTag(const std::string& name);

    const std::string& getName() const;

private:
    std::string name_;
};

// 用于表示语义配置的类
class SemanticsConfiguration {
public:
    bool isSemanticBoundary() const;
    void setSemanticBoundary(bool value);

private:
    bool is_semantic_boundary_ = false;
};

// 用于排序的抽象类
class SemanticsSortKey {
public:
    explicit SemanticsSortKey(const std::string& name = "");

    const std::string& getName() const;
    virtual bool operator<(const SemanticsSortKey& other) const = 0;

private:
    std::string name_;
};

// 用于表示带有顺序的语义排序键的类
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
