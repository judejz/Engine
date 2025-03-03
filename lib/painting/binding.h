#ifndef FLUTTER_LIB_PAINTING_BINDING_H
#define FLUTTER_LIB_PAINTING_BINDING_H

#include <string>
#include <vector>
#include <iostream>
#include <memory>
#include <functional>
#include <future>
#include "image_cache.h"
#include "shader_warm_up.h"
#include "flutter/lib/foundation/binding.h"
#include "flutter/lib/foundation/change_notifier.h"
#include "flutter/lib/ui/painting/codec.h"
#include "flutter/lib/ui/painting/image_decoder.h"
#include "flutter/lib/ui/painting/image_decoder_skia.h"
#include "flutter/shell/common/platform_view.h"
#include "flutter/shell/platform/common/geometry.h"

namespace keels {

class ServicesBinding : public virtual BindingBase {
public:
    // Implementation of ServicesBinding methods
    virtual void evict(const std::string& asset) {}
    virtual void handleMemoryPressure() {}
    virtual std::future<void> handleSystemMessage(const std::string& systemMessage) { return std::async(std::launch::async, []() {}); }
};

class _SystemFontsNotifier : public Listenable {
public:
    void notifyListeners();
    void addListener(const std::shared_ptr<std::function<void()>>& listener) override;
    void removeListener(const std::shared_ptr<std::function<void()>>& listener) override;
    std::string toString() const override;

private:
    struct Listener {
        size_t id;
        std::function<void()> callback;
    };
    std::vector<Listener> _systemFontsCallbacks;
    static std::atomic_size_t _nextId;
};

class PaintingBinding : public ServicesBinding {
public:
    static PaintingBinding& getInstance();
    void initInstances() override;
    static PaintingBinding& instance();
    static std::shared_ptr<ShaderWarmUp> shaderWarmUp;
    ImageCache& imageCache();
    ImageCache createImageCache();
    std::future<flutter::Codec> instantiateImageCodecFromBuffer(
        flutter::ImmutableBuffer buffer, int cacheWidth = 0, int cacheHeight = 0, bool allowUpscaling = false);
    std::future<flutter::Codec> instantiateImageCodecWithSize(
        flutter::ImmutableBuffer buffer, std::function<TargetImageSize(const Size&)> getTargetSize);
    void evict(const std::string& asset) override;
    void handleMemoryPressure() override;
    Listenable& systemFonts();
    std::future<void> handleSystemMessage(const std::string& systemMessage) override;

private:
    static PaintingBinding* _instance;
    ImageCache _imageCache;
    _SystemFontsNotifier _systemFonts;
    std::unique_ptr<flutter::ImageDecoder> image_decoder_;
    fml::WeakPtr<flutter::PlatformView> platform_view_;
};

} // namespace keels

#endif // BINDING_H