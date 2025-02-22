#ifndef ASSERTIONS_H
#define ASSERTIONS_H

#include "diagnostics.h"
#include "basic_types.h"
#include "stack_frame.h"
#include "utils.h"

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

namespace keels {

    // alias
    using DiagnosticPropertiesTransformer = std::function<std::vector<std::shared_ptr<DiagnosticsNode>>(std::vector<std::shared_ptr<DiagnosticsNode>>)>;
    using InformationCollector = std::function<std::vector<std::shared_ptr<DiagnosticsNode>>()>;

    using StackTraceDemangler = std::function<std::shared_ptr<StackTrace>(const std::shared_ptr<StackTrace>&)>;

    // immutable
    class PartialStackFrame {
    public:
        PartialStackFrame(
            const std::regex& package,
            const std::string& className,
            const std::string& method
        ) : package(package),
            className(className),
            method(method) {}
        
        bool matches(const StackFrame& stackFrame);
        std::regex package;
        std::string className;
        std::string method;

        static std::shared_ptr<PartialStackFrame> asynchronousSuspension;
    };

    // abstract
    class StackFilter {
    public:
        StackFilter() = default;
        virtual ~StackFilter() = default;

        virtual void filter(std::vector<StackFrame>& stackFrames,std::vector<std::optional<std::string>>& reasons) = 0;
    };

    class RepetitiveStackFrameFilter : public StackFilter {
    public:
        RepetitiveStackFrameFilter(
            const std::vector<PartialStackFrame>& frames,
            const std::string& replacement
        ) : frames(std::move(frames)),
            replacement(std::move(replacement)) {}

        size_t getNumFrames();
        
        std::vector<std::string> getReplacements();
        
        void filter(std::vector<StackFrame>& stackFrames, std::vector<std::optional<std::string>>& reasons) override;
        
        bool matchesFrames(const std::vector<StackFrame>& stackFrames);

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
            const std::shared_ptr<TextTreeConfiguration>& parentConfiguration,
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

    template <typename T>
    class ErrorDescription : public ErrorDiagnostic<T> {
    public:
        ErrorDescription(const std::string& message) : ErrorDiagnostic<T>(message) {}
        ErrorDescription(const std::vector<std::any>& messageParts) : ErrorDiagnostic<T>(messageParts) {}
    };

    template <typename T>
    class ErrorSummary : public ErrorDiagnostic<T> {
    public:
        ErrorSummary(const std::string& message) : ErrorDiagnostic<T>(message, DiagnosticsTreeStyle::FLAT, DiagnosticLevel::SUMMARY) {}
        ErrorSummary(const std::vector<std::any>& messageParts) : ErrorDiagnostic<T>(messageParts, DiagnosticsTreeStyle::FLAT, DiagnosticLevel::SUMMARY) {}
    };

    template <typename T>
    class ErrorHint : public ErrorDiagnostic<T> {
    public:
        ErrorHint(const std::string& message) : ErrorDiagnostic<T>(message, DiagnosticsTreeStyle::FLAT, DiagnosticLevel::HINT) {}
        ErrorHint(const std::vector<std::any>& messageParts) : ErrorDiagnostic<T>(messageParts, DiagnosticsTreeStyle::FLAT, DiagnosticLevel::HINT) {}
    };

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
            stack(std::move(stack)),
            library(std::move(library)),
            context(std::move(context)),
            stackFilter(std::move(stackFilter)),
            informationCollector(std::move(informationCollector)),
            silent(silent) {}
        
        std::shared_ptr<FlutterErrorDetails> copyWith(
            const std::shared_ptr<DiagnosticsNode>& context = nullptr,
            const std::optional<T>& exception = std::nullopt,
            const std::optional<InformationCollector>& informationCollector = std::nullopt,
            const std::optional<std::string>& library = std::nullopt,
            const std::optional<bool> silent = std::nullopt,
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
            if constexpr(std::is_convertible_v<T, FlutterError<T>>) {
                return exception;
            }
            if constexpr(std::is_convertible_v<T, AssertionError<T>>) {
                return exception.message;
            }
            return nullptr;
        }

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
                DiagnosticPropertiesBuilder builder = DiagnosticPropertiesBuilder();
                debugFillProperties(builder);
                for (const auto& node : builder.properties) {
                    if (node && node->getLevel() == DiagnosticLevel::SUMMARY) {
                        summary = node;
                        break;
                    }
                }
            }
            return summary?summary:ErrorSummary(formatException());
        }

        void debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) {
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
                properties->add(ErrorSummary<T>(message));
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
                properties->add(DiagnosticsStackTrace<T>("When the exception was thrown, this was the stack", stack, stackFilter));
            }
            if (informationCollector.has_value()) {
                properties->add(std::make_shared<ErrorSpacer>(ErrorSpacer()));
                for(const auto& node : informationCollector.value()()) {
                    properties->add(node);
                }
            }
        }

        std::string toStringShort() {
            return library.has_value() ? "Exception caught by" +  library.value() : "Exception caught";
        }

        std::string toString(DiagnosticLevel minLevel = DiagnosticLevel::INFO) {
            return toDiagnosticsNode(std::nullopt, DiagnosticsTreeStyle::ERROR)->toStringDeep(minLevel);
        }

        std::shared_ptr<DiagnosticsNode> toDiagnosticsNode(
            const std::optional<std::string>& name = std::nullopt,
            const std::optional<DiagnosticsTreeStyle>& style = std::nullopt
        ) {
            return FlutterErrorDetailsNode(name, this, style);
        }

    
        // member
        T exception;
        std::shared_ptr<StackTrace> stack;
        std::optional<std::string> library;
        std::shared_ptr<DiagnosticsNode> context;
        std::optional<IterableFilter<std::string>> stackFilter;
        std::optional<InformationCollector> informationCollector;
        bool silent;

        // static
        static std::vector<DiagnosticPropertiesTransformer> propertiesTransformers;
    };

    template <typename T>
    std::vector<DiagnosticPropertiesTransformer> FlutterErrorDetails<T>::propertiesTransformers = {};
 
    template <typename T>
    using FlutterExceptionHandler = std::function<void(const std::shared_ptr<FlutterErrorDetails<T>>&)>;

    // TODO this is a simplified  Implementation
    template <typename T>
    class FlutterError : public AssertionError<T>, DiagnosticableTreeMixin {
    public:
        FlutterError(const std::string& message) : FlutterError(
            [&]()->std::vector<std::shared_ptr<DiagnosticsNode>> {
                std::vector<std::string> lines = split(message, '\n');
                
                if (lines.empty()) {
                    return std::vector<std::shared_ptr<DiagnosticsNode>>{};
                }
                std::vector<std::shared_ptr<DiagnosticsNode>> diagnostics = {};
                diagnostics.push_back(ErrorSummary<T>(lines[0]));
                for (size_t i = 1; i < lines.size(); ++i) {
                    diagnostics.push_back(DiagnosticsNode::message(lines[i]));
                }
                return diagnostics;
            }()
        ) {}

        FlutterError(const std::vector<std::shared_ptr<DiagnosticsNode>>& diagnostics) : diagnostics(diagnostics) {}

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

        // member
        std::vector<std::shared_ptr<DiagnosticsNode>> diagnostics;

        // static
        static std::shared_ptr<StackTrace> defaultStackTraceDemangler(const std::shared_ptr<StackTrace>& stackTrace);

        static void resetErrorCount();

        static void dumpErrorToConsole(const std::shared_ptr<FlutterErrorDetails<T>>& details, bool forceReport = false);

        static void addDefaultStackFilter(const std::shared_ptr<StackFilter>& filter);

        static std::vector<std::string> defaultStackFilter(const std::vector<std::string>& frames);

        static void reportError(const std::shared_ptr<FlutterErrorDetails<T>>& details);

        static std::shared_ptr<FlutterExceptionHandler<T>> onError;
        static StackTraceDemangler demangleStackTrace;
        static std::shared_ptr<FlutterExceptionHandler<T>> presentError;
        static int64_t errorCount;
        static int64_t wrapWidth;
        static std::vector<std::shared_ptr<StackFilter>> stackFilters;
    };

    template <typename T>
    std::shared_ptr<StackTrace> FlutterError<T>::defaultStackTraceDemangler(const std::shared_ptr<StackTrace>& stackTrace) {
        return stackTrace;
    }

    template <typename T>
    void FlutterError<T>::resetErrorCount() {
        errorCount = 0;
    }

    template <typename T>
    void FlutterError<T>::dumpErrorToConsole(const std::shared_ptr<FlutterErrorDetails<T>>& details, bool forceReport) {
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
                std::cout << "Error without stach trace."  << std::endl;
            } else {
                std::cout << "Error with stack trace." << std::endl;
            }
        } else {
            std::cout << "Another exception was thrown." << std::endl;
        }
        errorCount += 1;
    }

    template <typename T>
    void FlutterError<T>::addDefaultStackFilter(const std::shared_ptr<StackFilter>& filter) {
        stackFilters.push_back(filter);
    }

    template <typename T>
    std::vector<std::string> FlutterError<T>::defaultStackFilter(const std::vector<std::string>& frames) {
        // TODO impl flutter error
        return {};
    }

    template <typename T>
    void FlutterError<T>::reportError(const std::shared_ptr<FlutterErrorDetails<T>>& details) {
        // TODO impl flutter error
    }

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
    
    template <typename T>
    void debugPrintStack(
        const std::shared_ptr<StackTrace>& stackTrace = nullptr, 
        const std::optional<std::string>& label = std::nullopt, 
        const std::optional<int64_t>& maxFrames = std::nullopt
    ) {
        if (label.has_value()) {
            std::cout<<label.value()<<std::endl;
            // TODO replace with debugPrint()
            // debugPrint(label.value());
        }
        auto newStackTrace = !stackTrace?StackTrace::getCurrent():FlutterError<T>::demangleStackTrace(stackTrace);
        std::vector<std::string> lines = split(newStackTrace->toString(), '\n');
        std::vector<std::string> linesFiltered = {};
        if (kIsWeb && !lines.empty()) {
            lines = std::copy_if(
                lines.begin(),
                lines.end(),
                std::back_inserter(linesFiltered), 
                [](const auto& line){
                    return line.find("StackTrace.current") != std::string::npos || 
                        line.find("dart-sdk/lib/_internal") != std::string::npos || 
                        line.find("dart:sdk_internal") != std::string::npos;
                }
            );
        }
        if(maxFrames.has_value() && maxFrames.value() < static_cast<int64_t>(linesFiltered.size())) {
            std::copy(linesFiltered.begin(),linesFiltered.begin() + maxFrames.value(), linesFiltered);
        }
        // TODO replace with debugPrint()
        // debugPrint(join(defaultStackFilter(linesFiltered), '\n'));
        std::cout<<join(FlutterError<T>::defaultStackFilter(linesFiltered), "\n")<<std::endl;
    }
    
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
            
            IterableFilter<std::string> filter = stackFilter.has_value()?stackFilter.value():FlutterError<T>::defaultStackFilter();
            std::vector<std::string> frames = filter(split(FlutterError<T>::demangleStackTrace(stack), '\n'));
    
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

        std::shared_ptr<DiagnosticPropertiesBuilder> getBuilder() {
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


#endif // ASSERTIONS_H

