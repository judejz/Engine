#include "binding.h"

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

std::future<ui::Codec> PaintingBinding::instantiateImageCodecFromBuffer(
    ui::ImmutableBuffer buffer, int cacheWidth, int cacheHeight, bool allowUpscaling) {
    assert(cacheWidth == 0 || cacheWidth > 0);
    assert(cacheHeight == 0 || cacheHeight > 0);
    return ui::instantiateImageCodecFromBuffer(
        buffer,
        cacheWidth,
        cacheHeight,
        allowUpscaling
    );
}

std::future<ui::Codec> PaintingBinding::instantiateImageCodecWithSize(
    ui::ImmutableBuffer buffer, std::function<ui::TargetImageSize(const ui::Size&)> getTargetSize) {
    return ui::instantiateImageCodecWithSize(buffer, getTargetSize);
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
    auto message = std::stoi(systemMessage);
    if (message == "fontsChange") {
        _systemFonts.notifyListeners();
    }
    return std::async(std::launch::async, []() {});
}