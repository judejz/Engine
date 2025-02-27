#ifndef IMAGE_PROVIDER_H
#define IMAGE_PROVIDER_H

#include <string>
#include <optional>
#include <memory>
#include <future>
#include <functional>
#include <iostream>
#include <stdexcept>
#include "flutter/lib/services/asset_bundle.h"

namespace keels {
class ImageConfiguration {
public:
    ImageConfiguration(
        std::optional<std::string> bundle = std::nullopt,
        std::optional<double> devicePixelRatio = std::nullopt,
        std::optional<std::string> locale = std::nullopt,
        std::optional<std::string> textDirection = std::nullopt,
        std::optional<std::pair<int, int>> size = std::nullopt,
        std::optional<std::string> platform = std::nullopt
    );

    std::optional<std::string> bundle;
    std::optional<double> devicePixelRatio;
    std::optional<std::string> locale;
    std::optional<std::string> textDirection;
    std::optional<std::pair<int, int>> size;
    std::optional<std::string> platform;

    static const ImageConfiguration empty;

    bool operator==(const ImageConfiguration& other) const;
    bool operator!=(const ImageConfiguration& other) const;

    std::string toString() const;
};

class ImageStream {
public:
    virtual ~ImageStream() = default;
    // Add methods for ImageStream as needed
};

// template <typename T>
class ImageProvider {
public:
    virtual ~ImageProvider() = default;

    virtual std::shared_ptr<ImageStream> resolve(const ImageConfiguration& configuration) = 0;

    // virtual std::future<std::string> obtainKey(const ImageConfiguration& configuration) = 0;

    virtual std::shared_ptr<ImageStream> createStream(const ImageConfiguration& configuration) {
        return std::make_shared<ImageStream>();
    }

    virtual void resolveStreamForKey(const ImageConfiguration& configuration, std::shared_ptr<ImageStream> stream, const std::string& key, std::function<void(std::exception_ptr)> handleError) = 0;

    virtual std::shared_ptr<ImageStream> loadImage(const std::string& key, std::function<std::future<void>(std::string)> decode) = 0;
};

class AssetBundleImageKey {
public:
    AssetBundleImageKey(std::shared_ptr<AssetBundle> bundle, const std::string& name, double scale)
        : bundle(bundle), name(name), scale(scale) {}

    std::shared_ptr<AssetBundle> bundle;
    std::string name;
    double scale;
};
    

// class AssetBundleImageProvider : public ImageProvider<AssetBundleImageKey> {
class AssetBundleImageProvider : public ImageProvider {
public:
    AssetBundleImageProvider(const std::string& assetName, double scale = 1.0, std::optional<std::string> bundle = std::nullopt, std::optional<std::string> package = std::nullopt);

    std::string assetName;
    double scale;
    std::optional<std::string> bundle;
    std::optional<std::string> package;

    std::string getKeyName() const;

    std::shared_ptr<ImageStream> resolve(const ImageConfiguration& configuration) override;

    // std::future<std::string> obtainKey(const ImageConfiguration& configuration) override;

    void resolveStreamForKey(const ImageConfiguration& configuration, std::shared_ptr<ImageStream> stream, const std::string& key, std::function<void(std::exception_ptr)> handleError) override;

    std::shared_ptr<ImageStream> loadImage(const std::string& key, std::function<std::future<void>(std::string)> decode) override;
};
} // namespace keels
#endif // IMAGE_PROVIDER_H