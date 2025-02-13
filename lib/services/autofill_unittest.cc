#include "autofill.h"
#include <gtest/gtest.h>

namespace keels {

TEST(AutofillConfigurationTest, CreateInstance) {
    std::string testIdentifier = "test_123";
    AutofillConfiguration config = AutofillConfiguration::create(testIdentifier);

    EXPECT_TRUE(config.isEnabled());
    
    EXPECT_EQ(config.getUniqueIdentifier(), testIdentifier);
}

TEST(AutofillConfigurationTest, IsEnabled) {
    AutofillConfiguration config = AutofillConfiguration::create("test_enabled");
    EXPECT_TRUE(config.isEnabled());
}

TEST(AutofillConfigurationTest, GetUniqueIdentifier) {
    std::string testIdentifier = "unique_id_456";
    AutofillConfiguration config = AutofillConfiguration::create(testIdentifier);
    EXPECT_EQ(config.getUniqueIdentifier(), testIdentifier);
}

} // namespace keels