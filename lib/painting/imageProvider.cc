#include "flutter/lib/painting/imageProvider.h"
#include "flutter/lib/painting/image_stream.h"
#include "flutter/lib/ui/painting.h"
#include <iostream>
namespace keels {
ImageConfiguration::ImageConfiguration(
    std::optional<std::string> bundle,
    std::optional<double> devicePixelRatio,
    std::optional<std::string> locale,
    std::optional<TextDirection> textDirection,
    std::optional<Size> size,
    std::optional<std::string> platform
) : bundle(bundle), devicePixelRatio(devicePixelRatio), locale(locale), textDirection(textDirection), size(size), platform(platform) {}

const ImageConfiguration ImageConfiguration::empty = ImageConfiguration();

bool ImageConfiguration::operator==(const ImageConfiguration& other) const {
    return bundle == other.bundle &&
           devicePixelRatio == other.devicePixelRatio &&
           locale == other.locale &&
           textDirection == other.textDirection &&
           size == other.size &&
           platform == other.platform;
}

bool ImageConfiguration::operator!=(const ImageConfiguration& other) const {
    return !(*this == other);
}

std::string textDirectionToString(const TextDirection& direction) {
    switch (direction) {
        case TextDirection::UNSET: return "UNSET";
        case TextDirection::RTL: return "RTL";
        case TextDirection::LTR: return "LTR";
        default: return "UNKNOWN";
    }
}

std::string ImageConfiguration::toString() const {
    std::string result = "ImageConfiguration(";
    if (bundle) {
        result += "bundle: " + *bundle + ", ";
    }
    if (devicePixelRatio) {
        result += "devicePixelRatio: " + std::to_string(*devicePixelRatio) + ", ";
    }
    if (locale) {
        result += "locale: " + *locale + ", ";
    }
    if (textDirection) {
        result += "textDirection: " + textDirectionToString(textDirection.value_or(TextDirection::UNSET)) + ", ";
    }
    if (size.has_value()) {
        result += "size: " + size.value().toString() + ", ";
    }
    if (platform) {
        result += "platform: " + *platform + ", ";
    }
    if (!result.empty()) {
        result.pop_back(); // Remove trailing comma
    }
    result += ")";
    return result;
}

std::shared_ptr<ImageStream> ImageProvider::createStream(const ImageConfiguration& configuration) {
    return std::make_shared<ImageStream>();
}

AssetBundleImageProvider::AssetBundleImageProvider(const std::string& assetName, double scale, std::optional<std::string> bundle, std::optional<std::string> package)
    : assetName(assetName), scale(scale), bundle(bundle), package(package) {}

std::string AssetBundleImageProvider::getKeyName() const {
    if (package) {
        return "packages/" + *package + "/" + assetName;
    }
    return assetName;
}

std::shared_ptr<ImageStream> AssetBundleImageProvider::resolve(const ImageConfiguration& configuration) {
    auto stream = createStream(configuration);
    // TODO

    return stream;
}

std::future<std::string> AssetBundleImageProvider::obtainKey(const ImageConfiguration& configuration) {
    return std::async(std::launch::async, [this, configuration]() {
        return getKeyName();
    });
}

void AssetBundleImageProvider::resolveStreamForKey(const ImageConfiguration& configuration, std::shared_ptr<ImageStream> stream, const std::string& key, std::function<void(std::exception_ptr)> handleError) {
    // TODO Implement resolution logic
}

std::shared_ptr<ImageStream> AssetBundleImageProvider::loadImage(const std::string& key, std::function<std::future<void>(std::string)> decode) {
    // TODO Implement image loading logic
    return std::make_shared<ImageStream>();
}
} // namespace keels