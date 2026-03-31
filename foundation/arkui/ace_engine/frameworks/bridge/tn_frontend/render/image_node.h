#ifndef TNFRONTEND_RENDER_IMAGENODE_H
#define TNFRONTEND_RENDER_IMAGENODE_H

#include <cstdint>
#include <functional>
#include <memory>

#include "render_node.h"
#include "image_wrapper/image_wrapper.h"
#include "image_wrapper/image_wrapper_factory.h"

namespace OHOS::Ace::Framework::TNFrontend {
enum class ImageMode : uint8_t {
    SCALE_TO_FILL = 0,
    ASPECT_FIT,
    ASPECT_FILL,
    WIDTH_FIX,
    HEIGHT_FIX,
};

enum class ImageForceRefreshStatus {
    NONE = 0,
    FORCE_REFRESH = 1,
    RESET_TO_NONE = 2,
};

struct CapDimension {
    float absoluteValue = NAN;
    float percentValue = NAN;
    CapDimension() = default;

    CapDimension(float val) : absoluteValue(val), percentValue(NAN) {}
    CapDimension(const std::string& str)
    {
        if (!str.empty() && str.back() == '%') {
            absoluteValue = NAN;
            percentValue = std::stof(str.substr(0, str.length() - 1));
        } else {
            absoluteValue = NAN;
            percentValue = NAN;
        }
    }

    bool operator==(const CapDimension& other) const
    {
        bool absEqual =
            (std::isnan(absoluteValue) && std::isnan(other.absoluteValue)) || (absoluteValue == other.absoluteValue);
        bool pctEqual =
            (std::isnan(percentValue) && std::isnan(other.percentValue)) || (percentValue == other.percentValue);
        return absEqual && pctEqual;
    }

    bool operator!=(const CapDimension& other) const
    {
        return !(*this == other);
    }

    std::optional<std::variant<float, std::string>> GetValue() const
    {
        if (!std::isnan(percentValue)) {
            return std::to_string(percentValue) + "%";
        } else if (!std::isnan(absoluteValue)) {
            return absoluteValue;
        } else {
            return std::nullopt;
        }
    }
};

struct ImageAttributes : public CommonAttributes {
    ImageMode mode = ImageMode::SCALE_TO_FILL;
    Color tintColor = 0;
    int placeholderDelayTime = 0;
    CapDimension capWidth;
    CapDimension capHeight;
    std::string src = "";
    std::string defaultSource = "";
    std::string areaID = "";
};

class ImageNode : public RenderNode {
public:
    ImageNode(NodeID id);
    ~ImageNode() = default;

    NodeKind GetKind() const override;
    void SetImageAttributes(const ImageAttributes& attrs, bool isFirstSet, bool isRichText = false);
    const std::string& GetSrc() const;
    ImageMode GetMode() const;
    const std::string& GetParsedSrc() const;
    std::shared_ptr<ImageWrapper>& GetJdImage();
    void UpdateLayout(const Layout& layout) override;
    void SetRequestLayoutCallback(const std::shared_ptr<std::function<void()>>& cb);

private:
    void SetForceRefreshStatus();

    ImageForceRefreshStatus forceRefreshStatus_ = ImageForceRefreshStatus::NONE;
    ImageAttributes attrs_ {};
    std::string parsedSrc_ = "";
    std::shared_ptr<std::function<void()>> requestLayoutCb_ = nullptr;
    std::shared_ptr<ImageWrapper> jdImage_;
};
} // namespace OHOS::Ace::Framework::TNFrontend

#endif // TNFRONTEND_RENDER_IMAGENODE_H