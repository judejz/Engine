#include "unified_key.h"

#include <algorithm>
#include <cctype>
#include <utility>
#include <vector>

namespace Keels::UDMF {
namespace {

std::string Trim(std::string s)
{
    auto notSpace = [](unsigned char ch) { return !std::isspace(ch); };
    s.erase(s.begin(), std::find_if(s.begin(), s.end(), notSpace));
    s.erase(std::find_if(s.rbegin(), s.rend(), notSpace).base(), s.end());
    return s;
}

std::vector<std::string> Split(const std::string& s, char delim)
{
    std::vector<std::string> out;
    size_t start = 0;
    while (start <= s.size()) {
        size_t pos = s.find(delim, start);
        if (pos == std::string::npos) {
            out.emplace_back(s.substr(start));
            break;
        }
        out.emplace_back(s.substr(start, pos - start));
        start = pos + 1;
    }
    return out;
}

bool ParseUnifiedKey(const std::string& raw, std::string& intention, std::string& bundleName, std::string& groupId)
{
    const std::string key = Trim(raw);
    if (key.empty()) {
        return false;
    }

    for (char delim : { '#', '/', '|', ':' }) {
        if (key.find(delim) == std::string::npos) {
            continue;
        }
        auto parts = Split(key, delim);
        if (parts.size() != 3) {
            continue;
        }
        intention = Trim(std::move(parts[0]));
        bundleName = Trim(std::move(parts[1]));
        groupId = Trim(std::move(parts[2]));
        return !intention.empty();
    }

    return false;
}

} // namespace

UnifiedKey::UnifiedKey(std::string key) : key(std::move(key))
{
    PreliminaryWork();
}

UnifiedKey::UnifiedKey(std::string intention, std::string bundle, std::string groupId)
    : intention(std::move(intention)), bundleName(std::move(bundle)), groupId(std::move(groupId))
{
    key = GetUnifiedKey();
}

std::string UnifiedKey::GetUnifiedKey()
{
    if (!intention.empty()) {
        return intention + "#" + bundleName + "#" + groupId;
    }
    return key;
}

bool UnifiedKey::IsValid()
{
    PreliminaryWork();
    return !intention.empty();
}

void UnifiedKey::PreliminaryWork()
{
    if (!ParseUnifiedKey(key, intention, bundleName, groupId)) {
        intention = "";
        bundleName = "";
        groupId = "";
    }
}

bool UnifiedKey::CheckCharacter(std::string data, std::bitset<MAX_BIT_SIZE> rule)
{
    if (rule.none()) {
        return true;
    }
    for (unsigned char ch : data) {
        if (ch >= MAX_BIT_SIZE || !rule.test(ch)) {
            return false;
        }
    }
    return true;
}

} // namespace Keels::UDMF

