#include "flutter/lib/foundation/diagnostics.h"

namespace keels {
    bool operator<(DiagnosticLevel lhs, DiagnosticLevel rhs) {
        return static_cast<int64_t>(lhs) < static_cast<int64_t>(rhs);
    }
    
    template <>
    std::string describeEnum(const DiagnosticLevel& enumEntry) {
        switch (enumEntry) {
            case DiagnosticLevel::HIDDEN:
                return "hidden";
            case DiagnosticLevel::FINE:
                return "fine";
            case DiagnosticLevel::DEBUG:
                return "debug";
            case DiagnosticLevel::INFO:
                return "info";
            case DiagnosticLevel::WARNING:
                return "warning";
            case DiagnosticLevel::HINT:
                return "hint";
            case DiagnosticLevel::SUMMARY:
                return "summary";        
            case DiagnosticLevel::ERROR:
                return "error";         
            case DiagnosticLevel::OFF:
                return "off"; 
            default:
                return "UNKNOWN";
        }
    }

    // TextTreeConfiguration
    TextTreeConfiguration::TextTreeConfiguration(const TextTreeConfiguration::TextTreeConfigParams& params) : 
        prefixLineOne(params.prefixLineOne),
        prefixOtherLines(params.prefixOtherLines),
        prefixLastChildLineOne(params.prefixLastChildLineOne),
        prefixOtherLinesRootNode(params.prefixOtherLinesRootNode),
        linkCharacter(params.linkCharacter),
        propertyPrefixIfChildren(params.propertyPrefixIfChildren),
        propertyPrefixNoChildren(params.propertyPrefixNoChildren),
        lineBreak(params.lineBreak),        
        lineBreakProperties(params.lineBreakProperties),
        afterName(params.afterName),
        afterDescriptionIfBody(params.afterDescriptionIfBody),
        afterDescription(params.afterDescription),
        beforeProperties(params.beforeProperties),
        afterProperties(params.afterProperties),
        mandatoryAfterProperties(params.mandatoryAfterProperties),
        propertySeparator(params.propertySeparator),
        bodyIndent(params.bodyIndent),
        footer(params.footer),
        showChildren(params.showChildren),
        addBlankLineIfNoChildren(params.addBlankLineIfNoChildren),
        isNameOnOwnLine(params.isNameOnOwnLine),
        isBlankLineBetweenPropertiesAndChildren(params.isBlankLineBetweenPropertiesAndChildren),
        beforeName(params.beforeName),
        suffixLineOne(params.suffixLineOne),
        mandatoryFooter(params.mandatoryFooter),
        childLinkSpace(std::string(icu::UnicodeString::fromUTF8(params.linkCharacter).length(), ' ')) {
    }
    
    // Default text tree configuration.
    //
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
    //
    // See also:
    //
    //  * [DiagnosticsTreeStyle.sparse], uses this style for ASCII art display.
    TextTreeConfiguration::TextTreeConfigParams sparseTextConfigurationParams = [](){
        TextTreeConfiguration::TextTreeConfigParams params;
        params.prefixLineOne = "├─";
        params.prefixOtherLines = " ";
        params.prefixLastChildLineOne = "└─";
        params.linkCharacter = "│";
        params.propertyPrefixIfChildren = "│ ";
        params.propertyPrefixNoChildren = "  ";
        params.prefixOtherLinesRootNode = " ";
        return params;
    }();
    TextTreeConfiguration sparseTextConfiguration = TextTreeConfiguration(sparseTextConfigurationParams);

    // Identical to [sparseTextConfiguration] except that the lines connecting
    // parent to children are dashed.
    //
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
    //
    // See also:
    //
    //  * [DiagnosticsTreeStyle.offstage], uses this style for ASCII art display.
    TextTreeConfiguration::TextTreeConfigParams dashedTextConfigurationParams = [](){
        TextTreeConfiguration::TextTreeConfigParams params;
        params.prefixLineOne = "╎╌";
        params.prefixOtherLines = " ";
        params.prefixLastChildLineOne = "└╌";
        params.linkCharacter = "╎";
        params.propertyPrefixIfChildren = "│ ";
        params.propertyPrefixNoChildren = "  ";
        params.prefixOtherLinesRootNode = " ";
        return params;
    }();
    TextTreeConfiguration dashedTextConfiguration = TextTreeConfiguration(dashedTextConfigurationParams);

    // Dense text tree configuration that minimizes horizontal whitespace.
    //
    // Example:
    //
    //     <root_name>: <root_description>(<property1>; <property2> <propertyN>)
    //     ├<child_name>: <child_description>(<property1>, <property2>, <propertyN>)
    //     └<child_name>: <child_description>(<property1>, <property2>, <propertyN>)
    //
    // See also:
    //
    //  * [DiagnosticsTreeStyle.dense], uses this style for ASCII art display.
    TextTreeConfiguration::TextTreeConfigParams denseTextConfigurationParams = [](){
        TextTreeConfiguration::TextTreeConfigParams params;
        params.propertySeparator = ", ";
        params.beforeProperties = "(";
        params.afterProperties = ")";
        params.lineBreakProperties = false;
        params.prefixLineOne = "├";
        params.prefixOtherLines = "";
        params.prefixLastChildLineOne = "└";
        params.linkCharacter = "│";
        params.propertyPrefixIfChildren = "│";
        params.propertyPrefixNoChildren = " ";
        params.prefixOtherLinesRootNode = "";
        params.addBlankLineIfNoChildren = false;
        params.isBlankLineBetweenPropertiesAndChildren = false;
        return params;
    }();
    TextTreeConfiguration denseTextConfiguration = TextTreeConfiguration(denseTextConfigurationParams);

    // Configuration that draws a box around a leaf node.
    //
    // Used by leaf nodes such as [TextSpan] to draw a clear border around the
    // contents of a node.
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
    //
    // See also:
    //
    //  * [DiagnosticsTreeStyle.transition], uses this style for ASCII art display.
    TextTreeConfiguration::TextTreeConfigParams transitionTextConfigurationParams = [](){
        TextTreeConfiguration::TextTreeConfigParams params;
        params.prefixLineOne = "╞═╦══ ";
        params.prefixLastChildLineOne = "╘═╦══ ";
        params.prefixOtherLines = " ║ ";
        params.footer = " ╚═══════════";
        params.linkCharacter = "│";
        params.propertyPrefixIfChildren = "";
        params.propertyPrefixNoChildren = "";
        params.prefixOtherLinesRootNode = "";
        params.afterName = " ═══";
        params.afterDescriptionIfBody = ":";
        params.bodyIndent = "  ";
        params.isNameOnOwnLine = true;
        params.addBlankLineIfNoChildren = false;
        params.isBlankLineBetweenPropertiesAndChildren = false;
        return params;
    }();
    TextTreeConfiguration transitionTextConfiguration = TextTreeConfiguration(transitionTextConfigurationParams);

    // Configuration that draws a box around a node ignoring the connection to the
    // parents.
    //
    // If nested in a tree, this node is best displayed in the property box rather
    // than as a traditional child.
    //
    // Used to draw a decorative box around detailed descriptions of an exception.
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
    //
    // See also:
    //
    //  * [DiagnosticsTreeStyle.error], uses this style for ASCII art display.
    TextTreeConfiguration::TextTreeConfigParams errorTextConfigurationParams = [](){
        TextTreeConfiguration::TextTreeConfigParams params;
        params.prefixLineOne = "╞═╦";
        params.prefixLastChildLineOne = "╘═╦";
        params.prefixOtherLines = " ║ ";
        params.footer = " ╚═══════════";
        params.linkCharacter = "│";
        params.propertyPrefixIfChildren = "";
        params.propertyPrefixNoChildren = "";
        params.prefixOtherLinesRootNode = "";
        params.beforeName = "══╡ ";
        params.suffixLineOne = " ╞══";
        params.mandatoryFooter = "═════";
        params.addBlankLineIfNoChildren = false;
        params.isBlankLineBetweenPropertiesAndChildren = false;
        return params;
    }();
    TextTreeConfiguration errorTextConfiguration = TextTreeConfiguration(errorTextConfigurationParams);

    // Whitespace only configuration where children are consistently indented
    // two spaces.
    //
    // Use this style for displaying properties with structured values or for
    // displaying children within a [transitionTextConfiguration] as using a style that
    // draws line art would be visually distracting for those cases.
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
    //
    // See also:
    //
    //  * [DiagnosticsTreeStyle.whitespace], uses this style for ASCII art display.
    TextTreeConfiguration::TextTreeConfigParams whitespaceTextConfigurationParams = [](){
        TextTreeConfiguration::TextTreeConfigParams params;
        params.prefixLineOne = "";
        params.prefixLastChildLineOne = "";
        params.prefixOtherLines = " ";
        params.prefixOtherLinesRootNode = "  ";
        params.propertyPrefixIfChildren = "";
        params.propertyPrefixNoChildren = "";
        params.linkCharacter = " ";
        params.addBlankLineIfNoChildren = false;
        params.afterDescriptionIfBody = ":";
        params.isBlankLineBetweenPropertiesAndChildren = false;
        return params;
    }();
    TextTreeConfiguration whitespaceTextConfiguration = TextTreeConfiguration(whitespaceTextConfigurationParams);

    // Whitespace only configuration where children are not indented.
    //
    // Use this style when indentation is not needed to disambiguate parents from
    // children as in the case of a [DiagnosticsStackTrace].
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
    //
    // See also:
    //
    //  * [DiagnosticsTreeStyle.flat], uses this style for ASCII art display.
    TextTreeConfiguration::TextTreeConfigParams flatTextConfigurationParams = [](){
        TextTreeConfiguration::TextTreeConfigParams params;
        params.prefixLineOne = "";
        params.prefixLastChildLineOne = "";
        params.prefixOtherLines = "";
        params.prefixOtherLinesRootNode = "";
        params.propertyPrefixIfChildren = "";
        params.propertyPrefixNoChildren = "";
        params.linkCharacter = "";
        params.addBlankLineIfNoChildren = false;
        params.afterDescriptionIfBody = ":";
        params.isBlankLineBetweenPropertiesAndChildren = false;
        return params;
    }();
    TextTreeConfiguration flatTextConfiguration = TextTreeConfiguration(flatTextConfigurationParams);

    // Render a node as a single line omitting children.
    //
    // Example:
    // `<name>: <description>(<property1>, <property2>, ..., <propertyN>)`
    //
    // See also:
    //
    //  * [DiagnosticsTreeStyle.singleLine], uses this style for ASCII art display.
    TextTreeConfiguration::TextTreeConfigParams singleLineTextConfigurationParams = [](){
        TextTreeConfiguration::TextTreeConfigParams params;
        params.propertySeparator = ", ";
        params.beforeProperties = "(";
        params.afterProperties = ")";
        params.prefixLineOne = "";
        params.prefixOtherLines = "";
        params.prefixLastChildLineOne = "";
        params.lineBreak = "";
        params.lineBreakProperties = false;
        params.addBlankLineIfNoChildren = false;
        params.showChildren = false;
        params.propertyPrefixIfChildren = "  ";
        params.propertyPrefixNoChildren = "  ";
        params.linkCharacter = "";
        params.prefixOtherLinesRootNode = "";
        return params;
    }();
    TextTreeConfiguration singleLineTextConfiguration = TextTreeConfiguration(singleLineTextConfigurationParams);

    // Render the name on a line followed by the body and properties on the next
    // line omitting the children.
    //
    // Example:
    //
    //     <name>:
    //       <description>(<property1>, <property2>, ..., <propertyN>)
    //
    // See also:
    //
    //  * [DiagnosticsTreeStyle.errorProperty], uses this style for ASCII art
    //    display.
    TextTreeConfiguration::TextTreeConfigParams errorPropertyTextConfigurationParams = [](){
        TextTreeConfiguration::TextTreeConfigParams params;
        params.propertySeparator = ", ";
        params.beforeProperties = "(";
        params.afterProperties = ")";
        params.prefixLineOne = "";
        params.prefixOtherLines = "";
        params.prefixLastChildLineOne = "";
        params.lineBreakProperties = false;
        params.addBlankLineIfNoChildren = false;
        params.showChildren = false;
        params.propertyPrefixIfChildren = "  ";
        params.propertyPrefixNoChildren = "  ";
        params.linkCharacter = "";
        params.prefixOtherLinesRootNode = "";
        params.isNameOnOwnLine = true;
        return params;
    }();
    TextTreeConfiguration errorPropertyTextConfiguration = TextTreeConfiguration(errorPropertyTextConfigurationParams);

    // Render a node on multiple lines omitting children.
    //
    // Example:
    // `<name>: <description>
    //   <property1>
    //   <property2>
    //   <propertyN>`
    //
    // See also:
    //
    //  * [DiagnosticsTreeStyle.shallow]
    TextTreeConfiguration::TextTreeConfigParams shallowTextConfigurationParams = [](){
        TextTreeConfiguration::TextTreeConfigParams params;
        params.prefixLineOne = "";
        params.prefixLastChildLineOne = "";
        params.prefixOtherLines = " ";
        params.prefixOtherLinesRootNode = "  ";
        params.propertyPrefixIfChildren = "";
        params.propertyPrefixNoChildren = "";
        params.linkCharacter = " ";
        params.addBlankLineIfNoChildren = false;
        params.afterDescriptionIfBody = ":";
        params.isBlankLineBetweenPropertiesAndChildren = false;
        params.showChildren = false;
        return params;
    }();
    TextTreeConfiguration shallowTextConfiguration = TextTreeConfiguration(shallowTextConfigurationParams);

    // PrefixedStringBuilder
    std::optional<std::string> PrefixedStringBuilder::getPrefixOtherLines() {
        return nextPrefixOtherLines_.has_value() ? nextPrefixOtherLines_ : prefixOtherLines_;
    }

    void PrefixedStringBuilder::setPrefixOtherLines(const std::optional<std::string>& prefix) {
        prefixOtherLines_ = prefix;
        nextPrefixOtherLines_ = std::nullopt;
    }

    void PrefixedStringBuilder::incrementPrefixOtherLines(const std::string& suffix, bool updateCurrentLine) {
        auto prefixOtherLines = getPrefixOtherLines().has_value() ? getPrefixOtherLines().value() : "";
        if (currentLine_.str().empty() || updateCurrentLine) {
            prefixOtherLines_ = prefixOtherLines + suffix;
            nextPrefixOtherLines_ = std::nullopt;
        } else {
            nextPrefixOtherLines_ = prefixOtherLines + suffix;
        }
    }

    bool PrefixedStringBuilder::getRequiresMultipleLines() {
        auto currentPrefix = getCurrentPrefix(true);
        auto wrapWidthLen = wrapWidth.has_value() ? wrapWidth.value() : 0;
        auto currentPrefixLen = currentPrefix.has_value() ? icu::UnicodeString::fromUTF8(currentPrefix.value()).length() : 0;
        auto currentLineLen = wrapWidth.has_value() ? icu::UnicodeString::fromUTF8(currentLine_.str()).length() : 0;

        return numLines_ > 1 || (numLines_ == 1 && !currentLine_.str().empty()) 
            || (static_cast<int64_t>(currentLineLen + currentPrefixLen) > wrapWidthLen);
    }

    bool PrefixedStringBuilder::isCurrentLineEmpty() {
        return currentLine_.str().empty();
    }

    void PrefixedStringBuilder::finalizeLine(bool addTrailingLineBreak) {
        bool firstLine = buffer_.str().empty();
        std::string text = currentLine_.str();
        currentLine_.str("");
        currentLine_.clear();
        if (wrappableRanges_.empty()) {
            writeLine(text, addTrailingLineBreak, firstLine);
            return;
        }

        auto prefixLineOneLen = icu::UnicodeString::fromUTF8(prefixLineOne).length();
        auto prefixOtherLinesLen = prefixOtherLines_.has_value() ? icu::UnicodeString::fromUTF8(prefixOtherLines_.value()).length() : 0;
        std::vector<std::string> lines = wordWrapLine(
            text, 
            wrappableRanges_, 
            wrapWidth.has_value() ? wrapWidth.value() : 0, 
            firstLine ? prefixLineOneLen : prefixOtherLinesLen, 
            prefixOtherLinesLen
        );
        for (size_t i = 0; i < lines.size(); i++) {
            writeLine(
                lines[i],
                addTrailingLineBreak || (i + 1) < lines.size(),
                firstLine
            );
        }
        wrappableRanges_.clear(); 
    }

    std::vector<std::string> PrefixedStringBuilder::wordWrapLine(
        const std::string& message, 
        const std::vector<int64_t>& wrapRanges, 
        int64_t width, 
        int64_t startOffset, 
        int64_t otherLineOffset
    ) {
        auto newMessage = icu::UnicodeString::fromUTF8(message);
        if ((static_cast<int64_t>(newMessage.length()) + startOffset) < width) {
            return {message};
        }

        std::vector<std::string> wrappedLine = {};
        int64_t startForLengthCalculations = -startOffset;
        bool addPrefix = false;
        int64_t index = 0;
        WordWrapParseMode mode = WordWrapParseMode::IN_SPACE;
        int64_t lastWordStart;
        std::optional<int64_t> lastWordEnd;
        int64_t start = 0;
        int64_t currentChunk = 0;

        // This helper is called with increasing indexes.
        auto noWrap = [&](int64_t index){
            while (true) {
                if (currentChunk >= static_cast<int64_t>(wrapRanges.size())) {
                  return true;
                }
        
                if (index < wrapRanges[currentChunk + 1]) {
                  break; // Found nearest chunk.
                }
                currentChunk += 2;
              }
              return index < wrapRanges[currentChunk];
        };

        while (true) {
            auto messageLen = static_cast<int64_t>(newMessage.length());
            switch (mode) {
                case WordWrapParseMode::IN_SPACE:
                    while ((index < messageLen) && (newMessage[index] == 0x0020)) {
                        index += 1;
                    }
                    lastWordStart = index;
                    mode = WordWrapParseMode::IN_WORD;
                    break;
                case WordWrapParseMode::IN_WORD:
                    while ((index < messageLen) && (newMessage[index] != 0x0020 || noWrap(index))) {
                        index += 1;
                    }
                    mode = WordWrapParseMode::AT_BREAK;
                    break;
                case WordWrapParseMode::AT_BREAK:
                    if ((index - startForLengthCalculations > width) || (index == messageLen)) {
                        if ((index - startForLengthCalculations <= width) || !lastWordEnd.has_value()) {
                            lastWordEnd = index;
                        }
                        std::string line;
                        icu::UnicodeString sub;
                        newMessage.extract(start, lastWordEnd.value() - start, sub);
                        sub.toUTF8String(line);
                        wrappedLine.push_back(line);
                        addPrefix = true;
                        if (lastWordEnd.value() >= messageLen) {
                            return wrappedLine;
                        }
                        if (lastWordEnd.value() == index) {
                            while (index < messageLen && (newMessage[index] == ' ')) {
                                index += 1;
                            }
                            start = index;
                            mode = WordWrapParseMode::IN_WORD;
                        } else {
                            assert(lastWordStart > lastWordEnd.value());
                            start = lastWordStart;
                            mode = WordWrapParseMode::AT_BREAK;
                        }
                        startForLengthCalculations = start - otherLineOffset;
                        assert(addPrefix);
                        lastWordEnd = std::nullopt;
                    } else {
                        lastWordEnd = index;
                        mode = WordWrapParseMode::IN_SPACE;
                    }
                    break;
            }
        }
    }

    void PrefixedStringBuilder::write(const std::string& s, bool allowWrap) {
        if (s.empty()) {
            return;
        }

        std::vector<std::string> lines = split(s, '\n');
        for (size_t i = 0; i < lines.size(); i++) {
            if (i > 0) {
                finalizeLine(true);
                updatePrefix();
            }
            std::string line = lines[i];
            if (!line.empty()) {
                if (allowWrap && wrapWidth.has_value()) {
                    int64_t wrapStart = icu::UnicodeString::fromUTF8(currentLine_.str()).length();
                    int64_t wrapEnd = wrapStart + icu::UnicodeString::fromUTF8(line).length();
                    if (!wrappableRanges_.empty() && wrappableRanges_.back() == wrapStart) {
                        wrappableRanges_.back() = wrapEnd;
                    } else {
                        wrappableRanges_.push_back(wrapStart);
                        wrappableRanges_.push_back(wrapEnd);
                    }
                }
                currentLine_ << line;
            }
        }
    }


    void PrefixedStringBuilder::updatePrefix() {
        if (nextPrefixOtherLines_.has_value()) {
            prefixOtherLines_ = nextPrefixOtherLines_;
            nextPrefixOtherLines_ = std::nullopt;
        }
    }

    void PrefixedStringBuilder::writeLine(const std::string& line, bool includeLineBreak, bool firstLine) {
        auto prefix = getCurrentPrefix(firstLine);
        auto newLine = (prefix.has_value() ? prefix.value() : "null") + line;
        buffer_ << trimRight(newLine);
        if (includeLineBreak) {
            buffer_ << "\n";
        }
        numLines_++;
    }

    std::optional<std::string> PrefixedStringBuilder::getCurrentPrefix(bool firstLine) {
        return buffer_.str().empty() ? std::make_optional(prefixLineOne) : prefixOtherLines_;
    }

    void PrefixedStringBuilder::writeRawLines(const std::string& lines) {
        if (lines.empty()) {
            return;
        }
        if (!currentLine_.str().empty()) {
            finalizeLine(true);
        }
        assert(currentLine_.str().empty());
        buffer_ << lines;
        if (lines.back() != '\n') {
            buffer_ << "\n";
        }
        numLines_++;
        updatePrefix();
    }

    void PrefixedStringBuilder::writeStretched(const std::string& text, int64_t targetLineLength) {
        write(text);
        auto prefix = getCurrentPrefix(buffer_.str().empty());
        auto prefixLength = prefix.has_value() ? icu::UnicodeString::fromUTF8(prefix.value()).length() : 0;
        int64_t currentLineLength = icu::UnicodeString::fromUTF8(currentLine_.str()).length() + prefixLength;
        assert(currentLine_.str().length() > 0);
        int64_t targetLength = targetLineLength - currentLineLength;
        if (targetLength > 0) {
            assert(!text.empty());
            icu::UnicodeString ustr = icu::UnicodeString::fromUTF8(text);
            auto lastChar = ustr.char32At(ustr.length() - 1);
            assert(lastChar != 0x000A);
            icu::UnicodeString repeatedStr;
            for (int i = 0; i < targetLength; ++i) {
                repeatedStr.append(lastChar);
            }
            std::string result;
            repeatedStr.toUTF8String(result);
            currentLine_ << result;
        }
        // Mark the entire line as not wrappable.
        wrappableRanges_.clear();
    }

    std::string PrefixedStringBuilder::build() {
        if (!currentLine_.str().empty()) {
            finalizeLine(false);
        }
        return buffer_.str();
    }

    // NoDefaultValue
    std::string NoDefaultValue::toString() {
        return "NoDefaultValue";
    }

    const NoDefaultValue kNoDefaultValue = NoDefaultValue();

    bool isSingleLine(const std::optional<DiagnosticsTreeStyle>& style) {
        return style.has_value() && style.value() == DiagnosticsTreeStyle::SINGLE_LINE;
    }

    // TextTreeRenderer
    std::shared_ptr<TextTreeConfiguration> TextTreeRenderer::childTextConfiguration(
        const std::shared_ptr<DiagnosticsNode>& child,
        const std::shared_ptr<TextTreeConfiguration>& textStyle
    ) {
        std::optional<DiagnosticsTreeStyle> childStyle = child->getStyle();
        if (isSingleLine(childStyle) || childStyle.value() == DiagnosticsTreeStyle::ERROR_PROPERTY) {
            return textStyle;
        }
        return child->getTextTreeConfiguration();
    }

    std::string TextTreeRenderer::render(
        const std::shared_ptr<DiagnosticsNode>& node,
        const std::string& prefixLineOne,
        const std::optional<std::string>& prefixOtherLines,
        const std::shared_ptr<TextTreeConfiguration>& parentConfiguration
    ) {
        if (kReleaseMode) {
            return "";
        }
        return debugRender(node, prefixLineOne, prefixOtherLines, parentConfiguration);
    }

    std::string TextTreeRenderer::debugRender(
        const std::shared_ptr<DiagnosticsNode>& node,
        const std::string& prefixLineOne,
        const std::optional<std::string>& prefixOtherLines,
        const std::shared_ptr<TextTreeConfiguration>& parentConfiguration
    ) {
        bool isSingleLineStyle = isSingleLine(node->getStyle()) && (parentConfiguration ? !parentConfiguration->lineBreakProperties : true);
        std::string newPrefixOtherLines = prefixOtherLines.has_value() ? prefixOtherLines.value() : prefixLineOne;
        std::string newPrefixLineOne = prefixLineOne;
        if (node->linePrefix.has_value()) {
            newPrefixLineOne += node->linePrefix.value();
            newPrefixOtherLines += node->linePrefix.value();
        }

        auto config = node->getTextTreeConfiguration();
        if (!config) {
            // TODO replace with throw error
            std::cerr << "TextTreeConfiguration is empty for debugRender" << std::endl;
            return "";
        }

        if (newPrefixOtherLines.empty()) {
            newPrefixOtherLines += config->prefixOtherLinesRootNode;
        }

        if (node->getStyle().has_value() && node->getStyle().value() == DiagnosticsTreeStyle::TRUNCATE_CHILDREN) {
            std::vector<std::string> descendants = {};
            int64_t maxDepth = 5;
            int64_t depth = 0;
            int64_t maxLines = 25;
            int64_t lines = 0;

            std::function<void(const std::shared_ptr<DiagnosticsNode>& node)> visitor = 
                [&visitor, &lines, &depth, &maxLines, &descendants, &newPrefixOtherLines, &maxDepth](const std::shared_ptr<DiagnosticsNode>& node){
                for (auto& child : node->getChildren()) {
                    if (lines < maxLines) {
                        depth += 1;
                        auto childName = child->name.has_value() ? child->name.value() : "null";
                        std::string spaces = "";
                        for (int i = 0; i < 2 * depth; ++i) {
                            spaces += " ";
                        }
                        descendants.push_back(newPrefixOtherLines + spaces + childName);
                        if (depth < maxDepth) {
                            visitor(child);
                        }
                        depth -= 1;
                    } else if (lines == maxLines) {
                        descendants.push_back(newPrefixOtherLines + "  ...(descendants list truncated after " + std::to_string(lines) + " lines)");
                    }
                    lines += 1;
                }
            };

            visitor(node);
            std::ostringstream information;
            information << newPrefixLineOne;
            auto nodeName = node->name.has_value() ? node->name.value() : "null";
            if (lines > 1) {
                information << "This " << nodeName << " had the following descendants (showing up to depth " << maxDepth << "):\n";
            } else if (descendants.size() == 1) {
                information << "This " << nodeName << " had the following child:\n";
            } else {
                information << "This " << nodeName << " has no descendants.\n";
            }
            for (const auto& desc : descendants) {
                information << desc << "\n";
            }
            return information.str();
        }
        auto prefixOtherLinesLength = static_cast<int64_t>(icu::UnicodeString::fromUTF8(newPrefixOtherLines).length());
        auto wrapWidth = std::max(wrapWidth_, prefixOtherLinesLength + wrapWidthProperties_);

        PrefixedStringBuilder builder(newPrefixLineOne, newPrefixOtherLines, wrapWidth);
        std::vector<std::shared_ptr<DiagnosticsNode>> children =  node->getChildren();
        std::string description = node->toDescription(parentConfiguration);
        if (!config->beforeName.empty()) {
            builder.write(config->beforeName);
        }

        bool wrapName = !isSingleLineStyle && node->getAllowNameWrap();
        bool wrapDescription = !isSingleLineStyle && node->getAllowWrap();
        bool uppercaseTitle = node->getStyle().has_value() && node->getStyle().value() == DiagnosticsTreeStyle::ERROR;
        std::optional<std::string> name = node->name;
        auto toUpperCase = [](const std::string& s){
            auto str = s;
            std::transform(str.begin(), str.end(), str.begin(), [](unsigned char c) {
                return std::toupper(c);
            });
            return str;
        };
        if (uppercaseTitle) {
            if (name.has_value()) {
                name = toUpperCase(name.value());
            }
        }
        if (description.empty()) {
            if (node->getShowName() && name.has_value()) {
                builder.write(name.value(), wrapName);
            }
        } else {
            bool includeName = false;
            if (name.has_value() && !name.value().empty() && node->getShowName()) {
                includeName = true;
                builder.write(name.value(), wrapName);
                if (node->showSeparator) {
                    builder.write(config->afterName, wrapName);
                }

                builder.write(
                    config->isNameOnOwnLine || description.find('\n') != std::string::npos ? "\n" : " ",
                    wrapName
                );
            }

            if (!isSingleLineStyle && builder.getRequiresMultipleLines() && !builder.isCurrentLineEmpty()) {
                builder.write("\n");
            }
            if (includeName) {
                builder.incrementPrefixOtherLines(
                    children.empty() ? config->propertyPrefixNoChildren : config->propertyPrefixIfChildren,
                    true
                );
            }
            if (uppercaseTitle) {
                description = toUpperCase(description);
            }
            builder.write(trimRight(description), wrapDescription);
            if (!includeName) {
                builder.incrementPrefixOtherLines(
                    children.empty() ? config->propertyPrefixNoChildren : config->propertyPrefixIfChildren,
                    false
                );
            }
        }

        if (!config->suffixLineOne.empty()) {
            if (!builder.wrapWidth.has_value()) {
                // TODO replace with throw error
                std::cerr << "builder.wrapWidth is empty for debugRender" << std::endl;
                return "";
            }
            builder.writeStretched(config->suffixLineOne, builder.wrapWidth.value());
        }

        std::vector<std::shared_ptr<DiagnosticsNode>> propertiesIterable;
        auto nodeProperties = node->getProperties();
        std::copy_if(
            nodeProperties.begin(),
            nodeProperties.end(),
            std::back_inserter(propertiesIterable),
            [this](const std::shared_ptr<DiagnosticsNode>& n) {return n && !n->isFiltered(minLevel_);}
        );
        std::vector<std::shared_ptr<DiagnosticsNode>> properties;
        if (maxDescendentsTruncatableNode_ >= 0 && node->getAllowTruncate()) {
            if (static_cast<int64_t>(propertiesIterable.size()) < maxDescendentsTruncatableNode_) {
                properties.assign(propertiesIterable.begin(), propertiesIterable.begin() + maxDescendentsTruncatableNode_);
                properties.push_back(DiagnosticsNode::message("..."));
            } else {
                properties = propertiesIterable;
            }

            if (maxDescendentsTruncatableNode_ < static_cast<int64_t>(children.size())) {
                children.assign(children.begin(), children.begin() + maxDescendentsTruncatableNode_);
                children.push_back(DiagnosticsNode::message("..."));
            }
        } else {
            properties = propertiesIterable;
        }

        auto bodyDescriptionNotEmpty = node->getEmptyBodyDescription().has_value() && !node->getEmptyBodyDescription().value().empty();
        if ((!properties.empty() || !children.empty() || bodyDescriptionNotEmpty) && (node->showSeparator || !description.empty())) {
            builder.write(config->afterDescriptionIfBody);
        }

        if (config->lineBreakProperties) {
            builder.write(config->lineBreak);
        }

        if (!properties.empty()) {
            builder.write(config->beforeProperties);
        }

        builder.incrementPrefixOtherLines(config->bodyIndent, false);
        if (bodyDescriptionNotEmpty && properties.empty() && children.empty() && !newPrefixLineOne.empty()) {
            auto emptyBodyDescription = node->getEmptyBodyDescription();
            builder.write(emptyBodyDescription.has_value()?emptyBodyDescription.value():"");
            if (config->lineBreakProperties) {
                builder.write(config->lineBreak);
            }
        }

        for (size_t i = 0; i < properties.size(); ++i) {
            const auto& property = properties[i];
            if (i > 0) {
                builder.write(config->propertySeparator);
            }
            const auto& propertyStyle = property->getTextTreeConfiguration();
            if (isSingleLine(property->getStyle())) {
                std::string propertyRender = render(
                        property,
                        propertyStyle->prefixLineOne,
                        propertyStyle->childLinkSpace + propertyStyle->prefixOtherLines,
                        config
                );

                std::vector<std::string> propertyLines = split(propertyRender, '\n');
                if (propertyLines.size() == 1 && !config->lineBreakProperties) {
                    builder.write(propertyLines.front());
                } else {
                    builder.write(propertyRender);
                    if (propertyRender.back() != '\n') {
                        builder.write("\n");
                    }
                }
            } else {
                auto builderPrefixOtherLines = builder.getPrefixOtherLines().has_value() ? builder.getPrefixOtherLines().value() : "null";
                std::string propertyRender = render(
                        property,
                        builderPrefixOtherLines + propertyStyle->prefixLineOne,
                        builderPrefixOtherLines + propertyStyle->childLinkSpace + propertyStyle->prefixOtherLines,
                        config
                );
                builder.writeRawLines(propertyRender);
            }
        }

        if (!properties.empty()) {
            builder.write(config->afterProperties);
        }
        builder.write(config->mandatoryAfterProperties);
        if (!config->lineBreakProperties) {
            builder.write(config->lineBreak);
        }

        builder.incrementPrefixOtherLines(config->bodyIndent, false);
        auto emptyBodyDescription = node->getEmptyBodyDescription();
        if (emptyBodyDescription.has_value() && properties.empty() && children.empty() && !newPrefixLineOne.empty()) {
            builder.write(emptyBodyDescription.value());
            if (config->lineBreakProperties) {
                builder.write(config->lineBreak);
            }
        }

        std::string prefixChildren = config->bodyIndent;
        std::string prefixChildrenRaw = newPrefixOtherLines + prefixChildren;
        if (children.empty() && config->addBlankLineIfNoChildren && builder.getRequiresMultipleLines() &&
            builder.getPrefixOtherLines().has_value() && !trimRight(builder.getPrefixOtherLines().value()).empty()) {
            builder.write(config->lineBreak);
        }

        if (!children.empty() && config->showChildren) {
            if (config->isBlankLineBetweenPropertiesAndChildren &&
                !properties.empty() && children.front()->getTextTreeConfiguration()->isBlankLineBetweenPropertiesAndChildren) {
                builder.write(config->lineBreak);
            }

            builder.setPrefixOtherLines(newPrefixOtherLines);

            for (size_t i = 0; i < children.size(); ++i) {
                const auto& child = children[i];
                const std::shared_ptr<TextTreeConfiguration>& childConfig = childTextConfiguration(child, config);

                if (i == children.size() - 1) {
                    const std::string lastChildPrefixLineOne = prefixChildrenRaw + childConfig->prefixLastChildLineOne;
                    const std::string childPrefixOtherLines = prefixChildrenRaw + childConfig->childLinkSpace + childConfig->prefixOtherLines;

                    builder.writeRawLines(render(
                        child,
                        lastChildPrefixLineOne,
                        childPrefixOtherLines,
                        config
                    ));

                    if (!childConfig->footer.empty()) {
                        builder.setPrefixOtherLines(prefixChildrenRaw);
                        builder.write(childConfig->childLinkSpace + childConfig->footer);
                        if (!childConfig->mandatoryFooter.empty()) {
                            builder.writeStretched(
                                childConfig->mandatoryFooter,
                                std::max(
                                    builder.wrapWidth.has_value() ? builder.wrapWidth.value() : 0,
                                    wrapWidthProperties_ + static_cast<int64_t>(icu::UnicodeString::fromUTF8(childPrefixOtherLines).length())
                                )
                            );
                        }
                        builder.write(config->lineBreak);
                    }
                } else {
                    const std::shared_ptr<TextTreeConfiguration>& nextChildConfig = childTextConfiguration(children[i + 1], config);
                    const std::string childPrefixLineOne = prefixChildrenRaw + childConfig->prefixLineOne;
                    const std::string childPrefixOtherLines = prefixChildrenRaw + nextChildConfig->linkCharacter + childConfig->prefixOtherLines;

                    builder.writeRawLines(render(
                        child,
                        childPrefixLineOne,
                        childPrefixOtherLines,
                        config
                    ));

                    if (!childConfig->footer.empty()) {
                        builder.setPrefixOtherLines(prefixChildrenRaw);
                        builder.write(childConfig->linkCharacter + childConfig->footer);
                        if (!childConfig->mandatoryFooter.empty()) {
                            builder.writeStretched(
                                childConfig->mandatoryFooter,
                                std::max(
                                    builder.wrapWidth.has_value() ? builder.wrapWidth.value() : 0,
                                    wrapWidthProperties_ + static_cast<int64_t>(icu::UnicodeString::fromUTF8(childPrefixOtherLines).length())
                                )
                            );
                        }
                        builder.write(config->lineBreak);
                    }
                }
            }
        }

        if (!parentConfiguration && !config->mandatoryFooter.empty()) {
            builder.writeStretched(config->mandatoryFooter, builder.wrapWidth.has_value()?builder.wrapWidth.value():0);
            builder.write(config->lineBreak);
        }

        return builder.build();
    }

    // StringProperty
    std::map<std::string, std::optional<std::any>> StringProperty::toJsonMap(const std::shared_ptr<DiagnosticsSerializationDelegate>& delegate) {
        std::map<std::string, std::optional<std::any>> json = DiagnosticsProperty::toJsonMap(delegate);
        json["quoted"] = quoted;
        return json;
    }

    std::string StringProperty::valueToString(const std::shared_ptr<TextTreeConfiguration>& parentConfiguration) {
        std::optional<std::string> text = this->getValue2();
        if (parentConfiguration && !parentConfiguration->lineBreakProperties && text.has_value()) {
            std::regex pattern("\n");
            text = std::regex_replace(text.value(), pattern, "\\n");
        }
        if (quoted && text.has_value()) {
            if (ifEmpty.has_value() && text.value().empty()) {
                return ifEmpty.value();
            }
            return "\"" + text.value() + "\"";
        }
        return text.has_value() ? text.value() : "null";
    }

    // DoubleProperty
    std::string DoubleProperty::numberToString() {
        auto v = getValue();
        if (!v.has_value()) {
            return "null";
        }
        return debugFormatDouble(std::any_cast<double>(v.value()));
    }

    // IntProperty
    std::string IntProperty::numberToString() {
        auto value = getValue();
        if (value.has_value()) {
            return std::to_string(std::any_cast<int64_t>(value.value()));
        }
        return "null";
    }

    // PercentProperty
    std::string PercentProperty::valueToString(const std::shared_ptr<TextTreeConfiguration>& parentConfiguration) {
        auto value = getValue();
        if (!value.has_value()) {
            return "null";
        }
        return unit.has_value() ? (numberToString() + " " + unit.value()) : numberToString();
    }

    std::string PercentProperty::numberToString() {
        std::optional<std::any> v = getValue();
        if (!v.has_value()) {
            return "null";
        }
        double value = std::any_cast<double>(v.value());
        double result = clampDouble(value, 0.0, 1.0) * 100.0;
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(1) << result << "%";
        return oss.str();
    }

    // FlagProperty
    std::map<std::string, std::optional<std::any>> FlagProperty::toJsonMap(const std::shared_ptr<DiagnosticsSerializationDelegate>& delegate) {
        std::map<std::string, std::optional<std::any>> json = DiagnosticsProperty::toJsonMap(delegate);
        if (ifTrue.has_value()) {
            json["ifTrue"] = ifTrue.value();
        }
        if (ifFalse.has_value()) {
            json["ifFalse"] = ifFalse.value();
        }

        return json;
    }

    std::string FlagProperty::valueToString(const std::shared_ptr<TextTreeConfiguration>& parentConfiguration) {
        auto v = getValue();
        auto flag = v.has_value()? std::any_cast<bool>(v.value()):false;
        if (flag) {
            if (ifTrue.has_value()) {
                return ifTrue.value();
            }
        } else {
            if (ifFalse.has_value()) {
                return ifFalse.value();
            }
        }
        return DiagnosticsProperty::valueToString(parentConfiguration);
    }

    bool FlagProperty::getShowName() {
        auto v = getValue();
        auto flag = v.has_value()? std::any_cast<bool>(v.value()):false;
        if (!v.has_value() || (flag && !ifTrue.has_value()) || (!flag && !ifFalse.has_value())) {
            return true;
        }
        return DiagnosticsProperty::getShowName();

    }

    DiagnosticLevel FlagProperty::getLevel() {
        auto v = getValue();
        auto flag = v.has_value()? std::any_cast<bool>(v.value()):false;
        if (flag) {
            if (!ifTrue.has_value()) {
                return DiagnosticLevel::HIDDEN;
            }
        } else {
            if (!ifFalse.has_value()) {
                return DiagnosticLevel::HIDDEN;
            }
        }
        return DiagnosticsProperty::getLevel();
    }

    // DiagnosticsNode
    std::shared_ptr<DiagnosticsProperty<void>> DiagnosticsNode::message(
        const std::string& message,
        DiagnosticsTreeStyle style,
        DiagnosticLevel level,
        bool allowWrap
    ) {
        return std::make_shared<DiagnosticsProperty<void>>(
            "",
            message,
            std::nullopt,
            std::nullopt,
            false,
            true,
            kNoDefaultValue,
            std::nullopt,
            false,
            std::nullopt,
            false,
            allowWrap,
            true,
            style,
            level
        );
    }

    std::string DiagnosticsNode::getType() {
       return "DiagnosticsNode";
   }

    bool DiagnosticsNode::isFiltered(DiagnosticLevel minLevel) {
        return kReleaseMode || getLevel() < minLevel;
    }

    DiagnosticLevel DiagnosticsNode::getLevel() {
        return kReleaseMode ? DiagnosticLevel::HIDDEN : DiagnosticLevel::INFO;
    }

    std::optional<std::string> DiagnosticsNode::getEmptyBodyDescription() {
        return std::nullopt;
    }

    bool DiagnosticsNode::getAllowWrap() {
        return false;
    }

    bool DiagnosticsNode::getAllowNameWrap() {
        return false;
    }

    bool DiagnosticsNode::getAllowTruncate() {
        return false;
    }

   std::string DiagnosticsNode::getSeparator() {
       return showSeparator ? ":" : "";
   }

    std::optional<std::map<std::string, std::string>> DiagnosticsNode::toTimelineArguments() {
        if (!kReleaseMode) {
            if (kProfileMode) {
                // TODO replace with throw error
                std::cerr << "DiagnosticsNode.toTimelineArguments used in non-debug build.\n"
                    << "The DiagnosticsNode.toTimelineArguments API is expensive and causes timeline traces "
                    << "to be non-representative. As such, it should not be used in profile builds. However, "
                    << "this application is compiled in profile mode and yet still invoked the method."
                    << std::endl;
            }
            std::map<std::string, std::string> result = {};
            for (const auto& property : getProperties()) {
                if (property->name.has_value()) {
                    result[property->name.value()] = property->toDescription(std::make_shared<TextTreeConfiguration>(singleLineTextConfiguration));
                }
            }
            return std::make_optional(result);
        }
        return std::nullopt;
    }

    std::map<std::string, std::optional<std::any>> DiagnosticsNode::toJsonMap(
        const std::shared_ptr<DiagnosticsSerializationDelegate>& delegate) {
        std::map<std::string, std::optional<std::any>> result = {};
        assert([&](){
            bool hasChildren = !getChildren().empty();
            result["description"] = toDescription();
            result["type"] = getType();
            if (name.has_value()) {
                result["name"] = name.value();
            }
            if (!showSeparator) {
                result["showSeparator"] = showSeparator;
            }
            if (getLevel() != DiagnosticLevel::INFO) {
                // TODO replace with level.name()
                result["level"] = getLevel();
            }
            if (!getShowName()) {
                result["showName"] = getShowName();
            }
            auto emptyBodyDescription = getEmptyBodyDescription();
            if (emptyBodyDescription.has_value()) {
                result["emptyBodyDescription"] = emptyBodyDescription.value();
            }
            if (this->getStyle().has_value() && this->getStyle().value() != DiagnosticsTreeStyle::SPARSE) {
                result["style"] = this->getStyle().value();
            }
            if (getAllowTruncate()) {
                result["allowTruncate"] = getAllowTruncate();
            }
            if (hasChildren) {
                result["hasChildren"] = hasChildren;
            }
            bool hasLinePrefix = linePrefix.has_value() && !linePrefix.value().empty();
            if (hasLinePrefix) {
                result["linePrefix"] = linePrefix.value();
            }
            if (!getAllowWrap()) {
                result["allowWrap"] = getAllowWrap();
            }
            if (getAllowNameWrap()) {
                result["allowNameWrap"] = getAllowNameWrap();
            }
            if (delegate) {
                auto thisPtr = std::make_shared<DiagnosticsNode>(*this);
                auto additionalProps = delegate->additionalNodeProperties(thisPtr);
                result.insert(additionalProps.begin(), additionalProps.end());

                if (delegate->getIncludeProperties()) {
                    result["properties"] = DiagnosticsNode::toJsonList(
                        delegate->filterProperties(getProperties(), thisPtr),
                        thisPtr,
                        delegate
                    );
                }

                if (delegate->getSubtreeDepth()) {
                    result["properties"] = DiagnosticsNode::toJsonList(
                        delegate->filterChildren(getChildren(), thisPtr),
                        thisPtr,
                        delegate
                    );
                }
            }
            return true;
        }());
        return result;
    }

    std::vector<std::map<std::string, std::optional<std::any>>> DiagnosticsNode::toJsonList(
        const std::optional<std::vector<std::shared_ptr<DiagnosticsNode>>>& nodes,
        const std::shared_ptr<DiagnosticsNode>& parent,
        const std::shared_ptr<DiagnosticsSerializationDelegate>& delegate
    ) {
        bool truncated = false;
        if (!nodes.has_value() || !delegate) {
            return {};
        }
        size_t originalNodeCount = nodes.value().size();
        auto newNodes = delegate->truncateNodesList(nodes.value(), parent);
        if (newNodes.size() != originalNodeCount) {
            newNodes.push_back(DiagnosticsNode::message("..."));
            truncated = true;
        }
        std::vector<std::map<std::string, std::optional<std::any>>> json = {};
        for (const auto& node : newNodes) {
            json.push_back(node->toJsonMap(delegate->delegateForNode(node)));
        }

        if (truncated) {
            std::map<std::string, std::optional<std::any>> entry;
            entry["truncated"] = true;
            json.push_back(entry);
        }
        return json;
    }

    std::string DiagnosticsNode::toString(
        const std::shared_ptr<TextTreeConfiguration>& parentConfiguration,
        const DiagnosticLevel minLevel
    ) {
        std::string result = "";
        assert(this->getStyle().has_value());
        assert([&](){
            if (isSingleLine(this->getStyle())) {
                result = toStringDeep("", std::nullopt, parentConfiguration, minLevel);
            } else {
                auto description = toDescription(parentConfiguration);
                if (!name.has_value() || name.value().empty() || !getShowName()) {
                    result = description;
                } else {
                    if (description.find('\n') != std::string::npos) {
                        result = name.value() + getSeparator() + "\n" + description;
                    } else {
                        result = name.value() + getSeparator() + " " + description;
                    }
                }
            }
            return true;
        }());
        return result;
    }

    std::shared_ptr<TextTreeConfiguration> DiagnosticsNode::getTextTreeConfiguration() {
        assert(this->getStyle().has_value());
        switch (this->getStyle().value()) {
            case DiagnosticsTreeStyle::NONE:
                return nullptr;
            case DiagnosticsTreeStyle::DENSE:
                return std::make_shared<TextTreeConfiguration>(denseTextConfiguration);
            case DiagnosticsTreeStyle::SPARSE:
                return std::make_shared<TextTreeConfiguration>(sparseTextConfiguration);
            case DiagnosticsTreeStyle::OFF_STAGE:
                return std::make_shared<TextTreeConfiguration>(dashedTextConfiguration);
            case DiagnosticsTreeStyle::WHITESPACE:
                return std::make_shared<TextTreeConfiguration>(whitespaceTextConfiguration);
            case DiagnosticsTreeStyle::TRANSITION:
                return std::make_shared<TextTreeConfiguration>(transitionTextConfiguration);
            case DiagnosticsTreeStyle::SINGLE_LINE:
                return std::make_shared<TextTreeConfiguration>(singleLineTextConfiguration);
            case DiagnosticsTreeStyle::ERROR_PROPERTY:
                return std::make_shared<TextTreeConfiguration>(errorPropertyTextConfiguration);
            case DiagnosticsTreeStyle::SHALLOW:
                return std::make_shared<TextTreeConfiguration>(shallowTextConfiguration);
            case DiagnosticsTreeStyle::ERROR:
                return std::make_shared<TextTreeConfiguration>(errorTextConfiguration);
            case DiagnosticsTreeStyle::FLAT:
                return std::make_shared<TextTreeConfiguration>(flatTextConfiguration);
            case DiagnosticsTreeStyle::TRUNCATE_CHILDREN:
                return std::make_shared<TextTreeConfiguration>(whitespaceTextConfiguration);
        }
        return nullptr;
    }

    std::string DiagnosticsNode::toStringDeep(
        const std::string& prefixLineOne,
        const std::optional<std::string>& prefixOtherLines,
        const std::shared_ptr<TextTreeConfiguration>& parentConfiguration,
        const DiagnosticLevel minLevel
    ) {
        std::string result = "";
        assert([&](){
            result = TextTreeRenderer(minLevel, 65).render(
                shared_from_this(),
                prefixLineOne,
                prefixOtherLines,
                parentConfiguration
            );
            return true;
        }());
        return result;
    }

    std::string DiagnosticsNode::toDescription(const std::shared_ptr<TextTreeConfiguration>& parentConfiguration) {
        return "";
    }
    
    std::optional<std::any> DiagnosticsNode::getValue() {
        return std::nullopt;
    }
    
    std::vector<std::shared_ptr<DiagnosticsNode>> DiagnosticsNode::getProperties() {
        return {};
    }

    std::vector<std::shared_ptr<DiagnosticsNode>> DiagnosticsNode::getChildren() {
        return {};
    }

    bool DiagnosticsNode::getShowName() {
        return showName;
    }

    std::optional<DiagnosticsTreeStyle> DiagnosticsNode::getStyle() {
        return style;
    }

    // DiagnosticableTreeNode
    std::vector<std::shared_ptr<DiagnosticsNode>> DiagnosticableTreeNode::getChildren() {
        if (value) {
            return value->debugDescribeChildren();
        }
        return {};
    }

    // DiagnosticPropertiesBuilder
    void DiagnosticPropertiesBuilder::add(const std::shared_ptr<DiagnosticsNode>& property) {
        assert([&](){
            properties.push_back(property);
            return true;
        }());
    }

    // Diagnosticable
    std::string Diagnosticable::getType() {
        return "Diagnosticable";
    }

    std::string Diagnosticable::toStringShort() {
        return describeIdentity<Diagnosticable>(shared_from_this());
    }

    std::string Diagnosticable::toString(DiagnosticLevel minLevel) {
        std::optional<std::string> fullString;
        assert([&](){
            auto diagnosticsNode = toDiagnosticsNode(std::nullopt, DiagnosticsTreeStyle::SINGLE_LINE);
            if (diagnosticsNode) {
                fullString=diagnosticsNode->toString(nullptr, minLevel);
            }
            return true;
        }());
        return fullString.has_value() ? fullString.value() : toStringShort();
    }

    std::shared_ptr<DiagnosticsNode> Diagnosticable::toDiagnosticsNode(
        const std::optional<std::string>& name,
        const std::optional<DiagnosticsTreeStyle>& style
    ) {
        return std::make_shared<DiagnosticableNode<Diagnosticable>>(
                name.has_value() ? name.value() : "", 
                shared_from_this(), 
                style
            );
    }

    // DiagnosticableTree
    std::string DiagnosticableTree::toStringShallow(const std::string& joiner, DiagnosticLevel minLevel) {
        std::optional<std::string> shallowString;
        assert([&](){
            std::ostringstream oss;
            oss << toString();
            oss << joiner;
            auto builder = std::make_shared<DiagnosticPropertiesBuilder>();
            debugFillProperties(builder);
            std::vector<std::string> filterResult;
            for (const auto& n : builder->properties) {
                if(!n->isFiltered(minLevel)) {
                    filterResult.push_back(n->toString());
                }
            }
            oss << join(filterResult, joiner);
            shallowString = oss.str();
            return true;
        }());
        return shallowString.has_value() ? shallowString.value() : toString();
    }

    std::string DiagnosticableTree::toStringDeep(
        const std::string& prefixLineOne,
        const std::optional<std::string>& prefixOtherLines,
        DiagnosticLevel minLevel
    ) {
        auto diagnosticsNode = toDiagnosticsNode();
        if (diagnosticsNode) {
            return diagnosticsNode->toStringDeep(prefixLineOne, prefixOtherLines, nullptr, minLevel);
        }
        return "";
    }

    std::string DiagnosticableTree::toStringShort() {
        return describeIdentity<DiagnosticableTree>(std::static_pointer_cast<DiagnosticableTree>(shared_from_this()));
    }

    std::shared_ptr<DiagnosticsNode> DiagnosticableTree::toDiagnosticsNode(
        const std::optional<std::string>& name,
        const std::optional<DiagnosticsTreeStyle>& style
    ) {
        return std::make_shared<DiagnosticableTreeNode>(
            name.has_value() ? name.value() : "", 
            std::static_pointer_cast<DiagnosticableTree>(shared_from_this()),
            style
        );
    }

    std::vector<std::shared_ptr<DiagnosticsNode>> DiagnosticableTree::debugDescribeChildren() {
        return {};
    }

    // DiagnosticableTreeMixin
    std::string DiagnosticableTreeMixin::toString(DiagnosticLevel minLevel) {
        auto diagnosticsNode = toDiagnosticsNode(std::nullopt, DiagnosticsTreeStyle::SINGLE_LINE);
        if (diagnosticsNode) {
            return diagnosticsNode->toString(nullptr, minLevel);
        }
        return "";
    }

    std::string DiagnosticableTreeMixin::toStringShallow(
        const std::string& joiner,
        DiagnosticLevel minLevel
    ) {
        std::optional<std::string> shallowString;
        assert([&](){
            std::ostringstream oss;
            oss << toStringShort();
            oss << joiner;
            auto builder = std::make_shared<DiagnosticPropertiesBuilder>();
            debugFillProperties(builder);
            std::vector<std::string> filterResult;
            for (const auto& n : builder->properties) {
                if(!n->isFiltered(minLevel)) {
                    filterResult.push_back(n->toString());
                }
            }
            oss << join(filterResult, joiner);
            shallowString = oss.str();
            return true;
        }());
        return shallowString.has_value() ? shallowString.value() : toString();
    }

    std::string DiagnosticableTreeMixin::toStringDeep(
        const std::string& prefixLineOne,
        const std::optional<std::string>& prefixOtherLines,
        DiagnosticLevel minLevel
    ) {
        auto diagnosticsNode = toDiagnosticsNode();
        if (diagnosticsNode) {
            return diagnosticsNode->toStringDeep(prefixLineOne, prefixOtherLines, nullptr, minLevel);
        }
        return "";
    }

    std::string DiagnosticableTreeMixin::toStringShort() {
        return describeIdentity<DiagnosticableTreeMixin>(std::static_pointer_cast<DiagnosticableTreeMixin>(shared_from_this()));
    }

    std::shared_ptr<DiagnosticsNode> DiagnosticableTreeMixin::toDiagnosticsNode(
        const std::optional<std::string>& name,
        const std::optional<DiagnosticsTreeStyle>& style
    ) {
        return std::make_shared<DiagnosticableTreeNode>(
            name.has_value() ? name.value() : "", 
            std::static_pointer_cast<DiagnosticableTreeMixin>(shared_from_this()),
            style
        );
    }

    std::vector<std::shared_ptr<DiagnosticsNode>> DiagnosticableTreeMixin::debugDescribeChildren() {
        return {};
    }

    // DiagnosticsBlock
    std::vector<std::shared_ptr<DiagnosticsNode>> DiagnosticsBlock::getChildren() {
        return children_;
    }

    std::vector<std::shared_ptr<DiagnosticsNode>> DiagnosticsBlock::getProperties() {
        return properties_;
    }

    std::string DiagnosticsBlock::toDescription(const std::shared_ptr<TextTreeConfiguration>& parentConfiguration) {
        return description_;
    }

    std::optional<std::any> DiagnosticsBlock::getValue() {
        return value;
    }

    bool DiagnosticsBlock::getAllowTruncate() {
        return allowTruncate;
    }

    // DiagnosticsSerializationDelegate
    std::shared_ptr<DiagnosticsSerializationDelegate> DiagnosticsSerializationDelegate::create(int64_t subtreeDepth, bool includeProperties) {
        return std::make_shared<DefaultDiagnosticsSerializationDelegate>(subtreeDepth, includeProperties);
    }

    // DefaultDiagnosticsSerializationDelegate
    std::map<std::string, std::optional<std::any>> DefaultDiagnosticsSerializationDelegate::additionalNodeProperties(
        const std::shared_ptr<DiagnosticsNode>& node) {
        return {};
    }

    std::shared_ptr<DiagnosticsSerializationDelegate> DefaultDiagnosticsSerializationDelegate::delegateForNode(
        const std::shared_ptr<DiagnosticsNode>& node) {
        return subtreeDepth > 0 ? copyWith(subtreeDepth -1) : std::make_shared<DefaultDiagnosticsSerializationDelegate>(*this);
    }

    bool DefaultDiagnosticsSerializationDelegate::getExpandPropertyValues() {
        return false;
    }

    int DefaultDiagnosticsSerializationDelegate::getSubtreeDepth() {
        return subtreeDepth;
    }

    bool DefaultDiagnosticsSerializationDelegate::getIncludeProperties() {
        return includeProperties;
    }

    std::vector<std::shared_ptr<DiagnosticsNode>> DefaultDiagnosticsSerializationDelegate::filterChildren(
        const std::vector<std::shared_ptr<DiagnosticsNode>>& nodes, const std::shared_ptr<DiagnosticsNode>& owner) {
        return nodes;
    }

    std::vector<std::shared_ptr<DiagnosticsNode>> DefaultDiagnosticsSerializationDelegate::filterProperties(
        const std::vector<std::shared_ptr<DiagnosticsNode>>& nodes, const std::shared_ptr<DiagnosticsNode>& owner) {
        return nodes;
    }

    std::vector<std::shared_ptr<DiagnosticsNode>> DefaultDiagnosticsSerializationDelegate::truncateNodesList(
        const std::vector<std::shared_ptr<DiagnosticsNode>>& nodes, const std::shared_ptr<DiagnosticsNode>& owner) {
        return nodes;
    }

    std::shared_ptr<DiagnosticsSerializationDelegate> DefaultDiagnosticsSerializationDelegate::copyWith(
        int64_t subtreeDepth, bool includeProperties) {
        return std::make_shared<DefaultDiagnosticsSerializationDelegate>(subtreeDepth, includeProperties);
    }

    std::shared_ptr<DiagnosticsSerializationDelegate> DefaultDiagnosticsSerializationDelegate::copyWith(
        const std::optional<int64_t>& subtreeDepth, const std::optional<bool>& includeProperties) {
            auto subtreeDepthParam = subtreeDepth.has_value() ? subtreeDepth.value() : this->subtreeDepth;
            auto includePropertiesParam = includeProperties.has_value() ? includeProperties.value() : this->includeProperties;
        return copyWith(subtreeDepthParam, includePropertiesParam);
    }

} // namespace keels