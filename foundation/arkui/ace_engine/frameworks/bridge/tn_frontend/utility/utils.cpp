#include "utils.h"

#include <regex>

#include "device_info.h"
#include "font_collector.h"
#include "render/text_base_node.h"

namespace OHOS::Ace::Framework::TNFrontend {
Keels_ArkUI_NumberValue Utils::arkUINumberValueArray[NUMBER_VALUE_ARRAY_MAX_LENGTH] {};

float Utils::VPToPX(float vpVal)
{
    return vpVal * DeviceInfo::GetPixelRatio();
}

float Utils::PXToVP(float pxVal)
{
    return pxVal / DeviceInfo::GetPixelRatio();
}

bool Utils::IsGesture(EventKind kind)
{
    return kind > EventKind::GESTURE_START && kind < EventKind::GESTURE_END;
}

Keels_ArkUI_NodeType Utils::ConvertToArkUINodeType(const AccessibilityRole role)
{
    static const std::vector<Keels_ArkUI_NodeType> accessibilityRoleToNodeKindVector = { KEELS_ARKUI_NODE_UNDEFINED,
        KEELS_ARKUI_NODE_BUTTON, KEELS_ARKUI_NODE_IMAGE, KEELS_ARKUI_NODE_SCROLL };
    auto index = static_cast<size_t>(role);
    if (index >= accessibilityRoleToNodeKindVector.size()) {
        return KEELS_ARKUI_NODE_UNDEFINED;
    }
    return accessibilityRoleToNodeKindVector[index];
}

size_t Utils::Utf8CharToByte(const std::string& str, size_t charCount)
{
    size_t byteCount = 0;
    while (charCount > 0 && byteCount < str.size()) {
        charCount -= 1;
        if ((str[byteCount] & 0x80) == 0) {
            byteCount += 1;
        } else if ((str[byteCount] & 0xE0) == 0xC0) {
            byteCount += 2;
        } else if ((str[byteCount] & 0xF0) == 0xE0) {
            byteCount += 3;
        } else if ((str[byteCount] & 0xF8) == 0xF0) {
            byteCount += 4;
        }
    }
    return byteCount;
}

bool Utils::StartsWith(const std::string& str, std::string_view prefix)
{
    return str.size() >= prefix.size() &&
           str.compare(0, prefix.size(), prefix.data(), prefix.size()) == 0;
}

bool Utils::EndsWith(const std::string& str, std::string_view suffix)
{
    if (str.size() < suffix.size()) {
        return false;
    }
    return str.compare(str.size() - suffix.size(), suffix.size(), suffix.data(), suffix.size()) == 0;
}

} // namespace OHOS::Ace::Framework::TNFrontend