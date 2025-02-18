#ifndef FLUTTER_LIB_FOUNDATION_LICENSES_H_
#define FLUTTER_LIB_FOUNDATION_LICENSES_H_

#include <string>
#include <vector>
#include <memory>
#include <functional>
#include <cassert>
#include <iostream>
#include <mutex>
#include <thread>
#include <future>
#include <optional>

namespace keels {
    enum class LicenseEntryWithLineBreaksParserState {
        BEFORE_PARAGRAPH,
        IN_PARAGRAPH
    };

    // Represents a single paragraph in a LicenseEntry.
    class LicenseParagraph {
    public:
        LicenseParagraph(const std::string& text, const int indent);

        std::string getText() const;
        int getIndent() const;

        static const int centeredIndent;

    private:
        std::string text_;
        int indent_;
    };

    // A license that covers part of the application's software or assets.
    class LicenseEntry {
    public:
        virtual ~LicenseEntry() = default;

        // Returns the names of the packages that this license entry applies to.
        virtual std::vector<std::string> getPackages() const = 0;

         virtual std::string getText() const = 0;

        // Returns the paragraphs of the license.
        virtual std::vector<std::shared_ptr<LicenseParagraph>> getParagraphs() const = 0;
    };

    // Variant of LicenseEntry for licenses that separate paragraphs with blank lines.
    class LicenseEntryWithLineBreaks : public LicenseEntry {
    public:
        LicenseEntryWithLineBreaks(const std::vector<std::string>& packages, const std::string& text);

        std::vector<std::string> getPackages() const override;

        std::string getText() const override;

        std::vector<std::shared_ptr<LicenseParagraph>> getParagraphs() const override;

    private:
        std::vector<std::string> packages_;
        std::string text_;
    };

    using LicenseEntryCollector = std::function<std::vector<std::shared_ptr<LicenseEntry>>()>;

    // A registry for packages to add licenses to.
    class LicenseRegistry {
    public:
        static void addLicense(const std::shared_ptr<LicenseEntryCollector>& collector);
        static std::future<std::vector<std::shared_ptr<LicenseEntry>>> getLicenses();

        static void reset();

        virtual ~LicenseRegistry() = default;

    private:
        static std::optional<std::vector<std::shared_ptr<LicenseEntryCollector>>> collectors_;
        static std::mutex mutex_;
    };

}

#endif // FLUTTER_LIB_FOUNDATION_LICENSES_H_