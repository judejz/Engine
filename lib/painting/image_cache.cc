
#include <iostream>
#include <cassert>
#include "image_cache.h"
namespace keels {
ImageCache::ImageCache(int maximumSize, int maximumSizeBytes)
    : _maximumSize(maximumSize), _maximumSizeBytes(maximumSizeBytes), _currentSizeBytes(0) {}

ImageCache::~ImageCache() {
    clear();
}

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

int ImageCache::getMaximumSize() const {
    return _maximumSize;
}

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

int ImageCache::getMaximumSizeBytes() const {
    return _maximumSizeBytes;
}

int ImageCache::getCurrentSize() const {
    return _cache.size();
}

int ImageCache::getCurrentSizeBytes() const {
    return _currentSizeBytes;
}

void ImageCache::clear() {
    for (const auto& image : _cache) {
        image.second.completer->dispose();
    }
    _cache.clear();
    for (const auto& pendingImage : _pendingImages) {
        pendingImage.second.listener();
    }
    _pendingImages.clear();
    _currentSizeBytes = 0;
}

bool ImageCache::evict(const std::string& key, bool includeLive) {
    if (includeLive) {
        auto liveImage = _liveImages.find(key);
        if (liveImage != _liveImages.end()) {
            liveImage->second.completer->dispose();
            _liveImages.erase(liveImage);
        }
    }
    auto pendingImage = _pendingImages.find(key);
    if (pendingImage != _pendingImages.end()) {
        pendingImage->second.listener();
        _pendingImages.erase(pendingImage);
        return true;
    }
    auto image = _cache.find(key);
    if (image != _cache.end()) {
        _currentSizeBytes -= image->second.sizeBytes;
        image->second.completer->dispose();
        _cache.erase(image);
        return true;
    }
    return false;
}

void ImageCache::putIfAbsent(const std::string& key, std::function<std::shared_ptr<ImageStreamCompleter>()> loader) {
    auto pendingImage = _pendingImages.find(key);
    if (pendingImage != _pendingImages.end()) {
        return;
    }
    auto image = _cache.find(key);
    if (image != _cache.end()) {
        _cache.erase(image);
        _trackLiveImage(key, image->second.completer, image->second.sizeBytes);
        _cache[key] = image->second;
        return;
    }

    auto liveImage = _liveImages.find(key);
    if (liveImage != _liveImages.end()) {
        _touch(key, {liveImage->second.completer, liveImage->second.sizeBytes});
        return;
    }

    auto result = loader();
    _trackLiveImage(key, result, 0);

    auto listener = [this, key, result]() {
        int sizeBytes = 0; // Assume sizeBytes is 0 for simplicity
        _CachedImage image = {result, sizeBytes};
        _trackLiveImage(key, result, sizeBytes);
        _touch(key, image);
        _pendingImages.erase(key);
    };

    _PendingImage pendingImageEntry = {result, listener};
    _pendingImages[key] = pendingImageEntry;
    result->addListener();
}

bool ImageCache::containsKey(const std::string& key) const {
    return _pendingImages.find(key) != _pendingImages.end() || _cache.find(key) != _cache.end();
}

void ImageCache::clearLiveImages() {
    for (const auto& image : _liveImages) {
        image.second.completer->dispose();
    }
    _liveImages.clear();
}

void ImageCache::_touch(const std::string& key, _CachedImage image) {
    if (image.sizeBytes <= _maximumSizeBytes && _maximumSize > 0) {
        _currentSizeBytes += image.sizeBytes;
        _cache[key] = image;
        _checkCacheSize();
    } else {
        image.completer->dispose();
    }
}

void ImageCache::_trackLiveImage(const std::string& key, std::shared_ptr<ImageStreamCompleter> completer, int sizeBytes) {
    auto liveImage = _liveImages.find(key);
    if (liveImage == _liveImages.end()) {
        _LiveImage liveImageEntry = {completer, sizeBytes, [this, key]() {
            _liveImages.erase(key);
        }};
        _liveImages[key] = liveImageEntry;
        completer->keepAlive();
    } else {
        liveImage->second.sizeBytes = sizeBytes;
    }
}

void ImageCache::_checkCacheSize() {
    while (_currentSizeBytes > _maximumSizeBytes || _cache.size() > static_cast<size_t>(_maximumSizeBytes)) {
        auto key = _cache.begin()->first;
        auto image = _cache.begin()->second;
        _currentSizeBytes -= image.sizeBytes;
        image.completer->dispose();
        _cache.erase(key);
    }
    assert(_currentSizeBytes >= 0);
    // assert(_cache.size() <= _maximumSize);
    assert(_currentSizeBytes <= _maximumSizeBytes);
}
} // namespace keels