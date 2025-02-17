#include "annotations.h"
#include <gtest/gtest.h>

namespace keels {
    TEST(AnnotationsTest, CategoryConstructor) {
        std::vector<std::string> sections = {"First section", "Second section", "Third section"};
        Category category(sections);

        EXPECT_EQ(sections, category.sections_);
    }

    TEST(AnnotationsTest, CategoryWithEmptySection) {
        std::vector<std::string> sections = {};
        Category category(sections);

        EXPECT_TRUE(category.sections_.empty());
    }

    TEST(AnnotationsTest, DocumentationIconConstructor) {
        DocumentationIcon documentationIcon("Test String");

        EXPECT_EQ(documentationIcon.url_, "Test String");
    }

    TEST(AnnotationsTest, SummaryConstructor) {
        Summary summary("Test String");

        EXPECT_EQ(summary.text_, "Test String");
    }
}
