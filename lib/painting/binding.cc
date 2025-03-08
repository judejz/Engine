#include "binding.h"

namespace keels {

// _SystemFontsNotifier 实现
void _SystemFontsNotifier::notifyListeners() {
    for (const auto& callback : _systemFontsCallbacks) {
        (*(callback.get()))();
    }
}

void _SystemFontsNotifier::addListener(const std::shared_ptr<VoidCallback>& listener) {
    _systemFontsCallbacks.insert(listener);
}

void _SystemFontsNotifier::removeListener(const std::shared_ptr<VoidCallback>& listener) {
    _systemFontsCallbacks.erase(listener);
}

std::string _SystemFontsNotifier::toString() const {
    return "_SystemFontsNotifier";
}

// PaintingBinding 实现
PaintingBinding* PaintingBinding::_instance = nullptr;
std::unique_ptr<ShaderWarmUp> PaintingBinding::shaderWarmUp = nullptr;

PaintingBinding& PaintingBinding::instance() {
    assert(_instance != nullptr && "PaintingBinding instance not initialized");
    return *_instance;
}

void PaintingBinding::initInstances() {
    BindingBase::initInstances();
    _instance = this;
    _imageCache = createImageCache();
    if (shaderWarmUp) {
        shaderWarmUp->execute();
    }
}

std::unique_ptr<ImageCache> PaintingBinding::createImageCache() {
    return std::make_unique<ImageCache>();
}

std::future<fml::RefPtr<Codec>> PaintingBinding::instantiateImageCodecFromBufferBind(
    fml::RefPtr<flutter::ImmutableBuffer> buffer,
    std::optional<int64_t> targetWidth,
    std::optional<int64_t> targetHeight,
    bool allowUpscaling) {
    assert(!targetWidth || *targetWidth > 0);
    assert(!targetHeight || *targetHeight > 0);
    return instantiateImageCodecFromBuffer(
        buffer,
        targetWidth,
        targetHeight,
        allowUpscaling
    );
}

std::future<fml::RefPtr<Codec>> PaintingBinding::instantiateImageCodecWithSizeBind(
    fml::RefPtr<flutter::ImmutableBuffer> buffer,
    std::optional<TargetImageSizeCallback> getTargetSize) {
    return instantiateImageCodecWithSize(buffer, getTargetSize);
}

void PaintingBinding::evict(const std::string& asset) {
    ServicesBinding::evict(asset);
    _imageCache->clear();
    _imageCache->clearLiveImages();
}

void PaintingBinding::handleMemoryPressure() {
    ServicesBinding::handleMemoryPressure();
    _imageCache->clear();
}

Future<void> PaintingBinding::handleSystemMessage(const std::map<std::string, std::string>& systemMessage) {
    return ServicesBinding::handleSystemMessage(systemMessage).then<void>([&]() {
        auto it = systemMessage.find("type");
        if (it != systemMessage.end() && it->second == "fontsChange") {
            _systemFonts.notifyListeners();
        }
    });
}

// 全局函数实现
ImageCache& imageCache() {
    return PaintingBinding::instance().imageCache();
}

}  // namespace keels