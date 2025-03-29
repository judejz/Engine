#include "flutter/lib/foundation/diagnostics.h"
#include "flutter/lib/foundation/assertions.h"
#include "flutter/lib/foundation/utils.h"
#include "flutter/lib/base/geometry.h"
#include "flutter/lib/ui/painting.h"
#include "third_party/json/include/nlohmann/json.hpp"
#include <gtest/gtest.h>
#include <string>
#include <vector>
#include <optional>
#include <map>
#include <unordered_map>
#include <sstream>
#include <limits>
#include <variant>

namespace keels {
    class TestTree : public DiagnosticableTreeMixin {
    public:
        TestTree(
            const std::string& name = "",
            const std::optional<DiagnosticsTreeStyle>& style = std::nullopt,
            const std::vector<std::shared_ptr<TestTree>>& children = {},
            const std::vector<std::shared_ptr<DiagnosticsNode>>& properties = {}
        ) : name(name), children(children), properties(properties), style(style) {}
    
        std::vector<std::shared_ptr<DiagnosticsNode>> debugDescribeChildren() override {
            std::vector<std::shared_ptr<DiagnosticsNode>> result = {};
            for (const auto& child : children) {
                result.push_back(child->toDiagnosticsNode(
                    "child " + child->name,
                    child->style
                ));
            }
            return result;
        }
    
        void debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) {
            DiagnosticableTreeMixin::debugFillProperties(properties);
            if (style.has_value()) {
                properties->defaultDiagnosticsTreeStyle = style.value();
            }
            for (const auto& property : this->properties) {
                properties->add(property);
            }
        }

        std::string getType() {
            return "TestTree";
        }
    
        std::string name;
        std::vector<std::shared_ptr<TestTree>> children;
        std::vector<std::shared_ptr<DiagnosticsNode>> properties;
        std::optional<DiagnosticsTreeStyle> style;
    };
        
    enum class ExampleEnum {
        hello,
        world,
        deferToChild,
    };
    
    template <>
    std::string describeEnum(const ExampleEnum& enumEntry) {
        switch (enumEntry) {
            case ExampleEnum::hello:
                return "hello";
            case ExampleEnum::world:
                return "world";
            case ExampleEnum::deferToChild:
                return "deferToChild";
            default:
                return "UNKNOWN";
        }
    }
        
    std::map<std::string, std::optional<std::any>> simulateJsonSerialization(const std::shared_ptr<DiagnosticsNode>& node) {
        auto result = node->toJsonMap(DiagnosticsSerializationDelegate::create());
        // TODO std::any to json
        // dump and parse to string to make sure all objects in the JSON for the [DiagnosticsNode] are valid JSON.
        // json jsonMap = result;
        // json::parse(jsonMap.dump());
        return result;
    }
        
    template <typename T>
    std::optional<T> getNodeJsonValue(const std::map<std::string, std::optional<std::any>>& json, const std::string& key) {
        if (json.count(key) && json.at(key).has_value()) {
            const auto value = std::any_cast<const T>(&json.at(key).value());
            if (value) {
                return *value;
            }
        }
        return std::nullopt;
    }
    
    template <typename T>
    void validate(
        const std::map<std::string, std::optional<std::any>>& json, 
        const std::string& key, 
        const std::optional<T>& expect, 
        const std::optional<T>& defaultValue = std::nullopt
    ) {
        std::optional<T> actual = getNodeJsonValue<T>(json, key);
        actual = actual.has_value() ? actual : defaultValue;
        if (actual.has_value() && expect.has_value()) {
            EXPECT_EQ(actual.value(), expect.value());
        } else {
            EXPECT_TRUE(!actual.has_value() && !expect.has_value()) << "validate [" + key + "] failed.";
        }
    }
        
    void validateNodeJsonSerializationHelper(
        const std::map<std::string, std::optional<std::any>>& json, 
        const std::shared_ptr<DiagnosticsNode>& node
    ) {
        validate<std::string>(json, "name", node->name);
        validate<bool>(json, "showSeparator", node->showSeparator, true);
        
        validate<std::string>(json, "description", node->toDescription());
    
        validate<DiagnosticLevel>(json, "level", node->getLevel(), DiagnosticLevel::INFO);
    
        validate<bool>(json, "showName", node->getShowName(), true);
    
        validate<std::string>(json, "emptyBodyDescription", node->getEmptyBodyDescription());
    
        validate<DiagnosticsTreeStyle>(json, "style", node->getStyle(), DiagnosticsTreeStyle::SPARSE);
    
        validate<std::string>(json, "type", node->getType());
    
        validate<bool>(json, "hasChildren", !node->getChildren().empty(), false);
    }
    
    void validateNodeJsonSerialization(const std::shared_ptr<DiagnosticsNode>& node) {
        validateNodeJsonSerializationHelper(simulateJsonSerialization(node), node);
    }
    
    template <typename T>
    void validatePropertyJsonSerializationHelper(
        const std::map<std::string, std::optional<std::any>>& json, 
        const std::shared_ptr<DiagnosticsProperty<T>>& property
    ) {
        if constexpr (!std::is_void_v<T>) {
            if (property->defaultValue.has_value() && !std::holds_alternative<NoDefaultValue>(property->defaultValue.value())) {
                auto actual = std::get<std::optional<T>>(property->defaultValue.value()).value();
                auto expect = std::any_cast<T>(json.at("defaultValue").value());
                EXPECT_EQ(actual, expect);    
            }
        }
        
        validate<std::string>(json, "ifEmpty", property->ifEmpty);
        validate<std::string>(json, "ifNull", property->ifNull);
        validate<std::string>(json, "tooltip", property->tooltip);
        validate<bool>(json, "missingIfNull", property->missingIfNull);
        // TODO std::any support equals
        // if (property->getException().has_value()) {
        //     validate<std::any>(json, "exception", property->getException());
        // }
        validate<std::string>(json, "propertyType", property->getPropertyType());
        EXPECT_EQ(json.count("defaultLevel"), true);
        if constexpr(std::is_convertible_v<T, Diagnosticable>) {
            EXPECT_EQ(json.at("isDiagnosticableValue"), true);
        } else {
            EXPECT_EQ(json.count("isDiagnosticableValue"), false);
        }
        validateNodeJsonSerializationHelper(json, property);
    }
    
    template <typename T>
    void validatePropertyJsonSerialization(const std::shared_ptr<DiagnosticsProperty<T>>& property) {
        validatePropertyJsonSerializationHelper<T>(simulateJsonSerialization(property), property);
    }
    
    void validateStringPropertyJsonSerialization(const std::shared_ptr<StringProperty>& property) {
        auto result = simulateJsonSerialization(property);
        if (result.count("quoted") && result.at("quoted").has_value()) {
            auto quoted = std::any_cast<bool&>(result.at("quoted").value());
            EXPECT_EQ(quoted, property->quoted);
        }
    
        EXPECT_TRUE(false) << "JSON [quoted] is empty";
    }
    
    void validateFlagPropertyJsonSerialization(const std::shared_ptr<FlagProperty>& property) {
        auto json = simulateJsonSerialization(property);
        validate<std::string>(json, "ifTrue", property->ifTrue);
        validate<std::string>(json, "ifFalse", property->ifFalse);
        validatePropertyJsonSerializationHelper<bool>(json, property);
    }
    
    void validateDoublePropertyJsonSerialization(const std::shared_ptr<DoubleProperty>& property) {
        auto json = simulateJsonSerialization(property);
        validate<std::string>(json, "unit", property->unit);
        validate<std::string>(json, "numberToString", property->numberToString());
        validatePropertyJsonSerializationHelper<double>(json, property);
    }
    
    template <typename T>
    void validateObjectFlagPropertyJsonSerialization(const std::shared_ptr<ObjectFlagProperty<T>>& property) {
        auto json = simulateJsonSerialization(property);
        validate<std::string>(json, "ifPresent", property->ifPresent);
        validatePropertyJsonSerializationHelper<T>(json, property);
    }
    
    template <typename T>
    void validateIterableFlagsPropertyJsonSerialization(const std::shared_ptr<FlagsSummary<T>>& property) {
        auto json = simulateJsonSerialization(property);
        if (property->getValue2().empty()) {
            EXPECT_EQ(json.count("values"), false);
        } else {
            std::vector<std::string> expect;
            for (const auto& entry : property->getValue2()) {
                if (entry.second.has_value()) {
                    expect.push_back(entry.first);
                }
            }
            EXPECT_EQ(std::any_cast<std::vector<std::string>>(json.at("values").value()), expect);
        }
        validatePropertyJsonSerializationHelper<std::unordered_map<std::string, std::optional<T>>>(json, property);
    }
    
    template <typename T>
    void validateIterablePropertyJsonSerialization(const std::shared_ptr<IterableProperty<T>>& property) {
        auto json = simulateJsonSerialization(property);
        auto v = property->getValue2();
        if (!v.has_value()) {
            EXPECT_EQ(json.count("values"), false);
        } else {
            std::vector<std::string> expect(v.value().size());
            std::transform(
                v.value().begin(), 
                v.value().end(), 
                expect.begin(),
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
            EXPECT_EQ(std::any_cast<std::vector<std::string>>(json.at("values").value()), expect);
        }
        validatePropertyJsonSerializationHelper<std::vector<T>>(json, property);
    }

    // Returns true if [c] represents a whitespace code unit.
    bool isWhitespace(int c) {
        return (c <= 0x000D && c >= 0x0009) || c == 0x0020;
    }
    
    // Returns true if [c] represents a vertical line Unicode line art code unit.
    //
    // See [https://en.wikipedia.org/wiki/Box-drawing_character]. This method only
    // specifies vertical line art code units currently used by Flutter line art.
    // There are other line art characters that technically also represent vertical
    // lines.
    bool isVerticalLine(int c) {
        return c == 0x2502 || c == 0x2503 || c == 0x2551 || c == 0x254e;
    }
    
    // Returns whether a [line] is all vertical tree connector characters.
    //
    // Example vertical tree connector characters: `│ ║ ╎`.
    // The last line of a text tree contains only vertical tree connector
    // characters indicates a poorly formatted tree.
    bool isAllTreeConnectorCharacters(const std::string& line) {
        for (char ch : line) {
            int c = static_cast<int>(static_cast<unsigned char>(ch));
            if (!isWhitespace(c) && !isVerticalLine(c)) {
                return false;
            }
        }
        return true;
    }
    
    bool hasAGoodToStringDeep(const std::shared_ptr<TestTree>& value) {
        std::vector<std::string> issues;
        auto description = value->toStringDeep();
        if (description.back() == '\n') {
            description.pop_back();
        } else {
            issues.emplace_back("Not terminated with a line break.");
        }
        std::vector<std::string> lines = split(description, '\n');
        if (lines.size() < 2) {
            issues.emplace_back("Does not have multiple lines.");
        }

        if (description.find("Instance of ") != std::string::npos) {
            issues.emplace_back("Contains text \"Instance of \".");
        }

        for (size_t i = 0; i < lines.size(); ++i) {
            const std::string& line = lines[i];
            if (line.empty()) {
                issues.emplace_back("Line " + std::to_string(i + 1) + " is empty.");
            }
        }

        if (!lines.empty() && isAllTreeConnectorCharacters(lines.back())) {
            issues.emplace_back("Last line is all tree connector characters.");
        }

        const std::string prefixLineOne = "PREFIX_LINE_ONE____";
        const std::string prefixOtherLines = "PREFIX_OTHER_LINES_";
        std::vector<std::string> prefixIssues;
        std::string descriptionWithPrefixes = value->toStringDeep(prefixLineOne, prefixOtherLines);
        if (descriptionWithPrefixes.back() == '\n') {
            descriptionWithPrefixes.pop_back();
        }
        std::vector<std::string> linesWithPrefixes = split(descriptionWithPrefixes, '\n');
        if (!linesWithPrefixes.empty() && linesWithPrefixes.front().find(prefixLineOne) != 0) {
            prefixIssues.emplace_back("First line does not contain expected prefix.");
        }

        for (size_t i = 1; i < linesWithPrefixes.size(); ++i) {
            if (linesWithPrefixes[i].find(prefixOtherLines) != 0) {
                prefixIssues.emplace_back("Line " + std::to_string(i + 1) + " does not contain the expected prefix.");
            }
        }

        if (!issues.empty() || !prefixIssues.empty()) {
            std::cout << "Mismatch issues:" << std::endl;
            for (const auto& issue : issues) {
                std::cout << issue << std::endl;
            }
            for (const auto& issue : prefixIssues) {
                std::cout << issue << std::endl;
            }
            // DEBUG
            return true;
        }

        return true; 
    }

    std::string normalizeString(const std::string& value) {
        std::regex pattern(R"(#[\da-fA-F]{5})");
        return std::regex_replace(value, pattern, "#00000");
    }

    
    bool equalsIgnoringHashCodes(const std::string& actual, const std::string& expect) {
        std::string normalized = normalizeString(actual);
        if (normalized != expect) {
            return false;
        }
        return true; 
    }
} // namespace keels

using namespace keels;
using json = nlohmann::json;

TEST(DiagnosticsTest, TreeDiagnosticsMixinControlTest) {
    auto goldenStyleTest = [](
        const std::string& description,
        const std::optional<DiagnosticsTreeStyle>& style = std::nullopt,
        const std::optional<DiagnosticsTreeStyle>& lastChildStyle = std::nullopt,
        const std::string& golden = ""
    ) {

        std::vector<std::shared_ptr<TestTree>> childrenOfNodeB = {
            std::make_shared<TestTree>("node B1", style),
            std::make_shared<TestTree>("node B2", style),
            std::make_shared<TestTree>("node B3", lastChildStyle.has_value() ? lastChildStyle : style)
        };
        std::vector<std::shared_ptr<TestTree>> children = {
            std::make_shared<TestTree>("node A", style),
            std::make_shared<TestTree>("node B", style, childrenOfNodeB),
            std::make_shared<TestTree>("node C", lastChildStyle.has_value() ? lastChildStyle : style)
        };

        auto tree = std::make_shared<TestTree>("", lastChildStyle, children);
        EXPECT_TRUE(hasAGoodToStringDeep(tree));
        EXPECT_TRUE(equalsIgnoringHashCodes(tree->toDiagnosticsNode(std::nullopt, style)->toStringDeep(), golden)) << description;

        validateNodeJsonSerialization(tree->toDiagnosticsNode());
    };
    std::string golden =
        "TestTree#00000\n"
        "├child node A: TestTree#00000\n"
        "├child node B: TestTree#00000\n"
        "│├child node B1: TestTree#00000\n"
        "│├child node B2: TestTree#00000\n"
        "│└child node B3: TestTree#00000\n"
        "└child node C: TestTree#00000\n";
    goldenStyleTest("dense", DiagnosticsTreeStyle::DENSE, std::nullopt, golden);

    golden =
        "TestTree#00000\n"
        " ├─child node A: TestTree#00000\n"
        " ├─child node B: TestTree#00000\n"
        " │ ├─child node B1: TestTree#00000\n"
        " │ ├─child node B2: TestTree#00000\n"
        " │ └─child node B3: TestTree#00000\n"
        " └─child node C: TestTree#00000\n";
    goldenStyleTest("sparse", DiagnosticsTreeStyle::SPARSE, std::nullopt, golden);

    golden =
        "TestTree#00000\n"
        " ╎╌child node A: TestTree#00000\n"
        " ╎╌child node B: TestTree#00000\n"
        " ╎ ╎╌child node B1: TestTree#00000\n"
        " ╎ ╎╌child node B2: TestTree#00000\n"
        " ╎ └╌child node B3: TestTree#00000\n"
        " └╌child node C: TestTree#00000\n";
    goldenStyleTest("dashed", DiagnosticsTreeStyle::OFF_STAGE, std::nullopt, golden);

    golden =
        "TestTree#00000\n"
        " ├─child node A: TestTree#00000\n"
        " ├─child node B: TestTree#00000\n"
        " │ ├─child node B1: TestTree#00000\n"
        " │ ├─child node B2: TestTree#00000\n"
        " │ ╘═╦══ child node B3 ═══\n"
        " │   ║ TestTree#00000\n"
        " │   ╚═══════════\n"
        " ╘═╦══ child node C ═══\n"
        "   ║ TestTree#00000\n"
        "   ╚═══════════\n";
    goldenStyleTest("leaf children", DiagnosticsTreeStyle::SPARSE, DiagnosticsTreeStyle::TRANSITION, golden);

    golden =
        "TestTree#00000\n"
        " ├─child node A: TestTree#00000\n"
        " ├─child node B: TestTree#00000\n"
        " │ ├─child node B1: TestTree#00000\n"
        " │ ├─child node B2: TestTree#00000\n"
        " │ ╘═╦══╡ CHILD NODE B3: TESTTREE#00000 ╞═══════════════════════════════\n"
        " │   ╚══════════════════════════════════════════════════════════════════\n"
        " ╘═╦══╡ CHILD NODE C: TESTTREE#00000 ╞════════════════════════════════\n"
        "   ╚══════════════════════════════════════════════════════════════════\n";
    goldenStyleTest("error children", DiagnosticsTreeStyle::SPARSE, DiagnosticsTreeStyle::ERROR, golden);

    golden =
        "TestTree#00000:\n"
        "  ╞═╦══ child node A ═══\n"
        "  │ ║ TestTree#00000\n"
        "  │ ╚═══════════\n"
        "  ╞═╦══ child node B ═══\n"
        "  │ ║ TestTree#00000:\n"
        "  │ ║   ╞═╦══ child node B1 ═══\n"
        "  │ ║   │ ║ TestTree#00000\n"
        "  │ ║   │ ╚═══════════\n"
        "  │ ║   ╞═╦══ child node B2 ═══\n"
        "  │ ║   │ ║ TestTree#00000\n"
        "  │ ║   │ ╚═══════════\n"
        "  │ ║   ╘═╦══ child node B3 ═══\n"
        "  │ ║     ║ TestTree#00000\n"
        "  │ ║     ╚═══════════\n"
        "  │ ╚═══════════\n"
        "  ╘═╦══ child node C ═══\n"
        "    ║ TestTree#00000\n"
        "    ╚═══════════\n";
    goldenStyleTest("transition", DiagnosticsTreeStyle::TRANSITION, std::nullopt, golden);

    golden =
        "══╡ TESTTREE#00000 ╞═════════════════════════════════════════════\n"
        "╞═╦══╡ CHILD NODE A: TESTTREE#00000 ╞════════════════════════════════\n"
        "│ ╚══════════════════════════════════════════════════════════════════\n"
        "╞═╦══╡ CHILD NODE B: TESTTREE#00000 ╞════════════════════════════════\n"
        "│ ║ ╞═╦══╡ CHILD NODE B1: TESTTREE#00000 ╞═══════════════════════════════\n"
        "│ ║ │ ╚══════════════════════════════════════════════════════════════════\n"
        "│ ║ ╞═╦══╡ CHILD NODE B2: TESTTREE#00000 ╞═══════════════════════════════\n"
        "│ ║ │ ╚══════════════════════════════════════════════════════════════════\n"
        "│ ║ ╘═╦══╡ CHILD NODE B3: TESTTREE#00000 ╞═══════════════════════════════\n"
        "│ ║   ╚══════════════════════════════════════════════════════════════════\n"
        "│ ╚══════════════════════════════════════════════════════════════════\n"
        "╘═╦══╡ CHILD NODE C: TESTTREE#00000 ╞════════════════════════════════\n"
        "  ╚══════════════════════════════════════════════════════════════════\n"
        "═════════════════════════════════════════════════════════════════\n";
    goldenStyleTest("error", DiagnosticsTreeStyle::ERROR, std::nullopt, golden);

    golden =
        "TestTree#00000:\n"
        "  child node A: TestTree#00000\n"
        "  child node B: TestTree#00000:\n"
        "    child node B1: TestTree#00000\n"
        "    child node B2: TestTree#00000\n"
        "    child node B3: TestTree#00000\n"
        "  child node C: TestTree#00000\n";
    goldenStyleTest("whitespace", DiagnosticsTreeStyle::WHITESPACE, std::nullopt, golden);

    goldenStyleTest("single line", DiagnosticsTreeStyle::SINGLE_LINE, std::nullopt, "TestTree#00000");
}

TEST(DiagnosticsTest, TreeDiagnosticsMixinTreeWithPropertiesTest) {
    auto goldenStyleTest = [](
        const std::string& description,
        const std::string& golden,
        const std::optional<DiagnosticsTreeStyle>& style = std::nullopt,
        const std::optional<DiagnosticsTreeStyle>& lastChildStyle = std::nullopt,
        const DiagnosticsTreeStyle propertyStyle = DiagnosticsTreeStyle::SINGLE_LINE,
        const std::optional<std::string>& name = std::nullopt
    ) {
        std::vector<std::shared_ptr<DiagnosticsNode>> properties = {
            std::make_shared<StringProperty>("stringProperty1", "value1", std::nullopt, std::nullopt, true, kNoDefaultValue, false, std::nullopt, propertyStyle, DiagnosticLevel::INFO),
            std::make_shared<DoubleProperty>("doubleProperty1", 42.5, std::nullopt, std::nullopt, std::nullopt, kNoDefaultValue, true, propertyStyle, DiagnosticLevel::INFO),
            std::make_shared<DoubleProperty>("roundedProperty", 1.0 / 3.0, std::nullopt, std::nullopt, std::nullopt, kNoDefaultValue, true, propertyStyle, DiagnosticLevel::INFO),
            std::make_shared<StringProperty>("DO_NOT_SHOW", "DO_NOT_SHOW", std::nullopt, std::nullopt, true, kNoDefaultValue, false, std::nullopt, propertyStyle, DiagnosticLevel::HIDDEN),
            std::make_shared<DiagnosticsProperty<std::string>>("DO_NOT_SHOW_NULL", std::nullopt, std::nullopt, std::nullopt, std::nullopt, true, true, std::nullopt, std::nullopt, false, std::nullopt, false, true, true, propertyStyle, DiagnosticLevel::INFO),
            std::make_shared<DiagnosticsProperty<std::string>>("nullProperty", std::nullopt, std::nullopt, std::nullopt, std::nullopt, true, true, kNoDefaultValue, std::nullopt, false, std::nullopt, false, true, true, propertyStyle, DiagnosticLevel::INFO),
            std::make_shared<StringProperty>("node_type", "<root node>", std::nullopt, std::nullopt, false, kNoDefaultValue, false, std::nullopt, propertyStyle, DiagnosticLevel::INFO),
        };

        std::vector<std::shared_ptr<TestTree>> children = {
            std::make_shared<TestTree>("node A", style),
            std::make_shared<TestTree>(
                "node B", 
                style, 
                std::vector<std::shared_ptr<TestTree>>{
                    std::make_shared<TestTree>("node B1", style),
                    std::make_shared<TestTree>("node B2", style, std::vector<std::shared_ptr<TestTree>>{}, std::vector<std::shared_ptr<DiagnosticsNode>>{
                        std::make_shared<StringProperty>("property1", "value1", std::nullopt, std::nullopt, true, kNoDefaultValue, false, std::nullopt, propertyStyle, DiagnosticLevel::INFO)
                    }),
                    std::make_shared<TestTree>("node B3", lastChildStyle.has_value() ? lastChildStyle : style, std::vector<std::shared_ptr<TestTree>>{}, std::vector<std::shared_ptr<DiagnosticsNode>>{
                        std::make_shared<StringProperty>("node_type", "<leaf node>", std::nullopt, std::nullopt, false, kNoDefaultValue, false, std::nullopt, propertyStyle, DiagnosticLevel::INFO),
                        std::make_shared<IntProperty>("foo", 42, std::nullopt, true, std::nullopt, kNoDefaultValue, propertyStyle, DiagnosticLevel::INFO)
                    })
                },
                std::vector<std::shared_ptr<DiagnosticsNode>>{
                    std::make_shared<StringProperty>("p1", "v1", std::nullopt, std::nullopt, true, kNoDefaultValue, false, std::nullopt, propertyStyle, DiagnosticLevel::INFO),
                    std::make_shared<StringProperty>("p2", "v2", std::nullopt, std::nullopt, true, kNoDefaultValue, false, std::nullopt, propertyStyle, DiagnosticLevel::INFO)
                }
            ),
            std::make_shared<TestTree>("node C", lastChildStyle.has_value() ? lastChildStyle : style, std::vector<std::shared_ptr<TestTree>>{}, std::vector<std::shared_ptr<DiagnosticsNode>>{
                std::make_shared<StringProperty>("foo", "multi\nline\nvalue!", std::nullopt, std::nullopt, true, kNoDefaultValue, false, std::nullopt, propertyStyle, DiagnosticLevel::INFO)
            })
        };

        auto tree = std::make_shared<TestTree>("", lastChildStyle, children, properties);
        if (tree->style.has_value() && tree->style.value() != DiagnosticsTreeStyle::SINGLE_LINE && tree->style.value() != DiagnosticsTreeStyle::ERROR_PROPERTY) {
            EXPECT_TRUE(hasAGoodToStringDeep(tree));
        }

        EXPECT_TRUE(equalsIgnoringHashCodes(tree->toDiagnosticsNode(name, style)->toStringDeep(), golden)) << description;

        validateNodeJsonSerialization(tree->toDiagnosticsNode());
    };

    std::string golden = 
        "TestTree#00000\n"
        " │ stringProperty1: value1\n"
        " │ doubleProperty1: 42.5\n"
        " │ roundedProperty: 0.3\n"
        " │ nullProperty: null\n"
        " │ <root node>\n"
        " │\n"
        " ├─child node A: TestTree#00000\n"
        " ├─child node B: TestTree#00000\n"
        " │ │ p1: v1\n"
        " │ │ p2: v2\n"
        " │ │\n"
        " │ ├─child node B1: TestTree#00000\n"
        " │ ├─child node B2: TestTree#00000\n"
        " │ │   property1: value1\n"
        " │ │\n"
        " │ └─child node B3: TestTree#00000\n"
        " │     <leaf node>\n"
        " │     foo: 42\n"
        " │\n"
        " └─child node C: TestTree#00000\n"
        "     foo:\n"
        "       multi\n"
        "       line\n"
        "       value!\n";

    goldenStyleTest("sparse", golden, DiagnosticsTreeStyle::SPARSE);

    golden = 
        "TestTree#00000\n"
        " │ stringProperty1:\n"
        " │   value1\n"
        " │ doubleProperty1:\n"
        " │   42.5\n"
        " │ roundedProperty:\n"
        " │   0.3\n"
        " │ nullProperty:\n"
        " │   null\n"
        " │ <root node>\n"
        " │\n"
        " ├─child node A: TestTree#00000\n"
        " ├─child node B: TestTree#00000\n"
        " │ │ p1:\n"
        " │ │   v1\n"
        " │ │ p2:\n"
        " │ │   v2\n"
        " │ │\n"
        " │ ├─child node B1: TestTree#00000\n"
        " │ ├─child node B2: TestTree#00000\n"
        " │ │   property1:\n"
        " │ │     value1\n"
        " │ │\n"
        " │ └─child node B3: TestTree#00000\n"
        " │     <leaf node>\n"
        " │     foo:\n"
        " │       42\n"
        " │\n"
        " └─child node C: TestTree#00000\n"
        "     foo:\n"
        "       multi\n"
        "       line\n"
        "       value!\n";
    goldenStyleTest("sparse with indented single line properties", golden, DiagnosticsTreeStyle::SPARSE, std::nullopt, DiagnosticsTreeStyle::ERROR_PROPERTY);

    golden = 
        "TestTree#00000(stringProperty1: value1, doubleProperty1: 42.5, roundedProperty: 0.3, nullProperty: null, <root node>)\n"
        "├child node A: TestTree#00000\n"
        "├child node B: TestTree#00000(p1: v1, p2: v2)\n"
        "│├child node B1: TestTree#00000\n"
        "│├child node B2: TestTree#00000(property1: value1)\n"
        "│└child node B3: TestTree#00000(<leaf node>, foo: 42)\n"
        "└child node C: TestTree#00000(foo: multi\\nline\\nvalue!)\n";
    goldenStyleTest("dense", golden, DiagnosticsTreeStyle::DENSE);

    golden = 
        "TestTree#00000\n"
        " │ stringProperty1: value1\n"
        " │ doubleProperty1: 42.5\n"
        " │ roundedProperty: 0.3\n"
        " │ nullProperty: null\n"
        " │ <root node>\n"
        " │\n"
        " ╎╌child node A: TestTree#00000\n"
        " ╎╌child node B: TestTree#00000\n"
        " ╎ │ p1: v1\n"
        " ╎ │ p2: v2\n"
        " ╎ │\n"
        " ╎ ╎╌child node B1: TestTree#00000\n"
        " ╎ ╎╌child node B2: TestTree#00000\n"
        " ╎ ╎   property1: value1\n"
        " ╎ ╎\n"
        " ╎ └╌child node B3: TestTree#00000\n"
        " ╎     <leaf node>\n"
        " ╎     foo: 42\n"
        " ╎\n"
        " └╌child node C: TestTree#00000\n"
        "     foo:\n"
        "       multi\n"
        "       line\n"
        "       value!\n";
    goldenStyleTest("dashed", golden, DiagnosticsTreeStyle::OFF_STAGE);

    golden = 
        "TestTree#00000\n"
        " │ stringProperty1: value1\n"
        " │ doubleProperty1: 42.5\n"
        " │ roundedProperty: 0.3\n"
        " │ nullProperty: null\n"
        " │ <root node>\n"
        " │\n"
        " ├─child node A: TestTree#00000\n"
        " ├─child node B: TestTree#00000\n"
        " │ │ p1: v1\n"
        " │ │ p2: v2\n"
        " │ │\n"
        " │ ├─child node B1: TestTree#00000\n"
        " │ ├─child node B2: TestTree#00000\n"
        " │ │   property1: value1\n"
        " │ │\n"
        " │ ╘═╦══ child node B3 ═══\n"
        " │   ║ TestTree#00000:\n"
        " │   ║   <leaf node>\n"
        " │   ║   foo: 42\n"
        " │   ╚═══════════\n"
        " ╘═╦══ child node C ═══\n"
        "   ║ TestTree#00000:\n"
        "   ║   foo:\n"
        "   ║     multi\n"
        "   ║     line\n"
        "   ║     value!\n"
        "   ╚═══════════\n";
    goldenStyleTest("transition children", golden, DiagnosticsTreeStyle::SPARSE, DiagnosticsTreeStyle::TRANSITION);

    golden = 
        "TestTree#00000\n"
        " │ stringProperty1: value1\n"
        " │ doubleProperty1: 42.5\n"
        " │ roundedProperty: 0.3\n"
        " │ nullProperty: null\n"
        " │ <root node>\n"
        " │\n"
        " ├─child node A: TestTree#00000\n"
        " ├─child node B: TestTree#00000\n"
        " │ │ p1: v1\n"
        " │ │ p2: v2\n"
        " │ │\n"
        " │ ├─child node B1: TestTree#00000\n"
        " │ ├─child node B2: TestTree#00000\n"
        " │ │   property1: value1\n"
        " │ │\n"
        " │ ╘═╦══╡ CHILD NODE B3: TESTTREE#00000 ╞═══════════════════════════════\n"
        " │   ║ <leaf node>\n"
        " │   ║ foo: 42\n"
        " │   ╚══════════════════════════════════════════════════════════════════\n"
        " ╘═╦══╡ CHILD NODE C: TESTTREE#00000 ╞════════════════════════════════\n"
        "   ║ foo:\n"
        "   ║   multi\n"
        "   ║   line\n"
        "   ║   value!\n"
        "   ╚══════════════════════════════════════════════════════════════════\n";
    goldenStyleTest("error children", golden, DiagnosticsTreeStyle::SPARSE, DiagnosticsTreeStyle::ERROR);

    golden = 
        "TestTree#00000:\n"
        "  stringProperty1: value1\n"
        "  doubleProperty1: 42.5\n"
        "  roundedProperty: 0.3\n"
        "  nullProperty: null\n"
        "  <root node>\n"
        "  ╞═╦══ child node A ═══\n"
        "  │ ║ TestTree#00000\n"
        "  │ ╚═══════════\n"
        "  ╞═╦══ child node B ═══\n"
        "  │ ║ TestTree#00000:\n"
        "  │ ║   p1: v1\n"
        "  │ ║   p2: v2\n"
        "  │ ║   ╞═╦══ child node B1 ═══\n"
        "  │ ║   │ ║ TestTree#00000\n"
        "  │ ║   │ ╚═══════════\n"
        "  │ ║   ╞═╦══ child node B2 ═══\n"
        "  │ ║   │ ║ TestTree#00000:\n"
        "  │ ║   │ ║   property1: value1\n"
        "  │ ║   │ ╚═══════════\n"
        "  │ ║   ╘═╦══ child node B3 ═══\n"
        "  │ ║     ║ TestTree#00000:\n"
        "  │ ║     ║   <leaf node>\n"
        "  │ ║     ║   foo: 42\n"
        "  │ ║     ╚═══════════\n"
        "  │ ╚═══════════\n"
        "  ╘═╦══ child node C ═══\n"
        "    ║ TestTree#00000:\n"
        "    ║   foo:\n"
        "    ║     multi\n"
        "    ║     line\n"
        "    ║     value!\n"
        "    ╚═══════════\n";
    goldenStyleTest("transition", golden, DiagnosticsTreeStyle::TRANSITION);

    golden = 
        "TestTree#00000:\n"
        "  stringProperty1: value1\n"
        "  doubleProperty1: 42.5\n"
        "  roundedProperty: 0.3\n"
        "  nullProperty: null\n"
        "  <root node>\n"
        "  child node A: TestTree#00000\n"
        "  child node B: TestTree#00000:\n"
        "    p1: v1\n"
        "    p2: v2\n"
        "    child node B1: TestTree#00000\n"
        "    child node B2: TestTree#00000:\n"
        "      property1: value1\n"
        "    child node B3: TestTree#00000:\n"
        "      <leaf node>\n"
        "      foo: 42\n"
        "  child node C: TestTree#00000:\n"
        "    foo:\n"
        "      multi\n"
        "      line\n"
        "      value!\n";
    goldenStyleTest("whitespace", golden, DiagnosticsTreeStyle::WHITESPACE);

    golden = 
        "TestTree#00000:\n"
        "stringProperty1: value1\n"
        "doubleProperty1: 42.5\n"
        "roundedProperty: 0.3\n"
        "nullProperty: null\n"
        "<root node>\n"
        "child node A: TestTree#00000\n"
        "child node B: TestTree#00000:\n"
        "p1: v1\n"
        "p2: v2\n"
        "child node B1: TestTree#00000\n"
        "child node B2: TestTree#00000:\n"
        "property1: value1\n"
        "child node B3: TestTree#00000:\n"
        "<leaf node>\n"
        "foo: 42\n"
        "child node C: TestTree#00000:\n"
        "foo:\n"
        "  multi\n"
        "  line\n"
        "  value!\n";
    goldenStyleTest("flat", golden, DiagnosticsTreeStyle::FLAT);

    golden = "TestTree#00000(stringProperty1: value1, doubleProperty1: 42.5, roundedProperty: 0.3, nullProperty: null, <root node>)";
    goldenStyleTest("single line", golden, DiagnosticsTreeStyle::SINGLE_LINE);

    golden = "some name: TestTree#00000(stringProperty1: value1, doubleProperty1: 42.5, roundedProperty: 0.3, nullProperty: null, <root node>)";
    goldenStyleTest("single line", golden, DiagnosticsTreeStyle::SINGLE_LINE, std::nullopt, DiagnosticsTreeStyle::SINGLE_LINE, "some name");

    golden = "TestTree#00000(stringProperty1: value1, doubleProperty1: 42.5, roundedProperty: 0.3, nullProperty: null, <root node>)\n";
    goldenStyleTest("indented single line", golden, DiagnosticsTreeStyle::ERROR_PROPERTY);

    golden = 
        "some name:\n"
        "  TestTree#00000(stringProperty1: value1, doubleProperty1: 42.5, roundedProperty: 0.3, nullProperty: null, <root node>)\n";
    goldenStyleTest("indented single line", golden, DiagnosticsTreeStyle::ERROR_PROPERTY, std::nullopt, DiagnosticsTreeStyle::SINGLE_LINE, "some name");

    golden = 
        "TestTree#00000\n"
        " │ stringProperty1: value1\n"
        " │ doubleProperty1: 42.5\n"
        " │ roundedProperty: 0.3\n"
        " │ nullProperty: null\n"
        " │ <root node>\n"
        " │\n"
        " ├─child node A: TestTree#00000\n"
        " ├─child node B: TestTree#00000\n"
        " │ │ p1: v1\n"
        " │ │ p2: v2\n"
        " │ │\n"
        " │ ├─child node B1: TestTree#00000\n"
        " │ ├─child node B2: TestTree#00000\n"
        " │ │   property1: value1\n"
        " │ │\n"
        " │ └─child node B3: TestTree#00000(<leaf node>, foo: 42)\n"
        " └─child node C: TestTree#00000(foo: multi\\nline\\nvalue!)\n";
    goldenStyleTest("single line last child", golden, DiagnosticsTreeStyle::SPARSE, DiagnosticsTreeStyle::SINGLE_LINE);

    golden = 
        "TestTree#00000\n"
        " │ stringProperty1: value1\n"
        " │ doubleProperty1: 42.5\n"
        " │ roundedProperty: 0.3\n"
        " │ nullProperty: null\n"
        " │ <root node>\n"
        " │\n"
        " ├─child node A: TestTree#00000\n"
        " ├─child node B: TestTree#00000\n"
        " │ │ p1: v1\n"
        " │ │ p2: v2\n"
        " │ │\n"
        " │ ├─child node B1: TestTree#00000\n"
        " │ ├─child node B2: TestTree#00000\n"
        " │ │   property1: value1\n"
        " │ │\n"
        " │ └─child node B3:\n"
        " │     TestTree#00000(<leaf node>, foo: 42)\n"
        " └─child node C:\n"
        "     TestTree#00000(foo: multi\\nline\\nvalue!)\n";
    goldenStyleTest("indented single line last child", golden, DiagnosticsTreeStyle::SPARSE, DiagnosticsTreeStyle::ERROR_PROPERTY);
}



// #endif

TEST(DiagnosticsTest, ToStringTest) {
    auto tree = std::make_shared<TestTree>(
        "", 
        std::nullopt, 
        std::vector<std::shared_ptr<TestTree>>{
            std::make_shared<TestTree>("node A")
        }, 
        std::vector<std::shared_ptr<DiagnosticsNode>>{
            std::make_shared<StringProperty>("stringProperty1", "value1", std::nullopt, std::nullopt, true, kNoDefaultValue, false),
            std::make_shared<DoubleProperty>("doubleProperty1", 42.5),
            std::make_shared<DoubleProperty>("roundedProperty", 1.0 / 3.0),
            std::make_shared<StringProperty>("DO_NOT_SHOW", "DO_NOT_SHOW", std::nullopt, std::nullopt, true, kNoDefaultValue, false, std::nullopt, DiagnosticsTreeStyle::SINGLE_LINE, DiagnosticLevel::HIDDEN),
            std::make_shared<StringProperty>("DEBUG_ONLY", "DEBUG_ONLY", std::nullopt, std::nullopt, true, kNoDefaultValue, false, std::nullopt, DiagnosticsTreeStyle::SINGLE_LINE, DiagnosticLevel::DEBUG)
        }
    );

    EXPECT_TRUE(equalsIgnoringHashCodes(tree->toString(), "TestTree#00000(stringProperty1: value1, doubleProperty1: 42.5, roundedProperty: 0.3)"));

    EXPECT_TRUE(equalsIgnoringHashCodes(tree->toString(DiagnosticLevel::DEBUG), "TestTree#00000(stringProperty1: value1, doubleProperty1: 42.5, roundedProperty: 0.3, DEBUG_ONLY: DEBUG_ONLY)"));
}

TEST(DiagnosticsTest, TransitionTest) {
    auto tree = std::make_shared<TestTree>(
        "",
        DiagnosticsTreeStyle::SPARSE,
        std::vector<std::shared_ptr<TestTree>>{
            std::make_shared<TestTree>(
                "node transition",
                DiagnosticsTreeStyle::TRANSITION,
                std::vector<std::shared_ptr<TestTree>>{
                    std::make_shared<TestTree>("dense child", DiagnosticsTreeStyle::DENSE),
                    std::make_shared<TestTree>(
                        "dense", 
                        DiagnosticsTreeStyle::DENSE, 
                        std::vector<std::shared_ptr<TestTree>>{},
                        std::vector<std::shared_ptr<DiagnosticsNode>>{
                            std::make_shared<StringProperty>("property1", "value1")
                        }
                    ),
                    std::make_shared<TestTree>(
                        "node B3", 
                        DiagnosticsTreeStyle::DENSE, 
                        std::vector<std::shared_ptr<TestTree>>{},
                        std::vector<std::shared_ptr<DiagnosticsNode>>{
                            std::make_shared<StringProperty>("node_type", "<leaf node>", std::nullopt, std::nullopt, false, kNoDefaultValue, false),
                            std::make_shared<IntProperty>("foo", 42)
                        }
                    ),
                },
                std::vector<std::shared_ptr<DiagnosticsNode>>{
                    std::make_shared<StringProperty>("p1", "v1"),
                    std::make_shared<TestTree>("", std::nullopt, std::vector<std::shared_ptr<TestTree>>{}, std::vector<std::shared_ptr<DiagnosticsNode>>{
                        std::make_shared<DiagnosticsProperty<bool>>("survived", true)
                    })->toDiagnosticsNode("tree property", DiagnosticsTreeStyle::WHITESPACE)
                }
            ),
            std::make_shared<TestTree>("node C", DiagnosticsTreeStyle::SPARSE, std::vector<std::shared_ptr<TestTree>>{}, std::vector<std::shared_ptr<DiagnosticsNode>>{
                std::make_shared<StringProperty>("foo", "multi\nline\nvalue!", std::nullopt, std::nullopt, true, kNoDefaultValue, false)
            })
        },
        std::vector<std::shared_ptr<DiagnosticsNode>>{
            std::make_shared<StringProperty>("stringProperty1", "value1")
        }
    );

    EXPECT_TRUE(hasAGoodToStringDeep(tree));

    std::string expect = 
        "TestTree#00000\n"
        " │ stringProperty1: \"value1\"\n"
        " ╞═╦══ child node transition ═══\n"
        " │ ║ TestTree#00000:\n"
        " │ ║   p1: \"v1\"\n"
        " │ ║   tree property: TestTree#00000:\n"
        " │ ║     survived: true\n"
        " │ ║   ├child dense child: TestTree#00000\n"
        " │ ║   ├child dense: TestTree#00000(property1: \"value1\")\n"
        " │ ║   └child node B3: TestTree#00000(<leaf node>, foo: 42)\n"
        " │ ╚═══════════\n"
        " └─child node C: TestTree#00000\n"
        "     foo:\n"
        "       multi\n"
        "       line\n"
        "       value!\n";
    EXPECT_TRUE(equalsIgnoringHashCodes(tree->toDiagnosticsNode()->toStringDeep(), expect));
}

TEST(DiagnosticsTest, DescribeEnumTest) {
    EXPECT_EQ(describeEnum<ExampleEnum>(ExampleEnum::hello), "hello");
    EXPECT_EQ(describeEnum<ExampleEnum>(ExampleEnum::world), "world");
    EXPECT_EQ(describeEnum<ExampleEnum>(ExampleEnum::deferToChild), "deferToChild");
}

TEST(DiagnosticsTest, StringPropertyTest) {
    EXPECT_EQ(std::make_shared<StringProperty>("name", "value", std::nullopt, std::nullopt, true, kNoDefaultValue, false)->toString(), "name: value");
}

TEST(DiagnosticsTest, BoolPropertyTest) {
    auto trueProperty = std::make_shared<DiagnosticsProperty<bool>>("name", true);
    EXPECT_EQ(trueProperty->toString(), "name: true");
    EXPECT_FALSE(trueProperty->isFiltered(DiagnosticLevel::INFO));
    EXPECT_TRUE(trueProperty->getValue2().value());
    validatePropertyJsonSerialization<bool>(trueProperty);

    auto falseProperty = std::make_shared<DiagnosticsProperty<bool>>("name", false);
    EXPECT_EQ(falseProperty->toString(), "name: false");
    EXPECT_FALSE(falseProperty->getValue2().value());
    EXPECT_FALSE(falseProperty->isFiltered(DiagnosticLevel::INFO));
    validatePropertyJsonSerialization<bool>(falseProperty);

    auto truthyProperty = std::make_shared<DiagnosticsProperty<bool>>("name", true, "truthy");
    EXPECT_EQ(truthyProperty->toString(), "name: truthy");
    validatePropertyJsonSerialization<bool>(truthyProperty);
    
    EXPECT_EQ(
        std::make_shared<DiagnosticsProperty<bool>>("name", true, std::nullopt, std::nullopt, std::nullopt, false) -> toString(),
        "true"
    );

    EXPECT_FALSE(std::make_shared<DiagnosticsProperty<bool>>("name", std::nullopt) -> isFiltered(DiagnosticLevel::INFO));

    EXPECT_TRUE(std::make_shared<DiagnosticsProperty<bool>>(
        "name", 
        true, 
        std::nullopt, 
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
        DiagnosticsTreeStyle::SINGLE_LINE, 
        DiagnosticLevel::HIDDEN) -> isFiltered(DiagnosticLevel::INFO)
    );

    EXPECT_TRUE(std::make_shared<DiagnosticsProperty<bool>>(
        "name", 
        std::nullopt, 
        std::nullopt, 
        std::nullopt, 
        std::nullopt, 
        true, 
        true, 
        std::nullopt) -> isFiltered(DiagnosticLevel::INFO)
    );

    auto missingBool = std::make_shared<DiagnosticsProperty<bool>>("name", std::nullopt, std::nullopt, "missing");
    EXPECT_EQ(missingBool->toString(), "name: missing");
    validatePropertyJsonSerialization<bool>(missingBool);
}

TEST(DiagnosticsTest, FlagPropertyTest) {
    auto trueFlag = std::make_shared<FlagProperty>("myFlag", true, "myFlag");
    EXPECT_EQ(trueFlag->toString(), "myFlag");
    validateFlagPropertyJsonSerialization(trueFlag);
    EXPECT_TRUE(trueFlag->getValue2().value());
    EXPECT_FALSE(trueFlag->isFiltered(DiagnosticLevel::FINE));

    auto falseFlag = std::make_shared<FlagProperty>("myFlag", false, "myFlag");
    validateFlagPropertyJsonSerialization(falseFlag);
    EXPECT_FALSE(falseFlag->getValue2().value());
    EXPECT_TRUE(falseFlag->isFiltered(DiagnosticLevel::FINE));

    auto show = std::make_shared<FlagProperty>("wasLayout", true, "layout computed");
    EXPECT_EQ(show->name.value(), "wasLayout");
    EXPECT_EQ(show->getValue2().value(), true);
    EXPECT_EQ(show->isFiltered(DiagnosticLevel::INFO), false);
    EXPECT_EQ(show->toString(), "layout computed");
    validateFlagPropertyJsonSerialization(show);

    auto hide = std::make_shared<FlagProperty>("wasLayout", false, "layout computed");
    EXPECT_EQ(hide->name.value(), "wasLayout");
    EXPECT_EQ(hide->getValue2().value(), false);
    EXPECT_EQ(hide->getLevel(), DiagnosticLevel::HIDDEN);
    EXPECT_EQ(hide->toString(), "wasLayout: false");
    validateFlagPropertyJsonSerialization(hide);

    auto hideTrue = std::make_shared<FlagProperty>("wasLayout", true, std::nullopt, "no layout computed");
    EXPECT_EQ(hideTrue->name.value(), "wasLayout");
    EXPECT_EQ(hideTrue->getValue2().value(), true);
    EXPECT_EQ(hideTrue->getLevel(), DiagnosticLevel::HIDDEN);
    EXPECT_EQ(hideTrue->toString(), "wasLayout: true");
    validateFlagPropertyJsonSerialization(hideTrue);
}

TEST(DiagnosticsTest, PropertyWithTooltipTest) {
    auto withTooltip = std::make_shared<DiagnosticsProperty<std::string>>(
        "name", 
        "value",
        std::nullopt,
        std::nullopt,
        std::nullopt,
        true,
        true,
        kNoDefaultValue,
        "tooltip"
    );

    EXPECT_EQ(withTooltip->toString(), "name: value (tooltip)");
    EXPECT_EQ(withTooltip->getValue2().value(), "value");
    EXPECT_FALSE(withTooltip->isFiltered(DiagnosticLevel::FINE));
    validatePropertyJsonSerialization<std::string>(withTooltip);
}

TEST(DiagnosticsTest, DoublePropertyTest) {
    auto doubleProperty = std::make_shared<DoubleProperty>("name", 42.0);
    EXPECT_EQ(doubleProperty->toString(), "name: 42.0");
    EXPECT_FALSE(doubleProperty->isFiltered(DiagnosticLevel::INFO));
    EXPECT_EQ(doubleProperty->getValue2().value(), 42.0);
    validateDoublePropertyJsonSerialization(doubleProperty);

    EXPECT_EQ(std::make_shared<DoubleProperty>("name", 1.3333)->toString(), "name: 1.3");

    EXPECT_EQ(std::make_shared<DoubleProperty>("name", std::nullopt)->toString(), "name: null");

    EXPECT_FALSE(std::make_shared<DoubleProperty>("name", std::nullopt)->isFiltered(DiagnosticLevel::INFO));

    EXPECT_EQ(std::make_shared<DoubleProperty>("name", std::nullopt, "missing")->toString(), "name: missing");

    auto doubleWithUnit = std::make_shared<DoubleProperty>("name", 42.0, std::nullopt, "px");
    EXPECT_EQ(doubleWithUnit->toString(), "name: 42.0px");
    validateDoublePropertyJsonSerialization(doubleWithUnit);
}

TEST(DiagnosticsTest, DoubleInfinitySerializationTest) {
    auto infProperty1 = std::make_shared<DoubleProperty>("double1", std::numeric_limits<double>::infinity());
    validateDoublePropertyJsonSerialization(infProperty1);
    EXPECT_EQ(infProperty1->toString(), "double1: inf");

    auto infProperty2 = std::make_shared<DoubleProperty>("double2", -std::numeric_limits<double>::infinity());
    validateDoublePropertyJsonSerialization(infProperty2);
    EXPECT_EQ(infProperty2->toString(), "double2: -inf");
}

TEST(DiagnosticsTest, UnsafeDoublePropertyTest) {
    auto safe = std::make_shared<DoubleProperty>(
        "name", 
        []()->std::optional<double> { return 42.0; }
    );
    EXPECT_EQ(safe->toString(), "name: 42.0");
    EXPECT_FALSE(safe->isFiltered(DiagnosticLevel::INFO));
    EXPECT_EQ(safe->getValue2().value(), 42.0);
    validateDoublePropertyJsonSerialization(safe);

    EXPECT_EQ(std::make_shared<DoubleProperty>(
        "name", 
        []()->std::optional<double> { return 1.3333; }
    )->toString(), "name: 1.3");

    EXPECT_EQ(std::make_shared<DoubleProperty>(
        "name", 
        []()->std::optional<double> { return std::nullopt; }
    )->toString(), "name: null");

    EXPECT_FALSE(std::make_shared<DoubleProperty>(
        "name", 
        []()->std::optional<double> { return std::nullopt; }
    )->isFiltered(DiagnosticLevel::INFO));

    // auto throwingProperty = std::make_shared<DoubleProperty>("name", []()->std::optional<double> {
    //     // TODO test function throw error
    // });
}

TEST(DiagnosticsTest, PercentPropertyTest) {
    EXPECT_EQ(std::make_shared<PercentProperty>("name", 0.4)->toString(), "name: 40.0%");

    auto complexPercentProperty = std::make_shared<PercentProperty>(
        "name", 
        0.99, 
        std::nullopt, 
        true, 
        "almost transparent", 
        "invisible"
    );
    EXPECT_EQ(complexPercentProperty->toString(), "name: 99.0% invisible (almost transparent)");
    validateDoublePropertyJsonSerialization(complexPercentProperty);

    EXPECT_EQ(std::make_shared<PercentProperty>(
        "name", 
        std::nullopt,
        std::nullopt, 
        true,
        "!",
        "invisible"
    )->toString(), "name: null (!)");

    EXPECT_EQ(std::make_shared<PercentProperty>("name", 0.4)->getValue2().value(), 0.4);

    EXPECT_EQ(std::make_shared<PercentProperty>("name", 0.0)->toString(), "name: 0.0%");

    EXPECT_EQ(std::make_shared<PercentProperty>("name", -10.0)->toString(), "name: 0.0%");

    EXPECT_EQ(std::make_shared<PercentProperty>("name", 1.0)->toString(), "name: 100.0%");

    EXPECT_EQ(std::make_shared<PercentProperty>("name", 3.0)->toString(), "name: 100.0%");

    EXPECT_EQ(std::make_shared<PercentProperty>("name", std::nullopt)->toString(), "name: null");

    EXPECT_EQ(std::make_shared<PercentProperty>("name", std::nullopt, "missing")->toString(), "name: missing");

    EXPECT_EQ(std::make_shared<PercentProperty>("name", std::nullopt, "missing", false)->toString(), "missing");

    EXPECT_EQ(std::make_shared<PercentProperty>("name", 0.5, std::nullopt, false)->toString(), "50.0%");
}

TEST(DiagnosticsTest, CallbackPropertyTest) {
    auto onClick = std::make_shared<std::function<void()>>([](){});
    auto present = std::make_shared<ObjectFlagProperty<std::shared_ptr<std::function<void()>>>>(
        "onClick", 
        onClick, 
        "clickable"
    );
    EXPECT_EQ(present->toString(), "clickable");
    EXPECT_FALSE(present->isFiltered(DiagnosticLevel::INFO));
    EXPECT_EQ(present->getValue2().value(), onClick);
    validateObjectFlagPropertyJsonSerialization<std::shared_ptr<std::function<void()>>>(present);

    auto missing = std::make_shared<ObjectFlagProperty<std::shared_ptr<std::function<void()>>>>(
        "onClick", 
        std::nullopt, 
        "clickable"
    );
    EXPECT_EQ(missing->toString(), "onClick: null");
    EXPECT_TRUE(missing->isFiltered(DiagnosticLevel::FINE));
    validateObjectFlagPropertyJsonSerialization<std::shared_ptr<std::function<void()>>>(missing);
}

TEST(DiagnosticsTest, MissingCallbackPropertyTest) {
    auto onClick = std::make_shared<std::function<void()>>([](){});
    auto present = std::make_shared<ObjectFlagProperty<std::shared_ptr<std::function<void()>>>>(
        "onClick", 
        onClick,
        std::nullopt,
        "disabled"
    );
    // TODO implement std::function to string
    // EXPECT_EQ(present->toString(), "onClick: Closure: () => void");
    EXPECT_EQ(present->isFiltered(DiagnosticLevel::FINE), true);
    EXPECT_EQ(present->getValue2().value(), onClick);
    validateObjectFlagPropertyJsonSerialization<std::shared_ptr<std::function<void()>>>(present);

    auto missing = std::make_shared<ObjectFlagProperty<std::shared_ptr<std::function<void()>>>>(
        "onClick", 
        std::nullopt, 
        std::nullopt,
        "disabled"
    );
    EXPECT_EQ(missing->toString(), "disabled");
    EXPECT_EQ(missing->isFiltered(DiagnosticLevel::INFO), false);
    validateObjectFlagPropertyJsonSerialization<std::shared_ptr<std::function<void()>>>(missing);
}

TEST(DiagnosticsTest, DescribeBoolPropertyTest) {
    auto yes = std::make_shared<FlagProperty>(
        "name", 
        true,
        "YES",
        "NO",
        true
    );

    EXPECT_EQ(yes->toString(), "name: YES");
    EXPECT_EQ(yes->getLevel(), DiagnosticLevel::INFO);
    EXPECT_EQ(yes->getValue2().value(), true);
    validateFlagPropertyJsonSerialization(yes);

    auto no = std::make_shared<FlagProperty>(
        "name", 
        false,
        "YES",
        "NO",
        true
    );
    EXPECT_EQ(no->toString(), "name: NO");
    EXPECT_EQ(no->getLevel(), DiagnosticLevel::INFO);
    EXPECT_EQ(no->getValue2().value(), false);
    validateFlagPropertyJsonSerialization(no);

    EXPECT_EQ(std::make_shared<FlagProperty>("name", true, "YES", "NO")->toString(), "YES");

    EXPECT_EQ(std::make_shared<FlagProperty>("name", false, "YES", "NO")->toString(), "NO");

    EXPECT_EQ(std::make_shared<FlagProperty>(
        "name", 
        true, 
        "YES", 
        "NO", 
        true, 
        std::nullopt, 
        DiagnosticLevel::HIDDEN
    )->getLevel(), DiagnosticLevel::HIDDEN);
}

TEST(DiagnosticsTest, EnumPropertyTest) {
    auto hello = std::make_shared<EnumProperty<ExampleEnum>>("name", ExampleEnum::hello);
    EXPECT_EQ(hello->getLevel(), DiagnosticLevel::INFO);
    EXPECT_EQ(hello->getValue2().value(), ExampleEnum::hello);
    EXPECT_EQ(hello->toString(), "name: hello");
    validatePropertyJsonSerialization<ExampleEnum>(hello);

    auto world = std::make_shared<EnumProperty<ExampleEnum>>("name", ExampleEnum::world);
    EXPECT_EQ(world->getLevel(), DiagnosticLevel::INFO);
    EXPECT_EQ(world->getValue2().value(), ExampleEnum::world);
    EXPECT_EQ(world->toString(), "name: world");
    validatePropertyJsonSerialization<ExampleEnum>(world);

    auto deferToChild = std::make_shared<EnumProperty<ExampleEnum>>("name", ExampleEnum::deferToChild);
    EXPECT_EQ(deferToChild->getLevel(), DiagnosticLevel::INFO);
    EXPECT_EQ(deferToChild->getValue2().value(), ExampleEnum::deferToChild);
    EXPECT_EQ(deferToChild->toString(), "name: deferToChild");
    validatePropertyJsonSerialization<ExampleEnum>(deferToChild);

    auto nullEnum = std::make_shared<EnumProperty<ExampleEnum>>("name", std::nullopt);
    EXPECT_EQ(nullEnum->getLevel(), DiagnosticLevel::INFO);
    EXPECT_FALSE(nullEnum->getValue2().has_value());
    EXPECT_EQ(nullEnum->toString(), "name: null");
    validatePropertyJsonSerialization<ExampleEnum>(nullEnum);

    auto matchesDefault = std::make_shared<EnumProperty<ExampleEnum>>("name", ExampleEnum::hello, ExampleEnum::hello);
    EXPECT_EQ(matchesDefault->getValue2().value(), ExampleEnum::hello);
    EXPECT_EQ(matchesDefault->toString(), "name: hello");
    EXPECT_EQ(matchesDefault->isFiltered(DiagnosticLevel::INFO), true);
    validatePropertyJsonSerialization<ExampleEnum>(matchesDefault);

    EXPECT_EQ(std::make_shared<EnumProperty<ExampleEnum>>(
        "name", 
        ExampleEnum::hello,
        kNoDefaultValue,
        DiagnosticLevel::HIDDEN
    )->getLevel(), DiagnosticLevel::HIDDEN);
}

TEST(DiagnosticsTest, IntPropertyTest) {
    auto regular = std::make_shared<IntProperty>("name", 42);
    EXPECT_EQ(regular->toString(), "name: 42");
    EXPECT_EQ(regular->getValue2().value(), 42);
    EXPECT_EQ(regular->getLevel(), DiagnosticLevel::INFO);

    auto nullValue = std::make_shared<IntProperty>("name", std::nullopt);
    EXPECT_EQ(nullValue->toString(), "name: null");
    EXPECT_FALSE(nullValue->getValue2().has_value());
    EXPECT_EQ(nullValue->getLevel(), DiagnosticLevel::INFO);

    auto hideNull = std::make_shared<IntProperty>("name", std::nullopt, std::nullopt, true, std::nullopt, std::nullopt);
    EXPECT_EQ(hideNull->toString(), "name: null");
    EXPECT_FALSE(hideNull->getValue2().has_value());
    EXPECT_EQ(hideNull->isFiltered(DiagnosticLevel::INFO), true);

    auto nullDescription = std::make_shared<IntProperty>("name", std::nullopt, "missing");
    EXPECT_EQ(nullDescription->toString(), "name: missing");
    EXPECT_FALSE(nullDescription->getValue2().has_value());
    EXPECT_EQ(nullDescription->getLevel(), DiagnosticLevel::INFO);

    auto hideName = std::make_shared<IntProperty>("name", 42, std::nullopt, false);
    EXPECT_EQ(hideName->toString(), "42");
    EXPECT_EQ(hideName->getValue2().value(), 42);
    EXPECT_EQ(hideName->getLevel(), DiagnosticLevel::INFO);

    auto withUnit = std::make_shared<IntProperty>("name", 42, std::nullopt, true, "pt");
    EXPECT_EQ(withUnit->toString(), "name: 42pt");
    EXPECT_EQ(withUnit->getValue2().value(), 42);
    EXPECT_EQ(withUnit->getLevel(), DiagnosticLevel::INFO);

    auto defaultValue = std::make_shared<IntProperty>("name", 42, std::nullopt, true, std::nullopt, 42);
    EXPECT_EQ(defaultValue->toString(), "name: 42");
    EXPECT_EQ(defaultValue->getValue2().value(), 42);
    EXPECT_EQ(defaultValue->isFiltered(DiagnosticLevel::INFO), true);

    auto notDefaultValue = std::make_shared<IntProperty>("name", 43, std::nullopt, true, std::nullopt, 42);
    EXPECT_EQ(notDefaultValue->toString(), "name: 43");
    EXPECT_EQ(notDefaultValue->getValue2().value(), 43);
    EXPECT_EQ(notDefaultValue->getLevel(), DiagnosticLevel::INFO);

    auto hidden = std::make_shared<IntProperty>(
        "name", 
        42, 
        std::nullopt, 
        true, 
        std::nullopt, 
        kNoDefaultValue, 
        DiagnosticsTreeStyle::SINGLE_LINE, 
        DiagnosticLevel::HIDDEN
    );
    EXPECT_EQ(hidden->toString(), "name: 42");
    EXPECT_EQ(hidden->getValue2().value(), 42);
    EXPECT_EQ(hidden->getLevel(), DiagnosticLevel::HIDDEN);
}

TEST(DiagnosticsTest, ObjectPropertyTest) {
    Rect rect = Rect::fromLTRB(0.0, 0.0, 20.0, 20.0);
    
    auto simple = std::make_shared<DiagnosticsProperty<Rect>>("name", rect);
    EXPECT_EQ(simple->getValue2().value(), rect);
    EXPECT_EQ(simple->getLevel(), DiagnosticLevel::INFO);
    EXPECT_EQ(simple->toString(), "name: Rect.fromLTRB(0.000000, 0.000000, 20.000000, 20.000000)");
    validatePropertyJsonSerialization<Rect>(simple);

    auto withDescription = std::make_shared<DiagnosticsProperty<Rect>>("name", rect, "small rect");
    EXPECT_EQ(withDescription->getValue2().value(), rect);
    EXPECT_EQ(withDescription->getLevel(), DiagnosticLevel::INFO);
    EXPECT_EQ(withDescription->toString(), "name: small rect");
    validatePropertyJsonSerialization<Rect>(withDescription);

    auto nullProperty = std::make_shared<DiagnosticsProperty<Rect>>("name", std::nullopt);
    EXPECT_EQ(nullProperty->getValue2().has_value(), false);
    EXPECT_EQ(nullProperty->getLevel(), DiagnosticLevel::INFO);
    EXPECT_EQ(nullProperty->toString(), "name: null");
    validatePropertyJsonSerialization<Rect>(nullProperty);

    auto hideNullProperty = std::make_shared<DiagnosticsProperty<Rect>>(
        "name", 
        std::nullopt, 
        std::nullopt,
        std::nullopt,
        std::nullopt,
        true,
        true,
        std::nullopt
    );
    EXPECT_EQ(hideNullProperty->getValue2().has_value(), false);
    EXPECT_EQ(hideNullProperty->isFiltered(DiagnosticLevel::INFO), true);
    EXPECT_EQ(hideNullProperty->toString(), "name: null");
    validatePropertyJsonSerialization<Rect>(hideNullProperty);

    auto nullDescription = std::make_shared<DiagnosticsProperty<Rect>>(
        "name", 
        std::nullopt, 
        "missing"
    );
    EXPECT_EQ(nullDescription->getValue2().has_value(), false);
    EXPECT_EQ(nullDescription->getLevel(), DiagnosticLevel::INFO);
    EXPECT_EQ(nullDescription->toString(), "name: missing");
    validatePropertyJsonSerialization<Rect>(nullDescription);

    auto hideName = std::make_shared<DiagnosticsProperty<Rect>>(
        "name", 
        rect,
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
        DiagnosticLevel::WARNING
    );
    EXPECT_EQ(hideName->getValue2().value(), rect);
    EXPECT_EQ(hideName->getLevel(), DiagnosticLevel::WARNING);
    EXPECT_EQ(hideName->toString(), "Rect.fromLTRB(0.000000, 0.000000, 20.000000, 20.000000)");
    validatePropertyJsonSerialization<Rect>(hideName);

    auto hideSeparator = std::make_shared<DiagnosticsProperty<Rect>>(
        "Creator", 
        rect,
        std::nullopt,
        std::nullopt,
        std::nullopt,
        true,
        false
    );
    EXPECT_EQ(hideSeparator->getValue2().value(), rect);
    EXPECT_EQ(hideSeparator->getLevel(), DiagnosticLevel::INFO);
    EXPECT_EQ(hideSeparator->toString(), "Creator Rect.fromLTRB(0.000000, 0.000000, 20.000000, 20.000000)");
    validatePropertyJsonSerialization<Rect>(hideSeparator);
}

TEST(DiagnosticsTest, LazyObjectPropertyTest) {
    Rect rect = Rect::fromLTRB(0.0, 0.0, 20.0, 20.0);
    
    auto simple = std::make_shared<DiagnosticsProperty<Rect>>(
        "name", 
        [&]()->std::optional<Rect> { return rect; },
        "small rect"
    );
    EXPECT_EQ(simple->getValue2().value(), rect);
    EXPECT_EQ(simple->getLevel(), DiagnosticLevel::INFO);
    EXPECT_EQ(simple->toString(), "name: small rect");
    validatePropertyJsonSerialization<Rect>(simple);

    auto nullProperty = std::make_shared<DiagnosticsProperty<Rect>>(
        "name", 
        []()->std::optional<Rect> { return std::nullopt; },
        "missing"
    );
    EXPECT_EQ(nullProperty->getValue2().has_value(), false);
    EXPECT_EQ(nullProperty->isFiltered(DiagnosticLevel::INFO), false);
    EXPECT_EQ(nullProperty->toString(), "name: missing");
    validatePropertyJsonSerialization<Rect>(nullProperty);

    auto hideNullProperty = std::make_shared<DiagnosticsProperty<Rect>>(
        "name", 
        []()->std::optional<Rect> { return std::nullopt; },
        "missing",
        std::nullopt,
        std::nullopt,
        true,
        true,
        std::nullopt
    );
    EXPECT_EQ(hideNullProperty->getValue2().has_value(), false);
    EXPECT_EQ(hideNullProperty->isFiltered(DiagnosticLevel::INFO), true);
    EXPECT_EQ(hideNullProperty->toString(), "name: missing");
    validatePropertyJsonSerialization<Rect>(hideNullProperty);

    auto hideName = std::make_shared<DiagnosticsProperty<Rect>>(
        "name", 
        [&]()->std::optional<Rect> { return rect; },
        "small rect",
        std::nullopt,
        std::nullopt,
        false
    );
    EXPECT_EQ(hideName->getValue2().value(), rect);
    EXPECT_EQ(hideName->isFiltered(DiagnosticLevel::INFO), false);
    EXPECT_EQ(hideName->toString(), "small rect");
    validatePropertyJsonSerialization<Rect>(hideName);

    // TODO implement function throw error
}

TEST(DiagnosticsTest, ColorPropertyTest) {
    Color color = Color::fromARGB(255, 255, 255, 255);

    auto simple = std::make_shared<DiagnosticsProperty<Color>>("name", color);
    validatePropertyJsonSerialization<Color>(simple);
    EXPECT_EQ(simple->getValue2().value(), color);
    EXPECT_EQ(simple->isFiltered(DiagnosticLevel::INFO), false);
    EXPECT_EQ(simple->toString(), "name: Color(0xffffffff)");
    EXPECT_EQ(simple->getPropertyType(), "Color");
}

TEST(DiagnosticsTest, HasPropertyTest) {
    auto onClick = std::make_shared<std::function<void()>>([](){});
   
    auto has =  ObjectFlagProperty<std::shared_ptr<std::function<void()>>>::has("onClick", onClick);
    EXPECT_EQ(has->name.value(), "onClick");
    EXPECT_EQ(has->getValue2().value(), onClick);
    EXPECT_EQ(has->isFiltered(DiagnosticLevel::INFO), false);
    EXPECT_EQ(has->toString(), "has onClick");
    validateObjectFlagPropertyJsonSerialization<std::shared_ptr<std::function<void()>>>(has);

    auto missing =  ObjectFlagProperty<std::shared_ptr<std::function<void()>>>::has("onClick", std::nullopt);
    EXPECT_EQ(missing->name.value(), "onClick");
    EXPECT_EQ(missing->getValue2().has_value(), false);
    EXPECT_EQ(missing->isFiltered(DiagnosticLevel::INFO), true);
    EXPECT_EQ(missing->toString(), "onClick: null");
    validateObjectFlagPropertyJsonSerialization<std::shared_ptr<std::function<void()>>>(missing);
}

TEST(DiagnosticsTest, IterableFlagsPropertyTest) {
    {
        auto onClick = std::make_shared<std::function<void()>>([](){});
        auto onMove = std::make_shared<std::function<void()>>([](){});

        std::unordered_map<std::string, std::optional<std::shared_ptr<std::function<void()>>>> value = {
            {"click", onClick},
            {"move", onMove}
        };

        auto flags =  std::make_shared<FlagsSummary<std::shared_ptr<std::function<void()>>>>("listeners", value);
        EXPECT_EQ(flags->name, "listeners");
        EXPECT_EQ(flags->getValue2(), value);
        EXPECT_EQ(flags->isFiltered(DiagnosticLevel::INFO), false);
        EXPECT_EQ(flags->toString(), "listeners: click, move");
        validateIterableFlagsPropertyJsonSerialization<std::shared_ptr<std::function<void()>>>(flags);
    }
    {
        auto onClick = std::make_shared<std::function<void()>>([](){});
        auto onMove = std::make_shared<std::function<void()>>([](){});

        std::unordered_map<std::string, std::optional<std::shared_ptr<std::function<void()>>>> value = {
            {"move", onMove},
            {"click", onClick}
        };

        auto flags =  std::make_shared<FlagsSummary<std::shared_ptr<std::function<void()>>>>("listeners", value);
        EXPECT_EQ(flags->name, "listeners");
        EXPECT_EQ(flags->getValue2(), value);
        EXPECT_EQ(flags->isFiltered(DiagnosticLevel::INFO), false);
        EXPECT_EQ(flags->toString(), "listeners: move, click");
        validateIterableFlagsPropertyJsonSerialization<std::shared_ptr<std::function<void()>>>(flags);
    }
    {
        auto onClick = std::make_shared<std::function<void()>>([](){});

        std::unordered_map<std::string, std::optional<std::shared_ptr<std::function<void()>>>> value = {
            {"move", std::nullopt},
            {"click", onClick}
        };

        auto flags =  std::make_shared<FlagsSummary<std::shared_ptr<std::function<void()>>>>("listeners", value);
        EXPECT_EQ(flags->isFiltered(DiagnosticLevel::INFO), false);
        EXPECT_EQ(flags->toString(), "listeners: click");
        validateIterableFlagsPropertyJsonSerialization<std::shared_ptr<std::function<void()>>>(flags);
    }
    {
        std::unordered_map<std::string, std::optional<std::shared_ptr<std::function<void()>>>> value = {
            {"enter", std::nullopt}
        };

        auto flags =  std::make_shared<FlagsSummary<std::shared_ptr<std::function<void()>>>>("listeners", value);
        EXPECT_EQ(flags->isFiltered(DiagnosticLevel::INFO), true);
        validateIterableFlagsPropertyJsonSerialization<std::shared_ptr<std::function<void()>>>(flags);
    }
    {
        std::unordered_map<std::string, std::optional<std::shared_ptr<std::function<void()>>>> value = {
            {"enter", std::nullopt}
        };

        auto flags =  std::make_shared<FlagsSummary<std::shared_ptr<std::function<void()>>>>(
            "listeners", 
            value,
            "<none>"
        );
        EXPECT_EQ(flags->toString(), "listeners: <none>");
        EXPECT_EQ(flags->isFiltered(DiagnosticLevel::INFO), false);
        validateIterableFlagsPropertyJsonSerialization<std::shared_ptr<std::function<void()>>>(flags);
    }
}

TEST(DiagnosticsTest, IterablePropertyTest) {
    std::vector<int64_t> ints = {1, 2, 3};
    auto intsProperty =  std::make_shared<IterableProperty<int64_t>>(
        "ints", 
        ints
    );
    EXPECT_EQ(intsProperty->name, "ints");
    EXPECT_EQ(intsProperty->getValue2().value(), ints);
    EXPECT_EQ(intsProperty->isFiltered(DiagnosticLevel::INFO), false);
    EXPECT_EQ(intsProperty->toString(), "ints: 1, 2, 3");

    std::vector<double> doubles = {1, 2, 3};
    auto doublesProperty =  std::make_shared<IterableProperty<double>>(
        "doubles", 
        doubles
    );
    EXPECT_EQ(doublesProperty->name, "doubles");
    EXPECT_EQ(doublesProperty->getValue2().value(), doubles);
    EXPECT_EQ(doublesProperty->isFiltered(DiagnosticLevel::INFO), false);
    EXPECT_EQ(doublesProperty->toString(), "doubles: 1.0, 2.0, 3.0");

    auto emptyProperty =  std::make_shared<IterableProperty<std::string>>(
        "name", 
        std::vector<std::string>{}
    );
    EXPECT_EQ(emptyProperty->name, "name");
    EXPECT_EQ(emptyProperty->getValue2().value().empty(), true);
    EXPECT_EQ(emptyProperty->isFiltered(DiagnosticLevel::INFO), false);
    EXPECT_EQ(emptyProperty->toString(), "name: []");
    validateIterablePropertyJsonSerialization<std::string>(emptyProperty);

    auto nullProperty =  std::make_shared<IterableProperty<std::string>>(
        "list", 
        std::nullopt
    );
    EXPECT_EQ(nullProperty->name, "list");
    EXPECT_EQ(nullProperty->getValue2().has_value(), false);
    EXPECT_EQ(nullProperty->isFiltered(DiagnosticLevel::INFO), false);
    EXPECT_EQ(nullProperty->toString(), "list: null");
    validateIterablePropertyJsonSerialization<std::string>(nullProperty);

    auto hideNullProperty =  std::make_shared<IterableProperty<std::string>>(
        "list", 
        std::nullopt,
        std::nullopt
    );
    EXPECT_EQ(hideNullProperty->name, "list");
    EXPECT_EQ(hideNullProperty->getValue2().has_value(), false);
    EXPECT_EQ(hideNullProperty->isFiltered(DiagnosticLevel::INFO), true);
    EXPECT_EQ(hideNullProperty->toString(), "list: null");
    validateIterablePropertyJsonSerialization<std::string>(hideNullProperty);

    // TODO IterableProperty support template T as std::any, std::any support toString(), and support to getType()
    // std::vector<std::any> objects = {
    //     Rect::fromLTRB(0.0, 0.0, 20.0, 20.0),
    //     Color::fromARGB(255, 255, 255, 255)
    // };
    // auto objectsProperty =  std::make_shared<IterableProperty<std::any>>(
    //     "objects", 
    //     objects
    // );
    // EXPECT_EQ(objectsProperty->name, "objects");
    // EXPECT_EQ(objectsProperty->getValue2().value(), objects);
    // EXPECT_EQ(objectsProperty->isFiltered(DiagnosticLevel::INFO), false);
    // EXPECT_EQ(objectsProperty->toString(), "objects: Rect.fromLTRB(0.0, 0.0, 20.0, 20.0), Color(0xffffffff)");
    // validateIterablePropertyJsonSerialization<std::any>(objectsProperty);

    std::vector<Color> singleElementList = {
        Color::fromARGB(255, 255, 255, 255)
    };
    auto objectProperty =  std::make_shared<IterableProperty<Color>>(
        "object", 
        singleElementList,
        kNoDefaultValue,
        std::nullopt,
        "[]",
        DiagnosticsTreeStyle::WHITESPACE
    );
    EXPECT_EQ(objectProperty->getValue2().value(), singleElementList);
    EXPECT_EQ(objectProperty->isFiltered(DiagnosticLevel::INFO), false);
    EXPECT_EQ(objectProperty->toString(), "object: Color(0xffffffff)");
    EXPECT_EQ(objectProperty->toStringDeep(), "object: Color(0xffffffff)\n");
    validateIterablePropertyJsonSerialization<Color>(objectProperty);

    std::string res = 
        "TestTree#00000\n"
        "   object: Color(0xffffffff)\n";
    EXPECT_TRUE(equalsIgnoringHashCodes(
        std::make_shared<TestTree>(
            "root", 
            std::nullopt,
            std::vector<std::shared_ptr<TestTree>>{},
            std::vector<std::shared_ptr<DiagnosticsNode>>{objectProperty}
        )->toStringDeep(),
        res
    ));
}

TEST(DiagnosticsTest, StackTraceTest) {
    auto stack = StackTrace::fromString(
        std::string(
            "#0      someMethod  (file:///diagnostics_test.dart:42:19)\n"
            "#1      someMethod2  (file:///diagnostics_test.dart:12:3)\n"
            "#2      someMethod3  (file:///foo.dart:4:1)\n"
        )
    );
    EXPECT_TRUE(equalsIgnoringHashCodes(
        std::make_shared<DiagnosticsStackTrace<std::string>>("Stack trace", stack)->toStringDeep(),
        std::string(
            "Stack trace:\n"
            "#0      someMethod  (file:///diagnostics_test.dart:42:19)\n"
            "#1      someMethod2  (file:///diagnostics_test.dart:12:3)\n"
            "#2      someMethod3  (file:///foo.dart:4:1)\n"
        )
    ));

    EXPECT_TRUE(equalsIgnoringHashCodes(
        std::make_shared<DiagnosticsStackTrace<std::string>>(
            "-- callback 2 --", 
            stack, 
            std::nullopt, 
            false
        )->toStringDeep(),
        std::string(
            "-- callback 2 --\n"
            "#0      someMethod  (file:///diagnostics_test.dart:42:19)\n"
            "#1      someMethod2  (file:///diagnostics_test.dart:12:3)\n"
            "#2      someMethod3  (file:///foo.dart:4:1)\n"
        )
    ));
}

TEST(DiagnosticsTest, MessageTest) {
    std::shared_ptr<DiagnosticsProperty<void>> message = DiagnosticsNode::message("hello world");
    EXPECT_EQ(message->toString(), "hello world");
    EXPECT_EQ(message->name.value().empty(), true);
    EXPECT_EQ(message->getValue2().has_value(), false);
    EXPECT_EQ(message->getShowName(), false);
    validateNodeJsonSerialization(message);

    auto messageProperty = std::make_shared<MessageProperty>("diagnostics", "hello world");
    EXPECT_EQ(messageProperty->toString(), "diagnostics: hello world");
    EXPECT_EQ(messageProperty->name.value(), "diagnostics");
    EXPECT_EQ(messageProperty->getValue2().has_value(), false);
    EXPECT_EQ(messageProperty->getShowName(), true);
    validatePropertyJsonSerialization<void>(messageProperty);
}

TEST(DiagnosticsTest, ErrorMessageStyleWrapTest) {
     auto createTreeWithWrappingNodes = [](
        const DiagnosticsTreeStyle& propertyStyle,
        const std::optional<DiagnosticsTreeStyle>& rootStyle = std::nullopt
     )->std::shared_ptr<DiagnosticsNode> {
        return std::make_shared<TestTree>(
            "Test tree",
            std::nullopt,
            std::vector<std::shared_ptr<TestTree>>{},
            std::vector<std::shared_ptr<DiagnosticsNode>>{
                DiagnosticsNode::message(
                    "--- example property at max length --", 
                    propertyStyle
                ),
                DiagnosticsNode::message(
                    std::string(
                        "This is a very long message that must wrap as it cannot fit on one line. "
                        "This is a very long message that must wrap as it cannot fit on one line. "
                        "This is a very long message that must wrap as it cannot fit on one line."
                    ), 
                    propertyStyle
                ),
                DiagnosticsNode::message(
                    "--- example property at max length --", 
                    propertyStyle
                ),
                std::make_shared<DiagnosticsProperty<std::string>>(
                    std::nullopt,
                    "Message that is not allowed to wrap even though it is very long. Message that is not allowed to wrap even though it is very long. Message that is not allowed to wrap even though it is very long. Message that is not allowed to wrap.",
                    std::nullopt,
                    std::nullopt,
                    std::nullopt,
                    true,
                    true,
                    kNoDefaultValue,
                    std::nullopt,
                    false,
                    std::nullopt,
                    false,
                    false
                ),
                DiagnosticsNode::message(
                    "--- example property at max length --", 
                    propertyStyle
                ),
                DiagnosticsNode::message(
                    std::string(
                        "This property has a very long property name that will be allowed to wrap unlike most property names. This property has a very long property name that will be allowed to wrap unlike most property names:\n"
                        "  http://someverylongurl.com/that-might-be-tempting-to-wrap-even-though-it-is-a-url-so-should-not-wrap.html"
                    ), 
                    propertyStyle
                ),
                DiagnosticsNode::message(
                    std::string(
                        "This property has a very long property name that will be allowed to wrap unlike most property names. This property has a very long property name that will be allowed to wrap unlike most property names:\n"
                        "  https://goo.gl/"                 
                    ), 
                    propertyStyle
                ),
                DiagnosticsNode::message(
                    std::string(
                        "Click on the following url:\n"
                        "  http://someverylongurl.com/that-might-be-tempting-to-wrap-even-though-it-is-a-url-so-should-not-wrap.html"                
                    ), 
                    propertyStyle
                ),
                DiagnosticsNode::message(
                    std::string(
                        "Click on the following url\n"
                        "  https://goo.gl/"
                    ), 
                    propertyStyle
                ),
                DiagnosticsNode::message(
                    "--- example property at max length --", 
                    propertyStyle
                ),
                std::make_shared<DiagnosticsProperty<std::string>>(
                    "multi-line value",
                    std::string(
                        "[1.0, 0.0, 0.0, 0.0]\n"
                        "[1.0, 1.0, 0.0, 0.0]\n"
                        "[1.0, 0.0, 1.0, 0.0]\n"
                        "[1.0, 0.0, 0.0, 1.0]\n"
                    ),
                    std::nullopt,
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
                    propertyStyle
                ),
                DiagnosticsNode::message(
                    "--- example property at max length --", 
                    propertyStyle
                ),
                std::make_shared<DiagnosticsProperty<std::string>>(
                    "This property has a very long property name that will be allowed to wrap unlike most property names. This property has a very long property name that will be allowed to wrap unlike most property names",
                    std::string(
                        "This is a very long message that must wrap as it cannot fit on one line. "
                        "This is a very long message that must wrap as it cannot fit on one line. "
                        "This is a very long message that must wrap as it cannot fit on one line."
                    ),
                    std::nullopt,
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
                    propertyStyle
                ),
                DiagnosticsNode::message(
                    "--- example property at max length --", 
                    propertyStyle
                ),
                std::make_shared<DiagnosticsProperty<std::string>>(
                    "This property has a very long property name that will be allowed to wrap unlike most property names. This property has a very long property name that will be allowed to wrap unlike most property names",
                    std::string(
                        "[1.0, 0.0, 0.0, 0.0]\n"
                        "[1.0, 1.0, 0.0, 0.0]\n"
                        "[1.0, 0.0, 1.0, 0.0]\n"
                        "[1.0, 0.0, 0.0, 1.0]\n"
                    ),
                    std::nullopt,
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
                    propertyStyle
                ),
                DiagnosticsNode::message(
                    "--- example property at max length --", 
                    propertyStyle
                ),
                std::make_shared<MessageProperty>(
                    "diagnosis",
                    "insufficient data to draw conclusion (less than five repaints)",
                    propertyStyle
                )
            }
        )->toDiagnosticsNode(std::nullopt, rootStyle);
     };

     auto renderer = std::make_shared<TextTreeRenderer>(
        DiagnosticLevel::DEBUG,
        40,
        40
     );

     EXPECT_TRUE(equalsIgnoringHashCodes(
        renderer->render(createTreeWithWrappingNodes(DiagnosticsTreeStyle::SINGLE_LINE, DiagnosticsTreeStyle::ERROR)),
        std::string(
            "══╡ TESTTREE#00000 ╞════════════════════\n"
            "--- example property at max length --\n"
            "This is a very long message that must\n"
            "wrap as it cannot fit on one line. This\n"
            "is a very long message that must wrap as\n"
            "it cannot fit on one line. This is a\n"
            "very long message that must wrap as it\n"
            "cannot fit on one line.\n"
            "--- example property at max length --\n"
            "Message that is not allowed to wrap even though it is very long. Message that is not allowed to wrap even though it is very long. Message that is not allowed to wrap even though it is very long. Message that is not allowed to wrap.\n"
            "--- example property at max length --\n"
            "This property has a very long property\n"
            "name that will be allowed to wrap unlike\n"
            "most property names. This property has a\n"
            "very long property name that will be\n"
            "allowed to wrap unlike most property\n"
            "names:\n"
            "  http://someverylongurl.com/that-might-be-tempting-to-wrap-even-though-it-is-a-url-so-should-not-wrap.html\n"
            "This property has a very long property\n"
            "name that will be allowed to wrap unlike\n"
            "most property names. This property has a\n"
            "very long property name that will be\n"
            "allowed to wrap unlike most property\n"
            "names:\n"
            "  https://goo.gl/\n"
            "Click on the following url:\n"
            "  http://someverylongurl.com/that-might-be-tempting-to-wrap-even-though-it-is-a-url-so-should-not-wrap.html\n"
            "Click on the following url\n"
            "  https://goo.gl/\n"
            "--- example property at max length --\n"
            "multi-line value:\n"
            "  [1.0, 0.0, 0.0, 0.0]\n"
            "  [1.0, 1.0, 0.0, 0.0]\n"
            "  [1.0, 0.0, 1.0, 0.0]\n"
            "  [1.0, 0.0, 0.0, 1.0]\n"
            "--- example property at max length --\n"
            "This property has a very long property\n"
            "name that will be allowed to wrap unlike\n"
            "most property names. This property has a\n"
            "very long property name that will be\n"
            "allowed to wrap unlike most property\n"
            "names:\n"
            "  This is a very long message that must\n"
            "  wrap as it cannot fit on one line.\n"
            "  This is a very long message that must\n"
            "  wrap as it cannot fit on one line.\n"
            "  This is a very long message that must\n"
            "  wrap as it cannot fit on one line.\n"
            "--- example property at max length --\n"
            "This property has a very long property\n"
            "name that will be allowed to wrap unlike\n"
            "most property names. This property has a\n"
            "very long property name that will be\n"
            "allowed to wrap unlike most property\n"
            "names:\n"
            "  [1.0, 0.0, 0.0, 0.0]\n"
            "  [1.0, 1.0, 0.0, 0.0]\n"
            "  [1.0, 0.0, 1.0, 0.0]\n"
            "  [1.0, 0.0, 0.0, 1.0]\n"
            "--- example property at max length --\n"
            "diagnosis: insufficient data to draw\n"
            "  conclusion (less than five repaints)\n"
            "════════════════════════════════════════\n"
        )
    ));

    EXPECT_TRUE(equalsIgnoringHashCodes(
        renderer->render(createTreeWithWrappingNodes(DiagnosticsTreeStyle::FLAT, DiagnosticsTreeStyle::SPARSE)),
        std::string(
            "TestTree#00000\n"
            "   --- example property at max length --\n"
            "   This is a very long message that must\n"
            "   wrap as it cannot fit on one line. This\n"
            "   is a very long message that must wrap as\n"
            "   it cannot fit on one line. This is a\n"
            "   very long message that must wrap as it\n"
            "   cannot fit on one line.\n"
            "   --- example property at max length --\n"
            "   Message that is not allowed to wrap even though it is very long. Message that is not allowed to wrap even though it is very long. Message that is not allowed to wrap even though it is very long. Message that is not allowed to wrap.\n"
            "   --- example property at max length --\n"
            "   This property has a very long property\n"
            "   name that will be allowed to wrap unlike\n"
            "   most property names. This property has a\n"
            "   very long property name that will be\n"
            "   allowed to wrap unlike most property\n"
            "   names:\n"
            "     http://someverylongurl.com/that-might-be-tempting-to-wrap-even-though-it-is-a-url-so-should-not-wrap.html\n"
            "   This property has a very long property\n"
            "   name that will be allowed to wrap unlike\n"
            "   most property names. This property has a\n"
            "   very long property name that will be\n"
            "   allowed to wrap unlike most property\n"
            "   names:\n"
            "     https://goo.gl/\n"
            "   Click on the following url:\n"
            "     http://someverylongurl.com/that-might-be-tempting-to-wrap-even-though-it-is-a-url-so-should-not-wrap.html\n"
            "   Click on the following url\n"
            "     https://goo.gl/\n"
            "   --- example property at max length --\n"
            "   multi-line value:\n"
            "   [1.0, 0.0, 0.0, 0.0]\n"
            "   [1.0, 1.0, 0.0, 0.0]\n"
            "   [1.0, 0.0, 1.0, 0.0]\n"
            "   [1.0, 0.0, 0.0, 1.0]\n"
            "   --- example property at max length --\n"
            "   This property has a very long property\n"
            "   name that will be allowed to wrap unlike\n"
            "   most property names. This property has a\n"
            "   very long property name that will be\n"
            "   allowed to wrap unlike most property\n"
            "   names:\n"
            "   This is a very long message that must\n"
            "   wrap as it cannot fit on one line. This\n"
            "   is a very long message that must wrap as\n"
            "   it cannot fit on one line. This is a\n"
            "   very long message that must wrap as it\n"
            "   cannot fit on one line.\n"
            "   --- example property at max length --\n"
            "   This property has a very long property\n"
            "   name that will be allowed to wrap unlike\n"
            "   most property names. This property has a\n"
            "   very long property name that will be\n"
            "   allowed to wrap unlike most property\n"
            "   names:\n"
            "   [1.0, 0.0, 0.0, 0.0]\n"
            "   [1.0, 1.0, 0.0, 0.0]\n"
            "   [1.0, 0.0, 1.0, 0.0]\n"
            "   [1.0, 0.0, 0.0, 1.0]\n"
            "   --- example property at max length --\n"
            "   diagnosis: insufficient data to draw\n"
            "   conclusion (less than five repaints)\n"
        )
    ));

    EXPECT_TRUE(equalsIgnoringHashCodes(
        renderer->render(createTreeWithWrappingNodes(DiagnosticsTreeStyle::ERROR_PROPERTY, DiagnosticsTreeStyle::ERROR)),
        std::string(
            "══╡ TESTTREE#00000 ╞════════════════════\n"
            "--- example property at max length --\n"
            "This is a very long message that must\n"
            "wrap as it cannot fit on one line. This\n"
            "is a very long message that must wrap as\n"
            "it cannot fit on one line. This is a\n"
            "very long message that must wrap as it\n"
            "cannot fit on one line.\n"
            "--- example property at max length --\n"
            "Message that is not allowed to wrap even though it is very long. Message that is not allowed to wrap even though it is very long. Message that is not allowed to wrap even though it is very long. Message that is not allowed to wrap.\n"
            "--- example property at max length --\n"
            "This property has a very long property\n"
            "name that will be allowed to wrap unlike\n"
            "most property names. This property has a\n"
            "very long property name that will be\n"
            "allowed to wrap unlike most property\n"
            "names:\n"
            "  http://someverylongurl.com/that-might-be-tempting-to-wrap-even-though-it-is-a-url-so-should-not-wrap.html\n"
            "This property has a very long property\n"
            "name that will be allowed to wrap unlike\n"
            "most property names. This property has a\n"
            "very long property name that will be\n"
            "allowed to wrap unlike most property\n"
            "names:\n"
            "  https://goo.gl/\n"
            "Click on the following url:\n"
            "  http://someverylongurl.com/that-might-be-tempting-to-wrap-even-though-it-is-a-url-so-should-not-wrap.html\n"
            "Click on the following url\n"
            "  https://goo.gl/\n"
            "--- example property at max length --\n"
            "multi-line value:\n"
            "  [1.0, 0.0, 0.0, 0.0]\n"
            "  [1.0, 1.0, 0.0, 0.0]\n"
            "  [1.0, 0.0, 1.0, 0.0]\n"
            "  [1.0, 0.0, 0.0, 1.0]\n"
            "--- example property at max length --\n"
            "This property has a very long property\n"
            "name that will be allowed to wrap unlike\n"
            "most property names. This property has a\n"
            "very long property name that will be\n"
            "allowed to wrap unlike most property\n"
            "names:\n"
            "  This is a very long message that must\n"
            "  wrap as it cannot fit on one line.\n"
            "  This is a very long message that must\n"
            "  wrap as it cannot fit on one line.\n"
            "  This is a very long message that must\n"
            "  wrap as it cannot fit on one line.\n"
            "--- example property at max length --\n"
            "This property has a very long property\n"
            "name that will be allowed to wrap unlike\n"
            "most property names. This property has a\n"
            "very long property name that will be\n"
            "allowed to wrap unlike most property\n"
            "names:\n"
            "  [1.0, 0.0, 0.0, 0.0]\n"
            "  [1.0, 1.0, 0.0, 0.0]\n"
            "  [1.0, 0.0, 1.0, 0.0]\n"
            "  [1.0, 0.0, 0.0, 1.0]\n"
            "--- example property at max length --\n"
            "diagnosis:\n"
            "  insufficient data to draw conclusion\n"
            "  (less than five repaints)\n"
            "════════════════════════════════════════\n"
        )
    ));
}

TEST(DiagnosticsTest, DiagnosticsPropertyForBasicTypesHasValueInJson) {
    auto intProperty = std::make_shared<DiagnosticsProperty<int64_t>>("int1", 10);
    std::map<std::string, std::optional<std::any>> json = simulateJsonSerialization(intProperty);
    EXPECT_EQ(std::any_cast<std::string>(json["name"].value()), "int1");
    EXPECT_EQ(std::any_cast<int64_t>(json["value"].value()), 10);

    intProperty = std::make_shared<DiagnosticsProperty<int64_t>>("int2", 20);
    json = simulateJsonSerialization(intProperty);
    EXPECT_EQ(std::any_cast<std::string>(json["name"].value()), "int2");
    EXPECT_EQ(std::any_cast<int64_t>(json["value"].value()), 20);

    auto doubleProperty = std::make_shared<DiagnosticsProperty<double>>("double", 33.3);
    json = simulateJsonSerialization(doubleProperty);
    EXPECT_EQ(std::any_cast<std::string>(json["name"].value()), "double");
    EXPECT_EQ(std::any_cast<double>(json["value"].value()), 33.3);

    doubleProperty = std::make_shared<DiagnosticsProperty<double>>("double2", 33.3);
    json = simulateJsonSerialization(doubleProperty);
    EXPECT_EQ(std::any_cast<std::string>(json["name"].value()), "double2");
    EXPECT_EQ(std::any_cast<double>(json["value"].value()), 33.3);

    auto boolProperty = std::make_shared<DiagnosticsProperty<bool>>("bool", true);
    json = simulateJsonSerialization(boolProperty);
    EXPECT_EQ(std::any_cast<std::string>(json["name"].value()), "bool");
    EXPECT_EQ(std::any_cast<bool>(json["value"].value()), true);

    boolProperty = std::make_shared<DiagnosticsProperty<bool>>("bool2", false);
    json = simulateJsonSerialization(boolProperty);
    EXPECT_EQ(std::any_cast<std::string>(json["name"].value()), "bool2");
    EXPECT_EQ(std::any_cast<bool>(json["value"].value()), false);

    auto stringProperty = std::make_shared<DiagnosticsProperty<std::string>>("string1", "hello");
    json = simulateJsonSerialization(stringProperty);
    EXPECT_EQ(std::any_cast<std::string>(json["name"].value()), "string1");
    EXPECT_EQ(std::any_cast<std::string>(json["value"].value()), "hello");

    stringProperty = std::make_shared<DiagnosticsProperty<std::string>>("string2", "world");
    json = simulateJsonSerialization(stringProperty);
    EXPECT_EQ(std::any_cast<std::string>(json["name"].value()), "string2");
    EXPECT_EQ(std::any_cast<std::string>(json["value"].value()), "world");
}

TEST(DiagnosticsTest, IntPropertyArgumentsPassedToSuper) {
    std::shared_ptr<DiagnosticsProperty<int64_t>> property = std::make_shared<IntProperty>(
        "Example", 
        0,
        "is null",
        false,
        std::nullopt,
        1,
        DiagnosticsTreeStyle::NONE,
        DiagnosticLevel::OFF
    );

    EXPECT_EQ(property->getValue2().value(), 0);
    EXPECT_EQ(property->ifNull.value(), "is null");
    EXPECT_EQ(property->getShowName(), false);
    EXPECT_EQ(std::get<std::optional<int64_t>>(property->defaultValue.value()).value(), 1);
    EXPECT_EQ(property->getStyle(), DiagnosticsTreeStyle::NONE);
    EXPECT_EQ(property->getLevel(), DiagnosticLevel::OFF);
}