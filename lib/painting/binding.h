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
    void notifyListeners() {
        for (const auto& callback : _systemFontsCallbacks) {
            callback();
        }
    }

    void addListener(std::function<void()> listener) override {
        _systemFontsCallbacks.push_back(listener);
    }

    void removeListener(std::function<void()> listener) override {
        _systemFontsCallbacks.erase(std::remove(_systemFontsCallbacks.begin(), _systemFontsCallbacks.end(), listener), _systemFontsCallbacks.end());
    }

private:
    std::vector<std::function<void()>> _systemFontsCallbacks;
};

class PaintingBinding : public BindingBase, public ServicesBinding {
public:
    static PaintingBinding& getInstance() {
        static PaintingBinding instance;
        return instance;
    }

    void initInstances() override {
        BindingBase::initInstances();
        _instance = this;
        _imageCache = createImageCache();
        if (shaderWarmUp) {
            shaderWarmUp->execute();
        }
    }

    static PaintingBinding& instance() {
        return getInstance();
    }

    static std::shared_ptr<ShaderWarmUp> shaderWarmUp;

    ImageCache& imageCache() {
        return _imageCache;
    }

    ImageCache createImageCache() {
        return ImageCache();
    }

    std::future<ui::Codec> instantiateImageCodecFromBuffer(
        ui::ImmutableBuffer buffer, int cacheWidth = 0, int cacheHeight = 0, bool allowUpscaling = false) {
        assert(cacheWidth == 0 || cacheWidth > 0);
        assert(cacheHeight == 0 || cacheHeight > 0);
        return ui::instantiateImageCodecFromBuffer(
            buffer,
            cacheWidth,
            cacheHeight,
            allowUpscaling
        );
    }

    std::future<ui::Codec> instantiateImageCodecWithSize(
        ui::ImmutableBuffer buffer, std::function<ui::TargetImageSize(const ui::Size&)> getTargetSize) {
        return ui::instantiateImageCodecWithSize(buffer, getTargetSize);
    }

    void evict(const std::string& asset) override {
        BindingBase::evict(asset);
        imageCache().clear();
        imageCache().clearLiveImages();
    }

    void handleMemoryPressure() override {
        BindingBase::handleMemoryPressure();
        imageCache().clear();
    }

    Listenable& systemFonts() {
        return _systemFonts;
    }

    std::future<void> handleSystemMessage(const std::string& systemMessage) override {
        auto future = BindingBase::handleSystemMessage(systemMessage);
        future.wait();
        auto message = std::stoi(systemMessage);
        if (message == "fontsChange") {
            _systemFonts.notifyListeners();
        }
        return std::async(std::launch::async, []() {});
    }

private:
    static PaintingBinding* _instance;
    ImageCache _imageCache;
    _SystemFontsNotifier _systemFonts;
};

std::shared_ptr<ShaderWarmUp> PaintingBinding::shaderWarmUp = nullptr;
PaintingBinding* PaintingBinding::_instance = nullptr;

#endif // BINDING_H