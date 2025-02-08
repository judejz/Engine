#ifndef ASSERTIONS_H
#define ASSERTIONS_H

#include "diagnostics.h"
#include "basic_types.h"
#include <iostream>
#include <string>
#include <regex>
#include <optional>
#include <vector>
#include <functional>
#include <any>
#include <cassert>

namespace keels {

    // 定义类型别名
    using DiagnosticPropertiesTransformer = std::function<std::vector<DiagnosticsNode>(std::vector<DiagnosticsNode>)>;
    using InformationCollector = std::function<std::vector<DiagnosticsNode>()>;

    // immutable
    class PartialStackFrame {
    public:
        PartialStackFrame(
            const std::regex& package,
            const std::string& className,
            const std::string& method
        ) : package_(package),
            className_(className),
            method_(method) {}

        const std::regex package_;
        const std::string className_;
        const std::string method_;
    };

    // abstract
    class StackFilter {
    public:
        StackFilter() = default;
        virtual ~StackFilter() = default;
    };

    class RepetitiveStackFrameFilter : public StackFilter {
    public:
        RepetitiveStackFrameFilter(
            std::vector<PartialStackFrame> frames,
            std::string replacement
        ) : frames_(std::move(frames)),
            replacement_(std::move(replacement)) {}

        const std::vector<PartialStackFrame> frames_;
        const std::string replacement_;
    };


    class StackTrace {
        // TODO dart-sdk/lib/core/stacktrace.dart to cpp
    public:
        StackTrace() = default;
    };

    // TODO with Diagnosticable
    class FlutterErrorDetails {
    public:
        FlutterErrorDetails(
            const std::any& exception,
            std::optional<StackTrace> stack = std::nullopt,
            std::optional<std::string> library = "Flutter framework",
            std::optional<DiagnosticsNode> context = std::nullopt,
            std::optional<IterableFilter<std::string>> stackFilter = std::nullopt,
            std::optional<InformationCollector> informationCollector = std::nullopt,
            bool silent = false
        ) : exception_(exception),
            stack_(std::move(stack)),
            library_(std::move(library)),
            context_(std::move(context)),
            stackFilter_(std::move(stackFilter)),
            informationCollector_(std::move(informationCollector)),
            silent_(silent) {}

        const std::any& exception_;
        const std::optional<StackTrace> stack_;
        const std::optional<std::string> library_;
        const std::optional<DiagnosticsNode> context_;
        const std::optional<IterableFilter<std::string>> stackFilter_;
        const std::optional<InformationCollector> informationCollector_;
        const bool silent_;

        // static
        static const std::vector<DiagnosticPropertiesTransformer> propertiesTransformers;
    };

    // TODO dart-sdk/lib/core/errors.dart to cpp
    class Error {
    public:
        Error() = default;
        virtual ~Error() = default;
    };

    // TODO dart-sdk/lib/core/errors.dart to cpp
    class AssertionError : public Error {
    public:
        AssertionError() = default;
    };

    using FlutterExceptionHandler = std::function<void(const FlutterErrorDetails&, bool)>;

    // TODO with DiagnosticableTreeMixin
    class FlutterError : public AssertionError {
    public:
        static void DumpErrorToConsole(FlutterErrorDetails details, bool forceReport = false);

        static FlutterExceptionHandler presentError;

        static void AddDefaultStackFilter(StackFilter filter);

        static void ResetErrorCount();

    private:
        static std::vector<StackFilter> stackFilters_;

        static int errorCount_;
    };

} // namespace keels


#endif // ASSERTIONS_H

