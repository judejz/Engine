#ifndef LOCALIZATIONS_H
#define LOCALIZATIONS_H

#include <string>
#include <vector>
#include <memory>
#include <optional>
#include <functional>

// Define enumeration types
enum class DatePickerDateOrder {
    dmy,
    mdy,
    ymd,
    ydm
};

enum class DatePickerDateTimeOrder {
    date_time_dayPeriod,
    date_dayPeriod_time,
    time_dayPeriod_date,
    dayPeriod_time_date
};

// CupertinoLocalizations base class
class CupertinoLocalizations {
public:
    virtual ~CupertinoLocalizations() = default;

    virtual std::string datePickerYear(int yearIndex) = 0;
    virtual std::string datePickerMonth(int monthIndex) = 0;
    virtual std::string datePickerStandaloneMonth(int monthIndex) = 0;
    virtual std::string datePickerDayOfMonth(int dayIndex, std::optional<int> weekDay = std::nullopt) = 0;
    virtual std::string datePickerMediumDate(const std::string& date) = 0;
    virtual std::string datePickerHour(int hour) = 0;
    virtual std::optional<std::string> datePickerHourSemanticsLabel(int hour) = 0;
    virtual std::string datePickerMinute(int minute) = 0;
    virtual std::optional<std::string> datePickerMinuteSemanticsLabel(int minute) = 0;
    virtual DatePickerDateOrder datePickerDateOrder() = 0;
    virtual DatePickerDateTimeOrder datePickerDateTimeOrder() = 0;
    virtual std::string anteMeridiemAbbreviation() = 0;
    virtual std::string postMeridiemAbbreviation() = 0;
    virtual std::string todayLabel() = 0;
    virtual std::string alertDialogLabel() = 0;
    virtual std::string tabSemanticsLabel(int tabIndex, int tabCount) = 0;
    virtual std::string timerPickerHour(int hour) = 0;
    virtual std::string timerPickerMinute(int minute) = 0;
    virtual std::string timerPickerSecond(int second) = 0;
    virtual std::optional<std::string> timerPickerHourLabel(int hour) = 0;
    virtual std::vector<std::string> timerPickerHourLabels() = 0;
    virtual std::optional<std::string> timerPickerMinuteLabel(int minute) = 0;
    virtual std::vector<std::string> timerPickerMinuteLabels() = 0;
    virtual std::optional<std::string> timerPickerSecondLabel(int second) = 0;
    virtual std::vector<std::string> timerPickerSecondLabels() = 0;
    virtual std::string cutButtonLabel() = 0;
    virtual std::string copyButtonLabel() = 0;
    virtual std::string pasteButtonLabel() = 0;
    virtual std::string clearButtonLabel() = 0;
    virtual std::string noSpellCheckReplacementsLabel() = 0;
    virtual std::string selectAllButtonLabel() = 0;
    virtual std::string lookUpButtonLabel() = 0;
    virtual std::string searchWebButtonLabel() = 0;
    virtual std::string shareButtonLabel() = 0;
    virtual std::string searchTextFieldPlaceholderLabel() = 0;
    virtual std::string modalBarrierDismissLabel() = 0;
    virtual std::string menuDismissLabel() = 0;
};

// LocalizationsDelegate template class
template <typename T>
class LocalizationsDelegate {
public:
    virtual ~LocalizationsDelegate() = default;

    virtual bool isSupported(const std::string& locale) = 0;
    virtual std::unique_ptr<T> load(const std::string& locale) = 0;
    virtual bool shouldReload(const LocalizationsDelegate& old) const = 0;
};

// DefaultCupertinoLocalizations class
class DefaultCupertinoLocalizations : public CupertinoLocalizations {
public:
    DefaultCupertinoLocalizations();

    std::string datePickerYear(int yearIndex) override;
    std::string datePickerMonth(int monthIndex) override;
    std::string datePickerStandaloneMonth(int monthIndex) override;
    std::string datePickerDayOfMonth(int dayIndex, std::optional<int> weekDay = std::nullopt) override;
    std::string datePickerMediumDate(const std::string& date) override;
    std::string datePickerHour(int hour) override;
    std::optional<std::string> datePickerHourSemanticsLabel(int hour) override;
    std::string datePickerMinute(int minute) override;
    std::optional<std::string> datePickerMinuteSemanticsLabel(int minute) override;
    DatePickerDateOrder datePickerDateOrder() override;
    DatePickerDateTimeOrder datePickerDateTimeOrder() override;
    std::string anteMeridiemAbbreviation() override;
    std::string postMeridiemAbbreviation() override;
    std::string todayLabel() override;
    std::string alertDialogLabel() override;
    std::string tabSemanticsLabel(int tabIndex, int tabCount) override;
    std::string timerPickerHour(int hour) override;
    std::string timerPickerMinute(int minute) override;
    std::string timerPickerSecond(int second) override;
    std::optional<std::string> timerPickerHourLabel(int hour) override;
    std::vector<std::string> timerPickerHourLabels() override;
    std::optional<std::string> timerPickerMinuteLabel(int minute) override;
    std::vector<std::string> timerPickerMinuteLabels() override;
    std::optional<std::string> timerPickerSecondLabel(int second) override;
    std::vector<std::string> timerPickerSecondLabels() override;
    std::string cutButtonLabel() override;
    std::string copyButtonLabel() override;
    std::string pasteButtonLabel() override;
    std::string clearButtonLabel() override;
    std::string noSpellCheckReplacementsLabel() override;
    std::string selectAllButtonLabel() override;
    std::string lookUpButtonLabel() override;
    std::string searchWebButtonLabel() override;
    std::string shareButtonLabel() override;
    std::string searchTextFieldPlaceholderLabel() override;
    std::string modalBarrierDismissLabel() override;
    std::string menuDismissLabel() override;

private:
    static const std::vector<std::string> shortWeekdays;
    static const std::vector<std::string> shortMonths;
    static const std::vector<std::string> months;
};

// _CupertinoLocalizationsDelegate class
class _CupertinoLocalizationsDelegate : public LocalizationsDelegate<CupertinoLocalizations> {
public:
    _CupertinoLocalizationsDelegate();

    bool isSupported(const std::string& locale) override;
    std::unique_ptr<CupertinoLocalizations> load(const std::string& locale) override;
    bool shouldReload(const LocalizationsDelegate<CupertinoLocalizations>& old) const override;

private:
    // Can add private member variables and methods
};

#endif // LOCALIZATIONS_H