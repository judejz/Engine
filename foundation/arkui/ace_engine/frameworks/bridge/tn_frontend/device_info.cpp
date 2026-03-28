#include "device_info.h"

#include <window_manager/oh_display_manager.h>

#include "native_node_api.h"

namespace OHOS::Ace::Framework::TNFrontend {
DeviceInfo DeviceInfo::info_ {};

DeviceInfo::DeviceInfo() noexcept
{
    OH_NativeDisplayManager_GetDefaultDisplayVirtualPixelRatio(&info_.pixelRatio_);
}

float DeviceInfo::GetPixelRatio()
{
    return info_.pixelRatio_;
}
} // namespace OHOS::Ace::Framework::TNFrontend
