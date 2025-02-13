#include "image_resolution.h"
#include <sstream>
#include <iostream>
#include <algorithm> // For std::min and std::max
#include <limits>

// --- Mock Implementations (Replace with your actual classes) ---
// You'll need to provide concrete implementations for these.

struct AssetMetadata {
    std::string key;
    std::optional<double> targetDevicePixelRatio;
    bool main;

     bool operator==(const AssetMetadata& other) const {
        return key == other.key &&
               targetDevicePixelRatio == other.targetDevicePixelRatio &&
               main == other.main;
    }
};

//Simplified AssetManifest
class AssetManifest {
public:

    // Mock implementation for getAssetVariants
    std::optional<std::vector<AssetMetadata>> getAssetVariants(const std::string& keyName) const {
        // In a real implementation, this would load data from an asset manifest file.
        // This mock implementation returns some dummy data for demonstration.
        if (keyName == "images/my_image.png") {
            return std::vector<AssetMetadata>{
                { "images/my_image.png", std::nullopt, true },
                { "images/my_image@2x.png", 2.0, false },
                { "images/my_image@3x.png", 3.0, false },
            };
        } else if (keyName == "images/low_res_image.png") {
             return std::vector<AssetMetadata>{
                { "images/low_res_image.png", std::nullopt, true },
                { "images/low_res_image@1.5x.png", 1.5, false },
            };
        }
        return std::nullopt;
    }

   static std::shared_ptr<AssetManifest> loadFromAssetBundle(const std::shared_ptr<AssetBundle>& bundle)
   {
        //In a real implementation you should load the manifest and create it from it.
        return std::make_shared<AssetManifest>();
   }
};

// Simplified AssetBundle
class AssetBundle {
  public:
    std::shared_ptr<AssetManifest> loadAssetManifest() const{
        //Simulate loading an asset manifest.
        return AssetManifest::loadFromAssetBundle(std::shared_ptr<AssetBundle>(nullptr)); // Pass a dummy shared pointer (or a real one if you have it).
    }
};

//Simplified ImageConfiguration
class ImageConfiguration{
public:
    std::optional<double> devicePixelRatio;
    std::shared_ptr<AssetBundle> bundle;
};
//Simplified AssetBundleImageKey
class AssetBundleImageKey {
public:
    AssetBundleImageKey(std::shared_ptr<AssetBundle> bundle, const std::string& name, double scale)
    : bundle(bundle), name(name), scale(scale){}
    std::shared_ptr<AssetBundle> bundle;
    std::string name;
    double scale;
    bool operator==(const AssetBundleImageKey& other) const {
        // You might need a more robust comparison depending on how AssetBundle is implemented.
        return  name == other.name && scale == other.scale;
    }
};
class AssetBundleImageProvider{
public:
    virtual ~AssetBundleImageProvider() = default;
};

std::shared_ptr<AssetBundle> rootBundle = std::make_shared<AssetBundle>();

// --- AssetImage Implementation ---

AssetImage::AssetImage(const std::string& assetName, std::shared_ptr<AssetBundle> bundle, const std::optional<std::string>& package)
    : assetName_(assetName), bundle_(bundle), package_(package) {
    keyName_ = package_ ? "packages/" + *package_ + "/" + assetName_ : assetName_;
}

const std::string& AssetImage::getAssetName() const { return assetName_; }
std::string AssetImage::getKeyName() const { return keyName_; }
std::shared_ptr<AssetBundle> AssetImage::getBundle() const { return bundle_; }
const std::optional<std::string>& AssetImage::getPackage() const { return package_; }
void AssetImage::obtainKey(asio::io_context& io_context, const ImageConfiguration& configuration, ObtainKeyCallback callback) {
    std::shared_ptr<AssetBundle> chosenBundle = bundle_ ? bundle_ : (configuration.bundle ? configuration.bundle : rootBundle);

     asio::post(io_context, [chosenBundle, configuration, callback, this]() {

        // Use Asio's post for asynchronous operation.
        std::shared_ptr<AssetManifest> manifest = AssetManifest::loadFromAssetBundle(chosenBundle);

        if (!manifest) {
            callback(std::nullopt); // Indicate failure
            return;
        }

        std::optional<std::vector<AssetMetadata>> candidateVariants = manifest->getAssetVariants(keyName_);

        AssetMetadata chosenVariant = _chooseVariant(keyName_, configuration, candidateVariants);

        AssetBundleImageKey key(chosenBundle, chosenVariant.key, chosenVariant.targetDevicePixelRatio.value_or(_naturalResolution));
        callback(key); // Success
    });
}

AssetMetadata AssetImage::_chooseVariant(const std::string& mainAssetKey,
                                         const ImageConfiguration& config,
                                         const std::optional<std::vector<AssetMetadata>>& candidateVariants) const
{
    if (!candidateVariants || candidateVariants->empty() || !config.devicePixelRatio) {
        return { mainAssetKey, std::nullopt, true };
    }
    //Use a map to store the candidates, to represent the SplayTreeMap
    std::map<double, AssetMetadata> candidatesByDevicePixelRatio;
    for (const auto& candidate : *candidateVariants) {
        candidatesByDevicePixelRatio[candidate.targetDevicePixelRatio.value_or(_naturalResolution)] = candidate;
    }

    return _findBestVariant(candidatesByDevicePixelRatio, *config.devicePixelRatio);
}

AssetMetadata AssetImage::_findBestVariant(const std::map<double, AssetMetadata>& candidatesByDpr, double value) const {

    auto it = candidatesByDpr.find(value);
     if (it != candidatesByDpr.end()) {
        return it->second;
    }

    // Find the closest keys (lower and upper)
    auto lowerIt = candidatesByDpr.lower_bound(value);
    auto upperIt = candidatesByDpr.upper_bound(value);

    double lowerKey = (lowerIt == candidatesByDpr.begin()) ?  -std::numeric_limits<double>::infinity() : std::prev(lowerIt)->first; // Key before
	double upperKey = (upperIt == candidatesByDpr.end()) ? std::numeric_limits<double>::infinity() : upperIt->first;    // Key after

    if (lowerKey == -std::numeric_limits<double>::infinity() ) {
         return candidatesByDpr.at(upperKey);
    }
    if (upperKey == std::numeric_limits<double>::infinity()) {
        return candidatesByDpr.at(lowerKey);
    }

    if (value < _kLowDprLimit || value > (lowerKey + upperKey) / 2.0) {
        return candidatesByDpr.at(upperKey);
    } else {
        return candidatesByDpr.at(lowerKey);
    }
}

bool AssetImage::operator==(const AssetImage& other) const {
    return keyName_ == other.keyName_ && bundle_ == other.bundle_;
}

bool AssetImage::operator!=(const AssetImage& other) const {
    return !(*this == other);
}

std::string AssetImage::toString() const {
    std::ostringstream oss;
    oss << "AssetImage(bundle: " << (bundle_ ? "/* AssetBundle */" : "null")
        << ", name: \"" << keyName_ << "\")";
    return oss.str();
}