#include "image_cache.h"
#include <algorithm>
#include <iostream>  // For debug output

// --- ImageCacheStatus Implementation --- (Unchanged)
namespace keels {
ImageCacheStatus::ImageCacheStatus(bool pending, bool keepAlive, bool live)
    : pending(pending), keepAlive(keepAlive), live(live) {
    assert(!pending || !keepAlive);
}

bool ImageCacheStatus::isTracked() const {
    return pending || keepAlive || live;
}

bool ImageCacheStatus::isUntracked() const {
    return !pending && !keepAlive && !live;
}
bool ImageCacheStatus::operator==(const ImageCacheStatus& other) const {
    return pending == other.pending && keepAlive == other.keepAlive && live == other.live;
}

bool ImageCacheStatus::operator!=(const ImageCacheStatus& other) const {
    return !(*this == other);
}

std::string ImageCacheStatus::toString() const {
    return "ImageCacheStatus(pending: " + std::to_string(pending) +
           ", live: " + std::to_string(live) +
           ", keepAlive: " + std::to_string(keepAlive) + ")";
}

// --- ImageCache Implementation ---

ImageCache::ImageCache(asio::io_context& io_context)
    : io_context_(io_context), _maximumSize(_kDefaultSize), _maximumSizeBytes(_kDefaultSizeBytes), _currentSizeBytes(0) {}

ImageCache::~ImageCache() {
    clear();  // Ensure resources are released
}
int ImageCache::getMaximumSize() const { return _maximumSize; }

void ImageCache::setMaximumSize(int value) {
    assert(value >= 0);
    if (value == _maximumSize) {
        return;
    }
    _maximumSize = value;
    if (_maximumSize == 0) {
        clear();
    } else {
        _checkCacheSize();
    }
}

int ImageCache::getCurrentSize() const { return _cache.size(); }
int ImageCache::getMaximumSizeBytes() const { return _maximumSizeBytes; }

void ImageCache::setMaximumSizeBytes(int value) {
    assert(value >= 0);
    if (value == _maximumSizeBytes) {
        return;
    }
    _maximumSizeBytes = value;
    if (_maximumSizeBytes == 0) {
        clear();
    } else {
        _checkCacheSize();
    }
}

int ImageCache::getCurrentSizeBytes() const { return _currentSizeBytes; }

void ImageCache::clear() {
#ifndef K_RELEASE_MODE
    std::cerr << "ImageCache.clear: pendingImages=" << _pendingImages.size()
              << ", keepAliveImages=" << _cache.size()
              << ", liveImages=" << _liveImages.size()
              << ", currentSizeInBytes=" << _currentSizeBytes << std::endl;
#endif
    for (auto& pair : _cache) {
        pair.second->dispose();
    }
    _cache.clear();
    //No need to remove listeners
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

    if (_pendingImages.erase(key) > 0) {
    #ifndef K_RELEASE_MODE
        std::cerr << "ImageCache.evict: type=pending" << std::endl;
    #endif
        return true;
    }

    auto it = _cache.find(key);
    if (it != _cache.end()) {
    #ifndef K_RELEASE_MODE
        std::cerr << "ImageCache.evict: type=keepAlive, sizeInBytes="
                  << (it->second->sizeBytes ? std::to_string(*it->second->sizeBytes) : "null") << std::endl;
    #endif
        _currentSizeBytes -= it->second->sizeBytes.value_or(0);
        it->second->dispose();
        _cache.erase(it);
        return true;
    }

#ifndef K_RELEASE_MODE
    std::cerr << "ImageCache.evict: type=miss" << std::endl;
#endif
    return false;
}

std::shared_ptr<ImageStreamCompleter> ImageCache::putIfAbsent(
    const std::string& key,
    std::function<std::shared_ptr<ImageStreamCompleter>()> loader,
    std::function<void(const std::string&, const std::string&)> onError
) {
#ifndef K_RELEASE_MODE
    std::cerr << "ImageCache.putIfAbsent: key=" << key << std::endl;
#endif

    // Check pending images
    auto pendingIt = _pendingImages.find(key);
    if (pendingIt != _pendingImages.end()) {
    #ifndef K_RELEASE_MODE
        std::cerr << "ImageCache.putIfAbsent: result=pending" << std::endl;
    #endif
        for(auto const& [key, val] : _cache)
        {
             if (val->completer == pendingIt->second->completer)
             {
                return pendingIt->second->completer;
             }
        }
        return nullptr;
    }

    // Check and move from cache to live images.
    auto cacheIt = _cache.find(key);
    if (cacheIt != _cache.end()) {
    #ifndef K_RELEASE_MODE
        std::cerr << "ImageCache.putIfAbsent: result=keepAlive" << std::endl;
    #endif
        _trackLiveImage(key, cacheIt->second->completer, cacheIt->second->sizeBytes);
        return cacheIt->second->completer; // Return the cached element
    }

    // Check live images
    auto liveIt = _liveImages.find(key);
    if (liveIt != _liveImages.end()) {
    #ifndef K_RELEASE_MODE
        std::cerr << "ImageCache.putIfAbsent: result=keepAlive" << std::endl;
    #endif
        _touch(key, liveIt->second); //_touch increases _currentSizeBytes
        return liveIt->second->completer;
    }

    // Load the image
    std::shared_ptr<ImageStreamCompleter> result;
    // fix me, delete expception, use errorcode later instead.
    // try {
        result = loader();
        if (!result) {
            return nullptr; // Handle null loader result
        }
        _trackLiveImage(key, result, std::nullopt);
    // } catch (...) {
    //     if (onError) {
    //         onError("Unknown Error", "Unknown Stack Trace"); // Simplified error handling
    //     }
    //     return nullptr;  // Or handle the error as appropriate
    // }

    bool trackPendingImage = _maximumSize > 0 && _maximumSizeBytes > 0;

    // Listener function (using a lambda directly).  Captures by reference.
    auto listener = [this, key, result, trackPendingImage](std::shared_ptr<ImageInfo> info, bool syncCall) -> Error {
        std::optional<int> sizeBytes;
        if(info!= nullptr){
            sizeBytes = info->sizeBytes();
        }

        auto image = std::make_shared<_CachedImage>(this->io_context_, result, sizeBytes);
        _trackLiveImage(key, result, sizeBytes);

        if (trackPendingImage) {
            _touch(key, image);
        } else {
            image->dispose();
        }

        // Remove from pending images.
        _pendingImages.erase(key);

#ifndef K_RELEASE_MODE
        std::cerr << "ImageCache.putIfAbsent.listener: syncCall=" << syncCall
                  << ", sizeInBytes=" << (sizeBytes ? std::to_string(*sizeBytes) : "null") << std::endl;
        std::cerr << "ImageCache.putIfAbsent.listener: currentSizeBytes=" << _currentSizeBytes
                  << ", currentSize=" << _cache.size() << std::endl;
#endif
        return Error(Error::Code::OK);
    };

    // Create the listener and add it to the completer.
    auto streamListener = ImageStreamListener(make_wrapper(listener));

    if (trackPendingImage) {
        // Create a std::shared_ptr from streamListener
        auto listenerPtr = std::make_shared<ImageStreamListener>(streamListener);
        // Create a _PendingImage object
        auto pendingImage = std::make_shared<_PendingImage>(io_context_, result, listenerPtr);
        _pendingImages.emplace(key, pendingImage);
    }
    result->addListener(streamListener);
    return result;
}

ImageCacheStatus ImageCache::statusForKey(const std::string& key) const {
    return ImageCacheStatus(
        _pendingImages.count(key) > 0,
        _cache.count(key) > 0,
        _liveImages.count(key) > 0
    );
}

bool ImageCache::containsKey(const std::string& key) const {
    return _pendingImages.count(key) > 0 || _cache.count(key) > 0;
}
int ImageCache::getLiveImageCount() const
{
    return _liveImages.size();
}

int ImageCache::getPendingImageCount() const
{
    return _pendingImages.size();
}

void ImageCache::clearLiveImages()
{
    for (auto& pair : _liveImages) {
        pair.second->dispose();
    }
    _liveImages.clear();
}
void ImageCache::_checkCacheSize()
{
#ifndef K_RELEASE_MODE
    std::vector<std::string> evictedKeys;
      std::cerr << "ImageCache._checkCacheSize: currentSize=" << _cache.size()
        << ", currentSizeBytes=" << _currentSizeBytes << std::endl;
#endif

    while (_currentSizeBytes > _maximumSizeBytes || _cache.size() > static_cast<size_t>(_maximumSize)) {
        if (_cache.empty()) break;  // Prevent infinite loop
        auto it = _cache.begin();
        _currentSizeBytes -= it->second->sizeBytes.value_or(0);
    #ifndef K_RELEASE_MODE
        evictedKeys.push_back(it->first);
    #endif
        it->second->dispose();
        _cache.erase(it);
    }

#ifndef K_RELEASE_MODE
     std::cerr << "ImageCache._checkCacheSize: endSize=" << _cache.size()
        << ", endSizeBytes=" << _currentSizeBytes << std::endl;
    std::cerr << "ImageCache._checkCacheSize: evictedKeys=[";
    for (size_t i = 0; i < evictedKeys.size(); ++i) {
         std::cerr << evictedKeys[i];
        if (i < evictedKeys.size() - 1) {
             std::cerr << ", ";
        }
    }
    std::cerr << "]" << std::endl;
#endif

    assert(_currentSizeBytes >= 0);
    assert(_cache.size() <= static_cast<size_t>(_maximumSize));
    assert(_currentSizeBytes <= _maximumSizeBytes);
}
void ImageCache::_trackLiveImage(const std::string& key, const std::shared_ptr<ImageStreamCompleter>& completer, std::optional<int> sizeBytes)
{
    // Check if the key already exists
    if (_liveImages.find(key) == _liveImages.end()) {
        // If not, create a new _LiveImage and insert it
        auto newLiveImage = std::make_shared<_LiveImage>(io_context_, completer, [this, key]() {
            _liveImages.erase(key);
        }, sizeBytes);
        _liveImages[key] = newLiveImage;
    } else {
        // If it exists, update the sizeBytes.
        _liveImages[key]->sizeBytes = sizeBytes;
    }
}
void ImageCache::_touch(const std::string& key, std::shared_ptr<_CachedImageBase> image)
{
   if (image->sizeBytes && *image->sizeBytes <= _maximumSizeBytes && _maximumSize > 0) {
        _currentSizeBytes += *image->sizeBytes;
        auto it = _cache.find(key);
         if (it != _cache.end()) {
            // Dispose the existing image at that key.
            it->second->dispose();
        }
        _cache[key] = image; // Insert or replace.
        _checkCacheSize();
    } else {
        image->dispose();
    }
}

// --- _CachedImageBase Implementation ---

_CachedImageBase::_CachedImageBase(asio::io_context& io_context, std::shared_ptr<ImageStreamCompleter> completer, std::optional<int> sizeBytes)
    : completer(completer),  // Initialize completer first
      sizeBytes(sizeBytes),  // Then sizeBytes.
      handle(completer->keepAlive()),   // Then handle (which depends on completer)
      io_context_(io_context)          // Finally, io_context_
{
#ifndef K_RELEASE_MODE
    std::cerr << "_CachedImageBase created" << std::endl;
#endif
}

_CachedImageBase::~_CachedImageBase() {
#ifndef K_RELEASE_MODE
    std::cerr << "_CachedImageBase destroyed" << std::endl;
#endif
    // The handle is disposed in dispose().
}

void _CachedImageBase::dispose() {
    if(handle){
        _delayedDispose(); // Use Asio for delayed disposal
    }
}

void _CachedImageBase::_delayedDispose() {
    // Use asio::post for delayed disposal.
    asio::post(io_context_, [handle = this->handle]() mutable {
         if(handle){
                handle->dispose();
         }
    });
}

std::string _CachedImageBase::toString() {
    return "CachedImage";
}

// --- _CachedImage Implementation ---

_CachedImage::_CachedImage(asio::io_context& io_context, std::shared_ptr<ImageStreamCompleter> completer, std::optional<int> sizeBytes)
    : _CachedImageBase(io_context, completer, sizeBytes) {}

// --- _LiveImage Implementation ---

_LiveImage::_LiveImage(asio::io_context& io_context, std::shared_ptr<ImageStreamCompleter> completer, std::function<void()> handleRemove, std::optional<int> sizeBytes)
    : _CachedImageBase(io_context, completer, sizeBytes), _handleRemove(handleRemove)
{
    completer->addOnLastListenerRemovedCallback(_handleRemove);
}

_LiveImage::~_LiveImage() {
    if (completer && _handleRemove) {
        completer->removeOnLastListenerRemovedCallback(_handleRemove);
    }
}
void _LiveImage::dispose() {
    if (completer && _handleRemove) {
        completer->removeOnLastListenerRemovedCallback(_handleRemove);
    }
    _CachedImageBase::dispose();
}

std::string _LiveImage::toString() {
    return "LiveImage";
}

// --- _PendingImage Implementation ---
_PendingImage::_PendingImage(asio::io_context& io_context, std::shared_ptr<ImageStreamCompleter> completer, std::shared_ptr<ImageStreamListener> listener)
    : _CachedImageBase(io_context, completer, std::nullopt), completer(completer), listener(listener)  {}
_PendingImage::~_PendingImage() {}
void _PendingImage::removeListener() {
    completer->removeListener(*listener);
}
std::string _PendingImage::toString() {
    return "PendingImage";
}
}