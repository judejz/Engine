#ifndef IMAGE_PROVIDER_H
#define IMAGE_PROVIDER_H

#include <string>
#include <memory>
#include <optional>
#include <functional>
#include <vector>
#include <map>
#include <cassert>
#include <asio.hpp>
#include <sstream> //For to string
#include <future>

// --- Forward Declarations (Simplified Mocks) ---
namespace ui {  //Simplified ui namespace
    struct Codec {};
    class ImmutableBuffer{
      public:
        static std::unique_ptr<ImmutableBuffer> fromFilePath(const std::string& path);
        static std::unique_ptr<ImmutableBuffer> fromUint8List(const std::vector<uint8_t>& data);
         virtual ~ImmutableBuffer() = default;
        virtual std::unique_ptr<ImmutableBuffer> clone() const = 0;
    };
    struct TargetImageSize{
      std::optional<int> width;
      std::optional<int> height;
    };
     using TargetImageSizeCallback = std::function<TargetImageSize(int intrinsicWidth, int intrinsicHeight)>;

}
class AssetBundle;
class ImageStream;
class ImageStreamCompleter;
class MultiFrameImageStreamCompleter; // Forward declaration
class ImageCache; // Forward declaration
class ImageCacheStatus;
class AssetBundleImageKey; // Forward declaration
class DiagnosticsNode;
class FlutterError; // Simplifed
class ImageConfiguration;
class ResizeImageKey;

// --- Enums (Simplified) ---

enum class TextDirection {
    ltr,
    rtl,
};

enum class TargetPlatform {
    android,
    iOS,
    fuchsia,
    linux,
    macOS,
    windows,
};
// --- Structs (Simplified) ---

struct Size {
    double width;
    double height;
     bool operator==(const Size& other) const {
        return width == other.width && height == other.height;
    }
};

// --- Callbacks (using std::function) ---
using DecoderBufferCallback = std::function<std::optional<std::shared_ptr<ui::Codec>>(const std::unique_ptr<ui::ImmutableBuffer>&, std::optional<int>, std::optional<int>, bool)>;
using ImageDecoderCallback = std::function<std::optional<std::shared_ptr<ui::Codec>>(const std::unique_ptr<ui::ImmutableBuffer>&, std::optional<ui::TargetImageSizeCallback> getTargetSize)>;
using ImageErrorListener = std::function<void(const std::string&, const std::string&)>; // Simplified error handling
template <typename T>
using KeyAndErrorHandlerCallback<T> = std::function<void(T, ImageErrorListener)>;
template <typename T>
using AsyncKeyErrorHandler<T> = std::function<void(std::optional<T>, const std::string&, const std::string&)>;
// --- ObtainKeyCallback ---
template <typename T>
using ObtainKeyCallback = std::function<void(std::optional<T>)>;

// --- ImageConfiguration ---
class ImageConfiguration {
public:
    ImageConfiguration(std::shared_ptr<AssetBundle> bundle = nullptr,
                       std::optional<double> devicePixelRatio = std::nullopt,
                       std::optional<std::string> locale = std::nullopt, // Simplified Locale
                       std::optional<TextDirection> textDirection = std::nullopt,
                       std::optional<Size> size = std::nullopt,
                       std::optional<TargetPlatform> platform = std::nullopt);

    ImageConfiguration copyWith(std::optional<std::shared_ptr<AssetBundle>> bundle = std::nullopt,
                                std::optional<double> devicePixelRatio = std::nullopt,
                                std::optional<std::string> locale = std::nullopt,
                                std::optional<TextDirection> textDirection = std::nullopt,
                                std::optional<Size> size = std::nullopt,
                                std::optional<TargetPlatform> platform = std::nullopt) const;

    std::shared_ptr<AssetBundle> getBundle() const { return bundle_; }
    std::optional<double> getDevicePixelRatio() const { return devicePixelRatio_; }
    std::optional<std::string> getLocale() const { return locale_; }  // Simplified
    std::optional<TextDirection> getTextDirection() const { return textDirection_; }
    std::optional<Size> getSize() const { return size_; }
    std::optional<TargetPlatform> getPlatform() const { return platform_; }


    bool operator==(const ImageConfiguration& other) const;
    bool operator!=(const ImageConfiguration& other) const;

    std::string toString() const;
    static const ImageConfiguration empty;

private:
    std::shared_ptr<AssetBundle> bundle_;
    std::optional<double> devicePixelRatio_;
    std::optional<std::string> locale_; // Simplified Locale
    std::optional<TextDirection> textDirection_;
    std::optional<Size> size_;
    std::optional<TargetPlatform> platform_;
};

// --- ImageProvider ---

template <typename T>
class ImageProvider {
public:
    virtual ~ImageProvider() = default;

    ImageStream resolve(const ImageConfiguration& configuration);

    virtual std::shared_ptr<ImageStream> createStream(const ImageConfiguration& configuration) {
        return std::make_shared<ImageStream>(); // Default implementation
    }
    std::shared_ptr<ImageCache> imageCache; //Replace with singleton

    std::future<std::optional<ImageCacheStatus>> obtainCacheStatus(const ImageConfiguration& configuration, ImageErrorListener handleError = nullptr);

    virtual void obtainKey(asio::io_context& io_context, const ImageConfiguration& configuration, ObtainKeyCallback<T> callback) = 0; // =0 makes it pure virtual

    virtual std::shared_ptr<ImageStreamCompleter> loadImage(T key, ImageDecoderCallback decode)
    {
        return std::make_shared<ImageStreamCompleter>();
    }

    std::string toString() const;

protected:
    //Methods which have deprecated annotations are not implemented, as the spec says.

    void resolveStreamForKey(const ImageConfiguration& configuration,
                              std::shared_ptr<ImageStream> stream,
                              const T& key,
                              ImageErrorListener handleError);
    template <typename U>
    void _createErrorHandlerAndKey(const ImageConfiguration& configuration,
                                   KeyAndErrorHandlerCallback<U> successCallback,
                                   AsyncKeyErrorHandler<U> errorCallback);
private:

};

// --- AssetImage (and related classes) ---

// Forward declarations (for dependencies within image_provider.h)

class AssetBundleImageProvider : public ImageProvider<AssetBundleImageKey> {
public:
   virtual ~AssetBundleImageProvider() = default;
    std::shared_ptr<ImageStreamCompleter> loadImage(AssetBundleImageKey key, ImageDecoderCallback decode) override;
};

class AssetImage : public AssetBundleImageProvider {
public:
    AssetImage(const std::string& assetName,
           std::shared_ptr<AssetBundle> bundle = nullptr,
           const std::optional<std::string>& package = std::nullopt);
    ~AssetImage() = default; //Ensure it's destructible

    const std::string& getAssetName() const;
    std::string getKeyName() const;
    std::shared_ptr<AssetBundle> getBundle() const;
    const std::optional<std::string>& getPackage() const;

   void obtainKey(asio::io_context& io_context, const ImageConfiguration& configuration, ObtainKeyCallback<AssetBundleImageKey> callback) override;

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
// --- ResizeImage and related classes ---
enum class ResizeImagePolicy {
    exact,
    fit,
};
struct ResizeImageKey {
  // Add necessary fields to uniquely identify a resized image.
  // This is an example, adjust based on your actual requirements.
  std::shared_ptr<AssetBundleImageKey> wrappedKey; // Key of the wrapped provider
  ResizeImagePolicy policy;
  std::optional<int> width;
  std::optional<int> height;
  bool allowUpscaling;

    ResizeImageKey(
        std::shared_ptr<AssetBundleImageKey> wrappedKey,
        ResizeImagePolicy policy,
        std::optional<int> width,
        std::optional<int> height,
        bool allowUpscaling
        ) : wrappedKey(wrappedKey) , policy(policy), width(width), height(height), allowUpscaling(allowUpscaling) {}

    bool operator==(const ResizeImageKey& other) const {
        // Compare all relevant fields
        return wrappedKey == other.wrappedKey &&
               policy == other.policy &&
               width == other.width &&
               height == other.height &&
               allowUpscaling == other.allowUpscaling;
    }
};
class ResizeImage : public ImageProvider<ResizeImageKey> {
public:

    ResizeImage(asio::io_context& io_context, std::shared_ptr<ImageProvider<AssetBundleImageKey>> imageProvider, std::optional<int> width = std::nullopt,
                std::optional<int> height= std::nullopt, ResizeImagePolicy policy = ResizeImagePolicy::exact,
                bool allowUpscaling = false);
    ~ResizeImage() = default;

   void obtainKey(asio::io_context& io_context, const ImageConfiguration& configuration, ObtainKeyCallback<ResizeImageKey> callback) override;
    std::shared_ptr<ImageStreamCompleter> loadImage(ResizeImageKey key, ImageDecoderCallback decode) override;
private:
    void _configureErrorListener(const std::shared_ptr<ImageStreamCompleter>& completer, const ResizeImageKey& key);
    asio::io_context& io_context_; // Add io_context_
public:
    std::shared_ptr<ImageProvider<AssetBundleImageKey>> imageProvider;
    std::optional<int> width;
    std::optional<int> height;
    ResizeImagePolicy policy;
    bool allowUpscaling;

};

// --- NetworkImage (Abstract Base Class) ---

class NetworkImage : public ImageProvider<NetworkImage> { // Note: T is NetworkImage itself
public:
    // Define pure virtual functions to enforce implementation in derived classes.
     NetworkImage(const std::string& url, double scale = 1.0, std::optional<std::map<std::string, std::string>> headers = std::nullopt)
     : url_(url), scale_(scale), headers_(headers){}
    virtual const std::string& getUrl() const = 0;
    virtual double getScale() const = 0;
    virtual const std::optional<std::map<std::string, std::string>>& getHeaders() const = 0;
    std::shared_ptr<ImageStreamCompleter> loadImage(NetworkImage key, ImageDecoderCallback decode) override=0;

    void obtainKey(asio::io_context& io_context, const ImageConfiguration& configuration, ObtainKeyCallback<NetworkImage> callback) override
    {
        // The key *is* the NetworkImage instance itself.  We use asio::post to ensure consistency.
        asio::post(io_context, [callback, this]() {
            callback(*this); // Directly call the callback with a copy of *this.
        });
    }

     bool operator==(const NetworkImage& other) const {

        return getUrl() == other.getUrl() && getScale() == other.getScale(); // Simplified
    }
    bool operator!=(const NetworkImage& other) const { return !(*this == other); }
      std::string toString() const {
        return "NetworkImage(url: " + getUrl() + ", scale: " + std::to_string(getScale()) +")"; // Simplified
    }
private:
    std::string url_;
    double scale_;
    std::optional<std::map<std::string,std::string>> headers_;
};

// --- FileImage ---
class FileImage : public ImageProvider<FileImage> {
public:
    FileImage(const std::string& filePath,  double scale = 1.0);
    ~FileImage() = default; // Add a destructor

   void obtainKey(asio::io_context& io_context, const ImageConfiguration& configuration, ObtainKeyCallback<FileImage> callback) override;
    std::shared_ptr<ImageStreamCompleter> loadImage(FileImage key, ImageDecoderCallback decode) override;

    bool operator==(const FileImage& other) const;
    bool operator!=(const FileImage& other) const;
    std::string toString() const;
    std::string getFilePath() const {return filePath_;}
    double getScale() const {return scale_;}
private:
    std::string filePath_;
    double scale_;
};

// --- MemoryImage ---

class MemoryImage : public ImageProvider<MemoryImage> {
public:
    MemoryImage(const std::vector<uint8_t>& bytes, double scale = 1.0);
    ~MemoryImage() = default;
    void obtainKey(asio::io_context& io_context, const ImageConfiguration& configuration, ObtainKeyCallback<MemoryImage> callback) override;
    std::shared_ptr<ImageStreamCompleter> loadImage(MemoryImage key, ImageDecoderCallback decode) override;
    bool operator==(const MemoryImage& other) const;
    bool operator!=(const MemoryImage& other) const;
     std::string toString() const;
    const std::vector<uint8_t>& getBytes() const { return bytes_;}
    double getScale() const{return scale_;}

private:
    std::vector<uint8_t> bytes_;
    double scale_;
};
// --- ExactAssetImage ---
class ExactAssetImage : public AssetBundleImageProvider {
public:
    ExactAssetImage(const std::string& assetName,
                    double scale = 1.0,
                    std::shared_ptr<AssetBundle> bundle = nullptr,
                    const std::optional<std::string>& package = std::nullopt);

    const std::string& getAssetName() const;
    std::string getKeyName() const;
    double getScale() const;
    std::shared_ptr<AssetBundle> getBundle() const;
    const std::optional<std::string>& getPackage() const;

   void obtainKey(asio::io_context& io_context, const ImageConfiguration& configuration, ObtainKeyCallback<AssetBundleImageKey> callback) override;

    bool operator==(const ExactAssetImage& other) const;
    bool operator!=(const ExactAssetImage& other) const;

    std::string toString() const;

private:
    std::string assetName_;
    std::string keyName_;
    double scale_;
    std::shared_ptr<AssetBundle> bundle_;
    std::optional<std::string> package_;
};

// --- Error Handling (Simplified) ---

class FlutterError { // Extremely simplified
public:
    static void reportError(const std::string& context, const std::string& message) {
        std::cerr << "FlutterError: " << context << ": " << message << std::endl;
    }
};
#endif // IMAGE_PROVIDER_H