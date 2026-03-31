#ifndef TNFRONTEND_UTILS_H
#define TNFRONTEND_UTILS_H

#include <cstdint>
#include <hilog/log.h>
#include <type_traits>
#include <string>
#include <string_view>

#include "api/native_node_api.h"
#include "event/event_types.h"
#include "general/constants.h"
#include "general/types.h"

namespace OHOS::Ace::Framework::TNFrontend {

class Utils {
public:
    static float VPToPX(float vpVal);
    static float PXToVP(float pxVal);
    static bool IsGesture(EventKind kind);
    static bool StartsWith(const std::string& str, std::string_view prefix);
    static bool EndsWith(const std::string& str, std::string_view suffix);

    template<typename... Args>
    static Keels_ArkUI_AttributeItem GetAttributeItemByNumberValue(Args... args)
    {
        constexpr size_t size = sizeof...(args);
        ProcessArgs<0>(args...);
        Keels_ArkUI_AttributeItem item = {
            .value = arkUINumberValueArray,
            .size = size,
        };
        return item;
    }

    static Keels_ArkUI_NodeType ConvertToArkUINodeType(const AccessibilityRole role);

    static size_t Utf8CharToByte(const std::string& str, size_t charCount);

private:
    static const constexpr size_t NUMBER_VALUE_ARRAY_MAX_LENGTH = 128L;
    static Keels_ArkUI_NumberValue arkUINumberValueArray[NUMBER_VALUE_ARRAY_MAX_LENGTH]; // make it full lifetime

    template<int N>
    static void ProcessArgs()
    {}

    template<int N, typename T, typename... Args>
    static void ProcessArgs(T first, Args... rest)
    {
        if constexpr (std::is_enum_v<T>) {
            ProcessArgs<N>(static_cast<std::underlying_type_t<T>>(first), rest...);
        } else {
            if constexpr (std::is_floating_point_v<T>) {
                arkUINumberValueArray[N].f32 = (std::isnan(first) ? 0.0 : first);
            } else if constexpr (std::is_integral_v<T>) {
                if constexpr (std::is_signed_v<T> || std::is_same_v<T, bool>) {
                    arkUINumberValueArray[N].i32 = first;
                } else {
                    arkUINumberValueArray[N].u32 = first;
                }
            } else {
                OH_LOG_Print(LOG_APP, LOG_DEBUG, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG,
                    "[GetAttributeItemByNumberValue] unsupported type");
            }
            ProcessArgs<N + 1>(rest...);
        }
    }
};
} // namespace OHOS::Ace::Framework::TNFrontend

#endif // TNFRONTEND_UTILS_H