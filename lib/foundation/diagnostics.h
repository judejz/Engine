#ifndef DIAGNOSTICS_H
#define DIAGNOSTICS_H

#include <string>
#include <iostream>
#include <sstream>
#include <optional>
#include <vector>
#include <cassert>

namespace keels {
    enum class DiagnosticLevel {
        HIDDEN,
        FINE,
        DEBUG,
        INFO,
        WARNING,
        HINT,
        SUMMARY,
        ERROR,
        OFF
    };

    enum class DiagnosticsTreeStyle {
        NONE,
        SPARSE,
        OFF_STAGE,
        DENSE,
        TRANSITION,
        ERROR,
        WHITESPACE,
        FLAT,
        SINGLE_LINE,
        ERROR_PROPERTY,
        SHALLOW,
        TRUNCATE_CHILDREN
    };

    class NoDefaultValue {
    public:
        NoDefaultValue() = default;
        virtual ~NoDefaultValue() = default;
    };

    class Diagnosticable {
    public:
        Diagnosticable() = default;
        virtual ~Diagnosticable() = default;
    };

    class DiagnosticsNode {
    public:
        DiagnosticsNode() = default;
        virtual ~DiagnosticsNode() = default;
    };

    class DiagnosticableTree {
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

        DiagnosticsNode toDiagnosticsNode(
            const std::optional<std::string>& name,
            std::optional<DiagnosticsTreeStyle> style
        );

    protected:
        std::vector<std::shared_ptr<DiagnosticsNode>> debugDescribeChildren();
    };

    class DiagnosticableTreeMixin : public DiagnosticableTree {
    public:
        DiagnosticableTreeMixin() = default;
        virtual ~DiagnosticableTreeMixin() = default;
    };

} // namespace keels

#endif // DIAGNOSTICS_H