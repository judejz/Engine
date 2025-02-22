#ifndef FLUTTER_LIB_FOUNDATION_DIAGNOSTICS_H_
#define FLUTTER_LIB_FOUNDATION_DIAGNOSTICS_H_

#include "constants.h"
#include "debug.h"
#include "utils.h"
#include "flutter/lib/base/clamp.h"

#include <string>
#include <iostream>
#include <sstream>
#include <optional>
#include <vector>
#include <cassert>
#include <map>
#include <algorithm>
#include <any>
#include <memory>
#include <cmath>
#include <iomanip>
#include <variant>
#include <regex>

namespace keels {
    enum class DiagnosticLevel {
        // Diagnostics that should not be shown.
        HIDDEN,
        
        // A diagnostic that is likely to be low value but where the diagnostic display is just as high quality as a diagnostic with a higher level.
        FINE,
        
        // Diagnostics that should only be shown when performing fine grained debugging of an object.
        DEBUG,

        // Interesting diagnostics that should be typically shown.
        INFO,

        // Very important diagnostics that indicate problematic property values.
        WARNING,

        // Diagnostics that provide a hint about best practices.
        HINT,

        // Diagnostics that summarize other diagnostics present.
        SUMMARY,

        // Diagnostics that indicate errors or unexpected conditions.
        ERROR,

        // Special level indicating that no diagnostics should be shown.
        OFF
    };

    enum class DiagnosticsTreeStyle {
        // A style that does not display the tree, for release mode.
        NONE,

        // Sparse style for displaying trees.
        SPARSE,

        // Connects a node to its parent with a dashed line.
        OFF_STAGE,

        // Slightly more compact version of the [sparse] style.
        DENSE,

        // Style that enables transitioning from nodes of one style to children of another.
        TRANSITION,

        // Style for displaying content describing an error.
        ERROR,

        // Render the tree just using whitespace without connecting parents to children using lines.
        WHITESPACE,

        // Render the tree without indenting children at all.
        FLAT,

        // Render the tree on a single line without showing children.
        SINGLE_LINE,

        // Render the tree using a style appropriate for properties that are part of an error message.
        ERROR_PROPERTY,

        // Render only the immediate properties of a node instead of the full tree.
        SHALLOW,

        // Render only the children of a node truncating before the tree becomes too large.
        TRUNCATE_CHILDREN
    };
 
    class TextTreeConfiguration {
    public:
        struct TextTreeConfigParams {
            std::string prefixLineOne;
            std::string prefixOtherLines;
            std::string prefixLastChildLineOne;
            std::string prefixOtherLinesRootNode;
            std::string linkCharacter;
            std::string propertyPrefixIfChildren;
            std::string propertyPrefixNoChildren;
            std::string lineBreak = "\n";        
            bool lineBreakProperties = true;
            std::string afterName = ":";
            std::string afterDescriptionIfBody = "";
            std::string afterDescription = "";
            std::string beforeProperties = "";
            std::string afterProperties = "";
            std::string mandatoryAfterProperties = "";
            std::string propertySeparator = "";
            std::string bodyIndent = "";
            std::string footer = "";
            bool showChildren = true;
            bool addBlankLineIfNoChildren = true;
            bool isNameOnOwnLine = false;
            bool isBlankLineBetweenPropertiesAndChildren = true;
            std::string beforeName = "";
            std::string suffixLineOne = "";
            std::string mandatoryFooter = "";
        };

        TextTreeConfiguration(const TextTreeConfigParams& params);

        // member
        std::string prefixLineOne;
        std::string prefixOtherLines;
        std::string prefixLastChildLineOne;
        std::string prefixOtherLinesRootNode;
        std::string linkCharacter;
        std::string propertyPrefixIfChildren;
        std::string propertyPrefixNoChildren;
        std::string lineBreak;        
        bool lineBreakProperties;
        std::string afterName;
        std::string afterDescriptionIfBody;
        std::string afterDescription;
        std::string beforeProperties;
        std::string afterProperties;
        std::string mandatoryAfterProperties;
        std::string propertySeparator;
        std::string bodyIndent;
        std::string footer;
        bool showChildren;
        bool addBlankLineIfNoChildren;
        bool isNameOnOwnLine;
        bool isBlankLineBetweenPropertiesAndChildren;
        std::string beforeName;
        std::string suffixLineOne;
        std::string mandatoryFooter;
        std::string childLinkSpace;
    };

    extern TextTreeConfiguration sparseTextConfiguration;
    extern TextTreeConfiguration dashedTextConfiguration;
    extern TextTreeConfiguration denseTextConfiguration;
    extern TextTreeConfiguration transitionTextConfiguration;
    extern TextTreeConfiguration errorTextConfiguration;
    extern TextTreeConfiguration whitespaceTextConfiguration;
    extern TextTreeConfiguration flatTextConfiguration;
    extern TextTreeConfiguration singleLineTextConfiguration;
    extern TextTreeConfiguration errorPropertyTextConfiguration;
    extern TextTreeConfiguration shallowTextConfiguration;

    enum class WordWrapParseMode {
        IN_SPACE,
        IN_WORD,
        AT_BREAK
    };

    // Returns a 5 character long hexadecimal string generated from
    // [Object.hashCode]'s 20 least-significant bits.
    template <typename T>
    std::string shortHash(const std::optional<T>& object) {
        if (!object.has_value()) {
            return "00000";
        }

        std::hash<T> hasher;
        std::size_t hashCode = hasher(*object);

        std::size_t mask = (1ULL << 20) - 1;
        hashCode &= mask;

        std::stringstream ss;
        ss << std::hex << std::setw(5) << std::setfill('0') << hashCode;
        
        return ss.str();
    }

    // TODO getRuntimeType
    // template <typename T>
    // std::string describeIdentity(const std::optional<T>& object) {
    //     return objectRuntimeType<T>(object, "<optimized out>") + "#" + shortHash<T>(object);
    // }

    bool isSingleLine(std::optional<DiagnosticsTreeStyle> style);

    class PrefixedStringBuilder {
    public:
        PrefixedStringBuilder(
            const std::string& prefixLineOne, 
            const std::optional<std::string>& prefixOtherLines, 
            const std::optional<int64_t>& wrapWidth
        ) : prefixLineOne(prefixLineOne), wrapWidth(wrapWidth), prefixOtherLines_(prefixOtherLines) {}

        std::optional<std::string> getPrefixOtherLines();
        void setPrefixOtherLines(const std::optional<std::string>& prefix);       
        void incrementPrefixOtherLines(const std::string& suffix, bool updateCurrentLine);
        bool getRequiresMultipleLines();
        bool isCurrentLineEmpty();
        void write(const std::string& s, bool allowWrap = false);
        std::optional<std::string> getCurrentPrefix(bool firstLine);
        void writeRawLines(const std::string& lines);
        void writeStretched(const std::string& text, int64_t targetLineLength);
        std::string build();
        
        // member
        std::string prefixLineOne;
        std::optional<int64_t> wrapWidth;

    private:
        void finalizeLine(bool addTrailingLineBreak);
        void updatePrefix();
        void writeLine(const std::string& line, bool includeLineBreak, bool firstLine);

        // static
        static std::vector<std::string> wordWrapLine(
            const std::string& message, 
            const std::vector<int64_t>& wrapRanges, 
            int64_t width, 
            int64_t startOffset = 0, 
            int64_t otherLineOffset = 0
        );

        // member
        std::optional<std::string> prefixOtherLines_;
        std::optional<std::string> nextPrefixOtherLines_;
        std::ostringstream buffer_;
        std::ostringstream currentLine_;
        std::vector<int64_t> wrappableRanges_ = {};
        int64_t numLines_ = 0;
    };

    class NoDefaultValue {
    public:
        NoDefaultValue() = default;
        virtual ~NoDefaultValue() = default;

        std::string toString();
    };

    extern const std::any kNoDefaultValue;

    template <typename T>
    using ComputePropertyValueCallback = std::function<std::optional<T>()>;

    class DiagnosticsNode;
    class DiagnosticsSerializationDelegate;
    template <typename T> class DiagnosticsProperty;
    template <> class DiagnosticsProperty<void>;
    class DiagnosticableTree;
    class DiagnosticableTreeNode;
    class Diagnosticable;
    class DiagnosticPropertiesBuilder;


    class TextTreeRenderer {
    public:
        TextTreeRenderer(
            DiagnosticLevel minLevel = DiagnosticLevel::DEBUG, 
            int64_t wrapWidth = 100, 
            int64_t wrapWidthProperties = 65,
            int64_t maxDescendentsTruncatableNode = -1
        ) : wrapWidth_(wrapWidth),
            wrapWidthProperties_(wrapWidthProperties),
            minLevel_(minLevel),
            maxDescendentsTruncatableNode_(maxDescendentsTruncatableNode) {}
        
        std::string render(
            const std::shared_ptr<DiagnosticsNode>& node,
            const std::string& prefixLineOne = "",
            const std::optional<std::string>& prefixOtherLines = std::nullopt,
            const std::shared_ptr<TextTreeConfiguration>& parentConfiguration = nullptr
        );

    private:
        std::shared_ptr<TextTreeConfiguration> childTextConfiguration(
            const std::shared_ptr<DiagnosticsNode>& child,  
            const std::shared_ptr<TextTreeConfiguration>& textStyle
        );
        std::string debugRender(
            const std::shared_ptr<DiagnosticsNode>& node, 
            const std::string& prefixLineOne = "", 
            const std::optional<std::string>& prefixOtherLines = std::nullopt, 
            const std::shared_ptr<TextTreeConfiguration>& parentConfiguration = nullptr
        );

        // member
        int64_t wrapWidth_;
        int64_t wrapWidthProperties_;
        DiagnosticLevel minLevel_;
        int64_t maxDescendentsTruncatableNode_;
    };

    // mixin
    class Diagnosticable {
    public:
        Diagnosticable() = default;
        virtual ~Diagnosticable() = default;
    
        virtual std::string getType();
        std::string toStringShort();
        std::string toString(DiagnosticLevel minLevel = DiagnosticLevel::INFO);
        std::shared_ptr<DiagnosticsNode> toDiagnosticsNode(
            const std::optional<std::string>& name = std::nullopt,
            const std::optional<DiagnosticsTreeStyle>& style = std::nullopt
        );
        void debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties);
    };

    class DiagnosticableTree : public Diagnosticable {
    public:
        DiagnosticableTree() = default;

        std::string toStringShallow(
            const std::string& joiner = ", ",
            DiagnosticLevel minLevel = DiagnosticLevel::DEBUG
        );

        std::string toStringDeep(
            const std::string& prefixLineOne = "",
            const std::optional<std::string>& prefixOtherLines = std::nullopt,
            DiagnosticLevel minLevel = DiagnosticLevel::DEBUG
        );

        std::string toStringShort();

        std::shared_ptr<DiagnosticsNode> toDiagnosticsNode(
            const std::optional<std::string>& name = std::nullopt,
            std::optional<DiagnosticsTreeStyle> style = std::nullopt
        );

        std::vector<std::shared_ptr<DiagnosticsNode>> debugDescribeChildren();
    };

    class DiagnosticableTreeMixin : public DiagnosticableTree {
    public:
        DiagnosticableTreeMixin() = default;
        virtual ~DiagnosticableTreeMixin() = default;

        std::string toString(DiagnosticLevel minLevel = DiagnosticLevel::INFO);
        std::string toStringShallow(
            const std::string& joiner = ", ",
            DiagnosticLevel minLevel = DiagnosticLevel::DEBUG
        );
        std::string toStringDeep(
            const std::string& prefixLineOne = "",
            const std::optional<std::string>& prefixOtherLines = std::nullopt,
            DiagnosticLevel minLevel = DiagnosticLevel::DEBUG
        );
        std::string toStringShort();
        std::shared_ptr<DiagnosticsNode> toDiagnosticsNode(
            const std::optional<std::string>& name = std::nullopt,
            std::optional<DiagnosticsTreeStyle> style = std::nullopt
        );
        std::vector<std::shared_ptr<DiagnosticsNode>> debugDescribeChildren();
        void debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties);

    };

    
    class DiagnosticsNode {
    public:
       DiagnosticsNode(
           const std::optional<std::string>& name,
           const std::optional<DiagnosticsTreeStyle>& style,
           bool showName = true,
           bool showSeparator = true,
           const std::optional<std::string>& linePrefix = std::nullopt
       ) : name(name), showSeparator(showSeparator), showName(showName), linePrefix(linePrefix), style(style) {
           assert([&](){
               auto result = !name.has_value() || name.value().empty() || name.value().back() != ':';
               if (!result) {
                   std::cerr << "Names of diagnostic nodes must not end with colons.\n"
                       << "name:\n"
                       << (name.has_value() ? name.value() : "null")
                       << std::endl;
               }
               return result;
           }());
       }

        bool isFiltered(DiagnosticLevel minLevel);
        std::optional<std::map<std::string, std::string>> toTimelineArguments();
        std::shared_ptr<TextTreeConfiguration> getTextTreeConfiguration();
        std::string toStringDeep(
            const std::string& prefixLineOne = "",
            const std::optional<std::string>& prefixOtherLines = std::nullopt,
            const std::shared_ptr<TextTreeConfiguration>& parentConfiguration = nullptr,
            const DiagnosticLevel minLevel = DiagnosticLevel::DEBUG
        );

        virtual ~DiagnosticsNode() = default;

        virtual DiagnosticLevel getLevel();
        virtual std::optional<std::string> getEmptyBodyDescription();
        virtual bool getAllowWrap();
        virtual bool getAllowNameWrap();
        virtual bool getAllowTruncate();
        virtual std::map<std::string, std::optional<std::any>> toJsonMap(
            const std::shared_ptr<DiagnosticsSerializationDelegate>& delegate);
        virtual std::string toString(
            const std::shared_ptr<TextTreeConfiguration>& parentConfiguration=nullptr,
            const DiagnosticLevel minLevel = DiagnosticLevel::INFO
        );
        
        virtual std::string getType();

        virtual std::string toDescription(const std::shared_ptr<TextTreeConfiguration>& parentConfiguration = nullptr);
        virtual std::optional<std::any> getValue();
        virtual std::vector<std::shared_ptr<DiagnosticsNode>> getProperties();
        virtual std::vector<std::shared_ptr<DiagnosticsNode>> getChildren();

        static std::shared_ptr<DiagnosticsProperty<void>> message(
            const std::string& message,
            DiagnosticsTreeStyle style = DiagnosticsTreeStyle::SINGLE_LINE,
            DiagnosticLevel level = DiagnosticLevel::INFO,
            bool allowWrap = true
        );

        static std::vector<std::map<std::string, std::optional<std::any>>> toJsonList(
            const std::optional<std::vector<std::shared_ptr<DiagnosticsNode>>>& nodes,
            const std::shared_ptr<DiagnosticsNode>& parent,
            const std::shared_ptr<DiagnosticsSerializationDelegate>& delegate
        );

       // member
       std::optional<std::string> name;
       bool showSeparator;
       bool showName;
       std::optional<std::string> linePrefix;
       std::optional<DiagnosticsTreeStyle> style;

   private:
       std::string getSeparator();
    };

    class DiagnosticsSerializationDelegate {
    public:
        virtual ~DiagnosticsSerializationDelegate() = default;

        virtual std::map<std::string, std::optional<std::any>> additionalNodeProperties(const std::shared_ptr<DiagnosticsNode>& node) = 0;
        virtual std::vector<std::shared_ptr<DiagnosticsNode>> filterChildren(
            const std::vector<std::shared_ptr<DiagnosticsNode>>& nodes,
            const std::shared_ptr<DiagnosticsNode>& owner
        ) = 0;
        virtual std::vector<std::shared_ptr<DiagnosticsNode>> filterProperties(
            const std::vector<std::shared_ptr<DiagnosticsNode>>& nodes,
            const std::shared_ptr<DiagnosticsNode>& owner
        ) = 0;
        virtual std::vector<std::shared_ptr<DiagnosticsNode>> truncateNodesList(
            const std::vector<std::shared_ptr<DiagnosticsNode>>& nodes,
            const std::shared_ptr<DiagnosticsNode>& owner
        ) = 0;
        virtual std::shared_ptr<DiagnosticsSerializationDelegate> delegateForNode(const std::shared_ptr<DiagnosticsNode>& node) = 0;

        virtual int getSubtreeDepth() = 0;
        virtual bool getIncludeProperties() = 0;
        virtual bool getExpandPropertyValues() = 0;
        virtual std::shared_ptr<DiagnosticsSerializationDelegate> copyWith(int64_t subtreeDepth = 0, bool includeProperties = false) = 0;

        static std::shared_ptr<DiagnosticsSerializationDelegate> create(int64_t subtreeDepth = 0, bool includeProperties = false);
    };
    
    class DefaultDiagnosticsSerializationDelegate : public DiagnosticsSerializationDelegate {
    public:
        DefaultDiagnosticsSerializationDelegate(int64_t subtreeDepth = 0, bool includeProperties = false)
            : subtreeDepth(subtreeDepth), includeProperties(includeProperties) {}

        std::map<std::string, std::optional<std::any>> additionalNodeProperties(const std::shared_ptr<DiagnosticsNode>& node) override;
        std::shared_ptr<DiagnosticsSerializationDelegate> delegateForNode(const std::shared_ptr<DiagnosticsNode>& node) override;
        bool getExpandPropertyValues() override;
        int getSubtreeDepth() override;
        bool getIncludeProperties() override;
        std::vector<std::shared_ptr<DiagnosticsNode>> filterChildren(
            const std::vector<std::shared_ptr<DiagnosticsNode>>& nodes,
            const std::shared_ptr<DiagnosticsNode>& owner
        ) override;
        std::vector<std::shared_ptr<DiagnosticsNode>> filterProperties(
            const std::vector<std::shared_ptr<DiagnosticsNode>>& nodes,
            const std::shared_ptr<DiagnosticsNode>& owner
        ) override;
        std::vector<std::shared_ptr<DiagnosticsNode>> truncateNodesList(
            const std::vector<std::shared_ptr<DiagnosticsNode>>& nodes,
            const std::shared_ptr<DiagnosticsNode>& owner
        ) override;
        std::shared_ptr<DiagnosticsSerializationDelegate> copyWith(int64_t subtreeDepth = 0, bool includeProperties = false) override;
        std::shared_ptr<DiagnosticsSerializationDelegate> copyWith(
            const std::optional<int64_t>& subtreeDepth = std::nullopt,
            const std::optional<bool>& includeProperties = std::nullopt
        );

        // member
        int64_t subtreeDepth;
        bool includeProperties;
    };

    template <typename T>
    class DiagnosticsProperty : public DiagnosticsNode {
    public:
        DiagnosticsProperty(
            const std::optional<std::string>& name,
            std::optional<T> value,
            const std::optional<std::string>& description = std::nullopt,
            const std::optional<std::string>& ifNull = std::nullopt,
            const std::optional<std::string>& ifEmpty = std::nullopt,
            bool showName = true,
            bool showSeparator = true,
            const std::optional<std::any>& defaultValue = kNoDefaultValue,
            const std::optional<std::string>& tooltip = std::nullopt,
            bool missingIfNull = false,
            const std::optional<std::string>& linePrefix = std::nullopt,
            bool expandableValue = false,
            bool allowWrap = true,
            bool allowNameWrap = true,
            DiagnosticsTreeStyle style = DiagnosticsTreeStyle::SINGLE_LINE,
            DiagnosticLevel level = DiagnosticLevel::INFO
        ) : DiagnosticsNode(name, style, showName, showSeparator, linePrefix),
            expandableValue(expandableValue),
            allowWrap(allowWrap),
            allowNameWrap(allowNameWrap),
            ifNull(ifNull.has_value() ? ifNull : (missingIfNull ? std::make_optional("MISSING") : std::nullopt)),
            ifEmpty(ifEmpty),
            tooltip(tooltip),
            missingIfNull(missingIfNull),
            defaultValue(defaultValue),
            description_(description),
            value_(value),
            valueComputed_(true),
            // exception_(exception),
            defaultLevel_(level) {}

        DiagnosticsProperty(
            const std::optional<std::string>& name,
            const ComputePropertyValueCallback<T>& computeValue,
            const std::optional<std::string>& description = std::nullopt,
            const std::optional<std::string>& ifNull = std::nullopt,
            const std::optional<std::string>& ifEmpty = std::nullopt,
            bool showName = true,
            bool showSeparator = true,
            const std::optional<std::any>& defaultValue = kNoDefaultValue,
            const std::optional<std::string>& tooltip = std::nullopt,
            bool missingIfNull = false,
            bool expandableValue = false,
            bool allowWrap = true,
            bool allowNameWrap = true,
            DiagnosticsTreeStyle style = DiagnosticsTreeStyle::SINGLE_LINE,
            DiagnosticLevel level = DiagnosticLevel::INFO
        ) : DiagnosticsNode(name, style, showName, showSeparator, std::nullopt),
            expandableValue(expandableValue),
            allowWrap(allowWrap),
            allowNameWrap(allowNameWrap),
            ifNull(ifNull.has_value() ? ifNull : (missingIfNull ? std::make_optional("MISSING") : std::nullopt)),
            ifEmpty(ifEmpty),
            tooltip(tooltip),
            missingIfNull(missingIfNull),
            defaultValue(defaultValue),
            description_(description),
            valueComputed_(false),
            defaultLevel_(level),
            computeValue_(computeValue) {
            // TODO assert defaultValue type is T or kNoDefaultValue?
            assert(defaultValue.has_value());
        }

        std::map<std::string, std::optional<std::any>> toJsonMap(
            const std::shared_ptr<DiagnosticsSerializationDelegate>& delegate) override {
            std::optional<T> v = getValue2();
            std::optional<std::vector<std::map<std::string, std::optional<std::any>>>> properties;
            if (!delegate) {
                return {};
            }
            if (v.has_value() && delegate->getExpandPropertyValues() && delegate->getIncludeProperties() && getProperties().empty()) {
                if constexpr (std::is_convertible_v<T, Diagnosticable>) {
                    auto diagnosticableValue = std::any_cast<Diagnosticable>(v.value());
                    auto newDelegate = delegate->copyWith(0, false);
                    properties = DiagnosticsNode::toJsonList(
                        newDelegate->filterProperties(diagnosticableValue.toDiagnosticsNode()->getProperties(), this),
                        this,
                        newDelegate
                    );
                }       
            }
            std::map<std::string, std::optional<std::any>> json = DiagnosticsNode::toJsonMap(delegate);
            if (properties.has_value()) {
                json["properties"] = properties;
            }
            if (defaultValue.has_value() && &defaultValue.value() != &kNoDefaultValue) {
                json["defaultValue"] = defaultValue.value();
            }
            if (ifEmpty.has_value()) {
                json["ifEmpty"] = ifEmpty.value();
            }
            if (ifNull.has_value()) {
                json["ifNull"] = ifNull.value();
            }
            if (tooltip.has_value()) {
                json["tooltip"] = tooltip.value();
            }
            json["missingIfNull"] = missingIfNull;
            auto exception = getException();
            if (exception.has_value()) {
                json["exception"] = exception.value();
            }
            // TODO get T type
            json["propertyType"] = "DiagnosticsProperty";
            // TODO replace with defaultLevel_.name
            json["defaultLevel"] = defaultLevel_;
            if constexpr(std::is_convertible_v<T, Diagnosticable> || std::is_convertible_v<T, DiagnosticsNode>) {
                json["isDiagnosticableValue"] = true;
            }
            // TODO v is num
            if (!v.has_value()) {
                json["value"] = "null";
            } else if constexpr(std::is_convertible_v<T, int64_t>) {
                auto val = std::any_cast<int64_t>(v.value());
                if (std::isfinite(val)) {
                    json["value"] = val;
                } else {
                    json["value"] = std::to_string(val);
                }
            } else if constexpr(std::is_convertible_v<T, double>) {
                auto val = std::any_cast<double>(v.value());
                if (std::isfinite(val)) {
                    json["value"] = val;
                } else {
                    json["value"] = std::to_string(val);
                }
                
            } else if constexpr(std::is_convertible_v<T, std::string>) {
                auto val = std::any_cast<std::string>(v.value());
                json["value"] = val;
            } else if constexpr(std::is_convertible_v<T, bool>) {
                auto val = std::any_cast<bool>(v.value());
                json["value"] = val;
            }
            return json;
        }

        std::string toDescription(const std::shared_ptr<TextTreeConfiguration>& parentConfiguration) override {
            if (description_.has_value()) {
                return addTooltip(description_.value());
            }

            if (exception_.has_value()) {
                // TODO exception type is std::any,check type and to string
                // return "EXCEPTION (" + exception_.value().toString() + ")";
                return "EXCEPTION IS NOT SUPPORT TO DESCRIPTION";
            }

            if (ifNull.has_value() && !getValue().has_value()) {
                return addTooltip(ifNull.value());
            }

            std::string result = valueToString(parentConfiguration);
            if (result.empty() && ifEmpty.has_value()) {
                result = ifEmpty.value();
            }

            return addTooltip(result);
        }

        std::optional<std::any> getException() {
            maybeCacheValue();
            return exception_;
        }

        std::vector<std::shared_ptr<DiagnosticsNode>> getProperties() override {
            if (expandableValue) {
                std::optional<T> object = getValue2();
                    if constexpr (std::is_convertible_v<T, DiagnosticsNode>) {
                        return object.getProperties();
                    }
                
                    if constexpr(std::is_convertible_v<T, Diagnosticable>) {
                        return object.toDiagnosticsNode(style)->getProperties();
                    }
            }
            return {};
        }

        std::vector<std::shared_ptr<DiagnosticsNode>> getChildren() override {
            if (expandableValue) {
                std::optional<T> object = getValue2();
                if constexpr (std::is_convertible_v<T, DiagnosticsNode>) {
                    return object.getChildren();
                }
                if constexpr(std::is_convertible_v<T, Diagnosticable>) {
                    return object.toDiagnosticsNode(style)->getChildren();
                }
            }
            return {};
        }

        virtual std::string valueToString(const std::shared_ptr<TextTreeConfiguration>& parentConfiguration) {
            std::optional<T> v = getValue2();
            if (!v.has_value()) {
                return "null";
            }
            if constexpr(std::is_convertible_v<T, DiagnosticableTree>) {
                return static_cast<DiagnosticableTree>(v.value()).toStringShort();
            }
            return "";
        }

        std::optional<T> getValue2() {
            auto v = getValue();
            if (v.has_value()) {
                return std::make_optional(std::any_cast<T>(v.value()));
            }
            return std::nullopt;
        }

        std::optional<std::any> getValue() override {
            maybeCacheValue();
            return value_;
        }

        virtual bool isInteresting() {
            if (defaultValue.has_value()) {
                if (&defaultValue.value() == &kNoDefaultValue) {
                    return true;
                }
                auto v = getValue();
                return v.has_value() && (&v.value() == &defaultValue.value());
            }
            return !getValue().has_value();
        }

        virtual DiagnosticLevel getLevel() override {
            if (defaultLevel_ == DiagnosticLevel::HIDDEN) {
                return defaultLevel_;
            }

            if (exception_.has_value()) {
                return DiagnosticLevel::ERROR;
            }

            if (!getValue().has_value() && missingIfNull) {
                return DiagnosticLevel::WARNING;
            }

            if (!isInteresting()) {
                return DiagnosticLevel::FINE;
            }

            return defaultLevel_;
        }

        // member
        bool expandableValue;
        bool allowWrap;
        bool allowNameWrap;
        std::optional<std::string> ifNull;
        std::optional<std::string> ifEmpty;
        std::optional<std::string> tooltip;
        bool missingIfNull;
        std::optional<std::any> defaultValue;

    private:
        std::string addTooltip(std::string text) {
            return !tooltip.has_value() ? text : (text + "("  + tooltip.value() + ")");
        }

        void maybeCacheValue() {
            if (valueComputed_) {
                return;
            }

            valueComputed_ = true;
            assert(computeValue_.has_value());
            value_ = computeValue_.value()();
            // TODO
            // try {
            //     value_ = computeValue_.value()();
            // } catch {const std::exception& exception} {
            //     exception_ = exception;
            //     value_ = std::nullopt;
            // }
        }

        // member
        std::optional<std::string> description_;
        std::optional<T> value_;
        bool valueComputed_;
        std::optional<std::any> exception_;
        DiagnosticLevel defaultLevel_;
       std::optional<ComputePropertyValueCallback<T>> computeValue_;
    };
        
    // support DiagnosticsProperty<void>
    template <>
    class DiagnosticsProperty<void> : public DiagnosticsNode {
    public:
        DiagnosticsProperty(
            const std::optional<std::string>& name,
            const std::optional<std::string>& description = std::nullopt,
            const std::optional<std::string>& ifNull = std::nullopt,
            const std::optional<std::string>& ifEmpty = std::nullopt,
            bool showName = true,
            bool showSeparator = true,
            const std::optional<std::any>& defaultValue = kNoDefaultValue,
            const std::optional<std::string>& tooltip = std::nullopt,
            bool missingIfNull = false,
            const std::optional<std::string>& linePrefix = std::nullopt,
            bool expandableValue = false,
            bool allowWrap = true,
            bool allowNameWrap = true,
            DiagnosticsTreeStyle style = DiagnosticsTreeStyle::SINGLE_LINE,
            DiagnosticLevel level = DiagnosticLevel::INFO
        ) : DiagnosticsNode(name, style, showName, showSeparator, linePrefix),
            expandableValue(expandableValue),
            allowWrap(allowWrap),
            allowNameWrap(allowNameWrap),
            ifNull(ifNull.has_value() ? ifNull : (missingIfNull ? std::make_optional("MISSING") : std::nullopt)),
            ifEmpty(ifEmpty),
            tooltip(tooltip),
            missingIfNull(missingIfNull),
            defaultValue(defaultValue),
            description_(description),
            value_(std::nullopt),
            valueComputed_(true),
            defaultLevel_(level) {}

        DiagnosticsProperty(
            const std::optional<std::string>& name,
            const ComputePropertyValueCallback<void>& computeValue,
            const std::optional<std::string>& description = std::nullopt,
            const std::optional<std::string>& ifNull = std::nullopt,
            const std::optional<std::string>& ifEmpty = std::nullopt,
            bool showName = true,
            bool showSeparator = true,
            const std::optional<std::any>& defaultValue = kNoDefaultValue,
            const std::optional<std::string>& tooltip = std::nullopt,
            bool missingIfNull = false,
            bool expandableValue = false,
            bool allowWrap = true,
            bool allowNameWrap = true,
            DiagnosticsTreeStyle style = DiagnosticsTreeStyle::SINGLE_LINE,
            DiagnosticLevel level = DiagnosticLevel::INFO
        ) : DiagnosticsNode(name, style, showName, showSeparator, std::nullopt),
            expandableValue(expandableValue),
            allowWrap(allowWrap),
            allowNameWrap(allowNameWrap),
            ifNull(ifNull.has_value() ? ifNull : (missingIfNull ? std::make_optional("MISSING") : std::nullopt)),
            ifEmpty(ifEmpty),
            tooltip(tooltip),
            missingIfNull(missingIfNull),
            defaultValue(defaultValue),
            description_(description),
            valueComputed_(false),
            defaultLevel_(level),
            computeValue_(computeValue) {
            assert(defaultValue.has_value());
        }

        virtual std::map<std::string, std::optional<std::any>> toJsonMap(
            const std::shared_ptr<DiagnosticsSerializationDelegate>& delegate) override {
            std::map<std::string, std::optional<std::any>> json = DiagnosticsNode::toJsonMap(delegate);
            if (defaultValue.has_value() && &defaultValue.value() != &kNoDefaultValue) {
                json["defaultValue"] = defaultValue.value();
            }
            if (ifEmpty.has_value()) {
                json["ifEmpty"] = ifEmpty.value();
            }
            if (ifNull.has_value()) {
                json["ifNull"] = ifNull.value();
            }
            if (tooltip.has_value()) {
                json["tooltip"] = tooltip.value();
            }
            json["missingIfNull"] = missingIfNull;
            auto exception = getException();
            if (exception.has_value()) {
                // TODO replace with exception.value()
                json["exception"] = exception.value();
            }
            json["propertyType"] = "void";
            // TODO replace with defaultLevel_.name
            json["defaultLevel"] = defaultLevel_;
            json["value"] = "null";
            return json;
        }

        std::string valueToString(const std::shared_ptr<TextTreeConfiguration>& parentConfiguration) {
            return "null";
        }

        std::string toDescription(const std::shared_ptr<TextTreeConfiguration>& parentConfiguration) override {
            return "null";
            if (description_.has_value()) {
                return addTooltip(description_.value());
            }

            if (exception_.has_value()) {
                // TODO exception type is std::any,check type and to string
                // return "EXCEPTION (" + exception_.value().toString() + ")";
                return "EXCEPTION IS NOT SUPPORT TO DESCRIPTION";
            }

            if (ifNull.has_value()) {
                return addTooltip(ifNull.value());
            }

            std::string result = valueToString(parentConfiguration);
            if (result.empty() && ifEmpty.has_value()) {
                result = ifEmpty.value();
            }

            return addTooltip(result);
        }

        // std::any is void
        std::optional<std::any> getValue() override {
            return std::nullopt;
        }

        std::optional<std::any> getException() {
            return exception_;
        }

        bool isInteresting() {
            if (defaultValue.has_value()) {
                if (&defaultValue.value() == &kNoDefaultValue) {
                    return true;
                }
                return false;
            }
            return true;
        }

        DiagnosticLevel getLevel() override {
            if (defaultLevel_ == DiagnosticLevel::HIDDEN) {
                return defaultLevel_;
            }

            if (exception_.has_value()) {
                return DiagnosticLevel::ERROR;
            }

            if (missingIfNull) {
                return DiagnosticLevel::WARNING;
            }

            if (!isInteresting()) {
                return DiagnosticLevel::FINE;
            }

            return defaultLevel_;
        }

        std::vector<std::shared_ptr<DiagnosticsNode>> getProperties() override {
            return {};
        }

        std::vector<std::shared_ptr<DiagnosticsNode>> getChildren() override {
            return {};
        }

        // member
        bool expandableValue;
        bool allowWrap;
        bool allowNameWrap;
        std::optional<std::string> ifNull;
        std::optional<std::string> ifEmpty;
        std::optional<std::string> tooltip;
        bool missingIfNull;
        std::optional<std::any> defaultValue;

    private:
       std::string addTooltip(std::string text) {
           return !tooltip.has_value() ? text : (text + "("  + tooltip.value() + ")");
       }

        void maybeCacheValue() {
            return;
        }

        // member
        std::optional<std::string> description_;
        std::optional<std::any> value_;
        [[maybe_unused]] bool valueComputed_;
        std::optional<std::any> exception_;
        DiagnosticLevel defaultLevel_;
        std::optional<ComputePropertyValueCallback<void>> computeValue_;
    };

    class MessageProperty : public DiagnosticsProperty<void> {
    public:
        MessageProperty(
            const std::string& name,
            const std::string& message,
            DiagnosticsTreeStyle style = DiagnosticsTreeStyle::SINGLE_LINE,
            DiagnosticLevel level = DiagnosticLevel::INFO
        ) : DiagnosticsProperty<void>(
            name, 
            message, 
            std::nullopt, 
            std::nullopt, 
            true, 
            true, 
            kNoDefaultValue, 
            std::nullopt, 
            false, 
            std::nullopt, 
            false, 
            true, 
            true,
            style,
            level) {}
    };

    class StringProperty : public DiagnosticsProperty<std::string> {
    public:
        StringProperty(
            const std::string& name,
            const std::optional<std::string>& value, 
            const std::optional<std::string>& description = std::nullopt,
            const std::optional<std::string>& tooltip = std::nullopt,
            bool showName = true,
            const std::optional<std::any>& defaultValue = kNoDefaultValue,
            bool quoted = true,
            const std::optional<std::string>& ifEmpty = std::nullopt,
            DiagnosticsTreeStyle style = DiagnosticsTreeStyle::SINGLE_LINE,
            DiagnosticLevel level = DiagnosticLevel::INFO
        ) : DiagnosticsProperty<std::string>(
                name, 
                value, 
                description, 
                std::nullopt, 
                ifEmpty, 
                showName, 
                true, 
                defaultValue, 
                tooltip, 
                false, 
                std::nullopt, 
                false, 
                true, 
                true,
                style,
                level
            ),
            quoted(quoted) {}
        
        std::map<std::string, std::optional<std::any>> toJsonMap(const std::shared_ptr<DiagnosticsSerializationDelegate>& delegate);
        std::string valueToString(const std::shared_ptr<TextTreeConfiguration>& parentConfiguration);

        // member
        bool quoted;
    };

    // TODO T extends num
    template <typename T>
    class NumProperty : public DiagnosticsProperty<T> {
    public:
        NumProperty(
            const std::string& name,
            const std::optional<T>& value,
            const std::optional<std::string>& ifNull = std::nullopt,
            const std::optional<std::string>& unit = std::nullopt,
            bool showName = true,
            const std::optional<std::any>& defaultValue = kNoDefaultValue,
            const std::optional<std::string>& tooltip = std::nullopt,
            DiagnosticsTreeStyle style = DiagnosticsTreeStyle::SINGLE_LINE,
            DiagnosticLevel level = DiagnosticLevel::INFO
        ) : DiagnosticsProperty<T>(
                std::make_optional(name),
                value,
                std::nullopt,
                ifNull,
                std::nullopt,
                showName,
                true,
                defaultValue,
                tooltip,
                false,
                std::nullopt,
                false,
                true,
                true,
                style,
                level
            ),
            unit(unit) {}
        
        NumProperty(
            const std::string& name,
            const ComputePropertyValueCallback<T>& computeValue,
            const std::optional<std::string>& ifNull = std::nullopt,
            const std::optional<std::string>& unit = std::nullopt,
            bool showName = true,
            const std::optional<std::any>& defaultValue = kNoDefaultValue,
            const std::optional<std::string>& tooltip = std::nullopt,
            DiagnosticsTreeStyle style = DiagnosticsTreeStyle::SINGLE_LINE,
            DiagnosticLevel level = DiagnosticLevel::INFO
        ) : DiagnosticsProperty<T>(
                std::make_optional(name),
                computeValue,
                std::nullopt,
                ifNull,
                std::nullopt,
                showName,
                true,
                defaultValue,
                tooltip,
                false,
                false,
                true,
                true,
                style,
                level
            ),
            unit(unit) {}

        std::map<std::string, std::optional<std::any>> toJsonMap(const std::shared_ptr<DiagnosticsSerializationDelegate>& delegate) override {
            std::map<std::string, std::optional<std::any>> json = DiagnosticsProperty<T>::toJsonMap(delegate);
            if (unit.has_value()) {
                json["unit"] = unit;
            }
            json["numberToString"] = numberToString();
            return json;
        }

        std::optional<std::any> getValue() override {
            return DiagnosticsProperty<T>::getValue();
        }

        std::string valueToString(const std::shared_ptr<TextTreeConfiguration>& parentConfiguration) override {
            if (!getValue().has_value()) {
                return "null";
            }
          
            return unit.has_value() ? (numberToString() + unit.value()) : numberToString();
        }

        // virtual
        virtual std::string numberToString() {
            auto v = getValue();
            if (!v.has_value()) {
                return "null";
            }
            return std::to_string(std::any_cast<T>(v.value()));
        }

        // member
        std::optional<std::string> unit;
    };

    class DoubleProperty : public NumProperty<double> {
    public:
        DoubleProperty(
            const std::string& name,
            const std::optional<double>& value,
            const std::optional<std::string>& ifNull = std::nullopt,
            const std::optional<std::string>& unit = std::nullopt,
            const std::optional<std::string>& tooltip = std::nullopt,
            const std::optional<std::any>& defaultValue = kNoDefaultValue,
            bool showName = true,
            DiagnosticsTreeStyle style = DiagnosticsTreeStyle::SINGLE_LINE,
            DiagnosticLevel level = DiagnosticLevel::INFO
        ) : NumProperty<double>(name, value, ifNull, unit, showName, defaultValue, tooltip, style, level) {}
    
    
        DoubleProperty(
            const std::string& name,
            const ComputePropertyValueCallback<double>& computeValue,
            const std::optional<std::string>& ifNull = std::nullopt,
            bool showName = true,
            const std::optional<std::string>& unit = std::nullopt,
            const std::optional<std::string>& tooltip = std::nullopt,
            const std::optional<std::any>& defaultValue = kNoDefaultValue,
            DiagnosticLevel level = DiagnosticLevel::INFO
        ) : NumProperty<double>(name, computeValue, ifNull, unit, showName, defaultValue, tooltip, DiagnosticsTreeStyle::SINGLE_LINE, level) {}
    
        std::string numberToString() ;
    };

    class IntProperty : public NumProperty<int64_t> {
    public:
        IntProperty(
            const std::string& name,
            const std::optional<int64_t>& value,
            const std::optional<std::string>& ifNull = std::nullopt,
            bool showName = true,
            const std::optional<std::string>& unit = std::nullopt,
            const std::optional<std::any>& defaultValue = kNoDefaultValue,
            DiagnosticsTreeStyle style = DiagnosticsTreeStyle::SINGLE_LINE,
            DiagnosticLevel level = DiagnosticLevel::INFO
        ) : NumProperty<int64_t>(name, value, ifNull, unit, showName, defaultValue, std::nullopt, style, level) {}

        std::string numberToString();
    };

    class PercentProperty : public DoubleProperty {
    public:
        PercentProperty(
            const std::string& name,
            const std::optional<double>& value,
            const std::optional<std::string>& ifNull = std::nullopt,
            bool showName = true,
            const std::optional<std::string>& tooltip = std::nullopt,
            const std::optional<std::string>& unit = std::nullopt,
            DiagnosticLevel level = DiagnosticLevel::INFO
        ) : DoubleProperty(name, value, ifNull, unit, tooltip, kNoDefaultValue, showName, DiagnosticsTreeStyle::SINGLE_LINE, level) {}

        std::string valueToString(const std::shared_ptr<TextTreeConfiguration>& parentConfiguration) ;
        std::string numberToString() ;
    };

    class FlagProperty : public DiagnosticsProperty<bool> {
    public:
        FlagProperty(
            const std::string& name,
            const std::optional<bool>& value,
            const std::optional<std::string>& ifTrue = std::nullopt,
            const std::optional<std::string>& ifFalse = std::nullopt,
            bool showName = false,
            const std::optional<std::any>& defaultValue = std::nullopt,
            DiagnosticLevel level = DiagnosticLevel::INFO
        ) : DiagnosticsProperty<bool>(
                name, 
                value, 
                std::nullopt, 
                std::nullopt, 
                std::nullopt, 
                showName, 
                true, 
                defaultValue, 
                std::nullopt, 
                false, 
                std::nullopt, 
                false, 
                true, 
                true,
                DiagnosticsTreeStyle::SINGLE_LINE,
                level
            ),
            ifTrue(ifTrue),
            ifFalse(ifFalse) {
            assert(ifTrue.has_value() || ifFalse.has_value());
        }

        std::map<std::string, std::optional<std::any>> toJsonMap(const std::shared_ptr<DiagnosticsSerializationDelegate>& delegate) ;
        std::string valueToString(const std::shared_ptr<TextTreeConfiguration>& parentConfiguration) ;
        // std::string numberToString() ;

        bool getShowName();
        DiagnosticLevel getLevel();

        // member
        std::optional<std::string> ifTrue;
        std::optional<std::string> ifFalse;
        
    };

    template <typename T>
    class IterableProperty : public DiagnosticsProperty<std::vector<T>> {
    public:
        IterableProperty(
            const std::string& name,
            const std::optional<std::vector<T>>& value, 
            const std::optional<std::any>& defaultValue = kNoDefaultValue,
            const std::optional<std::string>& ifNull = std::nullopt,
            const std::optional<std::string>& ifEmpty = "[]",
            DiagnosticsTreeStyle style = DiagnosticsTreeStyle::SINGLE_LINE,
            bool showName = true,
            bool showSeparator = true,
            DiagnosticLevel level = DiagnosticLevel::INFO
        ) : DiagnosticsProperty<std::vector<T>>(
                name, 
                value, 
                std::nullopt, 
                ifNull, 
                ifEmpty, 
                showName, 
                showSeparator, 
                defaultValue, 
                std::nullopt, 
                false, 
                std::nullopt, 
                false, 
                true, 
                true,
                style,
                level
            ) {}


        std::map<std::string, std::optional<std::any>> toJsonMap(const std::shared_ptr<DiagnosticsSerializationDelegate>& delegate)  {
            std::map<std::string, std::optional<std::any>> json = DiagnosticsProperty<std::vector<T>>::toJsonMap(delegate);
            auto v = getValue();
            if (v.has_value()) {
                std::vector<std::string> stringValues(v.value().size());
                std::transform(
                    v.value().begin(), 
                    v.value().end(), 
                    std::back_inserter(stringValues),
                    [](const T& val) {return std::to_string(val);});
                json["values"] = stringValues;
            }

            return json;
        }

        std::string valueToString(const std::shared_ptr<TextTreeConfiguration>& parentConfiguration)  {
            auto v = getValue();
            if (!v.has_value()) {
                return "null";
            }
        
            if (v.value().empty()) {
                auto ifEmpty = DiagnosticsProperty<std::vector<T>>::ifEmpty;
                return ifEmpty.has_value() ? ifEmpty.value() : "[]";
            }

            std::vector<std::string> formattedValues(v.value().size());
            std::transform(v.value().begin(), v.value().end(), std::back_inserter(formattedValues),[](const T& val) {
                if constexpr (std::is_same<T, double>::value) {
                    return debugFormatDouble(val);
                }
                return std::to_string(val);
            });
        
            if (parentConfiguration && !parentConfiguration->lineBreakProperties) {
                return "[" + join(formattedValues, ", ") + "]";
            }
        
            return join(formattedValues, isSingleLine( DiagnosticsProperty<std::vector<T>>::style) ? ", " : "\n");
        }

        DiagnosticLevel getLevel() {
            auto v = getValue();
            auto result = DiagnosticsProperty<std::vector<T>>::getLevel();
            auto ifEmpty = DiagnosticsProperty<std::vector<T>>::ifEmpty;
            if (!ifEmpty.has_value() && v.has_value() && v.value().empty() && result != DiagnosticLevel::HIDDEN) {
                return DiagnosticLevel::FINE;
            }
            return result;
        }

        std::optional<std::any> getValue() {
            return DiagnosticsProperty<std::vector<T>>::getValue();
        }
    };

    // TODO T extends Enum?
    template <typename T>
    class EnumProperty : public DiagnosticsProperty<T> {
    public:
        EnumProperty(
            const std::string& name,
            const std::optional<T>& value,
            const std::optional<std::any>& defaultValue = kNoDefaultValue,
            DiagnosticLevel level = DiagnosticLevel::INFO
        ) : DiagnosticsProperty<T>(
                name, 
                value, 
                std::nullopt, 
                std::nullopt, 
                std::nullopt, 
                true, 
                true, 
                defaultValue, 
                std::nullopt, 
                false, 
                std::nullopt, 
                false, 
                true, 
                true,
                DiagnosticsTreeStyle::SINGLE_LINE,
                level
            ) {}

        std::string valueToString(const std::shared_ptr<TextTreeConfiguration>& parentConfiguration)  {
            auto v = DiagnosticsProperty<T>::getValue();
            // TODO get enum value name
            return v.has_value() ? "": "null";
        }
    };

    template <typename T>
    class ObjectFlagProperty : public DiagnosticsProperty<T> {
    public:
        ObjectFlagProperty(
            const std::string& name,
            const std::optional<T>& value,
            const std::optional<std::string>& ifPresent = std::nullopt,
            const std::optional<std::string>& ifNull = std::nullopt,
            bool showName = false,
            DiagnosticLevel level = DiagnosticLevel::INFO
        ) : DiagnosticsProperty<T>(
                name, 
                value, 
                std::nullopt, 
                ifNull, 
                std::nullopt, 
                showName, 
                true, 
                kNoDefaultValue, 
                std::nullopt, 
                false, 
                std::nullopt, 
                false, 
                true, 
                true,
                DiagnosticsTreeStyle::SINGLE_LINE,
                level
            ),
            ifPresent(ifPresent) {
            assert(ifPresent.has_value() || ifNull.has_value());
        }

        ObjectFlagProperty(
            const std::string& name,
            const std::optional<T>& value,
            DiagnosticLevel level = DiagnosticLevel::INFO
        ) : DiagnosticsProperty<T>(
                name, 
                value, 
                std::nullopt, 
                std::nullopt, 
                std::nullopt, 
                false, 
                true, 
                kNoDefaultValue, 
                std::nullopt, 
                false, 
                std::nullopt, 
                false, 
                true, 
                true,
                DiagnosticsTreeStyle::SINGLE_LINE,
                level
            ),
            ifPresent("has" + name) {}
        
        std::string valueToString(const std::shared_ptr<TextTreeConfiguration>& parentConfiguration)  {
            auto v = DiagnosticsProperty<T>::getValue();
            if (v.has_value()) {
                if (ifPresent.has_value()) {
                    return ifPresent.value();
                }
            } else {
                auto ifNull = DiagnosticsProperty<T>::ifNull;
                if (ifNull.has_value()) {
                    return ifNull.value();
                }
            }
            return DiagnosticsProperty<T>::valueToString(parentConfiguration);
        }

        bool getShowName() {
            auto v = DiagnosticsProperty<T>::getValue();
            auto ifNull = DiagnosticsProperty<T>::ifNull;
            if ((v.has_value() && !ifPresent.has_value()) || (!v.has_value() && !ifNull.has_value())) {
                return true;
            }
            return DiagnosticsProperty<T>::getShowName();
        }

        DiagnosticLevel getLevel() {
            auto v = DiagnosticsProperty<T>::getValue();
            if (v.has_value()) {
                if (!ifPresent.has_value()) {
                    return DiagnosticLevel::HIDDEN;
                }
            } else {
                auto ifNull = DiagnosticsProperty<T>::ifNull;
                if (!ifNull.has_value()) {
                    return DiagnosticLevel::HIDDEN;
                }
            }
          
            return DiagnosticsProperty<T>::getLevel();
        }
    
        std::map<std::string, std::optional<std::any>> toJsonMap(
            const std::shared_ptr<DiagnosticsSerializationDelegate>& delegate)  {
            std::map<std::string, std::optional<std::any>> json = DiagnosticsProperty<T>::toJsonMap(delegate);
            if (ifPresent.has_value()) {
                json["ifPresent"] = ifPresent;
            }
    
            return json;
        }    

        // member
        std::optional<std::string> ifPresent;
    };

    template <typename T>
    class FlagsSummary : public DiagnosticsProperty<std::map<std::string, std::optional<T>>> {
    public:
        FlagsSummary(
            const std::string& name,
            const std::map<std::string, std::optional<T>>& value,
            const std::optional<std::string>& ifEmpty = std::nullopt,
            bool showName = true,
            bool showSeparator = true,
            DiagnosticLevel level = DiagnosticLevel::INFO
        ) : DiagnosticsProperty<std::map<std::string, std::optional<T>>>(
                name, 
                value, 
                std::nullopt, 
                std::nullopt, 
                ifEmpty, 
                showName, 
                showSeparator, 
                kNoDefaultValue, 
                std::nullopt, 
                false, 
                std::nullopt, 
                false, 
                true, 
                true,
                DiagnosticsTreeStyle::SINGLE_LINE,
                level
        ) {}

        std::map<std::string, std::optional<T>> getValue2() {
            auto v = DiagnosticsProperty<std::map<std::string, std::optional<T>>>::getValue();
            if (v.has_value()) {
                return v.value();
            }
            // TODO replace with throw error
            std::cerr << "value is empty for FlagsSummary" << std::endl;
            return {};
        }

        std::string valueToString(const std::shared_ptr<TextTreeConfiguration>& parentConfiguration)  {
            auto ifEmpty = DiagnosticsProperty<std::map<std::string, std::optional<T>>>::ifEmpty;
            if (!hasNonNullEntry() && ifEmpty.has_value()) {
                return ifEmpty.value();
            }
        
            std::vector<std::string> result = formattedValues();
            if (parentConfiguration && !parentConfiguration->lineBreakProperties) {
                return "[" + join(result, ", ") + "]";
            }
            
            return join(result, isSingleLine(DiagnosticsProperty<std::map<std::string, std::optional<T>>>::style) ? ", " : "\n");
        }

        DiagnosticLevel getLevel() {
            auto ifEmpty = DiagnosticsProperty<std::map<std::string, std::optional<T>>>::ifEmpty;
            if (!hasNonNullEntry() && !ifEmpty.has_value()) {
                return DiagnosticLevel::HIDDEN;
            }
            return DiagnosticsProperty<std::map<std::string, std::optional<T>>>::getLevel();
        }

        std::map<std::string, std::optional<std::any>> toJsonMap(
            const std::shared_ptr<DiagnosticsSerializationDelegate>& delegate)  {
            std::map<std::string, std::optional<std::any>> json = DiagnosticsProperty<std::map<std::string, std::optional<T>>>::toJsonMap(delegate);
            auto v = getValue2();
            if (!v.empty()) {
                json["values"] = formattedValues();
            }
    
            return json;
        }

    private:
        bool hasNonNullEntry() {
            auto v = getValue2();
            for (const auto& entry : v) {
                if (entry.second.has_value()) {
                    return true;
                }
            }
            return false;
        }

        std::vector<std::string> formattedValues() {
            std::vector<std::string> result;
            auto v = getValue2();
            for (const auto& entry : v) {
                if (entry.second.has_value()) {
                    result.push_back(entry.first);
                }
            }
            return result;
        }
    };

    // TODO T extends Diagnosticable
    template <typename T>
    class DiagnosticableNode : public DiagnosticsNode {
    public:
        DiagnosticableNode(
            const std::string& name,
            const std::shared_ptr<T>& value,
            const std::optional<DiagnosticsTreeStyle>& style
        ) : DiagnosticsNode(name, style), value(value) {}

        virtual std::shared_ptr<DiagnosticPropertiesBuilder> getBuilder() {
            if (kReleaseMode) {
                return nullptr;
            }
            assert([this](){
                if (!cachedBuilder_) {
                    cachedBuilder_ = std::make_shared<DiagnosticPropertiesBuilder>();
                    value->debugFillProperties(cachedBuilder_);
                }
                return true;
            }());
            return cachedBuilder_;
        }

        DiagnosticsTreeStyle getStyle() {
            if (kReleaseMode) {
                return DiagnosticsTreeStyle::NONE;
            }
            if (DiagnosticsNode::style.has_value()) {
                return DiagnosticsNode::style.value();
            }
            auto builder = getBuilder();
            assert(builder);
            return builder->defaultDiagnosticsTreeStyle;
        }

        std::optional<std::string> getEmptyBodyDescription() {
            if (kReleaseMode || kProfileMode) {
                return "";
            }
            auto builder = getBuilder();
            assert(builder);
            return builder->emptyBodyDescription;
        }

        std::vector<std::shared_ptr<DiagnosticsNode>> getProperties() {
            if (kReleaseMode || kProfileMode) {
                return {};
            }
            auto builder = getBuilder();
            assert(builder);
            return builder->properties;
        }

        std::vector<std::shared_ptr<DiagnosticsNode>> getChildren() {
            return {};
        }

        std::string toDescription(const std::shared_ptr<TextTreeConfiguration>& parentConfiguration = nullptr) {
            std::string result = "";
            assert([&](){
                result = value->toStringShort();
                return true;
            }());
            return result;
        }

        std::optional<std::any> getValue() {
            if (value) {
                return std::make_optional(value);
            }
            return std::nullopt;
        }

        // member
        std::shared_ptr<T> value;

    private:
        // member
        std::shared_ptr<DiagnosticPropertiesBuilder> cachedBuilder_;
    };

    class DiagnosticableTreeNode : public DiagnosticableNode<DiagnosticableTree> {
    public:
        DiagnosticableTreeNode(
            const std::string& name,
            const std::shared_ptr<DiagnosticableTree>& value,
            const std::optional<DiagnosticsTreeStyle>& style
        ) : DiagnosticableNode<DiagnosticableTree>(name, value, style) {}

        std::vector<std::shared_ptr<DiagnosticsNode>> getChildren();
    };

    class DiagnosticPropertiesBuilder {
    public:
        DiagnosticPropertiesBuilder() : properties({}) {}

        DiagnosticPropertiesBuilder(const std::vector<std::shared_ptr<DiagnosticsNode>>& properties)
            : properties(properties) {}

        void add(const std::shared_ptr<DiagnosticsNode>& property);

        // member
        std::vector<std::shared_ptr<DiagnosticsNode>> properties;
        std::optional<std::string> emptyBodyDescription;
        DiagnosticsTreeStyle defaultDiagnosticsTreeStyle = DiagnosticsTreeStyle::SPARSE;
    };

    

    class DiagnosticsBlock : public DiagnosticsNode {
    public:
        DiagnosticsBlock(
            const std::optional<std::string>& name = std::nullopt,
            const DiagnosticsTreeStyle& style = DiagnosticsTreeStyle::WHITESPACE,
            bool showName = true,
            bool showSeparator = true,
            const std::optional<std::string>& linePrefix = std::nullopt,
            const std::optional<std::any>& value = std::nullopt,
            const std::optional<std::string>& description = std::nullopt,
            DiagnosticLevel level = DiagnosticLevel::INFO,
            bool allowTruncate = false,
            const std::vector<std::shared_ptr<DiagnosticsNode>>& children = {},
            const std::vector<std::shared_ptr<DiagnosticsNode>>& properties = {}
        ) : DiagnosticsNode(name, style, showName && name.has_value(), showSeparator, linePrefix),
            level(level),
            value(value),
            allowTruncate(allowTruncate),
            children_(children),
            properties_(properties),
            description_(description.has_value() ? description.value() : "") {}

        std::vector<std::shared_ptr<DiagnosticsNode>> getChildren() override;
        std::vector<std::shared_ptr<DiagnosticsNode>> getProperties() override;
        std::string toDescription(const std::shared_ptr<TextTreeConfiguration>& parentConfiguration = nullptr) override;
        std::optional<std::any> getValue() override;

       // member
       DiagnosticLevel level;
       std::optional<std::any> value;
       bool allowTruncate;

    private:
        // member
        std::vector<std::shared_ptr<DiagnosticsNode>> children_;
        std::vector<std::shared_ptr<DiagnosticsNode>> properties_;
        std::string description_;
    };
} // namespace keels

#endif // FLUTTER_LIB_FOUNDATION_DIAGNOSTICS_H_