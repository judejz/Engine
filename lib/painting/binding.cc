#include "binding.h"
namespace keels {
// Static member initialization.
PaintingBinding* PaintingBinding::_instance = nullptr;

PaintingBinding::PaintingBinding(asio::io_context& io_context)
    : io_context_(io_context), _systemFonts() {}

void PaintingBinding::initInstances() {
  BindingBase::initInstances();
  ServicesBinding::initInstances();
  _instance = this;
  _imageCache = createImageCache();
  if (shaderWarmUp) {
    shaderWarmUp->execute();
  }
}

PaintingBinding* PaintingBinding::getInstance() {
  return static_cast<PaintingBinding*>(BindingBase::checkInstance(_instance));
}

void PaintingBinding::setShaderWarmUp(std::unique_ptr<ShaderWarmUp> warmUp) {
    shaderWarmUp = std::move(warmUp);
}

ImageCache* PaintingBinding::getImageCache() { return _imageCache.get(); }

std::unique_ptr<ImageCache> PaintingBinding::createImageCache() {
  return std::make_unique<ImageCache>(io_context_);
}

std::shared_ptr<ui::Codec> PaintingBinding::instantiateImageCodecFromBuffer(
    std::shared_ptr<ui::ImmutableBuffer> buffer,
    std::optional<int> cacheWidth,
    std::optional<int> cacheHeight,
    bool allowUpscaling) {
  assert(!cacheWidth.has_value() || *cacheWidth > 0);
  assert(!cacheHeight.has_value() || *cacheHeight > 0);
  return ui::instantiateImageCodecFromBuffer(buffer, cacheWidth, cacheHeight,
                                            allowUpscaling);
}

std::shared_ptr<ui::Codec> PaintingBinding::instantiateImageCodecWithSize(
        std::shared_ptr<ui::ImmutableBuffer> buffer,
        std::optional<ui::TargetImageSizeCallback> getTargetSize
    )
{
    return ui::instantiateImageCodecWithSize(buffer, getTargetSize);
}

void PaintingBinding::evict(const std::string& asset) {
  BindingBase::evict(asset);
  ServicesBinding::evict(asset);
   if (_imageCache)
    {
        _imageCache->clear();
        _imageCache->clearLiveImages();
    }
}

void PaintingBinding::handleMemoryPressure() {
  BindingBase::handleMemoryPressure();
  ServicesBinding::handleMemoryPressure();
    if (_imageCache)
    {
        _imageCache->clear();
    }
}

Listenable* PaintingBinding::getSystemFonts() { return &_systemFonts; }

std::future<void> PaintingBinding::handleSystemMessage(
    const std::map<std::string, std::string>& systemMessage) {
    return std::async(std::launch::async, [this, systemMessage](){
        BindingBase::handleSystemMessage(systemMessage);
        ServicesBinding::handleSystemMessage(systemMessage);
        const std::string& type = systemMessage.at("type");
        if (type == "fontsChange") {
          _systemFonts.notifyListeners();
        }
    });
}

void _SystemFontsNotifier::notifyListeners() {
  for (const auto& callback : _systemFontsCallbacks) {
    callback();
  }
}

void _SystemFontsNotifier::addListener(FunctionWrapper<std::function<void()>> listener) {
  _systemFontsCallbacks.emplace(listener.id(), listener);
}

void _SystemFontsNotifier::removeListener(FunctionWrapper<std::function<void()>> listener) {
  _systemFontsCallbacks.erase(listener.id());
}

// Helper function implementation
ImageCache* getImageCache() {
  return PaintingBinding::getInstance()->getImageCache();
}
}