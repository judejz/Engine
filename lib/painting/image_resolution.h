#ifndef IMAGE_RESOLUTION_H
#define IMAGE_RESOLUTION_H

#include <string>
#include <memory>
#include <optional>
#include <functional>
#include <vector>
#include <map>
#include <cassert>
#include <asio.hpp>

// Forward declarations
class AssetBundle;
class AssetManifest;
struct AssetMetadata;
class ImageConfiguration;
class AssetBundleImageKey;
class AssetBundleImageProvider;

// Callback type for obtainKey
using ObtainKeyCallback = std::function<void(std::optional<AssetBundleImageKey>)>;

class AssetImage : public AssetBundleImageProvider { // Assuming you have a base class
public:
    AssetImage(const std::string& assetName,
               std::shared_ptr<AssetBundle> bundle = nullptr,
               const std::optional<std::string>& package = std::nullopt);

    const std::string& getAssetName() const;
    std::string getKeyName() const;
    std::shared_ptr<AssetBundle> getBundle() const;
    const std::optional<std::string>& getPackage() const;

    void obtainKey(asio::io_context& io_context, const ImageConfiguration& configuration, ObtainKeyCallback callback);

    bool operator==(const AssetImage& other) const;
    bool operator!=(const AssetImage& other) const;

    std::string toString() const;

private:
    AssetMetadata _chooseVariant(const std::string& mainAssetKey,
                                 const ImageConfiguration& config,
                                 const std::optional<std::vector<AssetMetadata>>& candidateVariants) const;

    AssetMetadata _findBestVariant(const std::map<double, AssetMetadata>& candidatesByDpr, double value) const;

    std::string assetName_;
    std::string keyName_;
    std::shared_ptr<AssetBundle> bundle_;
    std::optional<std::string> package_;
    static constexpr double _naturalResolution = 1.0;
    static constexpr double _kLowDprLimit = 2.0;

};

#endif // IMAGE_RESOLUTION_H