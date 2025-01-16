#include "binding.h"

namespace keels {

void _SystemFontsNotifier::notifyListeners() {
    for (const auto& callback : _systemFontsCallbacks) {
        callback();
    }
}

void _SystemFontsNotifier::addListener(std::function<void()> listener) {
    _systemFontsCallbacks.push_back(listener);
}

void _SystemFontsNotifier::removeListener(std::function<void()> listener) {
    _systemFontsCallbacks.erase(std::remove(_systemFontsCallbacks.begin(), _systemFontsCallbacks.end(), listener), _systemFontsCallbacks.end());
}

PaintingBinding& PaintingBinding::getInstance() {
    static PaintingBinding instance;
    return instance;
}

void PaintingBinding::initInstances() {
    BindingBase::initInstances();
    _instance = this;
    _imageCache = createImageCache();
    if (shaderWarmUp) {
        shaderWarmUp->execute();
    }
}

PaintingBinding& PaintingBinding::instance() {
    return getInstance();
}

ImageCache& PaintingBinding::imageCache() {
    return _imageCache;
}

ImageCache PaintingBinding::createImageCache() {
    return ImageCache();
}

std::future<flutter::Codec> PaintingBinding::instantiateImageCodecFromBuffer(
    flutter::ImmutableBuffer buffer, int cacheWidth, int cacheHeight, bool allowUpscaling) {
    assert(cacheWidth == 0 || cacheWidth > 0);
    assert(cacheHeight == 0 || cacheHeight > 0);
    return flutter::instantiateImageCodecFromBuffer(
        buffer,
        cacheWidth,
        cacheHeight,
        allowUpscaling
    );
}

std::future<flutter::Codec> PaintingBinding::instantiateImageCodecWithSize(
    flutter::ImmutableBuffer buffer, std::function<flutter::TargetImageSize(const flutter::Size&)> getTargetSize) {
    return flutter::instantiateImageCodecWithSize(buffer, getTargetSize);
}

void PaintingBinding::evict(const std::string& asset) {
    BindingBase::evict(asset);
    imageCache().clear();
    imageCache().clearLiveImages();
}

void PaintingBinding::handleMemoryPressure() {
    BindingBase::handleMemoryPressure();
    imageCache().clear();
}

Listenable& PaintingBinding::systemFonts() {
    return _systemFonts;
}

std::future<void> PaintingBinding::handleSystemMessage(const std::string& systemMessage) {
    auto future = BindingBase::handleSystemMessage(systemMessage);
    future.wait();
    if (systemMessage == "fontsChange") {
        _systemFonts.notifyListeners();
    }
    return std::async(std::launch::async, []() {});
}

std::shared_ptr<ShaderWarmUp> PaintingBinding::shaderWarmUp = nullptr;
PaintingBinding* PaintingBinding::_instance = nullptr;

} // namespace keels