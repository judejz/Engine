#include "diagnostics.h"

namespace keels {
    std::string DiagnosticableTree::toStringShallow(const std::string& joiner, DiagnosticLevel minLevel) {
        std::string shallowString = "";
        assert([&](){
            // TODO Returns a one-line detailed description of the object.
            return true;
        }());
        return shallowString;
    }


    std::string DiagnosticableTree::toStringDeep(
        const std::string& prefixLineOne,
        const std::optional<std::string>& prefixOtherLines,
        DiagnosticLevel minLevel
    ) {
        // TODO impl toStringDeep func
        return "";
    }


    std::string DiagnosticableTree::toStringShort() {
        // TODO
        return "";
    }

    DiagnosticsNode DiagnosticableTree::toDiagnosticsNode(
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