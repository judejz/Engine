#include <limits>
#include "semantics.h"

namespace keels {
// SemanticsTag 类实现
SemanticsTag::SemanticsTag(const std::string& name) : name_(name) {}

const std::string& SemanticsTag::getName() const {
    return name_;
}

// AttributedString 类实现
AttributedString::AttributedString(const std::string& str, const std::vector<StringAttribute>& attrs)
    : string_(str), attributes_(attrs) {
    assert(!string_.empty() || attributes_.empty());
    for (size_t i = 0; i < attributes_.size(); ++i) {
        assert(string_.length() >= attributes_[i].getRange().start &&
        string_.length() >= attributes_[i].getRange().end &&
               "The range in attribute is outside of the string.");
    }
}


const std::string& AttributedString::getString() const {
    return string_;
}

const std::vector<StringAttribute>& AttributedString::getAttributes() const {
    return attributes_;
}

// SemanticsConfiguration 类实现
bool SemanticsConfiguration::isSemanticBoundary() const {
    return is_semantic_boundary_;
}

void SemanticsConfiguration::setSemanticBoundary(bool value) {
    is_semantic_boundary_ = value;
}

// SemanticsSortKey 类实现
SemanticsSortKey::SemanticsSortKey(const std::string& name) : name_(name) {}

const std::string& SemanticsSortKey::getName() const {
    return name_;
}

// OrdinalSortKey 类实现
OrdinalSortKey::OrdinalSortKey(double order, const std::string& name)
    : SemanticsSortKey(name), order_(order) {
    assert(order > -std::numeric_limits<double>::infinity());
    assert(order < std::numeric_limits<double>::infinity());
}

double OrdinalSortKey::getOrder() const {
    return order_;
}

bool OrdinalSortKey::operator<(const SemanticsSortKey& other) const {
    const OrdinalSortKey& other_key = static_cast<const OrdinalSortKey&>(other);
    return this->order_ < other_key.order_;
}
}
