#include "flutter/lib/painting/image_resolution.h"
namespace keels {
const double AssetImage::_kLowDprLimit = 2.0;
const double AssetImage::_naturalResolution = 1.0;

std::future<AssetManifest> AssetManifest::loadFromAssetBundle(std::shared_ptr<AssetBundle> bundle) {
    // Simulate loading the manifest asynchronously
    return std::async(std::launch::async, []() {
        return AssetManifest();
    });
}

std::vector<AssetMetadata> AssetManifest::getAssetVariants(const std::string& key) const {
    // Simulate getting asset variants
    return {};
}

AssetImage::AssetImage(const std::string& assetName, std::shared_ptr<AssetBundle> bundle, const std::string& package)
    : assetName(assetName), bundle(bundle), package(package) {}

std::string AssetImage::getKeyName() const {
    return package.empty() ? assetName : "packages/" + package + "/" + assetName;
}

std::future<AssetBundleImageKey> AssetImage::obtainKey(const ImageConfiguration& configuration) {
    std::shared_ptr<AssetBundle> chosenBundle = bundle ? bundle : configuration.bundle();
    std::promise<AssetBundleImageKey> promise;
    std::future<AssetBundleImageKey> result = promise.get_future();

    // AssetManifest::loadFromAssetBundle(chosenBundle).then([this, chosenBundle, configuration, &promise](AssetManifest manifest) {
    //     std::vector<AssetMetadata> candidateVariants = manifest.getAssetVariants(getKeyName());
    //     AssetMetadata chosenVariant = _chooseVariant(getKeyName(), configuration, candidateVariants);
    //     AssetBundleImageKey key(chosenBundle, chosenVariant.key, chosenVariant.targetDevicePixelRatio);
    //     promise.set_value(key);
    // }).on_error([&promise](std::exception_ptr e) {
    //     promise.set_exception(e);
    // });

    return CapsuleFuture::PostTask<AssetBundleImageKey>([&]() {
        // Load manifest synchronously within the task (CapsuleFuture handles threading)
        std::future<AssetManifest> manifestFuture = AssetManifest::loadFromAssetBundle(chosenBundle);
        AssetManifest manifest = manifestFuture.get(); // Blocking call to get manifest

        std::vector<AssetMetadata> candidateVariants = manifest.getAssetVariants(getKeyName());
        AssetMetadata chosenVariant = _chooseVariant(getKeyName(), configuration, candidateVariants);
        double scale = chosenVariant.targetDevicePixelRatio ? chosenVariant.targetDevicePixelRatio : _naturalResolution;
        return AssetBundleImageKey(chosenBundle, chosenVariant.key, scale);
    }, CapsuleFuture::TaskType::IO);

    return result;
}

AssetMetadata AssetImage::_chooseVariant(const std::string& mainAssetKey, const ImageConfiguration& config, const std::vector<AssetMetadata>& candidateVariants) const {
    if (candidateVariants.empty() || config.devicePixelRatio() == 0) {
        return AssetMetadata(mainAssetKey, 0, true);
    }

    std::map<double, AssetMetadata> candidatesByDevicePixelRatio;
    for (const auto& candidate : candidateVariants) {
        double dpr = candidate.targetDevicePixelRatio ? candidate.targetDevicePixelRatio : _naturalResolution;
        candidatesByDevicePixelRatio.insert({dpr, candidate});
    }

    return _findBestVariant(candidatesByDevicePixelRatio, config.devicePixelRatio().value_or(0.0));
}

AssetMetadata AssetImage::_findBestVariant(const std::map<double, AssetMetadata>& candidatesByDpr, double value) const {
    auto it = candidatesByDpr.find(value);
    if (it != candidatesByDpr.end()) {
        return it->second;
    }

    auto lower = candidatesByDpr.lower_bound(value);
    auto upper = candidatesByDpr.upper_bound(value);

    if (lower == candidatesByDpr.begin()) {
        return lower->second;
    }
    if (upper == candidatesByDpr.end()) {
        return (--upper)->second;
    }

    double lowerValue = (--lower)->first;
    double upperValue = upper->first;

    if (value < _kLowDprLimit || value > (lowerValue + upperValue) / 2) {
        return upper->second;
    } else {
        return lower->second;
    }
}
} // namespace keels
