#ifndef BINDING_H
#define BINDING_H

#include <string>
#include <vector>
#include <iostream>
#include <memory>
#include <functional>
#include <future>
#include "image_cache.h"
#include "shader_warm_up.h"
#include "flutter/shell/platform/common/geometry.h"
#include "flutter/lib/ui/painting/codec.h"
#include "flutter/lib/ui/painting/image_decoder.h"
#include "flutter/lib/ui/painting/image_decoder_skia.h"
#include "flutter/shell/common/platform_view.h"

namespace keels {

struct TargetImageSize {
    int width;
    int height;
};

class BindingBase {
public:
    virtual void initInstances() {}
    virtual void evict(const std::string& asset) {}
    virtual void handleMemoryPressure() {}
    virtual std::future<void> handleSystemMessage(const std::string& systemMessage) { return std::async(std::launch::async, []() {}); }
};

class ServicesBinding : public BindingBase {
public:
    // Implementation of ServicesBinding methods
};

class Listenable {
public:
    virtual void addListener(std::function<void()> listener) = 0;
    virtual void removeListener(std::function<void()> listener) = 0;
};

class _SystemFontsNotifier : public Listenable {
public:
    void notifyListeners();
    void addListener(std::function<void()> listener) override;
    void removeListener(std::function<void()> listener) override;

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
        flutter::ImmutableBuffer buffer, std::function<TargetImageSize(const flutter::Size&)> getTargetSize);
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