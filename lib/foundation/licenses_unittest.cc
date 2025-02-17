#include "licenses.h"
#include <gtest/gtest.h>
#include <string>
#include <memory>
#include <future>
#include <vector>

using namespace keels;

TEST(LicenseEntryWithLineBreaksTest, MostCases) {
    std::string licensesText = "A\nA\nA\n  B\nB\nB\n   C\nC\nC\n                  D\nD\nD\n\n"
                               "E\nE\n F\n  G\n G\nG\n\n[H\n H\n H]\n  \nI\fJ\n\fK\nK\n\f\n"
                               "L\nL L\nL  L\nL   L\nL    L\nL     L\n\n   M\nM   \n"
                               "M    \n\nN\n\nO\nO\n\n\nP\n\n\n\nQQQ\n\nRR RRR RRRR RRRRR\nR\n\n"
                               "S\n\n   T\n\n      U\n         V\n\n        W\n\n       X\n      \n"
                               "      Y";
    std::vector<std::shared_ptr<LicenseParagraph>> paragraphs = LicenseEntryWithLineBreaks(
        std::vector<std::string> {}, licensesText).getParagraphs();

    int index = 0;
    EXPECT_EQ(paragraphs[index]->getText(), "A A A");
    EXPECT_EQ(paragraphs[index]->getIndent(), 0);

    index += 1;
    EXPECT_EQ(paragraphs[index]->getText(), "B B B");
    EXPECT_EQ(paragraphs[index]->getIndent(), 0);

    index += 1;
    EXPECT_EQ(paragraphs[index]->getText(), "C C C");
    EXPECT_EQ(paragraphs[index]->getIndent(), 1);

    index += 1;
    EXPECT_EQ(paragraphs[index]->getText(), "D D D");
    EXPECT_EQ(paragraphs[index]->getIndent(), LicenseParagraph::centeredIndent);

    index += 1;
    EXPECT_EQ(paragraphs[index]->getText(), "E E");
    EXPECT_EQ(paragraphs[index]->getIndent(), 0);

    index += 1;
    EXPECT_EQ(paragraphs[index]->getText(), "F");
    EXPECT_EQ(paragraphs[index]->getIndent(), 0);

    index += 1;
    EXPECT_EQ(paragraphs[index]->getText(), "G G G");
    EXPECT_EQ(paragraphs[index]->getIndent(), 0);

    index += 1;
    EXPECT_EQ(paragraphs[index]->getText(), "[H H H]");
    EXPECT_EQ(paragraphs[index]->getIndent(), 0);

    index += 1;
    EXPECT_EQ(paragraphs[index]->getText(), "I");
    EXPECT_EQ(paragraphs[index]->getIndent(), 0);

    index += 1;
    EXPECT_EQ(paragraphs[index]->getText(), "J");
    EXPECT_EQ(paragraphs[index]->getIndent(), 0);

    index += 1;
    EXPECT_EQ(paragraphs[index]->getText(), "K K");
    EXPECT_EQ(paragraphs[index]->getIndent(), 0);

    index += 1;
    EXPECT_EQ(paragraphs[index]->getText(), "L L L L  L L   L L    L L     L");
    EXPECT_EQ(paragraphs[index]->getIndent(), 0);

    index += 1;
    EXPECT_EQ(paragraphs[index]->getText(), "M M    M    ");
    EXPECT_EQ(paragraphs[index]->getIndent(), 1);

    index += 1;
    EXPECT_EQ(paragraphs[index]->getText(), "N");
    EXPECT_EQ(paragraphs[index]->getIndent(), 0);

    index += 1;
    EXPECT_EQ(paragraphs[index]->getText(), "O O");
    EXPECT_EQ(paragraphs[index]->getIndent(), 0);

    index += 1;
    EXPECT_EQ(paragraphs[index]->getText(), "P");
    EXPECT_EQ(paragraphs[index]->getIndent(), 0);

    index += 1;
    EXPECT_EQ(paragraphs[index]->getText(), "QQQ");
    EXPECT_EQ(paragraphs[index]->getIndent(), 0);

    index += 1;
    EXPECT_EQ(paragraphs[index]->getText(), "RR RRR RRRR RRRRR R");
    EXPECT_EQ(paragraphs[index]->getIndent(), 0);

    index += 1;
    EXPECT_EQ(paragraphs[index]->getText(), "S");
    EXPECT_EQ(paragraphs[index]->getIndent(), 0);

    index += 1;
    EXPECT_EQ(paragraphs[index]->getText(), "T");
    EXPECT_EQ(paragraphs[index]->getIndent(), 1);

    index += 1;
    EXPECT_EQ(paragraphs[index]->getText(), "U");
    EXPECT_EQ(paragraphs[index]->getIndent(), 2);

    index += 1;
    EXPECT_EQ(paragraphs[index]->getText(), "V");
    EXPECT_EQ(paragraphs[index]->getIndent(), 3);

    index += 1;
    EXPECT_EQ(paragraphs[index]->getText(), "W");
    EXPECT_EQ(paragraphs[index]->getIndent(), 2);

    index += 1;
    EXPECT_EQ(paragraphs[index]->getText(), "X");
    EXPECT_EQ(paragraphs[index]->getIndent(), 2);

    index += 1;
    EXPECT_EQ(paragraphs[index]->getText(), "Y");
    EXPECT_EQ(paragraphs[index]->getIndent(), 2);

    index += 1;
    EXPECT_EQ(paragraphs.size(), static_cast<size_t>(index));
}

TEST(LicenseEntryWithLineBreaksTest, LeadingAndTrailingWhitespace) {
    EXPECT_EQ(LicenseEntryWithLineBreaks(std::vector<std::string>{}, "    \n\n    ").getParagraphs().size(), static_cast<size_t>(0));
    EXPECT_EQ(LicenseEntryWithLineBreaks(std::vector<std::string>{}, "    \r\n\r\n    ").getParagraphs().size(), static_cast<size_t>(0));

    std::vector<std::shared_ptr<LicenseParagraph>> paragraphs;

    paragraphs = LicenseEntryWithLineBreaks(std::vector<std::string>{}, "    \nA\n    ").getParagraphs();
    EXPECT_EQ(paragraphs[0]->getText(), "A");
    EXPECT_EQ(paragraphs[0]->getIndent(), 0);
    EXPECT_EQ(paragraphs.size(), static_cast<size_t>(1));

    paragraphs = LicenseEntryWithLineBreaks(std::vector<std::string>{}, "    \n\n\nA\n\n\n    ").getParagraphs();
    EXPECT_EQ(paragraphs[0]->getText(), "A");
    EXPECT_EQ(paragraphs[0]->getIndent(), 0);
    EXPECT_EQ(paragraphs.size(), static_cast<size_t>(1));
}

TEST(LicensesTest, LicenseRegistry) {
    EXPECT_EQ(LicenseRegistry::getLicenses().get().size(), static_cast<size_t>(0));
    LicenseRegistry::addLicense(std::make_shared<LicenseEntryCollector>([](){
        return std::vector<std::shared_ptr<LicenseEntry>> {
            std::make_shared<LicenseEntryWithLineBreaks>(std::vector<std::string>{}, "A"),
            std::make_shared<LicenseEntryWithLineBreaks>(std::vector<std::string>{}, "B"),
        };
    }));

    LicenseRegistry::addLicense(std::make_shared<LicenseEntryCollector>([](){
        return std::vector<std::shared_ptr<LicenseEntry>> {
            std::make_shared<LicenseEntryWithLineBreaks>(std::vector<std::string>{}, "C"),
            std::make_shared<LicenseEntryWithLineBreaks>(std::vector<std::string>{}, "D"),
        };
    }));

    EXPECT_EQ(LicenseRegistry::getLicenses().get().size(), static_cast<size_t>(4));
    std::vector<std::shared_ptr<LicenseEntry>> licenses = LicenseRegistry::getLicenses().get();
    EXPECT_EQ(licenses.size(), static_cast<size_t>(4));
    EXPECT_EQ(licenses[0]->getParagraphs()[0]->getText(), "A");
    EXPECT_EQ(licenses[1]->getParagraphs()[0]->getText(), "B");
    EXPECT_EQ(licenses[2]->getParagraphs()[0]->getText(), "C");
    EXPECT_EQ(licenses[3]->getParagraphs()[0]->getText(), "D");
}