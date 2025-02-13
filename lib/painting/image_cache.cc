#include "image_cache.g"

#include <iostream>
#include <cassert>
#include <algorithm>
#include <vector>

// Assuming these classes are defined elsewhere or will be defined later
class ImageStreamCompleter {
public:
    void addOnLastListenerRemovedCallback(std::function<void()> callback) {
        // Placeholder implementation
    }
    void removeOnLastListenerRemovedCallback(std::function<void()> callback) {
        // Placeholder implementation
    }
    void addListener(std::shared_ptr<ImageStreamListener> listener) {
        // Placeholder implementation
    }
    void removeListener(std::shared_ptr<ImageStreamListener> listener) {
        // Placeholder implementation
    }
};

class ImageStreamCompleterHandle {};
class ImageInfo {
public:
    int sizeBytes;
};
class VoidCallback {};
class ImageStreamListener {};
class TimelineTask {};
class FlutterMemoryAllocations {};
class Duration {};

bool kReleaseMode = false;
bool kFlutterMemoryAllocationsEnabled = false;

// ImageCache methods
ImageCache::ImageCache()
    : _maximumSize(_kDefaultSize),
      _maximumSizeBytes(_kDefaultSizeBytes),
      _currentSizeBytes(0) {}

ImageCache::~ImageCache() {}

int ImageCache::getMaximumSize() const {
    return _maximumSize;
}

void ImageCache::setMaximumSize(int value) {
    assert(value >= 0);
    if (value == _maximumSize) {
        return;
    }
    std::shared_ptr<TimelineTask> debugTimelineTask;
    if (!kReleaseMode) {
        // Placeholder for TimelineTask implementation
        // debugTimelineTask = std::make_shared<TimelineTask>();
        // debugTimelineTask->start("ImageCache.setMaximumSize", {{"value", std::to_string(value)}});
    }
    _maximumSize = value;
    if (_maximumSize == 0) {
        clear();
    } else {
        _checkCacheSize(debugTimelineTask);
    }
    if (!kReleaseMode) {
        // debugTimelineTask->finish();
    }
}

int ImageCache::getCurrentSize() const {
    return _cache.size();
}

int ImageCache::getMaximumSizeBytes() const {
    return _maximumSizeBytes;
}

void ImageCache::setMaximumSizeBytes(int value) {
    assert(value >= 0);
    if (value == _maximumSizeBytes) {
        return;
    }
    std::shared_ptr<TimelineTask> debugTimelineTask;
    if (!kReleaseMode) {
        // Placeholder for TimelineTask implementation
        // debugTimelineTask = std::make_shared<TimelineTask>();
        // debugTimelineTask->start("ImageCache.setMaximumSizeBytes", {{"value", std::to_string(value)}});
    }
    _maximumSizeBytes = value;
    if (_maximumSizeBytes == 0) {
        clear();
    } else {
        _checkCacheSize(debugTimelineTask);
    }
    if (!kReleaseMode) {
        // debugTimelineTask->finish();
    }
}

int ImageCache::getCurrentSizeBytes() const {
    return _currentSizeBytes;
}

void ImageCache::clear() {
    if (!kReleaseMode) {
        // Placeholder for Timeline.instantSync implementation
        // Timeline.instantSync("ImageCache.clear", {
        //     {"pendingImages", std::to_string(_pendingImages.size())},
        //     {"keepAliveImages", std::to_string(_cache.size())},
        //     {"liveImages", std::to_string(_liveImages.size())},
        //     {"currentSizeInBytes", std::to_string(_currentSizeBytes)}
        // });
    }
    for (auto& pair : _cache) {
        pair.second->dispose();
    }
    _cache.clear();
    for (auto& pair : _pendingImages) {
        pair.second->removeListener();
    }
    _pendingImages.clear();
    _currentSizeBytes = 0;
}

bool ImageCache::evict(const std::string& key, bool includeLive) {
    if (includeLive) {
        auto it = _liveImages.find(key);
        if (it != _liveImages.end()) {
            it->second->dispose();
            _liveImages.erase(it);
        }
    }
    auto pendingIt = _pendingImages.find(key);
        // Placeholder for TimelineTask implementation
        // debugTimelineTask = std::make_shared<TimelineTask>();
        // debugTimelineTask->start("ImageCache.setMaximumSize", {{"value", std::to_string(value)}});
    }
    _maximumSize = value;
    if (_maximumSize == 0) {
        clear();
    } else {
        _checkCacheSize(debugTimelineTask);
    }
    if (!kReleaseMode) {
        // debugTimelineTask->finish();
    }
}

int ImageCache::getCurrentSize() const {
    return _cache.size();
}

int ImageCache::getMaximumSizeBytes() const {
    return _maximumSizeBytes;
}

void ImageCache::setMaximumSizeBytes(int value) {
    assert(value >= 0);
    if (value == _maximumSizeBytes) {
        return;
    }
    std::shared_ptr<TimelineTask> debugTimelineTask;
    if (!kReleaseMode) {
        // Placeholder for TimelineTask implementation
        // debugTimelineTask = std::make_shared<TimelineTask>();
        // debugTimelineTask->start("ImageCache.setMaximumSizeBytes", {{"value", std::to_string(value)}});
    }
    _maximumSizeBytes = value;
    if (_maximumSizeBytes == 0) {
        clear();
    } else {
        _checkCacheSize(debugTimelineTask);
    }
    if (!kReleaseMode) {
        // debugTimelineTask->finish();
    }
}

int ImageCache::getCurrentSizeBytes() const {
    return _currentSizeBytes;
}

void ImageCache::clear() {
    if (!kReleaseMode) {
        // Placeholder for Timeline.instantSync implementation
        // Timeline.instantSync("ImageCache.clear", {
        //     {"pendingImages", std::to_string(_pendingImages.size())},
        //     {"keepAliveImages", std::to_string(_cache.size())},
        //     {"liveImages", std::to_string(_liveImages.size())},
        //     {"currentSizeInBytes", std::to_string(_currentSizeBytes)}
        // });
    }
    for (auto& pair : _cache) {
        pair.second->dispose();
    }
    _cache.clear();
    for (auto& pair : _pendingImages) {
        pair.second->removeListener();
    }
    _pendingImages.clear();
    _currentSizeBytes = 0;
}

bool ImageCache::evict(const std::string& key, bool includeLive) {
    if (includeLive) {
        auto it = _liveImages.find(key);
        if (it != _liveImages.end()) {
            it->second->dispose();
            _liveImages.erase(it);
        }
    }
    auto pendingIt = _pendingImages.find(key);
    if (pendingIt != _pendingImages.end()) {
        if (!kReleaseMode) {
            // Placeholder for Timeline.instantSync implementation
            // Timeline.instantSync("ImageCache.evict", {{"type", "pending"}});
        }
        pendingIt->second->removeListener();
        _pendingImages.erase(pendingIt);
        return true;
    }
    auto cacheIt = _cache.find(key);
    if (cacheIt != _cache.end()) {
        if (!kReleaseMode) {
            // Placeholder for Timeline.instantSync implementation
            // Timeline.instantSync("ImageCache.evict", {{"type", "keepAlive"}, {"sizeInBytes", std::to_string(*(cacheIt->second->getSizeBytes()))}});
        }
        _currentSizeBytes -= *(cacheIt->second->getSizeBytes());
        cacheIt->second->dispose();
        _cache.erase(cacheIt);
        return true;
    }
    if (!kReleaseMode) {
        // Placeholder for Timeline.instantSync implementation
        // Timeline.instantSync("ImageCache.evict", {{"type", "miss"}});
    }
    return false;
}

void ImageCache::_touch(const std::string& key, std::shared_ptr<_CachedImage> image, std::shared_ptr<TimelineTask> timelineTask) {
    if (image->getSizeBytes() != nullptr && *(image->getSizeBytes()) <= _maximumSizeBytes && _maximumSize > 0) {
        _currentSizeBytes += *(image->getSizeBytes());
        _cache[key] = image;
        _checkCacheSize(timelineTask);
    } else {
        image->dispose();
    }
}

void ImageCache::_trackLiveImage(const std::string& key, std::shared_ptr<ImageStreamCompleter> completer, int* sizeBytes) {
    auto it = _liveImages.find(key);
    if (it == _liveImages.end()) {
        auto liveImage = std::make_shared<_LiveImage>(completer, [this, key]() {
            _liveImages.erase(key);
        }, sizeBytes);
        _liveImages[key] = liveImage;
    } else {
        if (sizeBytes != nullptr) {
            it->second->sizeBytes = sizeBytes;
        }
    }
}

std::shared_ptr<ImageStreamCompleter> ImageCache::putIfAbsent(const std::string& key, std::function<std::shared_ptr<ImageStreamCompleter>()> loader, std::function<void(const std::string&, const std::string*)> onError) {
    std::shared_ptr<TimelineTask> debugTimelineTask;
    if (!kReleaseMode) {
        // Placeholder for TimelineTask implementation
        // debugTimelineTask = std::make_shared<TimelineTask>();
        // debugTimelineTask->start("ImageCache.putIfAbsent", {{"key", key}});
    }
    auto pendingIt = _pendingImages.find(key);
    if (pendingIt != _pendingImages.end()) {
        if (!kReleaseMode) {
            // debugTimelineTask->finish({{"result", "pending"}});
        }
        return pendingIt->second->getCompleter();
    }
    auto cacheIt = _cache.find(key);
    if (cacheIt != _cache.end()) {
        if (!kReleaseMode) {
            // debugTimelineTask->finish({{"result", "keepAlive"}});
        }
        _trackLiveImage(key, cacheIt->second->getCompleter(), cacheIt->second->getSizeBytes());
        _cache[key] = cacheIt->second;
        return cacheIt->second->getCompleter();
    }
    auto liveIt = _liveImages.find(key);
    if (liveIt != _liveImages.end()) {
        _touch(key, std::make_shared<_CachedImage>(liveIt->second->getCompleter(), liveIt->second->getSizeBytes()), debugTimelineTask);
        if (!kReleaseMode) {
            // debugTimelineTask->finish({{"result", "keepAlive"}});
        }
        return liveIt->second->getCompleter();
    }
    std::shared_ptr<ImageStreamCompleter> result;
    try {
        result = loader();
        _trackLiveImage(key, result, nullptr);
    } catch (const std::exception& e) {
        if (!kReleaseMode) {
            // debugTimelineTask->finish({{"result", "error"}, {"error", e.what()}});
        }
        if (onError != nullptr) {
            onError(e.what(), "");
            return nullptr;
        } else {
            throw;
        }
    }
    if (!kReleaseMode) {
        // debugTimelineTask->start("listener");
    }
    bool listenedOnce = false;
    bool trackPendingImage = _maximumSize > 0 && _maximumSizeBytes > 0;
    std::shared_ptr<_PendingImage> pendingImage;
    auto listener = [this, &amp;key, &amp;result, &amp;trackPendingImage, &amp;debugTimelineTask, &amp;listenedOnce](std::shared_ptr<ImageInfo> info, bool syncCall) {
        int* sizeBytes = nullptr;
        if (info != nullptr) {
            sizeBytes = new int(info->sizeBytes);
            info.reset(); // Assuming info is a smart pointer
        }
        auto image = std::make_shared<_CachedImage>(result, sizeBytes);
        _trackLiveImage(key, result, sizeBytes);
        if (trackPendingImage) {
            _touch(key, image, debugTimelineTask);
        } else {
            image->dispose();
        }
        _pendingImages.erase(key);
        if (!listenedOnce) {
            pendingImage->removeListener();
        }
        if (!kReleaseMode &amp;&amp; !listenedOnce) {
            // debugTimelineTask->finish({{"syncCall", std::to_string(syncCall)}, {"sizeInBytes", sizeBytes ? std::to_string(*sizeBytes) : "null"}});
            // debugTimelineTask->finish({{"currentSizeBytes", std::to_string(_currentSizeBytes)}, {"currentSize", std::to_string(getCurrentSize())}});
        }
        listenedOnce = true;
    };
    auto streamListener = std::make_shared<ImageStreamListener>(); // Assuming ImageStreamListener is a smart pointer
    pendingImage = std::make_shared<_PendingImage>(result, streamListener);
    if (trackPendingImage) {
        _pendingImages[key] = pendingImage;
    }
    result->addListener(streamListener);
    return result;
}

ImageCacheStatus ImageCache::statusForKey(const std::string& key) const {
    return ImageCacheStatus(_pendingImages.count(key) > 0, _cache.count(key) > 0, _liveImages.count(key) > 0);
}

bool ImageCache::containsKey(const std::string& key) const {
    return _pendingImages.count(key) > 0 || _cache.count(key) > 0;
}

int ImageCache::getLiveImageCount() const {
    return _liveImages.size();
}

int ImageCache::getPendingImageCount() const {
    return _pendingImages.size();
}

void ImageCache::clearLiveImages() {
    for (auto& pair : _liveImages) {
        pair.second->dispose();
    }
    _liveImages.clear();
}

void ImageCache::_checkCacheSize(std::shared_ptr<TimelineTask> timelineTask) {
    std::map<std::string, int> finishArgs;
    if (!kReleaseMode) {
        // Placeholder for TimelineTask implementation
        // timelineTask->start("checkCacheSize");
        // finishArgs["evictedKeys"] = std::vector<std::string>();
        // finishArgs["currentSize"] = getCurrentSize();
        // finishArgs["currentSizeBytes"] = getCurrentSizeBytes();
    }
    while (_currentSizeBytes > _maximumSizeBytes || _cache.size() > _maximumSize) {
        auto key = _cache.begin()->first;
        auto image = _cache[key];
        _currentSizeBytes -= *(image->getSizeBytes());
        image->dispose();
        _cache.erase(key);
        if (!kReleaseMode) {
            // finishArgs["evictedKeys"].push_back(key);
        }
    }
    if (!kReleaseMode) {
        // finishArgs["endSize"] = getCurrentSize();
        // finishArgs["endSizeBytes"] = getCurrentSizeBytes();
        // timelineTask->finish(finishArgs);
    }
    assert(_currentSizeBytes >= 0);
    assert(_cache.size() <= _maximumSize);
    assert(_currentSizeBytes <= _maximumSizeBytes);
}

// ImageCacheStatus methods
ImageCacheStatus::ImageCacheStatus(bool pending, bool keepAlive, bool live)
    : pending(pending), keepAlive(keepAlive), live(live) {
    assert(!pending || !keepAlive);
}

bool ImageCacheStatus::operator==(const ImageCacheStatus& other) const {
    return other.pending == pending &amp;&amp; other.keepAlive == keepAlive &amp;&amp; other.live == live;
}

int ImageCacheStatus::getHashCode() const {
    return std::hash<bool>{}(pending) ^ std::hash<bool>{}(keepAlive) ^ std::hash<bool>{}(live);
}

std::string ImageCacheStatus::toString() const {
    return "ImageCacheStatus(pending: " + std::to_string(pending) + ", live: " + std::to_string(live) + ", keepAlive: " + std::to_string(keepAlive) + ")";
}

bool ImageCacheStatus::tracked() const {
    return pending || keepAlive || live;
}

bool ImageCacheStatus::untracked() const {
    return !pending &amp;&amp; !keepAlive &amp;&amp; !live;
}

// _CachedImageBase methods
_CachedImageBase::_CachedImageBase(std::shared_ptr<ImageStreamCompleter> completer, int* sizeBytes)
    : completer(completer), sizeBytes(sizeBytes) {
    // Placeholder for FlutterMemoryAllocations implementation
    // if (kFlutterMemoryAllocationsEnabled) {
    //     FlutterMemoryAllocations::instance().dispatchObjectCreated(
    //         "package:flutter/painting.dart",
    //         "_CachedImageBase",
    //         this
    //     );
    // }
}

_CachedImageBase::~_CachedImageBase() {
    dispose();
}

void _CachedImageBase::dispose() {
    assert(handle != nullptr);
    // Placeholder for FlutterMemoryAllocations implementation
    // if (kFlutterMemoryAllocationsEnabled) {
    //     FlutterMemoryAllocations::instance().dispatchObjectDisposed(this);
    // }
    // Give any interested parties a chance to listen to the stream before we
    // potentially dispose it.
    SchedulerBinding::instance().addPostFrameCallback([this](const Duration&amp; timeStamp) {
        assert(handle != nullptr);
        handle.reset();
    }, "CachedImage.disposeHandle");
}

std::shared_ptr<ImageStreamCompleter> _CachedImageBase::getCompleter() const {
    return completer;
}

int* _CachedImageBase::getSizeBytes() const {
    return sizeBytes;
}

// _CachedImage methods
_CachedImage::_CachedImage(std::shared_ptr<ImageStreamCompleter> completer, int* sizeBytes)
    : _CachedImageBase(completer, sizeBytes) {}

// _LiveImage methods
_LiveImage::_LiveImage(std::shared_ptr<ImageStreamCompleter> completer, std::function<void()> handleRemove, int* sizeBytes)
    : _CachedImageBase(completer, sizeBytes), _handleRemove(handleRemove) {
    completer->addOnLastListenerRemovedCallback(_handleRemove);
}

_LiveImage::~_LiveImage() {
    dispose();
}

void _LiveImage::dispose() {
    completer->removeOnLastListenerRemovedCallback(_handleRemove);
    _CachedImageBase::dispose();
}

// _PendingImage methods
_PendingImage::_PendingImage(std::shared_ptr<ImageStreamCompleter> completer, std::shared_ptr<ImageStreamListener> listener)
    : completer(completer), listener(listener) {}

void _PendingImage::removeListener() {
    completer->removeListener(listener);
}

// Constants
const int _kDefaultSize = 1000;
const int _kDefaultSizeBytes = 100 << 20; // 100 MiB

// Placeholder for SchedulerBinding
class SchedulerBinding {
public:
    static SchedulerBinding&amp; instance() {
        static SchedulerBinding instance;
        return instance;
    }

    void addPostFrameCallback(std::function<void(const Duration&amp;)> callback, const std::string&amp; debugLabel) {
        // Placeholder implementation
    }
};

// Placeholder for FlutterMemoryAllocations
class FlutterMemoryAllocations {
public:
    static FlutterMemoryAllocations&amp; instance() {
        static FlutterMemoryAllocations instance;
        return instance;
    }

    void dispatchObjectCreated(const std::string&amp; library, const std::string&amp; className, void* object) {
        // Placeholder implementation
    }

    void dispatchObjectDisposed(void* object) {
        // Placeholder implementation
    }
};