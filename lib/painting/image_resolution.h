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
namespace keels {
class AssetBundle {
public:
    virtual ~AssetBundle() = default;
    virtual std::future<std::vector<uint8_t>> load(const std::string& key) = 0;
};

class AssetBundleImageKey {
public:
    AssetBundleImageKey(std::shared_ptr<AssetBundle> bundle, const std::string& name, double scale)
        : bundle(bundle), name(name), scale(scale) {}

    std::shared_ptr<AssetBundle> bundle;
    std::string name;
    double scale;
};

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

class ImageConfiguration {
public:
    ImageConfiguration(double devicePixelRatio, std::shared_ptr<AssetBundle> bundle)
        : devicePixelRatio(devicePixelRatio), bundle(bundle) {}

    double devicePixelRatio;
    std::shared_ptr<AssetBundle> bundle;
};

class AssetBundleImageProvider {
public:
    virtual ~AssetBundleImageProvider() = default;
    virtual std::future<AssetBundleImageKey> obtainKey(const ImageConfiguration& configuration) = 0;
};

class AssetImage : public AssetBundleImageProvider {
public:
    AssetImage(const std::string& assetName, std::shared_ptr<AssetBundle> bundle = nullptr, const std::string& package = "");

    std::string getKeyName() const;

    std::future<AssetBundleImageKey> obtainKey(const ImageConfiguration& configuration) override;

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