#include "licenses.h"
#include <gtest/gtest.h>

namespace keels {
    TEST(LicensesTest, LicenseRegistryAddLicense) {
        LicenseRegistry::collectors_ = {};
        EXPECT_TRUE(!LicenseRegistry::collectors_.has_value());
        LicenseEntryCollector collector1 = []() {
            StreamController<LicenseEntry> controller;
            LicenseEntryWithLineBreaks entry1({"package1"}, "A");
            controller.add(std::make_shared<LicenseEntryWithLineBreaks>(entry1));
            controller.close();
            return Stream<LicenseEntry>(controller);
        };

        LicenseEntryCollector collector2 = []() {
            StreamController<LicenseEntry> controller;
            LicenseEntryWithLineBreaks entry2({"package2"}, "B");
            controller.add(std::make_shared<LicenseEntryWithLineBreaks>(entry2));
            controller.close();
            return Stream<LicenseEntry>(controller);
        };


        LicenseRegistry::addLicense(collector1);
        LicenseRegistry::addLicense(collector2);

        ASSERT_TRUE(LicenseRegistry::collectors_.has_value());
        EXPECT_EQ(LicenseRegistry::collectors_->size(), static_cast<size_t>(2));

    }
}