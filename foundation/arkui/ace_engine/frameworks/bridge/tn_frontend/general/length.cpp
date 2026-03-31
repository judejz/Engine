// #include "length.h"

// #include "device_info.h"

// namespace OHOS::Ace::Framework::TNFrontend {
// Unit Length::GetUnit() const
// {
//     return unit_;
// }

// float Length::GetValue() const
// {
//     return value_;
// }

// Length Length::ToPx() const
// {
//     switch (unit_) {
//         case Unit::PX:
//             return *this;
//         case Unit::VP:
//             return Length{Unit::PX, value_ * DeviceInfo::GetPixelRatio()};
//         default:
//             // [TODO] log error, unsupported
//             return *this;
//     }
// }
// } // namespace OHOS::Ace::Framework::TNFrontend
