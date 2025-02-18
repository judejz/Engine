#include "licenses.h"

namespace keels {
    // LicenseParagraph implementation
    LicenseParagraph::LicenseParagraph(const std::string& text, const int indent)
        : text_(text), indent_(indent) {}

    std::string LicenseParagraph::getText() const {
        return text_;
    }

    int LicenseParagraph::getIndent() const {
        return indent_;
    }

    const int LicenseParagraph::centeredIndent = -1;

    // LicenseEntryWithLineBreaks implementation
    LicenseEntryWithLineBreaks::LicenseEntryWithLineBreaks(const std::vector<std::string>& packages, const std::string& text)
        : packages_(packages), text_(text) {}

    std::vector<std::string> LicenseEntryWithLineBreaks::getPackages() const {
        return packages_;
    }

    std::string LicenseEntryWithLineBreaks::getText() const {
            return text_;
        }

    std::vector<std::shared_ptr<LicenseParagraph>> LicenseEntryWithLineBreaks::getParagraphs() const {
        std::vector<std::shared_ptr<LicenseParagraph>> result;
        std::vector<std::string> lines;
        int lineStart = 0;
        int currentPosition = 0;
        int lastLineIndent = 0;
        int currentLineIndent = 0;
        std::optional<int> currentParagraphIndentation;

        LicenseEntryWithLineBreaksParserState state = LicenseEntryWithLineBreaksParserState::BEFORE_PARAGRAPH;

        auto addLine = [&]() {
            assert(lineStart < currentPosition);
            lines.push_back(text_.substr(lineStart, currentPosition - lineStart));
        };

        auto join = [&](const std::string& delimiter) {
            std::string newLines = "";
            for (size_t i=0; i< lines.size(); ++i) {
                newLines += lines[i];
                if (i != lines.size() - 1) {
                    newLines += delimiter;
                }
            }
            return newLines;
        };

        auto getParagraph = [&]() {
            assert(!lines.empty());
            assert(currentParagraphIndentation.has_value());
            LicenseParagraph paragraph(join(" "), currentParagraphIndentation.value());
            assert(paragraph.getText().substr(paragraph.getText().find_first_not_of(" \t\n\r\f\v")) == paragraph.getText());
            assert(!paragraph.getText().empty());
            lines.clear();
            return std::make_shared<LicenseParagraph>(paragraph);
        };

        while (currentPosition < static_cast<int>(text_.length())) {
            switch (state) {
                case LicenseEntryWithLineBreaksParserState::BEFORE_PARAGRAPH:
                    assert(lineStart == currentPosition);
                    switch (text_[currentPosition]) {
                        case ' ':
                            lineStart = currentPosition + 1;
                            currentLineIndent += 1;
                            state = LicenseEntryWithLineBreaksParserState::BEFORE_PARAGRAPH;
                            break;
                        case '\t':
                            lineStart = currentPosition + 1;
                            currentLineIndent += 8;
                            state = LicenseEntryWithLineBreaksParserState::BEFORE_PARAGRAPH;
                            break;
                        case '\r':
                        case '\n':
                        case '\f':
                            if (!lines.empty()) {
                                result.push_back(getParagraph());
                            }
                            if (text_[currentPosition] == '\r' && currentPosition < static_cast<int>(text_.length()) - 1 &&
                                text_[currentPosition + 1] == '\n') {
                                currentPosition += 1;
                            }
                            lastLineIndent = 0;
                            currentLineIndent = 0;
                            currentParagraphIndentation = std::nullopt;
                            lineStart = currentPosition + 1;
                            state = LicenseEntryWithLineBreaksParserState::BEFORE_PARAGRAPH;
                            break;
                        case '[':
                            currentLineIndent += 1;
                            goto startParagraph;
                        startParagraph:
                        default:
                            if (!lines.empty() && currentLineIndent > lastLineIndent) {
                                result.push_back(getParagraph());
                                currentParagraphIndentation = std::nullopt;
                            }
                            if (!currentParagraphIndentation.has_value()) {
                                if (currentLineIndent > 10) {
                                    currentParagraphIndentation = LicenseParagraph::centeredIndent;
                                } else {
                                    currentParagraphIndentation = currentLineIndent / 3;
                                }
                            }
                            state = LicenseEntryWithLineBreaksParserState::IN_PARAGRAPH;
                            break;
                    }
                    break;
                case LicenseEntryWithLineBreaksParserState::IN_PARAGRAPH:
                    switch (text_[currentPosition]) {
                        case '\n':
                            addLine();
                            lastLineIndent = currentLineIndent;
                            currentLineIndent = 0;
                            lineStart = currentPosition + 1;
                            state = LicenseEntryWithLineBreaksParserState::BEFORE_PARAGRAPH;
                            break;
                        case '\f':
                            addLine();
                            result.push_back(getParagraph());
                            lastLineIndent = 0;
                            currentLineIndent = 0;
                            currentParagraphIndentation = std::nullopt;
                            lineStart = currentPosition + 1;
                            state = LicenseEntryWithLineBreaksParserState::BEFORE_PARAGRAPH;
                            break;
                        default:
                            state = LicenseEntryWithLineBreaksParserState::IN_PARAGRAPH;
                            break;
                    }
                    break;
            }
            currentPosition += 1;
        }

        switch (state) {
            case LicenseEntryWithLineBreaksParserState::BEFORE_PARAGRAPH:
                if (!lines.empty()) {
                    result.push_back(getParagraph());
                }
                break;
            case LicenseEntryWithLineBreaksParserState::IN_PARAGRAPH:
                addLine();
                result.push_back(getParagraph());
                break;
        }

        return result;
    }


    std::optional<std::vector<std::shared_ptr<LicenseEntryCollector>>> LicenseRegistry::collectors_ = std::nullopt;
    std::mutex LicenseRegistry::mutex_;

    void LicenseRegistry::addLicense(const std::shared_ptr<LicenseEntryCollector>& collector) {
        if (!collectors_.has_value()) {
            collectors_ = std::vector<std::shared_ptr<LicenseEntryCollector>>{};
        }
        collectors_.value().push_back(collector);
    }

    std::future<std::vector<std::shared_ptr<LicenseEntry>>> LicenseRegistry::getLicenses() {
        std::lock_guard<std::mutex> lock(mutex_);
        std::promise<std::vector<std::shared_ptr<LicenseEntry>>> promise;
        std::future<std::vector<std::shared_ptr<LicenseEntry>>> future = promise.get_future();

        if (collectors_.has_value() && !collectors_.value().empty()) {
            std::thread([promise = std::move(promise)]() mutable {
                std::vector<std::shared_ptr<LicenseEntry>> allLicenses;

                for (const auto& collector : collectors_.value()) {
                    auto licenses = (*collector)();
                    allLicenses.insert(allLicenses.end(), licenses.begin(), licenses.end());
                }

                promise.set_value(allLicenses);
            }).detach();
        } else {
            promise.set_value({});
        }

        return future;
    }

    void LicenseRegistry::reset() {
        std::lock_guard<std::mutex> lock(mutex_);
        collectors_.reset();
    }
} // namespace keels