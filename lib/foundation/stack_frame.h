#ifndef FLUTTER_LIB_FOUNDATION_STACKFRAME_H_
#define FLUTTER_LIB_FOUNDATION_STACKFRAME_H_

#include "utils.h"
#include "constants.h"

#include <string>
#include <optional>
#include <utility>
#include <memory>
#include <regex>
#include <sstream>
#include <iostream>
#include <cassert>

namespace keels {
    class StackFrame {
    public:
        // Constructor
        StackFrame(
            int number,
            int column,
            int line,
            const std::string& packageScheme,
            const std::string& package,
            const std::string& packagePath,
            const std::string& className = "",
            const std::string& method = "",
            bool isConstructor = false,
            const std::string& source = ""
        );

        bool operator==(const StackFrame& other);

        const int number;
        const int column;
        const int line;
        const std::string packageScheme;
        const std::string package;
        const std::string packagePath;
        const std::string className;
        const std::string method;
        const bool isConstructor;
        const std::string source;

        // Hash function
        size_t Hash() const;

        // String representation
        std::string ToString() const;

        static std::vector<std::shared_ptr<StackFrame>> fromStackTrace(const std::shared_ptr<StackTrace>& stack);
        static std::vector<std::shared_ptr<StackFrame>> fromStackString(const std::string& stack);
        static std::shared_ptr<StackFrame> fromStackTraceLine(const std::string& line);
        static std::shared_ptr<StackFrame> tryParseWebFrame(const std::string& line);
        static std::shared_ptr<StackFrame> tryParseWebDebugFrame(const std::string& line);
        static std::shared_ptr<StackFrame> tryParseWebNonDebugFrame(const std::string& line);

        static const std::shared_ptr<StackFrame> asynchronousSuspension;
        static const std::shared_ptr<StackFrame> stackOverFlowElision;
        static const std::regex webNonDebugFramePattern;
    };
} // namespace keels
#endif // FLUTTER_LIB_FOUNDATION_STACKFRAME_H_