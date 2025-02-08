#ifndef LICENSES_H
#define LICENSES_H

#include <string>
#include <vector>
#include <memory>
#include <functional>
#include <cassert>
#include <iostream>
#include <future>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <optional>

namespace keels {
    template <typename T>
    class StreamController {
    public:
        StreamController() : isClosed_(false) {}
        // add
        void add(std::shared_ptr<T> value) {
            std::lock_guard<std::mutex> lock(mutex_);
            queue_.push(value);
            cv_.notify_all();
        }
        // close
        void close() {
            std::lock_guard<std::mutex> lock(mutex_);
            isClosed_ = true;
            cv_.notify_all();
        }
        // next
        std::optional<std::shared_ptr<T>> next() {
            std::unique_lock<std::mutex> lock(mutex_);
            cv_.wait(lock, [this] { return !queue_.empty() || isClosed_; });

            if (!queue_.empty()) {
                T value = queue_.front();
                queue_.pop();
                return value;
            }
            return std::nullopt;
        }

    private:
        std::queue<std::shared_ptr<T>> queue_;
        std::mutex mutex_;
        std::condition_variable cv_;
        bool isClosed_;
    };


    template <typename T>
    class Stream {
    public:
        Stream(StreamController<T>& controller):controller_(controller) {}

        std::optional<std::shared_ptr<T>> next() {
            return controller_.next();
        }

    private:
        StreamController<T>& controller_;
    };

    class LicenseParagraph {
    public:
        LicenseParagraph(const std::string& text, int indent);

    private:
        std::string text_;
        int indent_;
    };


    class LicenseEntry {
    public:
        LicenseEntry() = default;

        virtual ~LicenseEntry() = default;

        virtual std::vector<std::string> getPackages() const = 0;

        virtual std::vector<LicenseParagraph> getParagraphs() const = 0;
    };

    class LicenseEntryWithLineBreaks : public LicenseEntry {
    public:
        LicenseEntryWithLineBreaks(const std::vector<std::string>& packages, const std::string& text);

        std::vector<std::string> getPackages() const override;

        std::vector<LicenseParagraph> getParagraphs() const override;

    private:
        std::vector<std::string> packages;
        std::string text;
    };

    using LicenseEntryCollector = std::function<Stream<LicenseEntry>()>;


    class LicenseRegistry {
    public:
        static std::optional<std::vector<LicenseEntryCollector>> collectors_;

        static void addLicense(const LicenseEntryCollector& collector);
    };

} // namespace keels

#endif // LICENSE_H