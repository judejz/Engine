#include "imageProvider.h"
#include <sstream>
#include <cassert>
#include <cmath>
#include "flutter/lib/foundation/assertions.h"

namespace keels {

// ImageConfiguration implementation
ImageConfiguration::ImageConfiguration(
    std::shared_ptr<AssetBundle> bundle,
    std::optional<double> device_pixel_ratio,
    std::optional<Locale> locale,
    TextDirection text_direction,
    std::optional<Size> size,
    std::optional<TargetPlatform> platform)
    : bundle_(bundle),
      device_pixel_ratio_(device_pixel_ratio),
      locale_(locale),
      text_direction_(text_direction),
      size_(size),
      platform_(platform) {}

ImageConfiguration ImageConfiguration::copyWith(
    std::shared_ptr<AssetBundle> bundle,
    std::optional<double> device_pixel_ratio,
    std::optional<Locale> locale,
    TextDirection text_direction,
    std::optional<Size> size,
    std::optional<TargetPlatform> platform) const {
    return ImageConfiguration(
        bundle ? bundle : bundle_,
        device_pixel_ratio.has_value() ? device_pixel_ratio : device_pixel_ratio_,
        locale.has_value() ? locale : locale_,
        text_direction != TextDirection::UNSET ? text_direction : text_direction_,
        size.has_value() ? size : size_,
        platform.has_value() ? platform : platform_);
}

bool ImageConfiguration::operator==(const ImageConfiguration& other) const {
    return bundle_ == other.bundle_ &&
           device_pixel_ratio_ == other.device_pixel_ratio_ &&
           locale_ == other.locale_ &&
           text_direction_ == other.text_direction_ &&
           size_ == other.size_ &&
           platform_ == other.platform_;
}

size_t ImageConfiguration::hashCode() const {
    size_t result = 17;
    result = 31 * result + (bundle_ ? bundle_->hashCode() : 0);
    result = 31 * result + (device_pixel_ratio_ ? std::hash<double>{}(*device_pixel_ratio_) : 0);
    result = 31 * result + (locale_ ? locale_->hashCode() : 0);
    result = 31 * result + (text_direction_ != TextDirection::UNSET ? std::hash<int>{}(static_cast<int>(text_direction_)) : 0);
    result = 31 * result + (size_ ? size_->hashCode() : 0);
    result = 31 * result + (platform_ ? std::hash<int>{}(static_cast<int>(*platform_)) : 0);
    return result;
}

std::string ImageConfiguration::toString() const {
    std::ostringstream oss;
    oss << "ImageConfiguration(";
    bool has_args = false;
    if (bundle_) {
        oss << "bundle: " << bundle_->toString();
        has_args = true;
    }
    if (device_pixel_ratio_) {
        if (has_args) oss << ", ";
        oss << "devicePixelRatio: " << std::fixed << std::setprecision(1) << *device_pixel_ratio_;
        has_args = true;
    }
    if (locale_) {
        if (has_args) oss << ", ";
        oss << "locale: " << locale_->toString();
        has_args = true;
    }
    if (text_direction_ != TextDirection::UNSET) {
        if (has_args) oss << ", ";
        oss << "textDirection: " << (text_direction_ == TextDirection::LTR ? "ltr" : "rtl");
        has_args = true;
    }
    if (size_) {
        if (has_args) oss << ", ";
        oss << "size: " << size_->toString();
        has_args = true;
    }
    if (platform_) {
        if (has_args) oss << ", ";
        oss << "platform: " << targetPlatformToString(platform_.value());
        has_args = true;
    }
    oss << ")";
    return oss.str();
}

const ImageConfiguration ImageConfiguration::empty = ImageConfiguration();

// ImageProvider implementation
template<typename T>
std::future<std::shared_ptr<ImageStream>> ImageProvider<T>::resolve(const ImageConfiguration& configuration) {
    auto stream = createStream(configuration);
    std::promise<std::shared_ptr<ImageStream>> promise;
    auto future = promise.get_future();

    createErrorHandlerAndKey(
        configuration,
        [&stream, this, &configuration](const T& key, ImageErrorListener error_handler) {
            resolveStreamForKey(configuration, stream, key, error_handler);
        },
        [&stream](const T* key, const std::string& exception, std::optional<std::string> stack) -> std::future<void> {
            auto collector = [&]() -> std::vector<DiagnosticsNode> {
                return {
                    // DiagnosticsProperty<ImageProvider<T>>("Image provider", this),
                    // DiagnosticsProperty<ImageConfiguration>("Image configuration", configuration),
                    // DiagnosticsProperty<T>("Image key", key ? *key : T(), !key)
                };
            };
            if (!stream->completer()) {
                stream->setCompleter(std::make_shared<AbstractImageStreamCompleter>());
            }
            // stream->completer()->reportError(exception, stack, "while resolving an image", true, collector);
            return CapsuleFuture::PostTask([]() {});
        });

    CapsuleFuture::PostTask([&]() mutable {
        promise.set_value(stream);
    });

    return future;
}

template<typename T>
std::future<std::optional<ImageCacheStatus>> ImageProvider<T>::obtainCacheStatus(
    const ImageConfiguration& configuration,
    std::optional<ImageErrorListener> handle_error) {
    std::promise<std::optional<ImageCacheStatus>> promise;
    auto future = promise.get_future();

    createErrorHandlerAndKey(
        configuration,
        [&](const T& key, ImageErrorListener inner_handle_error) mutable {
            promise.set_value(PaintingBinding::instance().imageCache()->statusForKey(key.toString()));
        },
        [&](const T* key, const std::string& exception, std::optional<std::string> stack) mutable -> std::future<void> {
            if (handle_error.has_value()) {
                (*handle_error)(exception, stack);
            } else {
                auto collector = [&]() -> std::vector<DiagnosticsNode> {
                    return {
                        // DiagnosticsProperty<ImageProvider<T>>("Image provider", this),
                        // DiagnosticsProperty<ImageConfiguration>("Image configuration", configuration),
                        // DiagnosticsProperty<T>("Image key", key ? *key : T(), !key)
                    };
                };
                // FlutterError::reportError(FlutterErrorDetails(
                //     "while checking the cache location of an image", collector, exception, stack));
                std::cerr << "while checking the cache location of an image, error occurred code: " << exception << std::endl; 
            }
            promise.set_value(std::nullopt);
            return CapsuleFuture::PostTask([]() {});
        });

    return future;
}

template<typename T>
std::future<bool> ImageProvider<T>::evict(
    std::shared_ptr<ImageCache> cache,
    const ImageConfiguration& configuration) {
    cache = cache ? cache : PaintingBinding::instance().imageCache();
    return CapsuleFuture::PostTask<bool>([this, cache, configuration]() {
        auto key_future = obtainKey(configuration);
        auto key = key_future.get(); // Blocking; could be improved
        return cache->evict(key.toString());
    });
}

template<typename T>
std::shared_ptr<ImageStream> ImageProvider<T>::createStream(const ImageConfiguration& configuration) {
    return std::make_shared<ImageStream>();
}

template<typename T>
void ImageProvider<T>::resolveStreamForKey(
    const ImageConfiguration& configuration,
    std::shared_ptr<ImageStream> stream,
    const T& key,
    ImageErrorListener handle_error) {
    if (stream->completer()) {
        auto completer = PaintingBinding::instance().imageCache()->putIfAbsent(
            key.toString(), [stream]() { return stream->completer(); }/*, handle_error*/);
        assert(completer == stream->completer());
        return;
    }
    auto completer = PaintingBinding::instance().imageCache()->putIfAbsent(
        key.toString(),
        [&]() {
            auto result = loadImage(key, instantiateImageCodecWithSize);
            if (std::static_pointer_cast<AbstractImageStreamCompleter>(result)) {
                result = loadBuffer(key, instantiateImageCodecFromBuffer);
            }
            return result;
        },
        /*handle_error*/nullptr);
    if (completer) {
        stream->setCompleter(completer);
    }
}

template<typename T>
std::shared_ptr<ImageStreamCompleter> ImageProvider<T>::loadImage(const T& key, DecodeCB decode) {
    return std::make_shared<AbstractImageStreamCompleter>();
}

template<typename T>
std::shared_ptr<ImageStreamCompleter> ImageProvider<T>::loadBuffer(const T& key, DecoderBufferCallback decode) {
    return std::make_shared<AbstractImageStreamCompleter>();
}

template<typename T>
void ImageProvider<T>::createErrorHandlerAndKey(
    const ImageConfiguration& configuration,
    KeyAndErrorHandlerCallback<T> success_callback,
    AsyncKeyErrorHandler<T> error_callback) {
    std::optional<T> obtained_key;
    bool did_error = false;

    // auto handle_error = make_wrapper([&](Error::Code exception, const std::optional<std::string>& stack) {
    //     if (did_error) {
    //         return CapsuleFuture::PostTask([]() {});
    //     }
    //     did_error = true;
    //     return error_callback(obtained_key.has_value() ? &*obtained_key : nullptr, exception, stack.value());
    // });

    auto key_future = obtainKey(configuration);
    CapsuleFuture::PostTask([&]() mutable {
        // try {
            obtained_key = key_future.get();
            // success_callback(*obtained_key, handle_error);
        // } catch (const std::exception& e) {
        //     handle_error(e.what(), "");
        // }
    });
}

// AssetBundleImageKey implementation
AssetBundleImageKey::AssetBundleImageKey(std::shared_ptr<AssetBundle> bundle, const std::string& name, double scale)
    : bundle_(bundle), name_(name), scale_(scale) {}

bool AssetBundleImageKey::operator==(const AssetBundleImageKey& other) const {
    return bundle_ == other.bundle_ && name_ == other.name_ && scale_ == other.scale_;
}

size_t AssetBundleImageKey::hashCode() const {
    size_t result = 17;
    result = 31 * result + (bundle_ ? bundle_->hashCode() : 0);
    result = 31 * result + std::hash<std::string>{}(name_);
    result = 31 * result + std::hash<double>{}(scale_);
    return result;
}

std::string AssetBundleImageKey::toString() const {
    std::ostringstream oss;
    oss << "AssetBundleImageKey(bundle: " << (bundle_ ? bundle_->toString() : "null")
        << ", name: \"" << name_ << "\", scale: " << std::fixed << std::setprecision(1) << scale_ << ")";
    return oss.str();
}

// AssetBundleImageProvider implementation

std::future<AssetBundleImageKey> AssetBundleImageProvider::obtainKey(const ImageConfiguration& configuration) {
    return CapsuleFuture::PostTask<AssetBundleImageKey>([&]() {
        std::shared_ptr<AssetBundle> bundle = configuration.bundle() ? configuration.bundle() : rootBundle();
        std::string name = "default_asset";
        double scale = 1.0;
        return AssetBundleImageKey(bundle, name, scale);
    });
}

std::shared_ptr<ImageStreamCompleter> AssetBundleImageProvider::loadImage(const AssetBundleImageKey& key, DecodeCB decode) {
    // auto collector = [&]() -> std::vector<DiagnosticsNode> {
    //     return {
    //         // DiagnosticsProperty<AssetBundleImageProvider>("Image provider", this),
    //         // DiagnosticsProperty<AssetBundleImageKey>("Image key", key)
    //     };
    // };
    auto cd = loadAsync(key, [&decode](fml::RefPtr<flutter::ImmutableBuffer> buffer)->std::future<fml::RefPtr<Codec>>{ return decode(buffer, _getDefaultImageSize);});
    return std::make_shared<MultiFrameImageStreamCompleter>(
        cd,
        key.scale(),
        key.name()
        /*collector*/);
}

std::shared_ptr<ImageStreamCompleter> AssetBundleImageProvider::loadBuffer(const AssetBundleImageKey& key, DecoderBufferCallback decode) {
    // auto collector = [&]() -> std::vector<DiagnosticsNode> {
    //     return {
    //         // DiagnosticsProperty<AssetBundleImageProvider>("Image provider", this),
    //         // DiagnosticsProperty<AssetBundleImageKey>("Image key", key)
    //     };
    // };
    auto cd = loadAsync(key, [&decode](fml::RefPtr<flutter::ImmutableBuffer> buffer) {  return decode(buffer, 0, 0, true);});
    return std::make_shared<MultiFrameImageStreamCompleter>(
        cd,
        key.scale(),
        key.name()
        /*collector*/);
}

std::future<fml::RefPtr<Codec>> AssetBundleImageProvider::loadAsync(const AssetBundleImageKey& key, SimpleDecoderCallback decode) {
    auto buffer_future = key.bundle()->loadBuffer(key.name());
    auto buffer = buffer_future.get();
    return decode(buffer);
}

// ResizeImageKey implementation
ResizeImageKey::ResizeImageKey(
    const std::string& provider_cache_key,
    ResizeImagePolicy policy,
    std::optional<int> width,
    std::optional<int> height,
    bool allow_upscaling)
    : provider_cache_key_(provider_cache_key),
      policy_(policy),
      width_(width),
      height_(height),
      allow_upscaling_(allow_upscaling) {}

bool ResizeImageKey::operator==(const ResizeImageKey& other) const {
    return provider_cache_key_ == other.provider_cache_key_ &&
           policy_ == other.policy_ &&
           width_ == other.width_ &&
           height_ == other.height_ &&
           allow_upscaling_ == other.allow_upscaling_;
}

size_t ResizeImageKey::hashCode() const {
    size_t result = 17;
    result = 31 * result + std::hash<std::string>{}(provider_cache_key_);
    result = 31 * result + std::hash<int>{}(static_cast<int>(policy_));
    result = 31 * result + (width_ ? std::hash<int>{}(*width_) : 0);
    result = 31 * result + (height_ ? std::hash<int>{}(*height_) : 0);
    result = 31 * result + std::hash<bool>{}(allow_upscaling_);
    return result;
}

// ResizeImage implementation
template<typename T>
ResizeImage<T>::ResizeImage(
    std::shared_ptr<ImageProvider<T>> image_provider,
    std::optional<int> width,
    std::optional<int> height,
    ResizeImagePolicy policy,
    bool allow_upscaling)
    : image_provider_(image_provider),
      width_(width),
      height_(height),
      policy_(policy),
      allow_upscaling_(allow_upscaling) {
    assert(width_.has_value() || height_.has_value());
}
template<typename T>
std::future<ResizeImageKey> ResizeImage<T>::obtainKey(const ImageConfiguration& configuration) {
    return CapsuleFuture::PostTask<ResizeImageKey>([this, configuration]() {
        auto key_future = image_provider_->obtainKey(configuration);
        auto key = key_future.get();
        return ResizeImageKey(key, policy_, width_, height_, allow_upscaling_);
    });
}

template<typename T>
std::shared_ptr<ImageStreamCompleter> ResizeImage<T>::loadBuffer(const ResizeImageKey& key, DecoderBufferCallback decode) {
    auto decode_resize =
        [this, &decode](fml::RefPtr<flutter::ImmutableBuffer> buffer, std::optional<int> cache_width, std::optional<int> cache_height, bool allow_upscaling)->std::future<fml::RefPtr<flutter::Codec>> {
            assert(!cache_width && !cache_height && !allow_upscaling);
            return decode(buffer, width_, height_, allow_upscaling_);
        };
    auto completer = image_provider_->loadBuffer(key.providerCacheKey(), decode_resize);
    // if (!kReleaseMode) {
    //     std::ostringstream oss;
    //     oss << completer->debugLabel() << " - Resized(" << (width_ ? std::to_string(*width_) : "?") << "×" << (height_ ? std::to_string(*height_) : "?") << ")";
    //     completer->setDebugLabel(oss.str());
    // }
    configureErrorListener(completer, key);
    return completer;
}

template<typename T>
std::shared_ptr<ImageStreamCompleter> ResizeImage<T>::loadImage(const ResizeImageKey& key, DecodeCB decode) {
    auto decode_resize = [this, &key, &decode](fml::RefPtr<flutter::ImmutableBuffer> buffer, std::optional<TargetImageSizeCallback> get_target_size)->std::future<fml::RefPtr<Codec>> {
        assert(!get_target_size);
        return decode(buffer, [this, key](int intrinsic_width, int intrinsic_height) {
            switch (policy_) {
                case ResizeImagePolicy::kExact: {
                    std::optional<int> target_width = width_;
                    std::optional<int> target_height = height_;
                    if (!allow_upscaling_) {
                        if (target_width && *target_width > intrinsic_width) target_width = intrinsic_width;
                        if (target_height && *target_height > intrinsic_height) target_height = intrinsic_height;
                    }
                    return TargetImageSize(target_width, target_height);
                }
                case ResizeImagePolicy::kFit: {
                    double aspect_ratio = intrinsic_width / static_cast<double>(intrinsic_height);
                    int max_width = width_ ? *width_ : intrinsic_width;
                    int max_height = height_ ? *height_ : intrinsic_height;
                    int target_width = intrinsic_width;
                    int target_height = intrinsic_height;

                    if (target_width > max_width) {
                        target_width = max_width;
                        target_height = static_cast<int>(target_width / aspect_ratio);
                    }
                    if (target_height > max_height) {
                        target_height = max_height;
                        target_width = static_cast<int>(target_height * aspect_ratio);
                    }
                    if (allow_upscaling_) {
                        if (!width_) {
                            target_height = *height_;
                            target_width = static_cast<int>(target_height * aspect_ratio);
                        } else if (!height_) {
                            target_width = *width_;
                            target_height = static_cast<int>(target_width / aspect_ratio);
                        } else {
                            int derived_max_width = static_cast<int>(*height_ * aspect_ratio);
                            int derived_max_height = static_cast<int>(*width_ / aspect_ratio);
                            target_width = std::min(max_width, derived_max_width);
                            target_height = std::min(max_height, derived_max_height);
                        }
                    }
                    return TargetImageSize(target_width, target_height);
                }
            }
            return TargetImageSize(std::nullopt, std::nullopt); // Default case (unreachable)
        });
    };
    auto completer = image_provider_->loadImage(key.providerCacheKey(), decode_resize);
    // if (!kReleaseMode) {
    //     std::ostringstream oss;
    //     oss << completer->debugLabel() << " - Resized(" << (key.width() ? std::to_string(*key.width()) : "?") << "×" << (key.height() ? std::to_string(*key.height()) : "?") << ")";
    //     completer->setDebugLabel(oss.str());
    // }
    // configureErrorListener(completer, key);
    return completer;
}

template<typename T>
std::shared_ptr<ImageProvider<T>> ResizeImage<T>::resizeIfNeeded(std::optional<int> width, std::optional<int> height,
                                                              std::shared_ptr<ImageProvider<T>> provider) {
    if (!width || !height) {
        return std::make_shared<ResizeImage>(provider, width, height);
    }
    return provider;
}

template<typename T>
void ResizeImage<T>::configureErrorListener(std::shared_ptr<ImageStreamCompleter> completer, const ResizeImageKey& key) {
    // completer->addEphemeralErrorListener([key](const std::string& exception, const std::string& stack) {
    //     CapsuleFuture::PostTask([key]() {
    //         PaintingBinding::instance().imageCache()->evict(key.providerCacheKey());
    //     });
    // });
}

// NetworkImage implementation
NetworkImage::NetworkImage(const std::string& url, double scale, std::map<std::string, std::string> headers)
    : url_(url), scale_(scale), headers_(headers) {}

std::future<NetworkImage> NetworkImage::obtainKey(const ImageConfiguration& configuration) {
    return CapsuleFuture::PostTask<NetworkImage>([this]() { return *this; });
}

// FileImage implementation
FileImage::FileImage(const std::string& file_path, double scale)
    : file_path_(file_path), scale_(scale) {}

std::future<FileImage> FileImage::obtainKey(const ImageConfiguration& configuration) {
    return CapsuleFuture::PostTask<FileImage>([this]() { return *this; });
}

std::shared_ptr<ImageStreamCompleter> FileImage::loadImage(const FileImage& key, DecodeCB decode) {
    auto cd = loadAsync(key, [&decode](fml::RefPtr<flutter::ImmutableBuffer> buffer) { return decode(buffer, _getDefaultImageSize); });
    return std::make_shared<MultiFrameImageStreamCompleter>(
        cd,
        key.scale(),
        key.filePath());
        // [key]() -> std::vector<DiagnosticsNode> {
        //     return { ErrorDescription("Path: " + key.filePath()) };
        // });
}

std::shared_ptr<ImageStreamCompleter> FileImage::loadBuffer(const FileImage& key, DecoderBufferCallback decode) {
    auto cd = loadAsync(key, [&decode](fml::RefPtr<flutter::ImmutableBuffer> buffer) {  return decode(buffer, 0, 0,true); });
    return std::make_shared<MultiFrameImageStreamCompleter>(
        cd,
        key.scale(),
        key.filePath()
        // ,[key]() -> std::vector<DiagnosticsNode> {
        //     return { ErrorDescription("Path: " + key.filePath()) };}
        );
}

std::future<fml::RefPtr<Codec>> FileImage::loadAsync(const FileImage& key, SimpleDecoderCallback decode) {
    assert(key == *this);
    auto buffer_future = ImmutableBuffer::fromFilePath(key.filePath());
    auto buffer = buffer_future.get();
    auto codec_future = decode(buffer);
    if (buffer->length() == 0) {
        PaintingBinding::instance().imageCache()->evict(key.toString());
        // throw std::runtime_error("File is empty and cannot be loaded as an image.");
    }
    return codec_future;
}

bool FileImage::operator==(const FileImage& other) const {
    return file_path_ == other.file_path_ && scale_ == other.scale_;
}

size_t FileImage::hashCode() const {
    size_t result = 17;
    result = 31 * result + std::hash<std::string>{}(file_path_);
    result = 31 * result + std::hash<double>{}(scale_);
    return result;
}

std::string FileImage::toString() const {
    std::ostringstream oss;
    oss << "FileImage(\"" << file_path_ << "\", scale: " << std::fixed << std::setprecision(1) << scale_ << ")";
    return oss.str();
}

// MemoryImage implementation
MemoryImage::MemoryImage(const std::vector<uint8_t>& bytes, double scale)
    : bytes_(bytes), scale_(scale) {}

std::future<MemoryImage> MemoryImage::obtainKey(const ImageConfiguration& configuration) {
    return CapsuleFuture::PostTask<MemoryImage>([this]() { return *this; });
}

std::shared_ptr<ImageStreamCompleter> MemoryImage::loadImage(const MemoryImage& key, DecodeCB decode) {
    assert(key == *this);
    auto cd = loadAsync(key, [&decode](fml::RefPtr<flutter::ImmutableBuffer> buffer) { return decode(buffer, _getDefaultImageSize); });
    return std::make_shared<MultiFrameImageStreamCompleter>(
        cd,
        key.scale()
        /*"MemoryImage(" + describeIdentity(key.bytes()) + ")",
        []() -> std::vector<DiagnosticsNode> { return {}; }*/);
}

std::shared_ptr<ImageStreamCompleter> MemoryImage::loadBuffer(const MemoryImage& key, DecoderBufferCallback decode) {
    assert(key == *this);
    auto cd = loadAsync(key, [&decode](fml::RefPtr<flutter::ImmutableBuffer> buffer) {  return decode(buffer, 0, 0,true); });
    return std::make_shared<MultiFrameImageStreamCompleter>(
        cd,
        key.scale()
        /*"MemoryImage(" + describeIdentity(key.bytes()) + ")",
        []() -> std::vector<DiagnosticsNode> { return {}; }*/);
}

std::future<fml::RefPtr<Codec>> MemoryImage::loadAsync(const MemoryImage& key, SimpleDecoderCallback decode) {
    assert(key == *this);
    auto buffer_future = ImmutableBuffer::fromUint8List(bytes_);
    auto buffer = buffer_future.get();
    return decode(buffer);
}

bool MemoryImage::operator==(const MemoryImage& other) const {
    return bytes_ == other.bytes_ && scale_ == other.scale_;
}

size_t MemoryImage::hashCode() const {
    size_t result = 17;
    // result = 31 * result + std::hash<std::vector<uint8_t>>{}(bytes_);
    result = 31 * result + std::hash<double>{}(scale_);
    return result;
}

std::string MemoryImage::toString() const {
    std::ostringstream oss;
    // oss << "MemoryImage(" << describeIdentity(bytes_) << ", scale: " << std::fixed << std::setprecision(1) << scale_ << ")";
    return oss.str();
}

// ExactAssetImage implementation
ExactAssetImage::ExactAssetImage(
    const std::string& asset_name,
    double scale,
    std::shared_ptr<AssetBundle> bundle,
    const std::string& package)
    : asset_name_(asset_name), scale_(scale), bundle_(bundle), package_(package) {}

std::future<AssetBundleImageKey> ExactAssetImage::obtainKey(const ImageConfiguration& configuration) {
    return CapsuleFuture::PostTask<AssetBundleImageKey>([&]() {
        return AssetBundleImageKey(
            bundle_ ? bundle_ : (configuration.bundle() ? configuration.bundle() : rootBundle()),
            keyName(),
            scale_);
    });
}

bool ExactAssetImage::operator==(const ExactAssetImage& other) const {
    return keyName() == other.keyName() && scale_ == other.scale_ && bundle_ == other.bundle_;
}

size_t ExactAssetImage::hashCode() const {
    size_t result = 17;
    result = 31 * result + std::hash<std::string>{}(keyName());
    result = 31 * result + std::hash<double>{}(scale_);
    result = 31 * result + (bundle_ ? bundle_->hashCode() : 0);
    return result;
}

std::string ExactAssetImage::toString() const {
    std::ostringstream oss;
    oss << "ExactAssetImage(name: \"" << keyName() << "\", scale: " << std::fixed << std::setprecision(1) << scale_
        << ", bundle: " << (bundle_ ? bundle_->toString() : "null") << ")";
    return oss.str();
}

// NetworkImageLoadException implementation
NetworkImageLoadException::NetworkImageLoadException(int status_code, const std::string& uri)
    : status_code_(status_code), uri_(uri) {
    std::ostringstream oss;
    oss << "HTTP request failed, statusCode: " << status_code_ << ", " << uri_;
    message_ = oss.str();
}

std::string NetworkImageLoadException::toString() const {
    return message_;
}

std::shared_ptr<AssetBundle> rootBundle() {
    return nullptr;
}

// Explicit template instantiations
template class ImageProvider<AssetBundleImageKey>;
template class ImageProvider<ResizeImageKey>;
template class ImageProvider<NetworkImage>;
template class ImageProvider<FileImage>;
template class ImageProvider<MemoryImage>;

} // namespace keels
