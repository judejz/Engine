#include "imageProvider.h"
#include <iostream>
namespace keels {
ImageConfiguration::ImageConfiguration(
    std::optional<std::string> bundle,
    std::optional<double> devicePixelRatio,
    std::optional<std::string> locale,
    std::optional<std::string> textDirection,
    std::optional<std::pair<int, int>> size,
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
        result += "textDirection: " + *textDirection + ", ";
    }
    if (size) {
        result += "size: " + std::to_string(size->first) + "x" + std::to_string(size->second) + ", ";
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
    // auto keyFuture = obtainKey(configuration);

    // // Use a promise to handle the future result
    // std::promise<void> promise;
    // auto future = promise.get_future();

    // keyFuture.then([this, configuration, stream, &promise](std::future<std::string> future) {
        // try {
        //     auto key = future.get();
        //     resolveStreamForKey(configuration, stream, key, [&promise](std::exception_ptr e) {
        //         // Handle error
        //         promise.set_exception(e);
        //     });
        //     promise.set_value();
        // } catch (...) {
        //     // Handle error
        //     promise.set_exception(std::current_exception());
        // }
    // });

    // Wait for the promise to be set
    // future.wait();

    return stream;
}

std::future<std::string> AssetBundleImageProvider::obtainKey(const ImageConfiguration& configuration) {
    return std::async(std::launch::async, [this, configuration]() {
        return getKeyName();
    });
}

void AssetBundleImageProvider::resolveStreamForKey(const ImageConfiguration& configuration, std::shared_ptr<ImageStream> stream, const std::string& key, std::function<void(std::exception_ptr)> handleError) {
    // Implement resolution logic
}

std::shared_ptr<ImageStream> AssetBundleImageProvider::loadImage(const std::string& key, std::function<std::future<void>(std::string)> decode) {
    // Implement image loading logic
    return std::make_shared<ImageStream>();
}
} // namespace keels