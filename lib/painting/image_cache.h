#ifndef IMAGE_CACHE_G_H
#define IMAGE_CACHE_G_H

#include <memory>
#include <map>
#include <string>
#include <functional>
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

const int _kDefaultSize = 1000;
const int _kDefaultSizeBytes = 100 << 20; // 100 MiB

class ImageCache {
public:
    ImageCache();
    ~ImageCache();

    int getMaximumSize() const;
    void setMaximumSize(int value);

    int getCurrentSize() const;

    int getMaximumSizeBytes() const;
    void setMaximumSizeBytes(int value);

    int getCurrentSizeBytes() const;

    void clear();
    bool evict(const std::string& key, bool includeLive = true);
    void _touch(const std::string& key, std::shared_ptr<_CachedImage> image, std::shared_ptr<TimelineTask> timelineTask);
    void _trackLiveImage(const std::string& key, std::shared_ptr<ImageStreamCompleter> completer, int* sizeBytes);
    // image_cache.h
std::shared_ptr<ImageStreamCompleter> putIfAbsent(const std::string& key, std::function<std::shared_ptr<ImageStreamCompleter>()> loader, std::function<void(const std::string&, const std::string*)> onError = nullptr);
    ImageCacheStatus statusForKey(const std::string& key) const;
    bool containsKey(const std::string& key) const;
    int getLiveImageCount() const;
    int getPendingImageCount() const;
    void clearLiveImages();
    void _checkCacheSize(std::shared_ptr<TimelineTask> timelineTask);

private:
    std::map<std::string, std::shared_ptr<_PendingImage>> _pendingImages;
    std::map<std::string, std::shared_ptr<_CachedImage>> _cache;
    std::map<std::string, std::shared_ptr<_LiveImage>> _liveImages;
    size_t _maximumSize;
    int _maximumSizeBytes;
    int _currentSizeBytes;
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
    _CachedImageBase(std::shared_ptr<ImageStreamCompleter> completer, int* sizeBytes = nullptr);
    virtual ~_CachedImageBase();
    virtual void dispose();

public:
    std::shared_ptr<ImageStreamCompleter> getCompleter() const;
    int* getSizeBytes() const;
    void callDispose();
    void setSizeBytes(int* size) { sizeBytes_ = size; }
    void setHandle(std::shared_ptr<ImageStreamCompleterHandle> handle) { this->handle = handle; }

protected:
    std::shared_ptr<ImageStreamCompleter> completer_;
    int* sizeBytes_;
    std::shared_ptr<ImageStreamCompleterHandle> handle;
};

class _CachedImage : public _CachedImageBase {
public:
    _CachedImage(std::shared_ptr<ImageStreamCompleter> completer, int* sizeBytes = nullptr);
};

class _LiveImage : public _CachedImageBase {
public:
    _LiveImage(std::shared_ptr<ImageStreamCompleter> completer, std::function<void()> handleRemove, int* sizeBytes = nullptr);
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