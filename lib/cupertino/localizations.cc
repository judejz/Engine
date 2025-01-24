#include "localizations.h"
#include <algorithm>
#include <cassert>

// Implementation of DefaultCupertinoLocalizations
const std::vector<std::string> DefaultCupertinoLocalizations::shortWeekdays = {
    "Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"
};

const std::vector<std::string> DefaultCupertinoLocalizations::shortMonths = {
    "Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"
};

const std::vector<std::string> DefaultCupertinoLocalizations::months = {
    "January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"
};

DefaultCupertinoLocalizations::DefaultCupertinoLocalizations() {}

std::string DefaultCupertinoLocalizations::datePickerYear(int yearIndex) {
    return std::to_string(yearIndex);
}

std::string DefaultCupertinoLocalizations::datePickerMonth(int monthIndex) {
    return months[monthIndex - 1];
}

std::string DefaultCupertinoLocalizations::datePickerStandaloneMonth(int monthIndex) {
    return months[monthIndex - 1];
}

std::string DefaultCupertinoLocalizations::datePickerDayOfMonth(int dayIndex, std::optional<int> weekDay) {
    if (weekDay.has_value()) {
        return shortWeekdays[weekDay.value() - 1] + " " + std::to_string(dayIndex);
    }
    return std::to_string(dayIndex);
}

std::string DefaultCupertinoLocalizations::datePickerMediumDate(const std::string& date) {
    // Assume date is a formatted date string
    return date; // Actual implementation may require parsing and formatting the date
}

std::string DefaultCupertinoLocalizations::datePickerHour(int hour) {
    return std::to_string(hour);
}

std::optional<std::string> DefaultCupertinoLocalizations::datePickerHourSemanticsLabel(int hour) {
    return std::to_string(hour) + " o'clock";
}

std::string DefaultCupertinoLocalizations::datePickerMinute(int minute) {
    return std::to_string(minute);
}

std::optional<std::string> DefaultCupertinoLocalizations::datePickerMinuteSemanticsLabel(int minute) {
    if (minute == 1) {
        return "1 minute";
    }
    return std::to_string(minute) + " minutes";
}

DatePickerDateOrder DefaultCupertinoLocalizations::datePickerDateOrder() {
    return DatePickerDateOrder::mdy;
}

DatePickerDateTimeOrder DefaultCupertinoLocalizations::datePickerDateTimeOrder() {
    return DatePickerDateTimeOrder::date_time_dayPeriod;
}

std::string DefaultCupertinoLocalizations::anteMeridiemAbbreviation() {
    return "AM";
}

std::string DefaultCupertinoLocalizations::postMeridiemAbbreviation() {
    return "PM";
}

std::string DefaultCupertinoLocalizations::todayLabel() {
    return "Today";
}

std::string DefaultCupertinoLocalizations::alertDialogLabel() {
    return "Alert";
}

std::string DefaultCupertinoLocalizations::tabSemanticsLabel(int tabIndex, int tabCount) {
    assert(tabIndex >= 1 && tabCount >= 1);
    return "Tab " + std::to_string(tabIndex) + " of " + std::to_string(tabCount);
}

std::string DefaultCupertinoLocalizations::timerPickerHour(int hour) {
    return std::to_string(hour);
}

std::string DefaultCupertinoLocalizations::timerPickerMinute(int minute) {
    return std::to_string(minute);
}

std::string DefaultCupertinoLocalizations::timerPickerSecond(int second) {
    return std::to_string(second);
}

std::optional<std::string> DefaultCupertinoLocalizations::timerPickerHourLabel(int hour) {
    return hour == 1 ? "hour" : "hours";
}

std::vector<std::string> DefaultCupertinoLocalizations::timerPickerHourLabels() {
    return { "hour", "hours" };
}

std::optional<std::string> DefaultCupertinoLocalizations::timerPickerMinuteLabel(int minute) {
    return "min.";
}

std::vector<std::string> DefaultCupertinoLocalizations::timerPickerMinuteLabels() {
    return { "min." };
}

std::optional<std::string> DefaultCupertinoLocalizations::timerPickerSecondLabel(int second) {
    return "sec.";
}

std::vector<std::string> DefaultCupertinoLocalizations::timerPickerSecondLabels() {
    return { "sec." };
}

std::string DefaultCupertinoLocalizations::cutButtonLabel() {
    return "Cut";
}

std::string DefaultCupertinoLocalizations::copyButtonLabel() {
    return "Copy";
}

std::string DefaultCupertinoLocalizations::pasteButtonLabel() {
    return "Paste";
}

std::string DefaultCupertinoLocalizations::clearButtonLabel() {
    return "Clear";
}

std::string DefaultCupertinoLocalizations::noSpellCheckReplacementsLabel() {
    return "No Replacements Found";
}

std::string DefaultCupertinoLocalizations::selectAllButtonLabel() {
    return "Select All";
}

std::string DefaultCupertinoLocalizations::lookUpButtonLabel() {
    return "Look Up";
}

std::string DefaultCupertinoLocalizations::searchWebButtonLabel() {
    return "Search Web";
}

std::string DefaultCupertinoLocalizations::shareButtonLabel() {
    return "Share...";
}

std::string DefaultCupertinoLocalizations::searchTextFieldPlaceholderLabel() {
    return "Search";
}

std::string DefaultCupertinoLocalizations::modalBarrierDismissLabel() {
    return "Dismiss";
}

std::string DefaultCupertinoLocalizations::menuDismissLabel() {
    return "Dismiss menu";
}

// Implementation of _CupertinoLocalizationsDelegate
_CupertinoLocalizationsDelegate::_CupertinoLocalizationsDelegate() {}

bool _CupertinoLocalizationsDelegate::isSupported(const std::string& locale) {
    return locale == "en";
}

std::unique_ptr<CupertinoLocalizations> _CupertinoLocalizationsDelegate::load(const std::string& locale) {
    return std::make_unique<DefaultCupertinoLocalizations>();
}

bool _CupertinoLocalizationsDelegate::shouldReload(const LocalizationsDelegate<CupertinoLocalizations>& old) const {
    return false;
}