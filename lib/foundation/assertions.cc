#include "assertions.h"

namespace keels {
    // static init
    const std::vector<DiagnosticPropertiesTransformer> FlutterErrorDetails::propertiesTransformers = {};
    FlutterExceptionHandler FlutterError::presentError = FlutterError::DumpErrorToConsole;
    std::vector<StackFilter> FlutterError::stackFilters_ = {};
    int FlutterError::errorCount_ = 0;

    void FlutterError::DumpErrorToConsole(FlutterErrorDetails details, bool forceReport) {
        bool isInDebugMode = false;
        assert([&isInDebugMode]() {
            isInDebugMode = true;
            return true;
        }());
        const bool reportError = isInDebugMode || !details.silent_;
        if (!reportError && !forceReport) {
            return;
        }
        if (errorCount_ == 0 || forceReport) {
            // TODO print detail message and stack trace
            if (isInDebugMode) {
                std::cout << "Error without stach trace."  << std::endl;
            } else {
                 std::cout << "Error with stack trace." << std::endl;
            }
        } else {
            std::cout << "Another exception was thrown." << std::endl;
        }
        errorCount_ += 1;
    }


    void FlutterError::AddDefaultStackFilter(StackFilter filter) {
        stackFilters_.push_back(filter);
    }

    void FlutterError::ResetErrorCount() {
        errorCount_ = 0;
    }
}
