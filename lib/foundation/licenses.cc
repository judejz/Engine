#include "licenses.h"

namespace keels {
    LicenseEntryWithLineBreaks::LicenseEntryWithLineBreaks(const std::vector<std::string>& packages, const std::string& text)
        : packages(packages), text(text) {}

    std::vector<std::string> LicenseEntryWithLineBreaks::getPackages() const {
        return packages;
    }

    std::vector<LicenseParagraph> LicenseEntryWithLineBreaks::getParagraphs() const {
        // TODO
        return {};
    }


    std::optional<std::vector<LicenseEntryCollector>> LicenseRegistry::collectors_ = std::nullopt;

    void LicenseRegistry::addLicense(const LicenseEntryCollector& collector) {
        if (!collectors_.has_value()) {
            collectors_ = std::vector<LicenseEntryCollector>();
        }

        collectors_->push_back(collector);
    }
}