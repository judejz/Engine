/*
 * Copyright (c) 2021-2023 Huawei Device Co., Ltd.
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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_CALENDAR_CALENDAR_DATA_ADAPTER_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_CALENDAR_CALENDAR_DATA_ADAPTER_H

// #include <array>
#include <functional>
#include <map>
// #include <queue>
#include <vector>

#include "base/json/json_util.h"
#include "base/log/log.h"
#include "base/utils/string_utils.h"
#include "core/components/calendar/calendar_theme.h"

namespace Keels::Ace {

constexpr int32_t CALENDAR_MIN_DATE_YEAR = 1970;
constexpr int32_t CALENDAR_MIN_DATE_MONTH = 1;
constexpr int32_t CALENDAR_INVALID = -1;
constexpr int32_t CALENDAR_FIRST_DAY_NUM_OF_MONTH = 1;
constexpr int32_t CALENDAR_TOTAL_MONTH_OF_YEAR = 12;
constexpr int32_t CALENDAR_CACHE_PAGE = 3;

struct CalendarMonth {
    int32_t year = CALENDAR_MIN_DATE_YEAR;
    // calendar month value is from 0 to 11
    int32_t month = CALENDAR_MIN_DATE_MONTH;

    bool operator==(const CalendarMonth& calendarMonth) const
    {
        return calendarMonth.month == month && calendarMonth.year == year;
    }
    bool operator!=(const CalendarMonth& calendarMonth) const
    {
        return calendarMonth.month != month || calendarMonth.year != year;
    }
    bool operator>(const CalendarMonth& calendarMonth) const
    {
        return year > calendarMonth.year || (year == calendarMonth.year && month > calendarMonth.month);
    }
    bool operator<(const CalendarMonth& calendarMonth) const
    {
        return year < calendarMonth.year || (year == calendarMonth.year && month < calendarMonth.month);
    }

    static CalendarMonth GetNextMonth(const CalendarMonth& calendarMonth)
    {
        CalendarMonth nextMonth = calendarMonth;
        if (calendarMonth.month + 1 >= CALENDAR_TOTAL_MONTH_OF_YEAR) {
            nextMonth.month = 0;
            ++nextMonth.year;
        } else {
            ++nextMonth.month;
        }
        return nextMonth;
    }

    static CalendarMonth GetLastMonth(const CalendarMonth& calendarMonth)
    {
        CalendarMonth lastMonth = calendarMonth;
        if (calendarMonth.month - 1 < 0) {
            lastMonth.month = CALENDAR_TOTAL_MONTH_OF_YEAR - 1;
            --lastMonth.year;
        } else {
            --lastMonth.month;
        }
        return lastMonth;
    }

    std::string ToString() const
    {
        auto json = JsonUtil::Create(true);
        json->Put("year", year);
        json->Put("month", month);
        return json->ToString();
    }
};

struct HashFunc {
    std::size_t operator()(const CalendarMonth& key) const
    {
        return ((std::hash<uint32_t>()(key.year) ^ (std::hash<uint32_t>()(key.month) << 1)) >> 1);
    }
};

enum class MonthState { CUR_MONTH, PRE_MONTH, NEXT_MONTH };

struct CalendarDay {
    int32_t index = 0;
    int32_t day = 0;
    bool weekend = false;
    bool today = false;
    bool focused = false;
    bool touched = false;
    bool isFirstOfLunar = false;
    bool hasSchedule = false;
    bool markLunarDay = false;

    // For calendar selector
    bool isHovering = false;
    bool isPressing = false;
    bool isSelected = false;
    bool isKeyFocused = false;

    std::string lunarMonth;
    std::string lunarDay;
    std::string dayMark;
    std::string dayMarkValue;
    CalendarMonth month;

    static constexpr char INDEX[] { "index" };
    static constexpr char DAY[] { "day" };
    static constexpr char MONTH[] { "month" };
    static constexpr char YEAR[] { "year" };
    static constexpr char LUNAR_MONTH[] { "lunarMonth" };
    static constexpr char LUNAR_DAY[] { "lunarDay" };
    static constexpr char DAY_MARK[] { "dayMark" };
    static constexpr char DAY_MARK_VALUE[] { "dayMarkValue" };

    std::string ToString() const
    {
        auto json = JsonUtil::Create(true);
        json->Put(DAY, day);
        json->Put(INDEX, index);
        json->Put(MONTH, month.month);
        json->Put(YEAR, month.year);
        json->Put(LUNAR_MONTH, lunarMonth.c_str());
        json->Put(LUNAR_DAY, lunarDay.c_str());
        return json->ToString();
    }
};

struct CalendarDaysOfMonth {
    CalendarMonth month;
    int32_t firstDayIndex = CALENDAR_INVALID;
    int32_t lastDayIndex = CALENDAR_INVALID;
    int32_t today = CALENDAR_INVALID;
    std::vector<CalendarDay> days;
};

struct ObtainedMonth {
    int32_t year = 0;
    int32_t month = 0;
    int32_t firstDayIndex = CALENDAR_INVALID;
    std::vector<CalendarDay> days;
};

namespace StringUtils {

inline bool StringToCalendarDay(const std::string& str, CalendarDay& day)
{
    std::vector<int> date;
    StringSplitter(str, '-', date);
    if (date.size() == 3) {
        day.month.year = date[0];
        day.month.month = date[1] - 1;
        day.day = date[2];
        return true;
    }
    return false;
}

} // namespace StringUtils
} // namespace Keels::Ace

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_CALENDAR_CALENDAR_DATA_ADAPTER_H
