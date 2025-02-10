#include "semantics_event.h"
#include <iostream>

namespace keels {
SemanticsEvent::SemanticsEvent(const std::string& type) : type_(type) {}

const std::string& SemanticsEvent::getType() const {
    return type_;
}

std::map<std::string, std::any> SemanticsEvent::toMap(std::optional<int> nodeId) const {
    std::map<std::string, std::any> event = {{"type", type_}, {"data", getDataMap()}};
    if (nodeId) {
        event["nodeId"] = nodeId;
    }
    return event;
}

std::string SemanticsEvent::toString() const {
    std::vector<std::string> pairs;
    std::map<std::string, std::any> dataMap = getDataMap();
    for (const std::string& pair : dataMap) {
        pairs.push_back(pair.first + ": " + std::any_cast<std::string>(dataMap[pair.second]));
    }
    std::sort(pairs.begin(), pairs.end());
    return "SemanticsEvent(" + type_ + ", " + join(pairs, ", ") + ")";
}

std::string SemanticsEvent::join(const std::vector<std::string>& elements, const std::string& delimiter) {
    std::string res;
    for(size_t i = 0; i < elements.size(); ++i) {
        res += elements[i];
        if(i < elements.size() - 1) {
            res += delimiter;
        }
    }
    return res;
}

AnnounceSemanticsEvent::AnnounceSemanticsEvent(
    std::string message,
    TextDirection textDirection,
    Assertiveness assertiveness = Assertiveness::polite
) : SemanticsEvent("announce"), message_(message), textDirection_(textDirection), assertiveness_(assertiveness) {}

std::map<std::string, std::any> AnnounceSemanticsEvent::getDataMap() const override {
    std::map<std::string, std::any> data;
    data["message"] = message_;
    data["textDirection"] = static_cast<int>(textDirection_);
    if (assertiveness_ != Assertiveness::polite) {
        data["assertiveness"] = static_cast<int>(assertiveness_);
    }
    return data;
}

TooltipSemanticsEvent::TooltipSemanticsEvent(std::string message) : SemanticsEvent("tooltip"), message_(message) {}

std::map<std::string, std::any> TooltipSemanticsEvent::getDataMap() const override {
    return {{"message", message_}};
}

LongPressSemanticsEvent::LongPressSemanticsEvent() : SemanticsEvent("longPress") {}

std::map<std::string, std::any> LongPressSemanticsEvent::getDataMap() const override {
    return {};
}

TapSemanticEvent::TapSemanticEvent() : SemanticsEvent("tap") {}

std::map<std::string, std::any> TapSemanticEvent::getDataMap() const override {
    return {};
}

FocusSemanticEvent::FocusSemanticEvent() : SemanticsEvent("focus") {}

std::map<std::string, std::any> FocusSemanticEvent::getDataMap() const override {
    return {};
}
}