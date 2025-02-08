#include "diagnostics.h"

namespace keels {
    std::string toStringShallow(
        const std::string& joiner = "",
        DiagnosticLevel minLevel = DiagnosticLevel::DEBUG
    ) {
        // TODO
        return "";
    }


    std::string toStringDeep(
        const std::string& prefixLineOne = "",
        const std::optional<std::string>& prefixOtherLines = std::nullopt,
        DiagnosticLevel minLevel = DiagnosticLevel::DEBUG
    ) {
        // TODO
        return "";
    }


    std::string toStringShort() {
        // TODO
        return "";
    }

    DiagnosticsNode toDiagnosticsNode(
        const std::optional<std::string>& name,
        std::optional<DiagnosticsTreeStyle> style
    ) {
        // TODO
        return DiagnosticsNode();
    }

    std::vector<std::shared_ptr<DiagnosticsNode>> debugDescribeChildren() {
        return {};
    }
}