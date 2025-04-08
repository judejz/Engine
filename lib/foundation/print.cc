#include "flutter/lib/foundation/print.h"

namespace keels {
    DebugPrintCallback debugPrint = debugPrintThrottled;
    
    int64_t _debugPrintedCharacters = 0;
    const int64_t _kDebugPrintCapacity = 12 * 1024;
    const Duration _kDebugPrintPauseTime(std::chrono::milliseconds(1000));
    std::queue<std::string> _debugPrintBuffer = {};
    Stopwatch _debugPrintStopwatch = Stopwatch(); 
    std::shared_ptr<std::promise<void>> _debugPrintCompleter = nullptr;
    bool _debugPrintScheduled = false;

    std::regex _indentPattern("^ *(?:[-+*] |[0-9]+[.):] )?");


    void debugPrintSynchronously(
        const std::optional<std::string>& message, 
        const std::optional<int64_t>& wrapWidth
    ) {
        if (message.has_value() && wrapWidth.has_value())  {
            std::vector<std::string> messageLines = split(message.value(), '\n');
            std::vector<std::string> wrappedLines;
            for (const auto& line : messageLines) {
                auto wrapped = debugWordWrap(line, wrapWidth.value());
                wrappedLines.insert(wrappedLines.end(), wrapped.begin(), wrapped.end());
            }
            std::string output = join(wrappedLines, "\n");
            std::cout << output << std::endl;
        } else if (message.has_value()) {
            std::cout << message.value() << std::endl;
        }
    }

    void debugPrintThrottled(
        const std::optional<std::string>& message,
        const std::optional<int64_t>& wrapWidth
    ) {
        std::vector<std::string> messageLines;
        if (message.has_value()) {
            messageLines = split(message.value(), '\n');
        } else {
            messageLines = {"null"};
        }

        if (wrapWidth.has_value()) {
            for (const auto& line : messageLines) {
                auto wrappedLines = debugWordWrap(line, wrapWidth.value());
                for (const auto& wrappedLine : wrappedLines) {
                    _debugPrintBuffer.push(wrappedLine);
                }
            }
        } else {
            for (const auto& line : messageLines) {
                _debugPrintBuffer.push(line);
            }
        }

        if (!_debugPrintScheduled) {
            _debugPrintTask();
        }
    }

    void _debugPrintTask() {
        _debugPrintScheduled = false;

        if (_debugPrintStopwatch.elapsed() > _kDebugPrintPauseTime) {
            _debugPrintStopwatch.stop();
            _debugPrintStopwatch.reset();
            _debugPrintedCharacters = 0;
        }

        while (_debugPrintedCharacters < _kDebugPrintCapacity && !_debugPrintBuffer.empty()) {
            std::string line = _debugPrintBuffer.front();
            _debugPrintBuffer.pop();
            _debugPrintedCharacters += line.length();
            std::cout << line << std::endl;
        }

        if (!_debugPrintBuffer.empty()) {
            _debugPrintScheduled = true;
            _debugPrintedCharacters = 0;

            // run after delay
            std::thread([] {
                std::this_thread::sleep_for(std::chrono::milliseconds(_kDebugPrintPauseTime.inMilliseconds()));
                _debugPrintTask();
            }).detach();

            if (!_debugPrintCompleter) {
                _debugPrintCompleter = std::make_shared<std::promise<void>>();
            }
        } else {
            _debugPrintStopwatch.start();

            if (_debugPrintCompleter) {
                _debugPrintCompleter->set_value();
            }
            _debugPrintCompleter = nullptr;
        }
    }

    std::future<void> debugPrintDone() {
        if (_debugPrintCompleter) {
            return _debugPrintCompleter->get_future();
        }

        std::promise<void> readyPromise;
        readyPromise.set_value();
        return readyPromise.get_future();
    }

    std::vector<std::string> debugWordWrap(
        const std::string& message, 
        const int64_t width, 
        const std::string& wrapIndent
    ) {
        auto findResult = std::find_if(message.begin(), message.end(), [](unsigned char c) {return!std::isspace(c);});
        if (message.length() < static_cast<size_t>(width) || (findResult != message.end() && *findResult == '#')) {
            return {message};
        }

        std::vector<std::string> wrapped;
        std::smatch prefixMatch;
        std::string prefix;
        if (std::regex_search(message.cbegin(), message.cend(), prefixMatch, _indentPattern, std::regex_constants::match_continuous)) {
            prefix = wrapIndent + std::string(prefixMatch[0].length(), ' ');
        }

        size_t start = 0;
        size_t startForLengthCalculations = 0;
        bool addPrefix = false;
        size_t index = prefix.length();
        WordWrapParseMode mode = WordWrapParseMode::IN_SPACE;
        size_t lastWordStart = 0;
        std::optional<size_t> lastWordEnd;

        while (true) {
            switch (mode) {
                case WordWrapParseMode::IN_SPACE:
                    while (index < message.length() && message[index] == ' ') {
                        index += 1;
                    }
                    lastWordStart = index;
                    mode = WordWrapParseMode::IN_WORD;
                    break;

                case WordWrapParseMode::IN_WORD:
                    while (index < message.length() && message[index] != ' ') {
                        index += 1;
                    }
                    mode = WordWrapParseMode::AT_BREAK;
                    break;

                case WordWrapParseMode::AT_BREAK: {
                    if ((index - startForLengthCalculations > static_cast<size_t>(width)) || (index == message.length())) {
                        // we are over the width line, so break
                        if ((index - startForLengthCalculations <= static_cast<size_t>(width)) || !lastWordEnd.has_value()) {
                          // we should use this point, because either it doesn't actually go over the
                          // end (last line), or it does, but there was no earlier break point
                          lastWordEnd = index;
                        }
                        if (addPrefix) {
                            wrapped.push_back(prefix + message.substr(start, lastWordEnd.value() - start));
                        } else {
                            wrapped.push_back(message.substr(start, lastWordEnd.value() - start));
                            addPrefix = true;
                        }
                        if (lastWordEnd.value() >= message.length()) {
                            return wrapped;
                        }

                        if (lastWordEnd.value() == index) {
                            while ((index < message.length()) && (message[index] == ' ')) {
                                index += 1;
                            }
                            start = index;
                            mode = WordWrapParseMode::IN_WORD;
                        } else {
                            assert(lastWordStart > lastWordEnd.value());
                            start = lastWordStart;
                            mode = WordWrapParseMode::AT_BREAK;
                        }
                        startForLengthCalculations = start - prefix.length();
                        assert(addPrefix);
                        lastWordEnd = std::nullopt;
                    } else {
                        // save this break point, we're not yet over the line width
                        lastWordEnd = index;
                        // skip to the end of this break point
                        mode = WordWrapParseMode::IN_SPACE;
                    }
                    break;
                }
            }
        }
    }
}
