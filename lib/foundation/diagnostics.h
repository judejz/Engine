#ifndef FLUTTER_LIB_FOUNDATION_DIAGNOSTICS_H_
#define FLUTTER_LIB_FOUNDATION_DIAGNOSTICS_H_

#include "flutter/lib/foundation/constants.h"
#include "flutter/lib/foundation/debug.h"
#include "flutter/lib/foundation/object.h"
#include "flutter/lib/foundation/utils.h"
#include "flutter/lib/foundation/print.h"
#include "flutter/lib/base/clamp.h"
#include "third_party/icu/source/common/unicode/unistr.h"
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
#include <unordered_map>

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

    bool operator<(DiagnosticLevel lhs, DiagnosticLevel rhs);

    template <>
    std::string describeEnum(const DiagnosticLevel& enumEntry);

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

    // Configuration specifying how a particular [DiagnosticsTreeStyle] should be rendered as text art.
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
        // Prefix to add to the first line to display a child with this style.
        std::string prefixLineOne;

        // Prefix to add to other lines to display a child with this style.
        std::string prefixOtherLines;
        
        // Prefix to add to the first line to display the last child of a node with this style.
        std::string prefixLastChildLineOne;

        // Additional prefix to add to other lines of a node if this is the root node of the tree.
        std::string prefixOtherLinesRootNode;
        std::string linkCharacter;

        // Prefix to add before each property if the node as children.
        std::string propertyPrefixIfChildren;

        // Prefix to add before each property if the node does not have children.
        std::string propertyPrefixNoChildren;

        // Character(s) to use to separate lines.
        std::string lineBreak;      
        
        // Whether to place line breaks between properties or to leave all properties on one line.
        bool lineBreakProperties;

        // Text added immediately after the name of the node.
        std::string afterName;

        // Text to add immediately after the description line of a node with properties and/or children if the node has a body.
        std::string afterDescriptionIfBody;

        // Text to add immediately after the description line of a node with properties and/or children.
        std::string afterDescription;

        // Optional string to add before the properties of a node.
        std::string beforeProperties;

        // Optional string to add after the properties of a node.
        std::string afterProperties;

        // Mandatory string to add after the properties of a node regardless of whether the node has any properties.
        std::string mandatoryAfterProperties;

        // Property separator to add between properties.
        std::string propertySeparator;

        // Prefix to add to all lines of the body of the tree node.
        std::string bodyIndent;

        // Footer to add as its own line at the end of a non-root node.
        std::string footer;

        // Whether the children of a node should be shown.
        bool showChildren;

        // Whether to add a blank line at the end of the output for a node if it has no children.
        bool addBlankLineIfNoChildren;

        // Whether the name should be displayed on the same line as the description.
        bool isNameOnOwnLine;

        // Add a blank line between properties and children if both are present.
        bool isBlankLineBetweenPropertiesAndChildren;

        // Text added immediately before the name of the node.
        std::string beforeName;

        // Suffix to add to end of the first line to make its length match the footer.
        std::string suffixLineOne;

        // Footer to add even for root nodes.
        std::string mandatoryFooter;

        // Whitespace to draw instead of the childLink character if this node is the last child of its parent so no link line is required.
        std::string childLinkSpace;
    };

    // Default text tree configuration.
    // Example:
    //
    //     <root_name>: <root_description>
    //      │ <property1>
    //      │ <property2>
    //      │ ...
    //      │ <propertyN>
    //      ├─<child_name>: <child_description>
    //      │ │ <property1>
    //      │ │ <property2>
    //      │ │ ...
    //      │ │ <propertyN>
    //      │ │
    //      │ └─<child_name>: <child_description>
    //      │     <property1>
    //      │     <property2>
    //      │     ...
    //      │     <propertyN>
    //      │
    //      └─<child_name>: <child_description>'
    //        <property1>
    //        <property2>
    //        ...
    //        <propertyN>
    extern TextTreeConfiguration sparseTextConfiguration;

    // Identical to [sparseTextConfiguration] except that the lines connecting parent to children are dashed.
    // Example:
    //
    //     <root_name>: <root_description>
    //      │ <property1>
    //      │ <property2>
    //      │ ...
    //      │ <propertyN>
    //      ├─<normal_child_name>: <child_description>
    //      ╎ │ <property1>
    //      ╎ │ <property2>
    //      ╎ │ ...
    //      ╎ │ <propertyN>
    //      ╎ │
    //      ╎ └─<child_name>: <child_description>
    //      ╎     <property1>
    //      ╎     <property2>
    //      ╎     ...
    //      ╎     <propertyN>
    //      ╎
    //      ╎╌<dashed_child_name>: <child_description>
    //      ╎ │ <property1>
    //      ╎ │ <property2>
    //      ╎ │ ...
    //      ╎ │ <propertyN>
    //      ╎ │
    //      ╎ └─<child_name>: <child_description>
    //      ╎     <property1>
    //      ╎     <property2>
    //      ╎     ...
    //      ╎     <propertyN>
    //      ╎
    //      └╌<dashed_child_name>: <child_description>'
    //        <property1>
    //        <property2>
    //        ...
    //        <propertyN>
    extern TextTreeConfiguration dashedTextConfiguration;

    // Dense text tree configuration that minimizes horizontal whitespace.
    //
    // Example:
    //
    //     <root_name>: <root_description>(<property1>; <property2> <propertyN>)
    //     ├<child_name>: <child_description>(<property1>, <property2>, <propertyN>)
    //     └<child_name>: <child_description>(<property1>, <property2>, <propertyN>)
    extern TextTreeConfiguration denseTextConfiguration;

    // Configuration that draws a box around a leaf node.
    //
    // Example:
    //
    //     <parent_node>
    //     ╞═╦══ <name> ═══
    //     │ ║  <description>:
    //     │ ║    <body>
    //     │ ║    ...
    //     │ ╚═══════════
    //     ╘═╦══ <name> ═══
    //       ║  <description>:
    //       ║    <body>
    //       ║    ...
    //       ╚═══════════
    extern TextTreeConfiguration transitionTextConfiguration;

    // Configuration that draws a box around a node ignoring the connection to the parents
    //
    // Example:
    //
    //     ══╡ <name>: <description> ╞═════════════════════════════════════
    //     <body>
    //     ...
    //     ├─<normal_child_name>: <child_description>
    //     ╎ │ <property1>
    //     ╎ │ <property2>
    //     ╎ │ ...
    //     ╎ │ <propertyN>
    //     ╎ │
    //     ╎ └─<child_name>: <child_description>
    //     ╎     <property1>
    //     ╎     <property2>
    //     ╎     ...
    //     ╎     <propertyN>
    //     ╎
    //     ╎╌<dashed_child_name>: <child_description>
    //     ╎ │ <property1>
    //     ╎ │ <property2>
    //     ╎ │ ...
    //     ╎ │ <propertyN>
    //     ╎ │
    //     ╎ └─<child_name>: <child_description>
    //     ╎     <property1>
    //     ╎     <property2>
    //     ╎     ...
    //     ╎     <propertyN>
    //     ╎
    //     └╌<dashed_child_name>: <child_description>'
    //     ════════════════════════════════════════════════════════════════
    extern TextTreeConfiguration errorTextConfiguration;

    // Whitespace only configuration where children are consistently indented two spaces.
    //
    // Example:
    //
    //     <parent_node>
    //       <name>: <description>:
    //         <properties>
    //         <children>
    //       <name>: <description>:
    //         <properties>
    //         <children>
    extern TextTreeConfiguration whitespaceTextConfiguration;

    // Whitespace only configuration where children are not indented.
    //
    // Example:
    //
    //     <parent_node>
    //     <name>: <description>:
    //     <properties>
    //     <children>
    //     <name>: <description>:
    //     <properties>
    //     <children>
    extern TextTreeConfiguration flatTextConfiguration;

    // Render a node as a single line omitting children.
    //
    // Example:
    // `<name>: <description>(<property1>, <property2>, ..., <propertyN>)`
    extern TextTreeConfiguration singleLineTextConfiguration;

    // Render the name on a line followed by the body and properties on the next line omitting the children.
    //
    // Example:
    //
    //     <name>:
    //       <description>(<property1>, <property2>, ..., <propertyN>)
    extern TextTreeConfiguration errorPropertyTextConfiguration;

    // Render a node on multiple lines omitting children.
    //
    // Example:
    // `<name>: <description>
    //   <property1>
    //   <property2>
    //   <propertyN>`
    extern TextTreeConfiguration shallowTextConfiguration;

    // Returns a 5 character long hexadecimal string generated from [Object.hashCode]'s 20 least-significant bits.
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

    // TODO hash code of `object`
    // Returns a summary of the runtime type and hash code of `object`.
    template <typename T>
    std::string describeIdentity(const std::shared_ptr<T>& object) {
        return objectRuntimeType<T>(object, "<optimized out>") + "#00000";
    }

    bool isSingleLine(const std::optional<DiagnosticsTreeStyle>& style);

    // Builder that builds a String with specified prefixes for the first and subsequent lines.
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

        // Whether the string being built already has more than 1 line.
        bool getRequiresMultipleLines();
        bool isCurrentLineEmpty();

        // Write text ensuring the specified prefixes for the first and subsequent lines.
        void write(const std::string& s, bool allowWrap = false);
        std::optional<std::string> getCurrentPrefix(bool firstLine);

        // Write lines assuming the lines obey the specified prefixes. Ensures that a newline is added if one is not present.
        void writeRawLines(const std::string& lines);

        // Finishes the current line with a stretched version of text.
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
        // Wraps the given string at the given width.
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

        // Buffer containing lines that have already been completely laid out.
        std::ostringstream buffer_;

        // Buffer containing the current line that has not yet been wrapped.
        std::ostringstream currentLine_;

        // List of pairs of integers indicating the start and end of each block of text within _currentLine that can be wrapped.
        std::vector<int64_t> wrappableRanges_ = {};
        int64_t numLines_ = 0;
    };

    class NoDefaultValue {
    public:
        NoDefaultValue() = default;
        virtual ~NoDefaultValue() = default;

        std::string toString();
    };

    // Marker object indicating that a [DiagnosticsNode] has no default value.
    extern const NoDefaultValue kNoDefaultValue;

    // Signature for computing the value of a property.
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


    // Renderer that creates ASCII art representations of trees of [DiagnosticsNode] objects.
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

    // A mixin class for providing string and [DiagnosticsNode] debug representations describing the properties of an object.
    class Diagnosticable : public std::enable_shared_from_this<Diagnosticable> {
    public:
        Diagnosticable() = default;
        virtual ~Diagnosticable() = default;
    
        virtual std::string getType();
        std::string toStringShort();
        std::string toString(DiagnosticLevel minLevel = DiagnosticLevel::INFO);

        // Returns a debug representation of the object that is used by debugging tools and by [DiagnosticsNode.toStringDeep].
        virtual std::shared_ptr<DiagnosticsNode> toDiagnosticsNode(
            const std::optional<std::string>& name = std::nullopt,
            const std::optional<DiagnosticsTreeStyle>& style = std::nullopt
        );

        // Add additional properties associated with the node.
        virtual void debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) {};

        bool operator==(const Diagnosticable& other) const {
            // TODO this is a simplified implement, change to check context of Diagnosticable object
            return this == &other;
        }     
    };

    // A base class for providing string and [DiagnosticsNode] debug representations describing the properties and children of an object.
    class DiagnosticableTree : public Diagnosticable {
    public:
        DiagnosticableTree() = default;

        // Returns a one-line detailed description of the object.
        std::string toStringShallow(
            const std::string& joiner = ", ",
            DiagnosticLevel minLevel = DiagnosticLevel::DEBUG
        );

        // Returns a string representation of this node and its descendants.
        std::string toStringDeep(
            const std::string& prefixLineOne = "",
            const std::optional<std::string>& prefixOtherLines = std::nullopt,
            DiagnosticLevel minLevel = DiagnosticLevel::DEBUG
        );

        std::string toStringShort();

        std::shared_ptr<DiagnosticsNode> toDiagnosticsNode(
            const std::optional<std::string>& name = std::nullopt,
            const std::optional<DiagnosticsTreeStyle>& style = std::nullopt
        );

        // Returns a list of [DiagnosticsNode] objects describing this node's children.
        virtual std::vector<std::shared_ptr<DiagnosticsNode>> debugDescribeChildren();
    };

    // A mixin that helps dump string and [DiagnosticsNode] representations of trees.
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
            const std::optional<DiagnosticsTreeStyle>& style = std::nullopt
        ) override;
        std::vector<std::shared_ptr<DiagnosticsNode>> debugDescribeChildren() override;
        void debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) override {};

    };

    // Defines diagnostics data for a [value].
    class DiagnosticsNode : public std::enable_shared_from_this<DiagnosticsNode> {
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

       // Whether the diagnostic should be filtered due to its [level] being lower than `minLevel`.
        bool isFiltered(DiagnosticLevel minLevel);

        // Converts the properties ([getProperties]) of this node to a form useful for [Timeline] event arguments (as in [Timeline.startSync]).
        std::optional<std::map<std::string, std::string>> toTimelineArguments();

        // Returns a configuration specifying how this object should be rendered as text art.
        std::shared_ptr<TextTreeConfiguration> getTextTreeConfiguration();

        // Returns a string representation of this node and its descendants.
        std::string toStringDeep(
            const std::string& prefixLineOne = "",
            const std::optional<std::string>& prefixOtherLines = std::nullopt,
            const std::shared_ptr<TextTreeConfiguration>& parentConfiguration = nullptr,
            const DiagnosticLevel minLevel = DiagnosticLevel::DEBUG
        );

        virtual ~DiagnosticsNode() = default;

        // Priority level of the diagnostic used to control which diagnostics should be shown and filtered.
        virtual DiagnosticLevel getLevel();

        // Description to show if the node has no displayed properties or children.
        virtual std::optional<std::string> getEmptyBodyDescription();

        // Whether to wrap text on onto multiple lines or not.
        virtual bool getAllowWrap();

        // Whether to wrap the name onto multiple lines or not.
        virtual bool getAllowNameWrap();

        // Whether to allow truncation when displaying the node and its children.
        virtual bool getAllowTruncate();

        // Serialize the node to a JSON map according to the configuration provided in the [DiagnosticsSerializationDelegate].
        virtual std::map<std::string, std::optional<std::any>> toJsonMap(
            const std::shared_ptr<DiagnosticsSerializationDelegate>& delegate);

        // Returns a string representation of this diagnostic that is compatible with the style of the parent if the node is not the root.
        virtual std::string toString(
            const std::shared_ptr<TextTreeConfiguration>& parentConfiguration=nullptr,
            const DiagnosticLevel minLevel = DiagnosticLevel::INFO
        );
        
        virtual std::string getType();

        // Returns a description with a short summary of the node itself not including children or properties.
        virtual std::string toDescription(const std::shared_ptr<TextTreeConfiguration>& parentConfiguration = nullptr);

        // The actual object this is diagnostics data for.
        virtual std::optional<std::any> getValue();

        // Properties of this [DiagnosticsNode].
        virtual std::vector<std::shared_ptr<DiagnosticsNode>> getProperties();

        // Children of this [DiagnosticsNode].
        virtual std::vector<std::shared_ptr<DiagnosticsNode>> getChildren();

        virtual bool getShowName();

        virtual std::optional<DiagnosticsTreeStyle> getStyle();

        // Diagnostics containing just a string `message` and not a concrete name or value.
        static std::shared_ptr<DiagnosticsProperty<void>> message(
            const std::string& message,
            DiagnosticsTreeStyle style = DiagnosticsTreeStyle::SINGLE_LINE,
            DiagnosticLevel level = DiagnosticLevel::INFO,
            bool allowWrap = true
        );

        // Serializes a [List] of [DiagnosticsNode]s to a JSON list according to the configuration provided by the [DiagnosticsSerializationDelegate].
        static std::vector<std::map<std::string, std::optional<std::any>>> toJsonList(
            const std::optional<std::vector<std::shared_ptr<DiagnosticsNode>>>& nodes,
            const std::shared_ptr<DiagnosticsNode>& parent,
            const std::shared_ptr<DiagnosticsSerializationDelegate>& delegate
        );

       // member
       // Label describing the [DiagnosticsNode], typically shown before a separator (see [showSeparator]).
       std::optional<std::string> name;

       // Whether to show a separator between [name] and description.
       bool showSeparator;

       // Whether the name of the property should be shown when showing the default view of the tree.
       bool showName;

       // Prefix to include at the start of each line.
       std::optional<std::string> linePrefix;

       // Hint for how the node should be displayed.
       std::optional<DiagnosticsTreeStyle> style;

   private:
       std::string getSeparator();
    };

    // A delegate that configures how a hierarchy of [DiagnosticsNode]s should be serialized.
    class DiagnosticsSerializationDelegate : public std::enable_shared_from_this<DiagnosticsSerializationDelegate>{
    public:
        virtual ~DiagnosticsSerializationDelegate() = default;

        // Returns a serializable map of additional information that will be included in the serialization of the given [DiagnosticsNode].
        virtual std::map<std::string, std::optional<std::any>> additionalNodeProperties(const std::shared_ptr<DiagnosticsNode>& node) = 0;

        // Filters the list of [DiagnosticsNode]s that will be included as children for the given `owner` node.
        virtual std::vector<std::shared_ptr<DiagnosticsNode>> filterChildren(
            const std::vector<std::shared_ptr<DiagnosticsNode>>& nodes,
            const std::shared_ptr<DiagnosticsNode>& owner
        ) = 0;

        // Filters the list of [DiagnosticsNode]s that will be included as properties for the given `owner` node.
        virtual std::vector<std::shared_ptr<DiagnosticsNode>> filterProperties(
            const std::vector<std::shared_ptr<DiagnosticsNode>>& nodes,
            const std::shared_ptr<DiagnosticsNode>& owner
        ) = 0;

        // Truncates the given list of [DiagnosticsNode] that will be added to the serialization as children or properties of the `owner` node.
        virtual std::vector<std::shared_ptr<DiagnosticsNode>> truncateNodesList(
            const std::vector<std::shared_ptr<DiagnosticsNode>>& nodes,
            const std::shared_ptr<DiagnosticsNode>& owner
        ) = 0;

        // Returns the [DiagnosticsSerializationDelegate] to be used for adding the provided [DiagnosticsNode] to the serialization.
        virtual std::shared_ptr<DiagnosticsSerializationDelegate> delegateForNode(const std::shared_ptr<DiagnosticsNode>& node) = 0;

        // Controls how many levels of children will be included in the serialized hierarchy of [DiagnosticsNode]s.
        virtual int getSubtreeDepth() = 0;

        // Whether to include the properties of a [DiagnosticsNode] in the serialization.
        virtual bool getIncludeProperties() = 0;

        // Whether properties that have a [Diagnosticable] as value should be expanded.
        virtual bool getExpandPropertyValues() = 0;

        // Creates a copy of this [DiagnosticsSerializationDelegate] with the provided values.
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

    // Property with a [value] of type [T].
    template <typename T>
    class DiagnosticsProperty : public DiagnosticsNode {
    public:
        DiagnosticsProperty(
            const std::optional<std::string>& name,
            const std::optional<T>& value,
            const std::optional<std::string>& description = std::nullopt,
            const std::optional<std::string>& ifNull = std::nullopt,
            const std::optional<std::string>& ifEmpty = std::nullopt,
            bool showName = true,
            bool showSeparator = true,
            const std::optional<std::variant<NoDefaultValue, std::optional<T>>>& defaultValue = kNoDefaultValue,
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
            const std::optional<std::variant<NoDefaultValue, std::optional<T>>>& defaultValue = kNoDefaultValue,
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
            assert(!defaultValue.has_value() || std::holds_alternative<NoDefaultValue>(defaultValue.value()) || std::holds_alternative<std::optional<T>>(defaultValue.value()));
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
            if (defaultValue.has_value()) {
                if (!std::holds_alternative<NoDefaultValue>(defaultValue.value())) {
                    auto defaultVal = std::get<std::optional<T>>(defaultValue.value());
                    if (defaultVal.has_value()) {
                        json["defaultValue"] = defaultVal.value();
                    }
                }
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
            json["propertyType"] = getPropertyType();
            // TODO replace with defaultLevel_.name
            json["defaultLevel"] = defaultLevel_;
            if constexpr(std::is_convertible_v<T, Diagnosticable> || std::is_convertible_v<T, DiagnosticsNode>) {
                json["isDiagnosticableValue"] = true;
            }
            if (!v.has_value()) {
                json["value"] = "null";
            } else {
                if constexpr(std::is_same_v<T, std::string>) {
                    json["value"] = v.value();
                }

                if constexpr(std::is_same_v<T, bool>) {
                    json["value"] =  v.value() ? "true" : "false";
                }

                if constexpr(std::is_arithmetic_v<T>) {
                    if (std::isfinite(v.value())) {
                        json["value"] = v.value();
                    } else {
                        json["value"] = std::to_string(v.value());
                    }
                }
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
                        return object.toDiagnosticsNode(std::nullopt, this->getStyle())->getProperties();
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
                    return object.toDiagnosticsNode(std::nullopt, this->getStyle())->getChildren();
                }
            }
            return {};
        }

        virtual std::string valueToString(const std::shared_ptr<TextTreeConfiguration>& parentConfiguration) {
            std::optional<T> v = getValue2();
            if (!v.has_value()) {
                return "null";
            }
            if constexpr (std::is_convertible_v<T, DiagnosticableTree>) {
                return static_cast<DiagnosticableTree>(v.value()).toStringShort();
            }
            if constexpr (std::is_same_v<T, bool>) {
                return v.value() ? "true" : "false";
            }
            if constexpr (std::is_convertible_v<T, std::string>) {
                return static_cast<std::string>(v.value());
            }
            if constexpr (std::is_arithmetic_v<T>) {
                return std::to_string(v.value());
            }
            if constexpr (supportToString<T>::value) {
                return v.value().toString();
            }
            return "value not support to string";
        }

        std::optional<T> getValue2() {
            auto v = getValue();
            if (v.has_value()) {
                return std::any_cast<T>(v.value());
            }
            return std::nullopt;
        }

        std::optional<std::any> getValue() override {
            maybeCacheValue();
            if (value_.has_value()) {
                return std::make_optional<std::any>(value_.value());
            }
            return std::nullopt;
        }

        virtual bool isInteresting() {
            if (defaultValue.has_value()) {
                if (std::holds_alternative<NoDefaultValue>(defaultValue.value())) {
                    return true;
                }
                std::optional<T> v = getValue2();
                std::optional<T> defaultVal = std::get<std::optional<T>>(defaultValue.value());
                return !(v == defaultVal);
            }
            return getValue().has_value();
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

        // TODO support RTTI
        virtual std::string getPropertyType() {
            auto v = getValue2();
            if (!v.has_value()) {
                return "null";
            }
            if constexpr (supportGetType<T>::value) {
                return v.value().getType();
            }
            if constexpr (std::is_enum_v<T>) {
                return "enum";
            }
            if constexpr (std::is_same_v<T, std::string>) {
                return "string";
            }
            if constexpr (std::is_same_v<T, bool>) {
                return "bool";
            }
            if constexpr (std::is_arithmetic_v<T>) {
                return "num";
            }
            return "value not support getType()";
        }

        bool getAllowWrap() override {
            return allowWrap;
        }

        bool getAllowNameWrap() override {
            return allowNameWrap;
        }

        // member
        bool expandableValue;
        bool allowWrap;
        bool allowNameWrap;
        std::optional<std::string> ifNull;
        std::optional<std::string> ifEmpty;
        std::optional<std::string> tooltip;
        bool missingIfNull;
        std::optional<std::variant<NoDefaultValue, std::optional<T>>> defaultValue;

    private:
        std::string addTooltip(std::string text) {
            return !tooltip.has_value() ? text : (text + " ("  + tooltip.value() + ")");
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
            const std::optional<std::variant<NoDefaultValue, std::optional<std::any>>>& defaultValue = kNoDefaultValue,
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
            const std::optional<std::variant<NoDefaultValue, std::optional<std::any>>>& defaultValue = kNoDefaultValue,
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
            assert(!defaultValue.has_value() || std::holds_alternative<NoDefaultValue>(defaultValue.value()) || std::holds_alternative<std::optional<std::any>>(defaultValue.value()));
        }

        virtual std::map<std::string, std::optional<std::any>> toJsonMap(
            const std::shared_ptr<DiagnosticsSerializationDelegate>& delegate) override {
            std::map<std::string, std::optional<std::any>> json = DiagnosticsNode::toJsonMap(delegate);
            if (defaultValue.has_value()) {
                if (!std::holds_alternative<NoDefaultValue>(defaultValue.value())) {
                    auto defaultVal = std::get<std::optional<std::any>>(defaultValue.value());
                    if (defaultVal.has_value()) {
                        json["defaultValue"] = defaultVal.value();
                    }
                }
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
            json["propertyType"] = getPropertyType();
            // TODO replace with defaultLevel_.name
            json["defaultLevel"] = defaultLevel_;
            json["value"] = "null";
            return json;
        }

        std::string valueToString(const std::shared_ptr<TextTreeConfiguration>& parentConfiguration) {
            return "null";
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

        std::optional<std::any> getValue2() {
            return std::nullopt;
        }

        std::optional<std::any> getException() {
            return exception_;
        }

        bool isInteresting() {
            if (defaultValue.has_value()) {
                if (std::holds_alternative<NoDefaultValue>(defaultValue.value())) {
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

        virtual std::string getPropertyType() {
            return "null";
        }

        bool getAllowWrap() override {
            return allowWrap;
        }

        bool getAllowNameWrap() override {
            return allowNameWrap;
        }

        // member
        bool expandableValue;
        bool allowWrap;
        bool allowNameWrap;
        std::optional<std::string> ifNull;
        std::optional<std::string> ifEmpty;
        std::optional<std::string> tooltip;
        bool missingIfNull;
        std::optional<std::variant<NoDefaultValue, std::optional<std::any>>> defaultValue;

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

    // Debugging message displayed like a property.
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

    // Property which encloses its string [value] in quotes.
    class StringProperty : public DiagnosticsProperty<std::string> {
    public:
        StringProperty(
            const std::string& name,
            const std::optional<std::string>& value, 
            const std::optional<std::string>& description = std::nullopt,
            const std::optional<std::string>& tooltip = std::nullopt,
            bool showName = true,
            const std::optional<std::variant<NoDefaultValue, std::optional<std::string>>>& defaultValue = kNoDefaultValue,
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
            const std::optional<std::variant<NoDefaultValue, std::optional<T>>>& defaultValue = kNoDefaultValue,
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
            const std::optional<std::variant<NoDefaultValue, std::optional<T>>>& defaultValue = kNoDefaultValue,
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
                json["unit"] = unit.value();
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

    // Property describing a [double] [value] with an optional [unit] of measurement.
    class DoubleProperty : public NumProperty<double> {
    public:
        DoubleProperty(
            const std::string& name,
            const std::optional<double>& value,
            const std::optional<std::string>& ifNull = std::nullopt,
            const std::optional<std::string>& unit = std::nullopt,
            const std::optional<std::string>& tooltip = std::nullopt,
            const std::optional<std::variant<NoDefaultValue, std::optional<double>>>& defaultValue = kNoDefaultValue,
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
            const std::optional<std::variant<NoDefaultValue, std::optional<double>>>& defaultValue = kNoDefaultValue,
            DiagnosticLevel level = DiagnosticLevel::INFO
        ) : NumProperty<double>(name, computeValue, ifNull, unit, showName, defaultValue, tooltip, DiagnosticsTreeStyle::SINGLE_LINE, level) {}
    
        std::string numberToString() ;
    };

    // An int valued property with an optional unit the value is measured in.
    class IntProperty : public NumProperty<int64_t> {
    public:
        IntProperty(
            const std::string& name,
            const std::optional<int64_t>& value,
            const std::optional<std::string>& ifNull = std::nullopt,
            bool showName = true,
            const std::optional<std::string>& unit = std::nullopt,
            const std::optional<std::variant<NoDefaultValue, std::optional<int64_t>>>& defaultValue = kNoDefaultValue,
            DiagnosticsTreeStyle style = DiagnosticsTreeStyle::SINGLE_LINE,
            DiagnosticLevel level = DiagnosticLevel::INFO
        ) : NumProperty<int64_t>(name, value, ifNull, unit, showName, defaultValue, std::nullopt, style, level) {}

        std::string numberToString();
    };

    // Property which clamps a [double] to between 0 and 1 and formats it as a percentage.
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

    // Property where the description is either [ifTrue] or [ifFalse] depending on whether [value] is true or false.
    class FlagProperty : public DiagnosticsProperty<bool> {
    public:
        FlagProperty(
            const std::string& name,
            const std::optional<bool>& value,
            const std::optional<std::string>& ifTrue = std::nullopt,
            const std::optional<std::string>& ifFalse = std::nullopt,
            bool showName = false,
            const std::optional<std::variant<NoDefaultValue, std::optional<bool>>>& defaultValue = std::nullopt,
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

    // Property with an `Iterable<T>` [value] that can be displayed with different [DiagnosticsTreeStyle] for custom rendering.
    template <typename T>
    class IterableProperty : public DiagnosticsProperty<std::vector<T>> {
    public:
        IterableProperty(
            const std::string& name,
            const std::optional<std::vector<T>>& value, 
            const std::optional<std::variant<NoDefaultValue, std::optional<std::vector<T>>>>& defaultValue = kNoDefaultValue,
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
            auto v = this->getValue2();
            if (v.has_value()) {
                std::vector<std::string> stringValues(v.value().size());
                std::transform(
                    v.value().begin(), 
                    v.value().end(), 
                    stringValues.begin(),
                    [](const T& val)->std::string {
                        if constexpr (std::is_same_v<T, bool>) {
                            return val ? "true" : "false";
                        }
                        if constexpr (std::is_convertible_v<T, std::string>) {
                            return static_cast<std::string>(val);;
                        }
                        if constexpr (std::is_arithmetic_v<T>) {
                            return std::to_string(val);
                        }
                        if constexpr (supportToString<T>::value) {
                            return val.toString();
                        }
                        return "value not support to string";
                    }
                );
                json["values"] = stringValues;
            }

            return json;
        }

        std::string valueToString(const std::shared_ptr<TextTreeConfiguration>& parentConfiguration)  {
            auto v = this->getValue2();
            if (!v.has_value()) {
                return "null";
            }
        
            if (v.value().empty()) {
                auto ifEmpty = DiagnosticsProperty<std::vector<T>>::ifEmpty;
                return ifEmpty.has_value() ? ifEmpty.value() : "[]";
            }

            std::vector<std::string> formattedValues(v.value().size());
            std::transform(
                v.value().begin(),
                v.value().end(),
                formattedValues.begin(),
                [](const T& val)->std::string {
                    if constexpr (std::is_same_v<T, double>) {
                        return debugFormatDouble(val);
                    }
                    if constexpr (std::is_same_v<T, bool>) {
                        return val ? "true" : "false";
                    }
                    if constexpr (std::is_convertible_v<T, std::string>) {
                        return static_cast<std::string>(val);;
                    }
                    if constexpr (std::is_arithmetic_v<T>) {
                        return std::to_string(val);
                    }
                    if constexpr (supportToString<T>::value) {
                        return val.toString();
                    }
                    return "value not support to string";
                }
            );
        
            if (parentConfiguration && !parentConfiguration->lineBreakProperties) {
                return "[" + join(formattedValues, ", ") + "]";
            }
        
            return join(formattedValues, isSingleLine(this->getStyle()) ? ", " : "\n");
        }

        DiagnosticLevel getLevel() {
            auto v = this->getValue2();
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

    // [DiagnosticsProperty] that has an [Enum] as value.
    // TODO T extends Enum?
    template <typename T>
    class EnumProperty : public DiagnosticsProperty<T> {
    public:
        EnumProperty(
            const std::string& name,
            const std::optional<T>& value,
            const std::optional<std::variant<NoDefaultValue, std::optional<T>>>& defaultValue = kNoDefaultValue,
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
            auto v = DiagnosticsProperty<T>::getValue2();
            return v.has_value() ? describeEnum<T>(v.value()) : "null";
        }
    };

    // A property where the important diagnostic information is primarily whether the [value] is present (non-null) or absent (null), rather than the actual value of the property itself.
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
                json["ifPresent"] = ifPresent.value();
            }
    
            return json;
        }

        static std::shared_ptr<ObjectFlagProperty> has(
            const std::string& name,
            const std::optional<T>& value,
            DiagnosticLevel level = DiagnosticLevel::INFO
        ) {
            return std::make_shared<ObjectFlagProperty>(
                name,
                value,
                "has " + name,
                std::nullopt,
                false,
                level
            );
        }

        // member
        std::optional<std::string> ifPresent;
    };

    // A summary of multiple properties, indicating whether each of them is present (non-null) or absent (null).
    template <typename T>
    class FlagsSummary : public DiagnosticsProperty<std::unordered_map<std::string, std::optional<T>>> {
    public:
        FlagsSummary(
            const std::string& name,
            const std::unordered_map<std::string, std::optional<T>>& value,
            const std::optional<std::string>& ifEmpty = std::nullopt,
            bool showName = true,
            bool showSeparator = true,
            DiagnosticLevel level = DiagnosticLevel::INFO
        ) : DiagnosticsProperty<std::unordered_map<std::string, std::optional<T>>>(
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

        std::unordered_map<std::string, std::optional<T>> getValue2() {
            auto v = DiagnosticsProperty<std::unordered_map<std::string, std::optional<T>>>::getValue2();
            if (v.has_value()) {
                return v.value();
            }
            // TODO replace with throw error
            std::cerr << "value is empty for FlagsSummary" << std::endl;
            return {};
        }

        std::string valueToString(const std::shared_ptr<TextTreeConfiguration>& parentConfiguration)  {
            auto ifEmpty = DiagnosticsProperty<std::unordered_map<std::string, std::optional<T>>>::ifEmpty;
            if (!hasNonNullEntry() && ifEmpty.has_value()) {
                return ifEmpty.value();
            }
        
            std::vector<std::string> result = formattedValues();
            if (parentConfiguration && !parentConfiguration->lineBreakProperties) {
                return "[" + join(result, ", ") + "]";
            }
            
            return join(result, isSingleLine(this->getStyle()) ? ", " : "\n");
        }

        DiagnosticLevel getLevel() {
            auto ifEmpty = DiagnosticsProperty<std::unordered_map<std::string, std::optional<T>>>::ifEmpty;
            if (!hasNonNullEntry() && !ifEmpty.has_value()) {
                return DiagnosticLevel::HIDDEN;
            }
            return DiagnosticsProperty<std::unordered_map<std::string, std::optional<T>>>::getLevel();
        }

        std::map<std::string, std::optional<std::any>> toJsonMap(
            const std::shared_ptr<DiagnosticsSerializationDelegate>& delegate)  {
            std::map<std::string, std::optional<std::any>> json = DiagnosticsProperty<std::unordered_map<std::string, std::optional<T>>>::toJsonMap(delegate);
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

    // [DiagnosticsNode] that lazily calls the associated [Diagnosticable] [value] to implement [getChildren] and [getProperties].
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

        std::optional<DiagnosticsTreeStyle> getStyle() {
            if (kReleaseMode) {
                return DiagnosticsTreeStyle::NONE;
            }
            if (DiagnosticsNode::getStyle().has_value()) {
                return DiagnosticsNode::getStyle().value();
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

    // [DiagnosticsNode] for an instance of [DiagnosticableTree].
    class DiagnosticableTreeNode : public DiagnosticableNode<DiagnosticableTree> {
    public:
        DiagnosticableTreeNode(
            const std::string& name,
            const std::shared_ptr<DiagnosticableTree>& value,
            const std::optional<DiagnosticsTreeStyle>& style
        ) : DiagnosticableNode<DiagnosticableTree>(name, value, style) {}

        std::vector<std::shared_ptr<DiagnosticsNode>> getChildren();
    };

    // Builder to accumulate properties and configuration used to assemble a [DiagnosticsNode] from a [Diagnosticable] object.
    class DiagnosticPropertiesBuilder {
    public:
        DiagnosticPropertiesBuilder() : properties({}) {}

        DiagnosticPropertiesBuilder(const std::vector<std::shared_ptr<DiagnosticsNode>>& properties) : properties(properties) {}

        // Add a property to the list of properties.
        void add(const std::shared_ptr<DiagnosticsNode>& property);

        // member
        // List of properties accumulated so far.
        std::vector<std::shared_ptr<DiagnosticsNode>> properties;

        // Description to show if the node has no displayed properties or children.
        std::optional<std::string> emptyBodyDescription;

        // Default style to use for the [DiagnosticsNode] if no style is specified.
        DiagnosticsTreeStyle defaultDiagnosticsTreeStyle = DiagnosticsTreeStyle::SPARSE;
    };

    // [DiagnosticsNode] that exists mainly to provide a container for other diagnostics that typically lacks a meaningful value of its own.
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

        bool getAllowTruncate() override;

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

namespace std {
    template <>
    struct hash<keels::Diagnosticable> {
        std::size_t operator()(const keels::Diagnosticable& obj) const {
            return std::hash<const void*>()(&obj);
        }
    };
}

#endif // FLUTTER_LIB_FOUNDATION_DIAGNOSTICS_H_