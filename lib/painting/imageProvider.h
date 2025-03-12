#ifndef IMAGE_PROVIDER_H
#define IMAGE_PROVIDER_H

#include <memory>
#include <string>
#include <optional>
#include <variant>
#include <functional>
#include <vector>
#include <map>
#include <future>  // For std::future from CapsuleFuture
#include "flutter/lib/ui/capsule_future.h"  // Replace Future with CapsuleFuture
#include "flutter/lib/foundation/platform.h"
#include "flutter/lib/ui/text_glyphinfo.h"
#include "flutter/lib/ui/painting.h"
#include "flutter/lib/ui/uilocale.h"
#include "flutter/lib/base/geometry.h"
#include "image_cache.h"
#include "image_stream.h"
#include "flutter/lib/base/bytedata.h"
#include "binding.h"

namespace keels {

enum class ResizeImagePolicy {
    kExact,
    kFit
};

class AssetBundle {
public:
    virtual ~AssetBundle() = default;

    // Loads the asset with the given key as ByteData. Must be implemented by derived classes.
    virtual std::future<std::shared_ptr<ByteData>> load(const std::string& key) = 0;
    // Returns a string representation of the object.
    std::string toString() const {
        return "AssetBundle(" + std::to_string(reinterpret_cast<uintptr_t>(this)) + ")";
    }
    virtual size_t hashCode() = 0;
    std::future<fml::RefPtr<flutter::ImmutableBuffer>> loadBuffer(std::string key) {
        auto data = load(key);
        return ImmutableBuffer::fromUint8List(data.get()->getBuffer());
    }
};

// Callback types
template<typename T>
using KeyAndErrorHandlerCallback = std::function<void(const T&, ImageErrorListener)>;

template<typename T>
using AsyncKeyErrorHandler = std::function<std::future<void>(const T*, Error::Code, const std::string&)>;

using DecodeCB = std::function<std::future<fml::RefPtr<Codec>>(fml::RefPtr<flutter::ImmutableBuffer>, std::optional<TargetImageSizeCallback>)>;
using DecoderBufferCallback = std::function<std::future<fml::RefPtr<Codec>>(fml::RefPtr<flutter::ImmutableBuffer>, std::optional<int>, std::optional<int>, bool)>;
using SimpleDecoderCallback = std::function<std::future<fml::RefPtr<Codec>>(fml::RefPtr<flutter::ImmutableBuffer>)>;

// ImageConfiguration class
class ImageConfiguration {
public:
    ImageConfiguration(
        std::shared_ptr<AssetBundle> bundle = nullptr,
        std::optional<double> device_pixel_ratio = std::nullopt,
        std::optional<Locale> locale = std::nullopt,
        std::optional<TextDirection> text_direction = std::nullopt,
        std::optional<Size> size = std::nullopt,
        std::optional<TargetPlatform> platform = std::nullopt);

    ImageConfiguration copyWith(
        std::shared_ptr<AssetBundle> bundle,
        std::optional<double> device_pixel_ratio,
        std::optional<Locale> locale,
        std::optional<TextDirection> text_direction,
        std::optional<Size> size,
        std::optional<TargetPlatform> platform) const;

    bool operator==(const ImageConfiguration& other) const;
    size_t hashCode() const;
    std::string toString() const;

    static const ImageConfiguration empty;

    std::shared_ptr<AssetBundle> bundle() const { return bundle_; }
    std::optional<double> devicePixelRatio() const { return device_pixel_ratio_; }
    std::optional<Locale> locale() const { return locale_; }
    std::optional<TextDirection> textDirection() const { return text_direction_; }
    std::optional<Size> size() const { return size_; }
    std::optional<TargetPlatform> platform() const { return platform_; }

private:
    std::shared_ptr<AssetBundle> bundle_;
    std::optional<double> device_pixel_ratio_;
    std::optional<Locale> locale_;
    std::optional<TextDirection> text_direction_;
    std::optional<Size> size_;
    std::optional<TargetPlatform> platform_;
};

class ImageProviderBase {
public:
    virtual ~ImageProviderBase() = default;
    virtual std::future<std::shared_ptr<ImageStream>> resolve(const ImageConfiguration& configuration) = 0;
    virtual std::future<std::optional<ImageCacheStatus>> obtainCacheStatus(
        const ImageConfiguration& configuration,
        std::optional<ImageErrorListener> handle_error = std::nullopt) = 0;
    virtual std::future<bool> evict(
        std::shared_ptr<ImageCache> cache = nullptr,
        const ImageConfiguration& configuration = ImageConfiguration::empty) = 0;
};

// ImageProvider abstract base class
template<typename T>
class ImageProvider : public ImageProviderBase {
public:
    virtual ~ImageProvider() = default;

    std::future<std::shared_ptr<ImageStream>> resolve(const ImageConfiguration& configuration) override;
    std::future<std::optional<ImageCacheStatus>> obtainCacheStatus(
        const ImageConfiguration& configuration,
        std::optional<ImageErrorListener> handle_error = std::nullopt) override;

    virtual std::future<T> obtainKey(const ImageConfiguration& configuration) = 0;
    virtual std::shared_ptr<ImageStreamCompleter> loadImage(const T& key, DecodeCB decode);

    std::future<bool> evict(
        std::shared_ptr<ImageCache> cache = nullptr,
        const ImageConfiguration& configuration = ImageConfiguration::empty) override;
    virtual std::shared_ptr<ImageStreamCompleter> loadBuffer(const T& key, DecoderBufferCallback decode);

protected:
    virtual std::shared_ptr<ImageStream> createStream(const ImageConfiguration& configuration);
    virtual void resolveStreamForKey(
        const ImageConfiguration& configuration,
        std::shared_ptr<ImageStream> stream,
        const T& key,
        ImageErrorListener handle_error);

    void createErrorHandlerAndKey(
        const ImageConfiguration& configuration,
        KeyAndErrorHandlerCallback<T> success_callback,
        AsyncKeyErrorHandler<T> error_callback);
};

// AssetBundleImageKey
class AssetBundleImageKey {
public:
    AssetBundleImageKey(std::shared_ptr<AssetBundle> bundle, const std::string& name, double scale);

    bool operator==(const AssetBundleImageKey& other) const;
    size_t hashCode() const;
    std::string toString() const;

    std::shared_ptr<AssetBundle> bundle() const { return bundle_; }
    std::string name() const { return name_; }
    double scale() const { return scale_; }

private:
    std::shared_ptr<AssetBundle> bundle_;
    std::string name_;
    double scale_;
};

// AssetBundleImageProvider
class AssetBundleImageProvider : public ImageProvider<AssetBundleImageKey> {
public:
    AssetBundleImageProvider() = default;
    virtual std::future<AssetBundleImageKey> obtainKey(const ImageConfiguration& configuration) override;
    std::shared_ptr<ImageStreamCompleter> loadImage(const AssetBundleImageKey& key, DecodeCB decode) override;
    std::shared_ptr<ImageStreamCompleter> loadBuffer(const AssetBundleImageKey& key, DecoderBufferCallback decode) override;

protected:
    std::future<fml::RefPtr<Codec>> loadAsync(const AssetBundleImageKey& key, SimpleDecoderCallback decode);
};

// AbstractImageStreamCompleter
class AbstractImageStreamCompleter : public ImageStreamCompleter {
public:
    virtual ~AbstractImageStreamCompleter() = default;
};

// ResizeImageKey
class ResizeImageKey {
public:
    ResizeImageKey(
        const std::string& provider_cache_key,
        ResizeImagePolicy policy,
        std::optional<int> width,
        std::optional<int> height,
        bool allow_upscaling);

    bool operator==(const ResizeImageKey& other) const;
    size_t hashCode() const;

    std::string providerCacheKey() const { return provider_cache_key_; }
    ResizeImagePolicy policy() const { return policy_; }
    std::optional<int> width() const { return width_; }
    std::optional<int> height() const { return height_; }
    bool allowUpscaling() const { return allow_upscaling_; }
    std::string toString() const { return "ResizeImageKey(" + provider_cache_key_ + ")"; }

private:
    std::string provider_cache_key_;
    ResizeImagePolicy policy_;
    std::optional<int> width_;
    std::optional<int> height_;
    bool allow_upscaling_;
};

// ResizeImage
class ResizeImage : public ImageProvider<ResizeImageKey> {
public:
    ResizeImage(
        std::shared_ptr<ImageProvider<std::string>> image_provider,
        std::optional<int> width,
        std::optional<int> height,
        ResizeImagePolicy policy = ResizeImagePolicy::kExact,
        bool allow_upscaling = false);

    std::future<ResizeImageKey> obtainKey(const ImageConfiguration& configuration) override;
    std::shared_ptr<ImageStreamCompleter> loadImage(const ResizeImageKey& key, DecodeCB decode) override;
    std::shared_ptr<ImageStreamCompleter> loadBuffer(const ResizeImageKey& key, DecoderBufferCallback decode) override;
    // static std::shared_ptr<ImageProvider<std::string>> resizeIfNeeded(std::optional<int> width, std::optional<int> height,
    //                                                                   std::shared_ptr<ImageProvider<std::string>> provider);

private:
    void configureErrorListener(std::shared_ptr<ImageStreamCompleter> completer, const ResizeImageKey& key);

    std::shared_ptr<ImageProvider<std::string>> image_provider_;
    std::optional<int> width_;
    std::optional<int> height_;
    ResizeImagePolicy policy_;
    bool allow_upscaling_;
};

// NetworkImage
class NetworkImage : public ImageProvider<NetworkImage> {
public:
    NetworkImage(const std::string& url, double scale = 1.0, std::map<std::string, std::string> headers = {});

    virtual std::future<NetworkImage> obtainKey(const ImageConfiguration& configuration) override;
    virtual std::shared_ptr<ImageStreamCompleter> loadImage(const NetworkImage& key, DecodeCB decode) override { return nullptr; }
    virtual std::shared_ptr<ImageStreamCompleter> loadBuffer(const NetworkImage& key, DecoderBufferCallback decode) override {return nullptr; }

    std::string url() const { return url_; }
    double scale() const { return scale_; }
    const std::map<std::string, std::string>& headers() const { return headers_; }
    std::string toString() const { return "NetworkImage(" + url_ + ")"; }

private:
    std::string url_;
    double scale_;
    std::map<std::string, std::string> headers_;
};

// FileImage
class FileImage : public ImageProvider<FileImage> {
public:
    FileImage(const std::string& file_path, double scale = 1.0);

    std::future<FileImage> obtainKey(const ImageConfiguration& configuration) override;
    std::shared_ptr<ImageStreamCompleter> loadImage(const FileImage& key, DecodeCB decode) override;
    std::shared_ptr<ImageStreamCompleter> loadBuffer(const FileImage& key, DecoderBufferCallback decode) override;

    bool operator==(const FileImage& other) const;
    size_t hashCode() const;
    std::string toString() const;

    std::string filePath() const { return file_path_; }
    double scale() const { return scale_; }

private:
    std::future<fml::RefPtr<Codec>> loadAsync(const FileImage& key, SimpleDecoderCallback decode);

    std::string file_path_;
    double scale_;
};

// MemoryImage
class MemoryImage : public ImageProvider<MemoryImage> {
public:
    MemoryImage(const std::vector<uint8_t>& bytes, double scale = 1.0);

    std::future<MemoryImage> obtainKey(const ImageConfiguration& configuration) override;
    std::shared_ptr<ImageStreamCompleter> loadImage(const MemoryImage& key, DecodeCB decode) override;
    std::shared_ptr<ImageStreamCompleter> loadBuffer(const MemoryImage& key, DecoderBufferCallback decode) override;

    bool operator==(const MemoryImage& other) const;
    size_t hashCode() const;
    std::string toString() const;

    const std::vector<uint8_t>& bytes() const { return bytes_; }
    double scale() const { return scale_; }

private:
    std::future<fml::RefPtr<Codec>> loadAsync(const MemoryImage& key, SimpleDecoderCallback decode);

    std::vector<uint8_t> bytes_;
    double scale_;
};

// ExactAssetImage
class ExactAssetImage : public AssetBundleImageProvider {
public:
    ExactAssetImage(
        const std::string& asset_name,
        double scale = 1.0,
        std::shared_ptr<AssetBundle> bundle = nullptr,
        const std::string& package = "");

    std::future<AssetBundleImageKey> obtainKey(const ImageConfiguration& configuration) override;

    bool operator==(const ExactAssetImage& other) const;
    size_t hashCode() const;
    std::string toString() const;

    std::string keyName() const { return package_.empty() ? asset_name_ : "packages/" + package_ + "/" + asset_name_; }

private:
    std::string asset_name_;
    double scale_;
    std::shared_ptr<AssetBundle> bundle_;
    std::string package_;
};

// NetworkImageLoadException
class NetworkImageLoadException {
public:
    NetworkImageLoadException(int status_code, const std::string& uri);

    std::string toString() const;

    int statusCode() const { return status_code_; }
    std::string uri() const { return uri_; }

private:
    int status_code_;
    std::string uri_;
    std::string message_;
};

// Placeholder for rootBundle
extern std::shared_ptr<AssetBundle> rootBundle();

} // namespace keels

#endif // IMAGE_PROVIDER_H
