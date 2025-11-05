#include "base/i18n/time_format.h"
#include <gtest/gtest.h>

using namespace OHOS::Ace;


TEST(TIME_TEST,time_test1){
    bool is24Hour = true;
    int32_t hourType = static_cast<int32_t>(ZeroPrefixType::SHOW);
    std::string hourFmt = TimeFormat::GetHourFormat(hourType, is24Hour);
    EXPECT_EQ(hourFmt,"2-digit");
}

TEST(TIME_TEST,time_test2){
    int32_t minuteType = static_cast<int32_t>(ZeroPrefixType::HIDE);
    std::string minFmt = TimeFormat::GetMinuteFormat(minuteType);
    EXPECT_EQ(minFmt,"2-digit");
}

TEST(TIME_TEST,time_test3){
    int32_t secondType = static_cast<int32_t>(ZeroPrefixType::AUTO);
    std::string secFmt = TimeFormat::GetSecondFormat(secondType);
    EXPECT_EQ(secFmt,"2-digit");
}





