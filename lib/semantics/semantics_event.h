#ifndef SEMANTICSEVENT_H
#define SEMANTICSEVENT_H

#include <string>
#include <memory>
#include <any>
#include <optional>
#include <map>
#include <vector>

namespace keels {
enum class Assertiveness {
    // The assistive technology will speak changes whenever the user is idle.
    polite,

    // The assistive technology will interrupt any announcement that it is currently making to notify the user
    // about the change.
    assertive, 
};

// TODO Temporarily defined here
enum class TextDirection {
    LTR,
    RTL, 
};

class SemanticsEvent {
public:
    explicit SemanticsEvent(const std::string& type);

    const std::string& getType() const;

    std::map<std::string, std::any> toMap(std::optional<int> nodeId) const;

    virtual std::map<std::string, std::any> getDataMap() const = 0;

    std::string toString() const;

    virtual ~SemanticsEvent() = default;

private:
    static std::string join(const std::vector<std::string>& elements, const std::string& delimiter);
    std::string type_;
};

class AnnounceSemanticsEvent : public SemanticsEvent {
public:
    AnnounceSemanticsEvent(
        std::string message, TextDirection textDirection, Assertiveness assertiveness = Assertiveness::polite);

    std::map<std::string, std::any> getDataMap() const override;

private:
    std::string message_;
    TextDirection textDirection_;
    Assertiveness assertiveness_;
};

class TooltipSemanticsEvent : public SemanticsEvent {
public:
    explicit TooltipSemanticsEvent(std::string message);

    std::map<std::string, std::any> getDataMap() const override;

private:
    std::string message_;
};

class LongPressSemanticsEvent : public SemanticsEvent {
public:
    LongPressSemanticsEvent();

    std::map<std::string, std::any> getDataMap() const override;
};

class TapSemanticEvent : public SemanticsEvent {
public:
    TapSemanticEvent();

    std::map<std::string, std::any> getDataMap() const override;
};

class FocusSemanticEvent : public SemanticsEvent {
public:
    FocusSemanticEvent();

    std::map<std::string, std::any> getDataMap() const override;
};
}

#endif // SEMANTICSEVENT_H
