#ifndef IMAGE_CACHE_H
#define IMAGE_CACHE_H

#include <unordered_map>
#include <memory>
#include <functional>
#include <optional>
#include <string>
#include <vector>
namespace keels {
class ImageStreamCompleter {
public:
    virtual ~ImageStreamCompleter() = default;
    virtual void addListener() = 0;
    virtual void removeListener() = 0;
    virtual void keepAlive() = 0;
    virtual void dispose() = 0;
};

class ImageCache {
public:
    ImageCache(int maximumSize = 1000, int maximumSizeBytes = 100 << 20);
    ~ImageCache();

    void setMaximumSize(int value);
    int getMaximumSize() const;

    void setMaximumSizeBytes(int value);
    int getMaximumSizeBytes() const;

    int getCurrentSize() const;
    int getCurrentSizeBytes() const;

    void clear();
    bool evict(const std::string& key, bool includeLive = true);
    void putIfAbsent(const std::string& key, std::function<std::shared_ptr<ImageStreamCompleter>()> loader);
    bool containsKey(const std::string& key) const;
    void clearLiveImages();

private:
    struct _PendingImage {
        std::shared_ptr<ImageStreamCompleter> completer;
        std::function<void()> listener;
    };

    struct _CachedImage {
        std::shared_ptr<ImageStreamCompleter> completer;
        int sizeBytes;
    };

    struct _LiveImage {
        std::shared_ptr<ImageStreamCompleter> completer;
        int sizeBytes;
        std::function<void()> handleRemove;
    };

    std::unordered_map<std::string, _PendingImage> _pendingImages;
    std::unordered_map<std::string, _CachedImage> _cache;
    std::unordered_map<std::string, _LiveImage> _liveImages;

    int _maximumSize;
    int _maximumSizeBytes;
    int _currentSizeBytes;

    void _touch(const std::string& key, _CachedImage image);
    void _trackLiveImage(const std::string& key, std::shared_ptr<ImageStreamCompleter> completer, int sizeBytes);
    void _checkCacheSize();
};
} // namespace keels
#endif // IMAGE_CACHE_H