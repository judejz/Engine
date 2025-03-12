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
    // A object representation of a frame from a stack trace.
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

        StackFrame(const StackFrame& other) : 
            number(other.number),
            column(other.column),
            line(other.line),
            packageScheme(other.packageScheme),
            package(other.package),
            packagePath(other.packagePath),
            className(other.className),
            method(other.method),
            isConstructor(other.isConstructor),
            source(other.source) {}

        bool operator==(const StackFrame& other) const;

        // The zero-indexed frame number.
        const int number;

        // The source column number.
        const int column;

        // The source line number.
        const int line;

        // The scheme of the package for this frame, e.g. "dart" for dart:core/errors_patch.dart or "package" for package:flutter/src/widgets/text.dart.
        const std::string packageScheme;

        // The package for this frame, e.g. "core" for dart:core/errors_patch.dart or "flutter" for package:flutter/src/widgets/text.dart.
        const std::string package;

         // The path of the file for this frame, e.g. "errors_patch.dart" for dart:core/errors_patch.dart or "src/widgets/text.dart" for package:flutter/src/widgets/text.dart.
        const std::string packagePath;

        // The class name, if any, for this frame.
        const std::string className;

        // The method name for this frame.
        const std::string method;

        // Whether or not this was thrown from a constructor.
        const bool isConstructor;

        // The original source of this stack frame.
        const std::string source;

        // Hash function
        size_t Hash() const;

        // String representation
        std::string ToString() const;

        // Parses a list of [StackFrame]s from a [StackTrace] object.
        static std::vector<std::shared_ptr<StackFrame>> fromStackTrace(const std::shared_ptr<StackTrace>& stack);

        // Parses a list of [StackFrame]s from the [StackTrace.toString] method.
        static std::vector<std::shared_ptr<StackFrame>> fromStackString(const std::string& stack);

        // Parses a single [StackFrame] from a single line of a [StackTrace].
        static std::shared_ptr<StackFrame> fromStackTraceLine(const std::string& line);

        // Parses a single [StackFrame] from a line of a [StackTrace].
        static std::shared_ptr<StackFrame> tryParseWebFrame(const std::string& line);

        // Parses a single [StackFrame] from a line of a [StackTrace].
        static std::shared_ptr<StackFrame> tryParseWebDebugFrame(const std::string& line);

        // Parses `line` as a stack frame in profile and release Web builds. If not recognized as a stack frame, returns null.
        static std::shared_ptr<StackFrame> tryParseWebNonDebugFrame(const std::string& line);

        // A stack frame representing an asynchronous suspension.
        static const StackFrame asynchronousSuspension;
        // A stack frame representing a Dart elided stack overflow frame.
        static const StackFrame stackOverFlowElision;
        static const std::regex webNonDebugFramePattern;
        static const std::regex webDebugFramePatternWithPackage;
        static const std::regex webDebugFramePatternWithoutPackage;
    };
} // namespace keels
#endif // FLUTTER_LIB_FOUNDATION_STACKFRAME_H_