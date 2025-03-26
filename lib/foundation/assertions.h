#ifndef FLUTTER_LIB_FOUNDATION_ASSERTIONS_H_
#define FLUTTER_LIB_FOUNDATION_ASSERTIONS_H_

#include "flutter/lib/foundation/diagnostics.h"
#include "flutter/lib/foundation/basic_types.h"
#include "flutter/lib/foundation/stack_frame.h"
#include "flutter/lib/foundation/utils.h"

#include <iostream>
#include <string>
#include <regex>
#include <optional>
#include <vector>
#include <functional>
#include <any>
#include <cassert>
#include <memory>
#include <type_traits>
#include <unordered_map>
#include <cmath>

namespace keels {

    // Signature for [DiagnosticPropertiesBuilder] transformer.
    using DiagnosticPropertiesTransformer = std::function<std::vector<std::shared_ptr<DiagnosticsNode>>(const std::vector<std::shared_ptr<DiagnosticsNode>>&)>;
    
    // Signature for [FlutterErrorDetails.informationCollector] callback and other callbacks that collect information describing an error.
    using InformationCollector = std::function<std::vector<std::shared_ptr<DiagnosticsNode>>()>;

    // Signature for a function that demangles [StackTrace] objects into a format that can be parsed by [StackFrame].
    using StackTraceDemangler = std::function<std::shared_ptr<StackTrace>(const std::shared_ptr<StackTrace>&)>;

    // Partial information from a stack frame for stack filtering purposes.
    class PartialStackFrame {
    public:
        PartialStackFrame(
            const std::regex& package,
            const std::string& className,
            const std::string& method
        ) : package(package),
            className(className),
            method(method) {}
        
        // Tests whether the [StackFrame] matches the information in this [PartialStackFrame].
        bool matches(const std::shared_ptr<StackFrame>& stackFrame);
        
        // The package to match, e.g. `package:flutter/src/foundation/assertions.dart`, or `dart:ui/window.dart`.
        std::regex package;

        // The class name for the method.
        std::string className;

        // The method name for this frame line.
        std::string method;

        // An `<asynchronous suspension>` line in a stack trace.
        static std::shared_ptr<PartialStackFrame> asynchronousSuspension;
    };

    // A class that filters stack frames for additional filtering on [FlutterError.defaultStackFilter].
    class StackFilter {
    public:
        // Abstract const constructor. This constructor enables subclasses to provide const constructors so that they can be used in const expressions.
        StackFilter() = default;
        virtual ~StackFilter() = default;

        // Filters the list of [StackFrame]s by updating corresponding indices in `reasons`.
        virtual void filter(std::vector<std::shared_ptr<StackFrame>>& stackFrames, std::vector<std::optional<std::string>>& reasons) = 0;
    };

    // A [StackFilter] that filters based on repeating lists of [PartialStackFrame]s.
    class RepetitiveStackFrameFilter : public StackFilter {
    public:
        RepetitiveStackFrameFilter(
            const std::vector<PartialStackFrame>& frames,
            const std::string& replacement
        ) : frames(frames),
            replacement(replacement) {}

        // The number of frames in this pattern.
        size_t getNumFrames();
        
        // The string to replace the frames with.
        std::vector<std::string> getReplacements();
        
        void filter(std::vector<std::shared_ptr<StackFrame>>& stackFrames, std::vector<std::optional<std::string>>& reasons) override;
        
        bool matchesFrames(const std::vector<std::shared_ptr<StackFrame>>& stackFrames);

        // member
        std::vector<PartialStackFrame> frames;
        std::string replacement;
    };

    template <typename T>
    class ErrorDiagnostic : public DiagnosticsProperty<std::vector<T>> {
    public:
        ErrorDiagnostic(
            const std::string& message,
            DiagnosticsTreeStyle style = DiagnosticsTreeStyle::FLAT,
            DiagnosticLevel level = DiagnosticLevel::INFO
        ) : DiagnosticsProperty<std::vector<T>>(
            std::nullopt,
            std::vector<T>{message},
            std::nullopt,
            std::nullopt,
            std::nullopt,
            false,
            false,
            std::nullopt,
            std::nullopt,
            false,
            std::nullopt,
            false,
            true,
            true,
            style,
            level
        ) {}

        ErrorDiagnostic(
            const std::vector<T>& messageParts,
            DiagnosticsTreeStyle style = DiagnosticsTreeStyle::FLAT,
            DiagnosticLevel level = DiagnosticLevel::INFO
        ) : DiagnosticsProperty<std::vector<T>>(
            std::nullopt,
            messageParts,
            std::nullopt,
            std::nullopt,
            std::nullopt,
            false,
            false,
            std::nullopt,
            std::nullopt,
            false,
            std::nullopt,
            false,
            true,
            true,
            style,
            level
        ) {}

        virtual ~ErrorDiagnostic() = default;

        std::string toString (
            const std::shared_ptr<TextTreeConfiguration>& parentConfiguration = nullptr,
            DiagnosticLevel minLevel = DiagnosticLevel::INFO) override {
            return valueToString(parentConfiguration);
        }

        // std::any is like std::vector<T>
        std::optional<std::any> getValue() override {
            return DiagnosticsProperty<std::vector<T>>::getValue();
        }

        std::optional<std::vector<T>> getValue2() {
            auto v = getValue();
            if (!v.has_value()) {
                return std::nullopt;
            }
            return std::make_optional(std::any_cast<std::vector<T>>(v.value()));
        }

        std::string valueToString(const std::shared_ptr<TextTreeConfiguration>& parentConfiguration = nullptr) override {
            auto v = getValue2();
            if (!v.has_value()) {
                return "";
            }
            std::ostringstream oss;
            for (auto& val : v.value()) {
                oss << val;
            }
            return oss.str();
        }
    };

    // An explanation of the problem and its cause, any information that may help track down the problem, background information, etc.
    template <typename T>
    class ErrorDescription : public ErrorDiagnostic<T> {
    public:
        ErrorDescription(const std::string& message) : ErrorDiagnostic<T>(message) {}
        ErrorDescription(const std::vector<std::any>& messageParts) : ErrorDiagnostic<T>(messageParts) {}
    };

    // A short (one line) description of the problem that was detected.
    template <typename T>
    class ErrorSummary : public ErrorDiagnostic<T> {
    public:
        ErrorSummary(const std::string& message) : ErrorDiagnostic<T>(message, DiagnosticsTreeStyle::FLAT, DiagnosticLevel::SUMMARY) {}
        ErrorSummary(const std::vector<std::any>& messageParts) : ErrorDiagnostic<T>(messageParts, DiagnosticsTreeStyle::FLAT, DiagnosticLevel::SUMMARY) {}
    };

    // An [ErrorHint] provides specific, non-obvious advice that may be applicable.
    template <typename T>
    class ErrorHint : public ErrorDiagnostic<T> {
    public:
        ErrorHint(const std::string& message) : ErrorDiagnostic<T>(message, DiagnosticsTreeStyle::FLAT, DiagnosticLevel::HINT) {}
        ErrorHint(const std::vector<std::any>& messageParts) : ErrorDiagnostic<T>(messageParts, DiagnosticsTreeStyle::FLAT, DiagnosticLevel::HINT) {}
    };

    // An [ErrorSpacer] creates an empty [DiagnosticsNode], that can be used to tune the spacing between other [DiagnosticsNode] objects.
    class ErrorSpacer : public DiagnosticsProperty<void> {
    public:
        ErrorSpacer() : DiagnosticsProperty<void>(
            "",
            "",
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
            DiagnosticLevel::INFO
        ) {}
    };

    template <typename T> class DiagnosticsStackTrace;
    template <typename T> class FlutterError;
    template <typename T> class FlutterErrorDetailsNode;
    template <typename T>
    void debugPrintStack(
        const std::shared_ptr<StackTrace>& stackTrace = nullptr, 
        const std::optional<std::string>& label = std::nullopt, 
        const std::optional<int64_t>& maxFrames = std::nullopt
    );

    // Class for information provided to [FlutterExceptionHandler] callbacks.
    template <typename T>
    class FlutterErrorDetails : public Diagnosticable {
    public:
        FlutterErrorDetails(
            const T& exception,
            const std::shared_ptr<StackTrace>& stack = nullptr,
            const std::optional<std::string>& library = "Flutter framework",
            const std::shared_ptr<DiagnosticsNode>& context = nullptr,
            const std::optional<IterableFilter<std::string>>& stackFilter = std::nullopt,
            const std::optional<InformationCollector>& informationCollector = std::nullopt,
            bool silent = false
        ) : exception(exception),
            stack(stack),
            library(library),
            context(context),
            stackFilter(stackFilter),
            informationCollector(informationCollector),
            silent(silent) {}
        
        // Creates a copy of the error details but with the given fields replaced with new values.
        std::shared_ptr<FlutterErrorDetails> copyWith(
            const std::shared_ptr<DiagnosticsNode>& context = nullptr,
            const std::optional<T>& exception = std::nullopt,
            const std::optional<InformationCollector>& informationCollector = std::nullopt,
            const std::optional<std::string>& library = std::nullopt,
            const std::optional<bool>& silent = std::nullopt,
            const std::shared_ptr<StackTrace>& stack = nullptr,
            const std::optional<IterableFilter<std::string>>& stackFilter = std::nullopt
        ) {
            return FlutterErrorDetails(
                exception.has_value() ? exception.value() : this->exception,
                stack? stack : this->stack,
                library.has_value() ? library.value() : this->library,
                context ? context : this->context,
                stackFilter.has_value() ? stackFilter.value() : this->stackFilter,
                informationCollector.has_value() ? informationCollector.value() : this->informationCollector,
                silent.has_value() ? silent.value() : this->silent
            );
        }

        // Converts the [exception] to a string.
        std::string exceptionAsString() {
            // TODO simplified  Implementation
            std::string longMessage;
            if constexpr(std::is_convertible_v<AssertionError<T>, T>) {
                auto e = static_cast<AssertionError<T>&>(exception);
                longMessage = e.toString();
            } else if constexpr(std::is_convertible_v<T, std::string>) {
                longMessage = exception;
            } else if constexpr(std::is_convertible_v<std::runtime_error, T>) {
                auto e = static_cast<std::runtime_error&>(exception);
                longMessage = e.what();
            } else if constexpr(std::is_convertible_v<T, std::exception>) {
                auto e = static_cast<std::exception&>(exception);
                longMessage = e.what();
            } else {
                longMessage = "  <no message available>";
            }
            return longMessage;
        }

        std::shared_ptr<Diagnosticable> exceptionToDiagnosticable() {
            if constexpr(std::is_same_v<T, FlutterError<T>>) {
                return exception;
            }
            if constexpr(std::is_same_v<T, AssertionError<T>>) {
                return exception.message;
            }
            return nullptr;
        }

        // Returns a short (one line) description of the problem that was detected.
        std::shared_ptr<DiagnosticsNode> getSummary() {
            auto formatException = [this](){
                return split(exceptionAsString(),'\n')[0];
            };
            if (kReleaseMode) {
                return DiagnosticsNode::message(formatException());
            }
            std::shared_ptr<Diagnosticable> diagnosticable = exceptionToDiagnosticable();
            std::shared_ptr<DiagnosticsNode> summary = nullptr;
            if (diagnosticable) {
                auto builder = std::make_shared<DiagnosticPropertiesBuilder>();
                debugFillProperties(builder);
                for (const auto& node : builder->properties) {
                    if (node && node->getLevel() == DiagnosticLevel::SUMMARY) {
                        summary = node;
                        break;
                    }
                }
            }
            return summary?summary:std::make_shared<ErrorSummary<T>>(formatException());
        }

        void debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) override {
            Diagnosticable::debugFillProperties(properties);
            auto contextDescription = ErrorDescription<T>(context ? context->toString() : "");
            std::shared_ptr<DiagnosticsNode> verb = std::make_shared<DiagnosticsNode>(ErrorDescription<T>("thrown" + contextDescription.toString(nullptr)));
            std::shared_ptr<Diagnosticable> diagnosticable = exceptionToDiagnosticable();
            // simplified  Implementation
            std::shared_ptr<DiagnosticsNode> errorName;
            std::string prefix = "";
            if constexpr (std::is_convertible_v<T, AssertionError<T>>) {
                prefix = "AssertionError: ";
                errorName = std::make_shared<DiagnosticsNode>(ErrorDescription<T>("assertion"));
            } else if constexpr (std::is_convertible_v<T, std::string>) {
                prefix = "std::string: ";
                errorName = std::make_shared<DiagnosticsNode>(ErrorDescription<T>("message"));
            } else {
                prefix = "unknown type of exception: ";
                errorName = std::make_shared<DiagnosticsNode>(ErrorDescription<T>("unknown type of exception"));
            }
            properties->add(std::make_shared<DiagnosticsNode>(ErrorDescription<T>("The following " + errorName->toString() + "was " + verb->toString() + ":")));
            if (diagnosticable) {
                diagnosticable->debugFillProperties(properties);
            } else {   
                std::string message = exceptionAsString();
                if (prefix.length() < message.length() && message.rfind(prefix, 0) == 0) {
                    message = message.substr(0, prefix.length());
                }
                properties->add(std::make_shared<ErrorSummary<T>>(message));
            }
        
            if (stack) {
                if (std::is_convertible_v<T, AssertionError<T>> && !diagnosticable) {
                    std::vector<std::shared_ptr<StackFrame>> stackFrames = StackFrame::fromStackTrace(FlutterError<T>::demangleStackTrace(stack));
                    std::vector<std::shared_ptr<StackFrame>> stackFramesFiltered;
                    for (const auto& frame : stackFrames) {
                        if (frame->packageScheme != "dart") {
                            stackFramesFiltered.push_back(frame);
                        }
                    }
                    bool ourFault =  stackFrames.size() >= 2 && stackFrames[0]->package == "flutter" && stackFrames[1]->package == "flutter";
                    if (ourFault) {
                        properties->add(std::make_shared<ErrorSpacer>(ErrorSpacer()));
                        std::ostringstream oss;
                        oss << "Either the assertion indicates an error in the framework itself, or we should "
                            << "provide substantially more information in this error message to help you determine "
                            << "and fix the underlying cause.\n"
                            << "In either case, please report this assertion by filing a bug on GitHub:\n"
                            << "  https://github.com/flutter/flutter/issues/new?template=2_bug.yml";
                        properties->add(std::make_shared<ErrorHint<T>>(ErrorHint<T>(oss.str())));
                    }
                }
                properties->add(std::make_shared<ErrorSpacer>(ErrorSpacer()));
                properties->add(std::make_shared<DiagnosticsStackTrace<T>>("When the exception was thrown, this was the stack", stack, stackFilter));
            }
            if (informationCollector.has_value()) {
                properties->add(std::make_shared<ErrorSpacer>(ErrorSpacer()));
                for(const auto& node : informationCollector.value()()) {
                    properties->add(node);
                }
            }
        }

        std::string toStringShort() {
            return library.has_value() ? "Exception caught by " +  library.value() : "Exception caught";
        }

        std::string toString(DiagnosticLevel minLevel = DiagnosticLevel::INFO) {
            return toDiagnosticsNode(std::nullopt, DiagnosticsTreeStyle::ERROR)->toStringDeep(
                "",
                std::nullopt,
                nullptr,
                minLevel
            );
        }

        std::shared_ptr<DiagnosticsNode> toDiagnosticsNode(
            const std::optional<std::string>& name = std::nullopt,
            const std::optional<DiagnosticsTreeStyle>& style = std::nullopt
        ) {
            return std::make_shared<FlutterErrorDetailsNode<T>>(
                name.has_value() ? name.value() : "",
                std::static_pointer_cast<FlutterErrorDetails>(shared_from_this()),
                style
            );
        }

    
        // member
        // The exception. Often this will be an [AssertionError], maybe specifically a [FlutterError]. However, this could be any value at all.
        T exception;

        // The stack trace from where the [exception] was thrown (as opposed to where it was caught).
        std::shared_ptr<StackTrace> stack;

        // A human-readable brief name describing the library that caught the error message. This is used by the default error handler in the header dumped to the console.
        std::optional<std::string> library;

        // A [DiagnosticsNode] that provides a human-readable description of where the error was caught (as opposed to where it was thrown).
        std::shared_ptr<DiagnosticsNode> context;

        // A callback which filters the [stack] trace. Receives an iterable of strings representing the frames encoded in the way that [StackTrace.toString()] provides. Should return an iterable of lines to output for the stack.
        std::optional<IterableFilter<std::string>> stackFilter;

        // A callback which will provide information that could help with debugging the problem.
        std::optional<InformationCollector> informationCollector;

        // Whether this error should be ignored by the default error reporting behavior in release mode.
        bool silent;

        // static
        // Transformers to transform [DiagnosticsNode] in [DiagnosticPropertiesBuilder] into a more descriptive form.
        static std::vector<DiagnosticPropertiesTransformer> propertiesTransformers;
    };

    template <typename T>
    std::vector<DiagnosticPropertiesTransformer> FlutterErrorDetails<T>::propertiesTransformers = {};
 
    // Signature for [FlutterError.onError] handler.
    template <typename T>
    using FlutterExceptionHandler = std::function<void(const std::shared_ptr<FlutterErrorDetails<T>>&)>;

    // TODO this is a simplified  Implementation
    // Error class used to report Flutter-specific assertion failures and contract violations.
    template <typename T>
    class FlutterError : public AssertionError<T>, public DiagnosticableTreeMixin {
    public:
        FlutterError(const std::string& message) : FlutterError(
            [&]()->std::vector<std::shared_ptr<DiagnosticsNode>> {
                std::vector<std::string> lines = split(message, '\n');
                
                if (lines.empty()) {
                    return std::vector<std::shared_ptr<DiagnosticsNode>>{};
                }
                std::vector<std::shared_ptr<DiagnosticsNode>> diagnostics = {};
                diagnostics.push_back(std::make_shared<ErrorSummary<T>>(lines[0]));
                for (size_t i = 1; i < lines.size(); ++i) {
                    diagnostics.push_back(DiagnosticsNode::message(lines[i]));
                }
                return diagnostics;
            }()
        ) {}

        FlutterError(const std::vector<std::shared_ptr<DiagnosticsNode>>& diagnostics) : AssertionError<T>(std::nullopt), diagnostics(diagnostics) {}

        // The message associated with this error.
        std::string getMessage() {
            return toString();
        }

        void debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) {
            if (properties) {
                return;
            }
            for (const auto& node : diagnostics) {
                properties->add(node);
            }
        }

        std::string toStringShort() {
            return "FlutterError";
        }

        std::string toString(DiagnosticLevel minLevel = DiagnosticLevel::INFO) {
            // TODO impl flutter error
            return "FlutterError";
        }

        std::string getType() {
            return "FlutterError";
        }

        // member

        // The information associated with this error, in structured form.
        std::vector<std::shared_ptr<DiagnosticsNode>> diagnostics;

        // static
        static std::shared_ptr<StackTrace> defaultStackTraceDemangler(const std::shared_ptr<StackTrace>& stackTrace) {
            return stackTrace;
        }

        // Resets the count of errors used by [dumpErrorToConsole] to decide whether to show a complete error message or an abbreviated one.
        static void resetErrorCount() {
            errorCount = 0;
        }

        // Prints the given exception details to the console.
        static void dumpErrorToConsole(const std::shared_ptr<FlutterErrorDetails<T>>& details, bool forceReport = false) {
            if (!details) {
                return;
            }
            bool isInDebugMode = false;
            assert([&]() {
                isInDebugMode = true;
                return true;
            }());
            const bool reportError = isInDebugMode || !details->silent;
            if (!reportError && !forceReport) {
                return;
            }
            if (errorCount == 0 || forceReport) {
                // TODO print detail message and stack trace
                if (isInDebugMode) {
                    debugPrint(TextTreeRenderer(
                        DiagnosticLevel::DEBUG,
                        100,
                        wrapWidth,
                        5
                    ).render(
                        details->toDiagnosticsNode(std::nullopt, DiagnosticsTreeStyle::ERROR)
                    ), std::nullopt);
                    std::cout << "Error without stack trace."  << std::endl;
                } else {
                    std::cout << "Error with stack trace." << std::endl;

                    debugPrintStack<T>(
                        details->stack,
                        details->exceptionAsString(),
                        100
                    );
                }
            } else {
                debugPrint("Another exception was thrown: " + details->getSummary()->toString(), std::nullopt);
                std::cout << "Another exception was thrown." << std::endl;
            }
            errorCount += 1;
        }

        // Adds a stack filtering function to [defaultStackFilter].
        static void addDefaultStackFilter(const std::shared_ptr<StackFilter>& filter) {
            stackFilters.push_back(filter);
        }

        // Converts a stack to a string that is more readable by omitting stack frames that correspond to Dart internals.
        static std::vector<std::string> defaultStackFilter(const std::vector<std::string>& frames) {
            std::unordered_map<std::string, int64_t> removedPackagesAndClasses = {
                {"dart:async-patch", 0},
                {"dart:async", 0},
                {"package:stack_trace", 0},
                {"class _AssertionError", 0},
                {"class _FakeAsync", 0},
                {"class _FrameCallbackEntry", 0},
                {"class _Timer", 0},
                {"class _RawReceivePortImpl", 0}
            };
            int skipped = 0;
            std::vector<std::shared_ptr<StackFrame>> parsedFrames = StackFrame::fromStackString(join(frames, "\n"));
            for (auto it = parsedFrames.begin(); it != parsedFrames.end();) {
                const auto& frame = *it;
                std::string className = "class " + frame->className;
                std::string package = frame->packageScheme + ":" + frame->package;
                if (removedPackagesAndClasses.find(className) != removedPackagesAndClasses.end()) {
                    skipped += 1;
                    removedPackagesAndClasses[className] += 1;
                    it = parsedFrames.erase(it);
                } else if(removedPackagesAndClasses.find(package) != removedPackagesAndClasses.end()) {
                    skipped += 1;
                    removedPackagesAndClasses[package] += 1;
                    it = parsedFrames.erase(it);
                } else {
                    ++it;
                }
            }

            std::vector<std::optional<std::string>> reasons(parsedFrames.size(), std::nullopt);
            for (const auto& filter : stackFilters) {
                filter->filter(parsedFrames, reasons);
            }

            std::vector<std::string> result;

            // Collapse duplicated reasons.
            for (size_t index = 0; index < parsedFrames.size(); index++) {
                if (!parsedFrames[index]) {
                    continue;
                }
                size_t start = index;
                while (index < reasons.size() - 1 && reasons[index].has_value() && reasons[index + 1] == reasons[index]) {
                    index++;
                }
                std::string suffix = "";
                if (reasons[index].has_value()) {
                    if (index != start) {
                        suffix = " (" + std::to_string(index - start + 2) + " frames)";
                    } else {
                        suffix = " (1 frame)";
                    }
                }
                std::string resultLine = (reasons[index].has_value() ? reasons[index].value() : parsedFrames[index]->source) + suffix;
                result.push_back(resultLine);
            }

            // Only include packages we actually elided from.
            std::vector<std::string> where;
            for (const auto& entry : removedPackagesAndClasses) {
                if (entry.second > 0) {
                    where.push_back(entry.first);
                }
            }
            std::sort(where.begin(), where.end());

            if (skipped == 1) {
                result.push_back("(elided one frame from " + where[0] + ")");
            } else if (skipped > 1) {
                if (where.size() > 1) {
                    where[where.size() - 1] = "and " + where[where.size() - 1];
                }
                if (where.size() > 2) {
                    std::string joined;
                    for (size_t i = 0; i < where.size(); ++i) {
                        if (i > 0) {
                            joined += ", ";
                        }
                        joined += where[i];
                    }
                    result.push_back("(elided " + std::to_string(skipped) + " frames from " + joined + ")");
                } else {
                    std::string joined;
                    for (size_t i = 0; i < where.size(); ++i) {
                        if (i > 0) {
                            joined += " ";
                        }
                        joined += where[i];
                    }
                    result.push_back("(elided " + std::to_string(skipped) + " frames from " + joined + ")");
                }
            }

            return result;
        }

        // Calls [onError] with the given details, unless it is null.
        static void reportError(const std::shared_ptr<FlutterErrorDetails<T>>& details) {
            // TODO impl flutter error
        }

        static std::shared_ptr<FlutterExceptionHandler<T>> onError;
        static StackTraceDemangler demangleStackTrace;

        // Called whenever the Flutter framework wants to present an error to the users.
        static std::shared_ptr<FlutterExceptionHandler<T>> presentError;
        static int64_t errorCount;

        // The width to which [dumpErrorToConsole] will wrap lines.
        static int64_t wrapWidth;
        static std::vector<std::shared_ptr<StackFilter>> stackFilters;
    };

    template <typename T>
    std::shared_ptr<FlutterExceptionHandler<T>> FlutterError<T>::onError = FlutterError<T>::presentError;

    template <typename T>
    StackTraceDemangler FlutterError<T>::demangleStackTrace = FlutterError<T>::defaultStackTraceDemangler;
    
    template <typename T>
    std::shared_ptr<FlutterExceptionHandler<T>> FlutterError<T>::presentError = FlutterError<T>::dumpErrorToConsole;

    template <typename T>
    int64_t FlutterError<T>::errorCount = 0;
    
    template <typename T>
    int64_t FlutterError<T>::wrapWidth = 100;

    template <typename T>
    std::vector<std::shared_ptr<StackFilter>> FlutterError<T>::stackFilters = {};
    
    // Dump the stack to the console using [debugPrint] and [FlutterError.defaultStackFilter].
    template <typename T>
    void debugPrintStack(
        const std::shared_ptr<StackTrace>& stackTrace, 
        const std::optional<std::string>& label, 
        const std::optional<int64_t>& maxFrames
    ) {
        if (label.has_value()) {
            debugPrint(label.value(), std::nullopt);
        }
        auto newStackTrace = !stackTrace?StackTrace::getCurrent():FlutterError<T>::demangleStackTrace(stackTrace);
        std::vector<std::string> lines;
        if (newStackTrace) {
            lines = split(newStackTrace->toString(), '\n');
        }
        if (kIsWeb && !lines.empty()) {
            auto it = std::find_if_not(lines.begin(), lines.end(), [](const std::string& line) {
                return line.find("StackTrace.current") != std::string::npos ||
                       line.find("dart-sdk/lib/_internal") != std::string::npos ||
                       line.find("dart:sdk_internal") != std::string::npos;
            });
            lines.erase(lines.begin(), it);
        }
        if(maxFrames.has_value()) {
            lines.resize(std::min(maxFrames.value(), static_cast<int64_t>(lines.size())));
        }

        debugPrint(join(FlutterError<T>::defaultStackFilter(lines), "\n"), std::nullopt);
    }
    
    // Diagnostic with a [StackTrace] [value] suitable for displaying stack traces as part of a [FlutterError] object.
    template <typename T>
    class DiagnosticsStackTrace : public DiagnosticsBlock {
    public:
        DiagnosticsStackTrace(
            const std::string& name, 
            const std::shared_ptr<StackTrace>& stack = nullptr, 
            const std::optional<IterableFilter<std::string>>& stackFilter = std::nullopt, 
            bool showSeparator = true
        ) : DiagnosticsBlock(
                name,
                DiagnosticsTreeStyle::FLAT,
                true,
                showSeparator,
                std::nullopt,
                stack,
                std::nullopt,
                DiagnosticLevel::INFO,
                true,
                {},
                applyStackFilter(stack, stackFilter)
            ) {}

        DiagnosticsStackTrace(
            const std::string& name, 
            const std::string& frame, 
            bool showSeparator = true
        ) : DiagnosticsBlock(
                name,
                DiagnosticsTreeStyle::WHITESPACE,
                true,
                showSeparator,
                std::nullopt,
                std::nullopt,
                std::nullopt,
                DiagnosticLevel::INFO,
                false,
                {},
                {createStackFrame(frame)}
            ) {}

        bool getAllowTruncate() {
            return false;
        }

        static std::vector<std::shared_ptr<DiagnosticsNode>> applyStackFilter(
            const std::shared_ptr<StackTrace>& stack, 
            const std::optional<IterableFilter<std::string>>& stackFilter
        ) {
            if (!stack) {
                return {};
            }
            
            IterableFilter<std::string> filter = stackFilter.has_value()?stackFilter.value():FlutterError<T>::defaultStackFilter;
            auto newStackTrace = FlutterError<T>::demangleStackTrace(stack);
            std::vector<std::string> frames;
            if (newStackTrace) {
                frames = filter(split(newStackTrace->toString(), '\n'));
            }
    
            std::vector<std::shared_ptr<DiagnosticsNode>> result;
            for (const auto& frame : frames) {
                result.push_back(createStackFrame(frame));
            }
            return result;
        }

        static std::shared_ptr<DiagnosticsNode> createStackFrame(const std::string& frame) {
            return DiagnosticsNode::message(frame, DiagnosticsTreeStyle::SINGLE_LINE,DiagnosticLevel::INFO,false);
        }
    };

    template <typename T>
    class FlutterErrorDetailsNode : public DiagnosticableNode<FlutterErrorDetails<T>> {
    public:
        FlutterErrorDetailsNode(
            const std::string& name,
            const std::shared_ptr<FlutterErrorDetails<T>>& value,
            const std::optional<DiagnosticsTreeStyle>& style
        ) : DiagnosticableNode<FlutterErrorDetails<T>>(name, value, style) {}

        std::shared_ptr<DiagnosticPropertiesBuilder> getBuilder() override {
            std::shared_ptr<DiagnosticPropertiesBuilder> builder = DiagnosticableNode<FlutterErrorDetails<T>>::getBuilder();
            if (!builder) {
                return nullptr;
            }
            std::vector<std::shared_ptr<DiagnosticsNode>> properties = builder->properties;
            for (const auto& transformer : FlutterErrorDetails<T>::propertiesTransformers) {
                properties = transformer(properties);
            }
            return std::make_shared<DiagnosticPropertiesBuilder>(properties);
        }
    };

} // namespace keels


#endif // FLUTTER_LIB_FOUNDATION_ASSERTIONS_H_

