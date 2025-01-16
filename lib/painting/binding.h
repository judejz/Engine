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
#include "flutter/lib/ui/painting/codec.h"

namespace keels {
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
    std::vector<std::function<void()>> _systemFontsCallbacks;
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
        flutter::ImmutableBuffer buffer, std::function<flutter::TargetImageSize(const flutter::Size&)> getTargetSize);
    void evict(const std::string& asset) override;
    void handleMemoryPressure() override;
    Listenable& systemFonts();
    std::future<void> handleSystemMessage(const std::string& systemMessage) override;

private:
    static PaintingBinding* _instance;
    ImageCache _imageCache;
    _SystemFontsNotifier _systemFonts;
};

} // namespace keels

#endif // BINDING_H