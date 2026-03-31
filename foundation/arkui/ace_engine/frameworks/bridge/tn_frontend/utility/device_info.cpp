#include "device_info.h"

#include <window_manager/oh_display_manager.h>

#include "api/native_node_api.h"

namespace OHOS::Ace::Framework::TNFrontend {
DeviceInfo DeviceInfo::info_ {};

DeviceInfo::DeviceInfo() noexcept
{
    Refresh();
}

float DeviceInfo::GetPixelRatio()
{
    return info_.pixelRatio_;
}

void DeviceInfo::Refresh()
{
    OH_NativeDisplayManager_GetDefaultDisplayVirtualPixelRatio(&info_.pixelRatio_);
}
} // namespace OHOS::Ace::Framework::TNFrontend
