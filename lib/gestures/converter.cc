#include "converter.h"

namespace keels {
int64_t synthesiseDownButtons(int64_t buttons, PointerDeviceKind kind) {
    switch (kind) {
        case PointerDeviceKind::MOUSE:
        case PointerDeviceKind::TRACKPAD:
            return buttons;
        case PointerDeviceKind::TOUCH:
        case PointerDeviceKind::STYLUS:
        case PointerDeviceKind::INVERTEDSTYLUS:
        case PointerDeviceKind::UNKNOWN:
            return buttons == 0 ? kPrimaryButton : buttons;
        // FIXME: 缺少default分支可能导致未定义行为，但原始Dart代码已穷举所有枚举
    }
}

std::vector<std::unique_ptr<PointerEvent>> PointerEventConverter::expand(
    const std::vector<std::shared_ptr<PointerData>>& data,
    const DevicePixelRatioGetter& devicePixelRatioForView) 
{
    std::vector<std::unique_ptr<PointerEvent>> result;
    // 预分配内存以提高性能
    result.reserve(data.size()); 
    
    // for (const auto& datum : data) {
    //     // 原始过滤条件保留
    //     if (datum->signalKind == PointerSignalKind::unknown) {
    //         continue;
    //     }
    //     // 原始逻辑转换
    //     const auto devicePixelRatio = devicePixelRatioForView(datum->viewId);
    //     if (!devicePixelRatio.has_value()  || *devicePixelRatio <= 0) {
    //         continue;
    //     }
    //     // 类型安全转换（Dart的int是64位）
    //     const double ratio = *devicePixelRatio;
    //     const auto position = Offset(datum->physicalX / ratio, datum->physicalY / ratio);
    //     // 其他转换逻辑...
    //     // 事件类型分发逻辑
    //     switch (datum->signalKind.value_or(PointerSignalKind::none))  {
    //         case PointerSignalKind::none:
    //             // 处理不同PointerChange类型...
    //             break;
    //         case PointerSignalKind::scroll:
    //             // FIXME: 浮点数检查可能影响性能，考虑使用快速数学优化
    //             if (!std::isfinite(datum->scrollDeltaX) || 
    //                 !std::isfinite(datum->scrollDeltaY)) {
    //                 continue;
    //             }
    //             // 创建滚动事件...
    //             break;
    //         // 其他case处理...
    //         default:
    //             throw std::runtime_error("Unreachable code");
    //     }
    // }
    
    return result;
}

double PointerEventConverter::toLogicalPixels(double physicalPixels, double devicePixelRatio) {
    return physicalPixels / devicePixelRatio;
}
} // namespace keels