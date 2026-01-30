/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <gtest/gtest.h>

#include "base/i18n/time_format.h"

using namespace Keels::Ace;

TEST(TIME_TEST, time_test1)
{
    bool is24Hour = true;
    int32_t hourType = static_cast<int32_t>(ZeroPrefixType::SHOW);
    std::string hourFmt = TimeFormat::GetHourFormat(hourType, is24Hour);
    EXPECT_EQ(hourFmt, "2-digit");
}

TEST(TIME_TEST, time_test2)
{
    int32_t minuteType = static_cast<int32_t>(ZeroPrefixType::HIDE);
    std::string minFmt = TimeFormat::GetMinuteFormat(minuteType);
    EXPECT_EQ(minFmt, "2-digit");
}

TEST(TIME_TEST, time_test3)
{
    int32_t secondType = static_cast<int32_t>(ZeroPrefixType::AUTO);
    std::string secFmt = TimeFormat::GetSecondFormat(secondType);
    EXPECT_EQ(secFmt, "2-digit");
}
