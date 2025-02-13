#ifndef IMAGE_CACHE_ASIO_H
#define IMAGE_CACHE_ASIO_H

#include <map>
#include <memory>
#include <cstdint>
#include <functional>
#include <string>
#include <cassert>
#include <asio.hpp> // Include Asio

// Uncomment the next line to simulate release mode (no debug output)
// #define K_RELEASE_MODE

// Forward declarations (assuming you have these classes)
class ImageStreamCompleter;
class ImageStreamCompleterHandle;
class ImageStreamListener;
struct ImageInfo;

// ImageCacheStatus (using enum class for type safety)
enum class ImageCacheStatusType {
    Pending,
    KeepAlive,
    Live,
    Untracked, // Added for clarity
};

class ImageCacheStatus {
public:
    ImageCacheStatus(bool pending = false, bool keepAlive = false, bool live = false);

    bool isTracked() const;
    bool isUntracked() const;

    bool operator==(const ImageCacheStatus& other) const;
    bool operator!=(const ImageCacheStatus& other) const;

    std::string toString() const; // Simplified toString

    bool pending;
    bool keepAlive;
    bool live;
};

// Forward declare _CachedImageBase
class _CachedImageBase;

class ImageCache {
public:
    ImageCache(asio::io_context& io_context); // Now takes an io_context
    ~ImageCache();

    int getMaximumSize() const;
    void setMaximumSize(int value);

    int getCurrentSize() const;

    int getMaximumSizeBytes() const;
    void setMaximumSizeBytes(int value);

    int getCurrentSizeBytes() const;

    void clear();
    bool evict(const std::string& key, bool includeLive = true);

    std::shared_ptr<ImageStreamCompleter> putIfAbsent(
        const std::string& key,
        std::function<std::shared_ptr<ImageStreamCompleter>()> loader,
        std::function<void(const std::string&, const std::string&)> onError = nullptr // Simplified
    );

    ImageCacheStatus statusForKey(const std::string& key) const;
    bool containsKey(const std::string& key) const;

    int getLiveImageCount() const;
    int getPendingImageCount() const;

    void clearLiveImages();

private:

    void _touch(const std::string& key, std::shared_ptr<_CachedImageBase> image);
    void _trackLiveImage(const std::string& key, const std::shared_ptr<ImageStreamCompleter>& completer, std::optional<int> sizeBytes);
    void _checkCacheSize();

    asio::io_context& io_context_; // Store a reference to the io_context

    std::map<std::string, std::shared_ptr<ImageStreamCompleterHandle>> _pendingImages;
    std::map<std::string, std::shared_ptr<_CachedImageBase>> _cache;
    std::map<std::string, std::shared_ptr<_CachedImageBase>> _liveImages;

    int _maximumSize;
    int _maximumSizeBytes;
    int _currentSizeBytes;
    static constexpr int _kDefaultSize = 1000;
    static constexpr int _kDefaultSizeBytes = 100 << 20;

};

// _CachedImageBase and derived classes
class _CachedImageBase {
public:
    _CachedImageBase(asio::io_context& io_context, std::shared_ptr<ImageStreamCompleter> completer, std::optional<int> sizeBytes = std::nullopt);
    virtual ~_CachedImageBase();

    void dispose(); // Made public

protected:
    std::shared_ptr<ImageStreamCompleterHandle> handle;
    asio::io_context& io_context_; // Add io_context_

private:
    void _delayedDispose(); // Helper for delayed disposal

public: //Public for simplicity
    std::shared_ptr<ImageStreamCompleter> completer;
    std::optional<int> sizeBytes;
};

class _CachedImage : public _CachedImageBase {
public:
    _CachedImage(asio::io_context& io_context, std::shared_ptr<ImageStreamCompleter> completer, std::optional<int> sizeBytes = std::nullopt);
};

class _LiveImage : public _CachedImageBase {
public:
    _LiveImage(asio::io_context& io_context, std::shared_ptr<ImageStreamCompleter> completer, std::function<void()> handleRemove, std::optional<int> sizeBytes = std::nullopt);
    ~_LiveImage(); // Destructor

private:
    std::function<void()> _handleRemove;
};

#endif // IMAGE_CACHE_ASIO_H