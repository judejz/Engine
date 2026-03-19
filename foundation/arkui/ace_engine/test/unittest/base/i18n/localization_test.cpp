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

#include "base/i18n/localization.h"

using namespace Keels::Ace;

class LunarDateTest : public testing::Test {
protected:
    LunarDate CreateDate(int y, int m, int d, bool leap)
    {
        LunarDate date;
        date.year = y;
        date.month = m;
        date.day = d;
        date.isLeapMonth = leap;
        return date;
    }
};

TEST_F(LunarDateTest, Equal_WhenAllFieldsSame)
{
    LunarDate a = CreateDate(2024, 5, 10, false);
    LunarDate b = CreateDate(2024, 5, 10, false);

    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a != b);
}

TEST_F(LunarDateTest, NotEqual_WhenLeapMonthDifferent)
{
    LunarDate a = CreateDate(2024, 5, 10, false);
    LunarDate b = CreateDate(2024, 5, 10, true);

    EXPECT_FALSE(a == b);
    EXPECT_TRUE(a != b);
}