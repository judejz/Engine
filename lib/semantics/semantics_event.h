#ifndef SEMANTICSEVENT_H
#define SEMANTICSEVENT_H

#include <string>
#include <memory>

namespace keels {

class SemanticsEvent {
public:
    explicit SemanticsEvent(const std::string& type);

    const std::string& getType() const;

    virtual ~SemanticsEvent() = default;

private:
    std::string type_;
};

class LongPressSemanticsEvent : public SemanticsEvent {
public:
    LongPressSemanticsEvent();
};

class TapSemanticEvent : public SemanticsEvent {
public:
    TapSemanticEvent();
};

class FocusSemanticEvent : public SemanticsEvent {
public:
    FocusSemanticEvent();
};
}

#endif // SEMANTICSEVENT_H
