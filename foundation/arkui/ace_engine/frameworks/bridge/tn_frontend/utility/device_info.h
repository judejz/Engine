#ifndef TNFRONTEND_DEVICEINFO_H
#define TNFRONTEND_DEVICEINFO_H

namespace OHOS::Ace::Framework::TNFrontend {
class DeviceInfo final {
public:
    DeviceInfo(const DeviceInfo&) = delete;
    DeviceInfo(DeviceInfo&&) = delete;
    DeviceInfo& operator=(const DeviceInfo&) = delete;
    DeviceInfo& operator=(DeviceInfo&&) = delete;

    static float GetPixelRatio();
    static void Refresh();

private:
    DeviceInfo() noexcept;
    ~DeviceInfo() = default;

    static DeviceInfo info_;
    float pixelRatio_ = 0.0f;
};
} // namespace OHOS::Ace::Framework::TNFrontend

#endif // TNFRONTEND_DEVICEINFO_H