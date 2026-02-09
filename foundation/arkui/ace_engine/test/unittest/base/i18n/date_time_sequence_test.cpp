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
#include <string>

#include "base/i18n/date_time_sequence.h"

using namespace Keels::Ace;

class DateTimeSequenceTest : public testing::Test {
};

TEST_F(DateTimeSequenceTest, GetDateOrder_ArabicLocale_ReturnMappedOrder)
{
    const std::string locale = "ar";

    OrderResult result = DateTimeSequence::GetDateOrder(locale);

    EXPECT_EQ(result.dateOrder, "y-M-d");
}

TEST_F(DateTimeSequenceTest, ProcessNormal_WithY_FirstOccurrence)
{
    int order[4] = {0};
    int lengths[4] = {0};

    DateTimeSequenceTestAccessor::ProcessNormal('y', order, 4, lengths, 4);

    EXPECT_EQ(order[0], static_cast<int>('y'));

    EXPECT_EQ(lengths[0], 1);
    EXPECT_EQ(lengths[1], 1);
    EXPECT_EQ(lengths[2], 0);
    EXPECT_EQ(lengths[3], 0);
}