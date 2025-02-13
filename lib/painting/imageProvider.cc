#include "image_provider.h"
#include <future>
#include <iostream>
#include <cmath>
#include <limits>

// --- Mock Implementations (Replace with your actual classes) ---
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
   virtual ~AssetBundle() = default;
    std::shared_ptr<AssetManifest> loadAssetManifest() const{
        //Simulate loading an asset manifest.
        return AssetManifest::loadFromAssetBundle(std::shared_ptr<AssetBundle>(nullptr)); // Pass a dummy shared pointer (or a real one if you have it).
    }
    virtual std::unique_ptr<ui::ImmutableBuffer> loadBuffer(const std::string& key) { return nullptr; }
};
std::shared_ptr<AssetBundle> rootBundle = std::make_shared<AssetBundle>(); // Define rootBundle

class ImageStream {
public:
  std::shared_ptr<ImageStreamCompleter> completer;
  void setCompleter(std::shared_ptr<ImageStreamCompleter> comp)
  {
    completer = comp;
  }
};

//Dummy ImageStreamCompleter
class ImageStreamCompleter {
public:
    virtual ~ImageStreamCompleter() = default;
    void reportError(
        const std::string& context,
        const std::string& exception,
        const std::string& stack = "", // Simplified stack trace
        bool silent = false)
        {

        }
     void addEphemeralErrorListener(std::function<void(const std::string& exception, const std::string& stackTrace)> listener)
     {

     }
    std::string debugLabel; //Ensure debugLabel exists
};
class MultiFrameImageStreamCompleter : public ImageStreamCompleter { // Mock Implementation
public:
    MultiFrameImageStreamCompleter(
        std::optional<std::shared_ptr<ui::Codec>> codec,
        double scale,
        const std::string& debugLabel,
        std::function<std::vector<std::shared_ptr<DiagnosticsNode>>() > informationCollector = nullptr) {
        // In a real implementation, you'd handle the codec, scale, etc.
         this->debugLabel = debugLabel; // Initialize the debugLabel
    }

};
class DiagnosticsNode {
    // Placeholder for diagnostics information.  A real implementation
    // would likely have more data.
};

// --- ImageConfiguration Implementation ---
const ImageConfiguration ImageConfiguration::empty = ImageConfiguration();
ImageConfiguration::ImageConfiguration(std::shared_ptr<AssetBundle> bundle,
                                       std::optional<double> devicePixelRatio,
                                       std::optional<std::string> locale,
                                       std::optional<TextDirection> textDirection,
                                       std::optional<Size> size,
                                       std::optional<TargetPlatform> platform)
    : bundle_(bundle), devicePixelRatio_(devicePixelRatio), locale_(locale),
      textDirection_(textDirection), size_(size), platform_(platform) {}

ImageConfiguration ImageConfiguration::copyWith(std::optional<std::shared_ptr<AssetBundle>> bundle,
                                                std::optional<double> devicePixelRatio,
                                                std::optional<std::string> locale,
                                                std::optional<TextDirection> textDirection,
                                                std::optional<Size> size,
                                                std::optional<TargetPlatform> platform) const {
    return ImageConfiguration(
        bundle.value_or(bundle_),
        devicePixelRatio.value_or(devicePixelRatio_),
        locale.value_or(locale_),
        textDirection.value_or(textDirection_),
        size.value_or(size_),
        platform.value_or(platform_)
    );
}

bool ImageConfiguration::operator==(const ImageConfiguration& other) const {
    return bundle_ == other.bundle_ &&
           devicePixelRatio_ == other.devicePixelRatio_ &&
           locale_ == other.locale_ &&
           textDirection_ == other.textDirection_ &&
           size_ == other.size_ &&
           platform_ == other.platform_;
}

bool ImageConfiguration::operator!=(const ImageConfiguration& other) const {
    return !(*this == other);
}

std::string ImageConfiguration::toString() const {
    std::ostringstream result;
    result << "ImageConfiguration(";
    bool hasArguments = false;

    if (bundle_) {
        result << "bundle: /* AssetBundle */"; // Simplified
        hasArguments = true;
    }
    if (devicePixelRatio_) {
        if (hasArguments) {
            result << ", ";
        }
        result << "devicePixelRatio: " << *devicePixelRatio_;
        hasArguments = true;
    }
    if (locale_) {
        if (hasArguments) {
            result << ", ";
        }
        result << "locale: " << *locale_;
        hasArguments = true;
    }
    if (textDirection_) {
        if (hasArguments) {
            result << ", ";
        }
        result << "textDirection: " << static_cast<int>(*textDirection_); // Simplified
        hasArguments = true;
    }
    if (size_) {
        if (hasArguments) {
            result << ", ";
        }
        result << "size: " << size_->width << "x" << size_->height;
        hasArguments = true;
    }
    if (platform_) {
        if (hasArguments) {
            result << ", ";
        }
        result << "platform: " << static_cast<int>(*platform_); // Simplified
        hasArguments = true;
    }

    result << ")";
    return result.str();
}

// --- ImageProvider Implementation ---

ImageStream ImageProvider<AssetBundleImageKey>::resolve(const ImageConfiguration& configuration)
{
    ImageStream stream = *createStream(configuration);
     auto successCallback = [this, configuration, &stream](AssetBundleImageKey key, ImageErrorListener errorHandler) {
        this->resolveStreamForKey(configuration, std::make_shared<ImageStream>(stream), key, errorHandler);
    };

    auto errorCallback = [&stream](std::optional<AssetBundleImageKey> key, const std::string& exception, const std::string& stack) {

        if (stream.completer == nullptr) {
           // stream.setCompleter(std::make_shared<_ErrorImageCompleter>()); //ErrorImageCompleter is an empty class that extends ImageStreamCompleter
        }

        if(stream.completer != nullptr){ //Avoid calling reportError on a nullptr
            stream.completer->reportError(
            "while resolving an image",
            exception,
            stack,
            true // silent
            );
        }

    };
    _createErrorHandlerAndKey(configuration,successCallback,errorCallback);
    return stream;
}

//Default implementation, it can be overriden
std::string ImageProvider<AssetBundleImageKey>::toString() const {

    return "ImageProvider<AssetBundleImageKey>()"; // Simplified
}
// --- _createErrorHandlerAndKey Implementation ---
template <typename T>
void ImageProvider<T>::_createErrorHandlerAndKey(
    const ImageConfiguration& configuration,
    KeyAndErrorHandlerCallback<T> successCallback,
    AsyncKeyErrorHandler<T> errorCallback
)
{
    std::optional<T> obtainedKey;
    bool didError = false;
    auto handleError = [errorCallback, &didError, &obtainedKey](const std::string& exception, const std::string& stack) mutable { //Make it mutable
        if(didError){
            return;
        }
        if(!didError)
        {
            didError = true;
            errorCallback(obtainedKey, exception, stack);
        }
    };
    //Key point, we must use a promise/future to call obtainKey
    std::promise<T> keyPromise;
    auto future = keyPromise.get_future();
    obtainKey(configuration, [&keyPromise](std::optional<T> key) mutable{
        if(key){
            keyPromise.set_value(key.value());
        }
        else{
           // keyPromise.set_value(std::nullopt); //You cannot set optional to a promise
        }
    });
    future.then([successCallback, handleError, &obtainedKey](T key) {
        obtainedKey = key;
        try {
            successCallback(key, handleError);
        } catch (const std::exception& e) {
            handleError(e.what(), "Stack trace not available");
        }
    });
}

void ImageProvider<AssetBundleImageKey>::resolveStreamForKey(const ImageConfiguration& configuration,
                              std::shared_ptr<ImageStream> stream,
                              const AssetBundleImageKey& key,
                              ImageErrorListener handleError)
{

}

std::future<std::optional<ImageCacheStatus>> ImageProvider<AssetBundleImageKey>::obtainCacheStatus(
    const ImageConfiguration& configuration,
    ImageErrorListener handleError
)
{
    // Use a promise/future pair to convert the callback-based obtainKey
    // to a future-based return value.

    std::promise<std::optional<ImageCacheStatus>> promise;
    std::future<std::optional<ImageCacheStatus>> future = promise.get_future();
     auto successCallback = [this, &promise](AssetBundleImageKey key, ImageErrorListener /*innerHandleError*/) {
        // In a real implementation, you'd get the status from the ImageCache.
        //promise.set_value(PaintingBinding::instance.imageCache.statusForKey(key)); // Replace with your actual cache.
        promise.set_value(std::nullopt); // Placeholder
    };

    auto errorCallback = [&promise, handleError](std::optional<AssetBundleImageKey> /*key*/, const std::string& exception, const std::string& stack) {

        if (handleError != nullptr) {
            handleError(exception, stack);
        }
        promise.set_value(std::nullopt); // Indicate failure

    };
    _createErrorHandlerAndKey(configuration, successCallback, errorCallback);
    return future;
}
// --- AssetImage Implementation ---

AssetImage::AssetImage(const std::string& assetName, std::shared_ptr<AssetBundle> bundle, const std::optional<std::string>& package)
    : assetName_(assetName), bundle_(bundle), package_(package) {
    keyName_ = package_ ? "packages/" + *package_ + "/" + assetName_ : assetName_;
}

const std::string& AssetImage::getAssetName() const { return assetName_; }
std::string AssetImage::getKeyName() const { return keyName_; }
std::shared_ptr<AssetBundle> AssetImage::getBundle() const { return bundle_; }
const std::optional<std::string>& AssetImage::getPackage() const { return package_; }

void AssetImage::obtainKey(asio::io_context& io_context, const ImageConfiguration& configuration, ObtainKeyCallback<AssetBundleImageKey> callback) {
    std::shared_ptr<AssetBundle> chosenBundle = bundle_ ? bundle_ : (configuration.getBundle() ? configuration.getBundle() : rootBundle);

    asio::post(io_context, [chosenBundle, configuration, callback, this]() {
        std::shared_ptr<AssetManifest> manifest = AssetManifest::loadFromAssetBundle(chosenBundle);

        if (!manifest) {
            callback(std::nullopt);
            return;
        }

		std::optional<std::vector<AssetMetadata>> candidateVariants = manifest->getAssetVariants(keyName_);
		AssetMetadata chosenVariant = _chooseVariant(keyName_, configuration, candidateVariants);

        AssetBundleImageKey key(chosenBundle, chosenVariant.key, chosenVariant.targetDevicePixelRatio.value_or(_naturalResolution));
        callback(key);
    });
}


AssetMetadata AssetImage::_chooseVariant(const std::string& mainAssetKey,
                                         const ImageConfiguration& config,
                                         const std::optional<std::vector<AssetMetadata>>& candidateVariants) const
{
    if (!candidateVariants || candidateVariants->empty() || !config.getDevicePixelRatio()) {
        return { mainAssetKey, std::nullopt, true };
    }
    //Use a map to store the candidates, to represent the SplayTreeMap
    std::map<double, AssetMetadata> candidatesByDevicePixelRatio;
    for (const auto& candidate : *candidateVariants) {
        candidatesByDevicePixelRatio[candidate.targetDevicePixelRatio.value_or(_naturalResolution)] = candidate;
    }

    return _findBestVariant(candidatesByDevicePixelRatio, *config.getDevicePixelRatio());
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

// --- AssetBundleImageProvider implementation ---
std::shared_ptr<ImageStreamCompleter> AssetBundleImageProvider::loadImage(AssetBundleImageKey key, ImageDecoderCallback decode)
{
    return std::make_shared<MultiFrameImageStreamCompleter>(std::nullopt, key.scale, key.name);
}

// --- ResizeImage Implementation ---
ResizeImage::ResizeImage(asio::io_context& io_context, std::shared_ptr<ImageProvider<AssetBundleImageKey>> imageProvider, std::optional<int> width,
                std::optional<int> height, ResizeImagePolicy policy,
                bool allowUpscaling):  io_context_(io_context), imageProvider(imageProvider), width(width), height(height), policy(policy), allowUpscaling(allowUpscaling)
{
    assert(width != std::nullopt || height != std::nullopt);
}
void ResizeImage::obtainKey(asio::io_context& io_context, const ImageConfiguration& configuration, ObtainKeyCallback<ResizeImageKey> callback)
{
    // We need a callback to receive the result of imageProvider->obtainKey
    auto innerCallback = [this, callback, &io_context](std::optional<AssetBundleImageKey> innerKey) {
        if (!innerKey) {
            callback(std::nullopt); // Propagate the error
            return;
        }

        // Now that we have the inner key, we can create the ResizeImageKey *synchronously*.
        // We still use asio::post to ensure consistency and to stay on the io_context thread.
        asio::post(io_context, [this, innerKey, callback]() {

            callback(ResizeImageKey(std::make_shared<AssetBundleImageKey>(innerKey.value()), policy, width, height, allowUpscaling));

        });
    };

    // Call the inner imageProvider's obtainKey, passing our callback.
    imageProvider->obtainKey(io_context, configuration, innerCallback);
}

std::shared_ptr<ImageStreamCompleter> ResizeImage::loadImage(ResizeImageKey key, ImageDecoderCallback decode)
{
    auto decodeResize = [this, decode](const std::unique_ptr<ui::ImmutableBuffer>& buffer, std::optional<ui::TargetImageSizeCallback> getTargetSize)->std::optional<std::shared_ptr<ui::Codec>>
    {

        assert(getTargetSize == std::nullopt);
        return decode(buffer, [this](int intrinsicWidth, int intrinsicHeight) {
             switch (policy) {
                case ResizeImagePolicy::exact:
                {
                    std::optional<int> targetWidth = width;
                    std::optional<int> targetHeight = height;
                     if (!allowUpscaling) {
                        if (targetWidth != std::nullopt && targetWidth > intrinsicWidth) {
                            targetWidth = intrinsicWidth;
                        }
                        if (targetHeight != std::nullopt && targetHeight > intrinsicHeight) {
                            targetHeight = intrinsicHeight;
                        }
                    }
                    return ui::TargetImageSize{targetWidth, targetHeight};
                }

                case ResizeImagePolicy::fit:
                {
                     double aspectRatio = static_cast<double>(intrinsicWidth) / static_cast<double>(intrinsicHeight);
                    int maxWidth = width.value_or(intrinsicWidth);
                    int maxHeight = height.value_or(intrinsicHeight);

                    int targetWidth = intrinsicWidth;
                    int targetHeight = intrinsicHeight;

                    if (targetWidth > maxWidth) {
                        targetWidth = maxWidth;
                        targetHeight = static_cast<int>(std::round(targetWidth / aspectRatio));
                    }
                    if (targetHeight > maxHeight) {
                        targetHeight = maxHeight;
                        targetWidth = static_cast<int>(std::round(targetHeight * aspectRatio));
                    }

                     if (allowUpscaling) {
                        if (!width) {
                            assert(height);
                            targetHeight = *height;
                            targetWidth = static_cast<int>(std::round(targetHeight * aspectRatio));
                        } else if (!height) {
                            targetWidth = *width;
                            targetHeight = static_cast<int>(std::round(targetWidth / aspectRatio));
                        } else {
                            int derivedMaxWidth = static_cast<int>(std::round(maxHeight * aspectRatio));
                            int derivedMaxHeight = static_cast<int>(std::round(maxWidth / aspectRatio));
                            targetWidth = std::min(maxWidth, derivedMaxWidth);
                            targetHeight = std::min(maxHeight, derivedMaxHeight);
                        }
                    }

                    return ui::TargetImageSize{targetWidth, targetHeight};
                }
                default:
                    return ui::TargetImageSize{std::nullopt, std::nullopt}; // Or some default behavior
            }
        });
    };

     std::shared_ptr<ImageStreamCompleter> completer = imageProvider->loadImage(AssetBundleImageKey(nullptr,"", 1.0), decodeResize); //Use a default key
    _configureErrorListener(completer, key);
    return completer;

}
void ResizeImage::_configureErrorListener(const std::shared_ptr<ImageStreamCompleter>& completer, const ResizeImageKey& key)
{

}
// --- FileImage Implementation ---

FileImage::FileImage(const std::string& filePath,  double scale) : filePath_(filePath), scale_(scale) {}

void FileImage::obtainKey(asio::io_context& io_context, const ImageConfiguration& configuration, ObtainKeyCallback<FileImage> callback) {
    asio::post(io_context, [callback, this]() {
        callback(*this);  // Key is the FileImage itself.
    });
}

std::shared_ptr<ImageStreamCompleter> FileImage::loadImage(FileImage key, ImageDecoderCallback decode) {
    // Simplified, no actual file loading yet
     return std::make_shared<MultiFrameImageStreamCompleter>(std::nullopt, key.scale_, key.filePath_);
}

bool FileImage::operator==(const FileImage& other) const {
    return filePath_ == other.filePath_ && scale_ == other.scale_;
}

bool FileImage::operator!=(const FileImage& other) const {
    return !(*this == other);
}
std::string FileImage::toString() const {
    std::ostringstream oss;
    oss << "FileImage(filePath: \"" << filePath_ << "\", scale: " << scale_ << ")";
    return oss.str();
}
// --- MemoryImage Implementation ---

MemoryImage::MemoryImage(const std::vector<uint8_t>& bytes, double scale) : bytes_(bytes), scale_(scale) {}

void MemoryImage::obtainKey(asio::io_context& io_context, const ImageConfiguration& configuration, ObtainKeyCallback<MemoryImage> callback) {
    asio::post(io_context, [callback, this]() {
         callback(*this); // Key is the MemoryImage itself
    });
}

std::shared_ptr<ImageStreamCompleter> MemoryImage::loadImage(MemoryImage key, ImageDecoderCallback decode) {
    // Simplified, no actual decoding yet
    return std::make_shared<MultiFrameImageStreamCompleter>(std::nullopt, key.scale_, "MemoryImage");
}
bool MemoryImage::operator==(const MemoryImage& other) const {
    return bytes_ == other.bytes_ && scale_ == other.scale_;
}

bool MemoryImage::operator!=(const MemoryImage& other) const {
    return !(*this == other);
}
 std::string MemoryImage::toString() const { // Simplified
    std::ostringstream oss;
    oss << "MemoryImage(bytes: [";
    if (bytes_.size() > 10) {
        for (size_t i = 0; i < 7; ++i) {
            oss << static_cast<int>(bytes_[i]) << ", ";
        }
        oss << "..., ";
         oss << static_cast<int>(bytes_[bytes_.size() -1]) << "], scale: " << scale_ << ")";
    } else {
         for (size_t i = 0; i < bytes_.size(); ++i) {
            oss << static_cast<int>(bytes_[i]);
            if(i < bytes_.size() -1){
                oss << ", ";
            }
         }
    }
    return oss.str();
}
// --- ExactAssetImage Implementation ---
ExactAssetImage::ExactAssetImage(const std::string& assetName,
                                 double scale,
                                 std::shared_ptr<AssetBundle> bundle,
                                 const std::optional<std::string>& package)
    : assetName_(assetName),
      keyName_(package ? "packages/" + *package + "/" + assetName : assetName),
      scale_(scale),
      bundle_(bundle),
      package_(package) {}

const std::string& ExactAssetImage::getAssetName() const { return assetName_; }
std::string ExactAssetImage::getKeyName() const { return keyName_; }
double ExactAssetImage::getScale() const { return scale_; }
std::shared_ptr<AssetBundle> ExactAssetImage::getBundle() const { return bundle_; }
const std::optional<std::string>& ExactAssetImage::getPackage() const { return package_; }

 void ExactAssetImage::obtainKey(asio::io_context& io_context, const ImageConfiguration& configuration, ObtainKeyCallback<AssetBundleImageKey> callback) {
    asio::post(io_context, [this, configuration, callback]() {
        std::shared_ptr<AssetBundle> chosenBundle = bundle_ ? bundle_ : (configuration.getBundle() ? configuration.getBundle() : rootBundle);
        callback(AssetBundleImageKey(chosenBundle, keyName_, scale_));
    });
}

bool ExactAssetImage::operator==(const ExactAssetImage& other) const {
    return keyName_ == other.keyName_ && scale_ == other.scale_ && bundle_ == other.bundle_;
}

bool ExactAssetImage::operator!=(const ExactAssetImage& other) const {
    return !(*this == other);
}

std::string ExactAssetImage::toString() const {
    std::ostringstream oss;
    oss << "ExactAssetImage(name: \"" << keyName_ << "\", scale: " << scale_
        << ", bundle: " << (bundle_ ? "/* AssetBundle */" : "null") << ")";
    return oss.str();
}

// --- Dummy ui namespace implementations ---
namespace ui{
struct ConcreteImmutableBuffer : public ImmutableBuffer {
    std::vector<uint8_t> data;
    ConcreteImmutableBuffer(std::vector<uint8_t> bytes) : data(std::move(bytes)) {}
      ConcreteImmutableBuffer(std::string filePath) {}
    std::unique_ptr<ImmutableBuffer> clone() const override {
        // Perform a deep copy for the clone.
        return std::make_unique<ConcreteImmutableBuffer>(data);
    }
};
std::unique_ptr<ImmutableBuffer> ImmutableBuffer::fromFilePath(const std::string& path) {
     return std::make_unique<ConcreteImmutableBuffer>(path); // Placeholder
}
std::unique_ptr<ImmutableBuffer> ImmutableBuffer::fromUint8List(const std::vector<uint8_t>& data) {
    return std::make_unique<ConcreteImmutableBuffer>(data); // Placeholder

}
}