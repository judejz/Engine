#ifndef IMAGE_RESOLUTION_H
#define IMAGE_RESOLUTION_H

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <future>
#include <cassert>
#include <algorithm>
#include <memory>

#include "flutter/lib/painting/imageProvider.h"

namespace keels {

class AssetMetadata {
public:
    AssetMetadata(const std::string& key, double targetDevicePixelRatio, bool main)
        : key(key), targetDevicePixelRatio(targetDevicePixelRatio), main(main) {}

    std::string key;
    double targetDevicePixelRatio;
    bool main;
};

class AssetManifest {
public:
    static std::future<AssetManifest> loadFromAssetBundle(std::shared_ptr<AssetBundle> bundle);

    std::vector<AssetMetadata> getAssetVariants(const std::string& key) const;
};

class AssetImage : public AssetBundleImageProvider {
public:
    AssetImage(const std::string& assetName, std::shared_ptr<AssetBundle> bundle = nullptr, const std::string& package = "");

    std::string getKeyName() const;

    // [TODO] see the definition of ImageProvider class for details
    // std::future<AssetBundleImageKey> obtainKey(const ImageConfiguration& configuration) override;
    std::future<AssetBundleImageKey> obtainKey(const ImageConfiguration& configuration);

private:
    AssetMetadata _chooseVariant(const std::string& mainAssetKey, const ImageConfiguration& config, const std::vector<AssetMetadata>& candidateVariants) const;

    AssetMetadata _findBestVariant(const std::map<double, AssetMetadata>& candidatesByDpr, double value) const;

    std::string assetName;
    std::shared_ptr<AssetBundle> bundle;
    std::string package;

    static const double _kLowDprLimit;
    static const double _naturalResolution;
};
} // namespace keels
#endif // IMAGE_RESOLUTION_H
