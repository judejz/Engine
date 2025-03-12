#ifndef FLUTTER_LIB_FOUNDATION_PRINT_H_
#define FLUTTER_LIB_FOUNDATION_PRINT_H_

#include "flutter/lib/foundation/utils.h"
#include "flutter/lib/base/duration.h"
#include "flutter/lib/base/stopwatch.h"

#include <string>
#include <queue>
#include <vector>
#include <functional>
#include <chrono>
#include <future>
#include <regex>
#include <mutex>
#include <atomic>
#include <iostream>
#include <sstream>
#include <thread>
#include <cassert>

namespace keels {
    // Signature for [debugPrint] implementations.
    using DebugPrintCallback = std::function<void(const std::optional<std::string>& message, const std::optional<int64_t>& wrapWidth)>;

    // Prints a message to the console, which you can access using the "flutter" tool's "logs" command ("flutter logs").
    extern DebugPrintCallback debugPrint;

    // Alternative implementation of [debugPrint] that does not throttle. Used by tests.
    void debugPrintSynchronously(
        const std::optional<std::string>& message, 
        const std::optional<int64_t>& wrapWidth = std::nullopt
    );

    // Implementation of [debugPrint] that throttles messages. This avoids dropping
    // messages on platforms that rate-limit their logging (for example, Android).
    void debugPrintThrottled(
        const std::optional<std::string>& message,
        const std::optional<int64_t>& wrapWidth = std::nullopt
    );

    extern int64_t _debugPrintedCharacters;
    extern const int64_t _kDebugPrintCapacity;
    extern const Duration _kDebugPrintPauseTime;
    extern std::queue<std::string> _debugPrintBuffer;
    // flutter_ignore: stopwatch (see analyze.dart)
    extern Stopwatch _debugPrintStopwatch;

    // Ignore context: This is not used in tests, only for throttled logging.
    extern std::shared_ptr<std::promise<void>> _debugPrintCompleter;
    extern bool _debugPrintScheduled;

    void _debugPrintTask();

    // A Future that resolves when there is no longer any buffered content being
    // printed by [debugPrintThrottled] (which is the default implementation for
    // [debugPrint], which is used to report errors to the console).
    std::future<void> debugPrintDone();

    extern std::regex _indentPattern;

    enum class WordWrapParseMode {
        IN_SPACE,
        IN_WORD,
        AT_BREAK
    };

    std::vector<std::string> debugWordWrap(
        const std::string& message, 
        const int64_t width, 
        const std::string& wrapIndent = ""
    );
}
#endif // FLUTTER_LIB_FOUNDATION_PRINT_H_
