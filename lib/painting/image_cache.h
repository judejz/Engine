#ifndef FLUTTER_LIB_PAINTING_IMAGE_CACHE_H_
#define FLUTTER_LIB_PAINTING_IMAGE_CACHE_H_

#include <memory>
#include <map>
#include <string>
#include <functional>
#include <unordered_map>

#include "flutter/lib/foundation/memory_allocations.h"
namespace keels {
// Forward declarations
class ImageStreamCompleter;
class ImageStreamCompleterHandle;
class ImageInfo;
class ImageStreamListener;
class TimelineTask;

class _CachedImage;
class ImageCacheStatus;
class _LiveImage;
class _PendingImage;

constexpr int64_t _kDefaultSize = 1000;
constexpr int64_t _kDefaultSizeBytes = 100 << 20; // 100 MiB

class ImageCache {
public:
    ImageCache();
    ~ImageCache();

    int64_t getMaximumSize() const { return _maximumSize; }
    void setMaximumSize(int64_t value);

    size_t getCurrentSize() const;

    int64_t getMaximumSizeBytes() const { return _maximumSizeBytes; }
    void setMaximumSizeBytes(int64_t value);

    int64_t getCurrentSizeBytes() const {return _currentSizeBytes;}

    void clear();
    bool evict(const std::string& key, bool includeLive = true);
    void _touch(const std::string& key, std::shared_ptr<_CachedImage> image, std::shared_ptr<TimelineTask> timelineTask);
    void _trackLiveImage(const std::string& key, std::shared_ptr<ImageStreamCompleter> completer, const std::optional<int64_t> &sizeBytes);
    // image_cache.h
std::shared_ptr<ImageStreamCompleter> putIfAbsent(const std::string& key, std::function<std::shared_ptr<ImageStreamCompleter>()> loader, std::function<void(const std::string&, const std::string*)> onError = nullptr);
    ImageCacheStatus statusForKey(const std::string& key) const;
    bool containsKey(const std::string& key) const;
    int getLiveImageCount() const;
    int getPendingImageCount() const;
    void clearLiveImages();
    void _checkCacheSize(std::shared_ptr<TimelineTask> timelineTask);

private:
    std::unordered_map<std::string, std::shared_ptr<_PendingImage>> _pendingImages;
    std::unordered_map<std::string, std::shared_ptr<_CachedImage>> _cache;
    std::unordered_map<std::string, std::shared_ptr<_LiveImage>> _liveImages;
    int64_t _maximumSize;
    int64_t _maximumSizeBytes;
    int64_t _currentSizeBytes;
};

class ImageCacheStatus {
public:
    ImageCacheStatus(bool pending = false, bool keepAlive = false, bool live = false);
    bool operator==(const ImageCacheStatus& other) const;
    int getHashCode() const;
    std::string toString() const;

    bool pending;
    bool keepAlive;
    bool live;
    bool tracked() const;
    bool untracked() const;
};

class _CachedImageBase {
public:
    _CachedImageBase(std::shared_ptr<ImageStreamCompleter> completer, const std::optional<int64_t> &sizeBytes=std::nullopt);
    virtual ~_CachedImageBase();
    virtual void dispose();

public:
    std::shared_ptr<ImageStreamCompleter> getCompleter() const;
    const std::optional<int64_t> &getSizeBytes() const {return sizeBytes_;}
    void callDispose();
    void setSizeBytes(int64_t size) { sizeBytes_ = size; }
    void setHandle(std::shared_ptr<ImageStreamCompleterHandle> handle) { this->handle = handle; }

protected:
    std::shared_ptr<ImageStreamCompleter> completer_;
    std::optional<int64_t> sizeBytes_;
    std::shared_ptr<ImageStreamCompleterHandle> handle;
};

class _CachedImage : public _CachedImageBase {
public:
    _CachedImage(std::shared_ptr<ImageStreamCompleter> completer, const std::optional<int64_t> &sizeBytes = std::nullopt);
};

class _LiveImage : public _CachedImageBase {
public:
    _LiveImage(std::shared_ptr<ImageStreamCompleter> completer, std::function<void()> handleRemove, const std::optional<int64_t>& sizeBytes = std::nullopt);
    ~_LiveImage();
    void dispose() override;

private:
    std::function<void()> _handleRemove;
};

class _PendingImage {
public:
    _PendingImage(std::shared_ptr<ImageStreamCompleter> completer, std::shared_ptr<ImageStreamListener> listener);
    void removeListener();
    std::shared_ptr<ImageStreamCompleter> getCompleter() const;

private:
    std::shared_ptr<ImageStreamCompleter> completer;
    std::shared_ptr<ImageStreamListener> listener;
};
} // namespace keels
#endif // IMAGE_CACHE_G_H