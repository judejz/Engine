#ifndef PAINTING_BINDING_H
#define PAINTING_BINDING_H

#include <memory>
#include <set>
#include <map>
#include <string>
#include <cassert>
#include <functional>
#include "flutter/lib/foundation/binding.h"
#include "flutter/lib/services/binding.h"
#include "flutter/lib/base/future.h"
#include "flutter/lib/foundation/change_notifier.h"
#include "flutter/lib/ui/painting.h"
#include "image_cache.h"
#include "shader_warm_up.h"

namespace keels {

class _SystemFontsNotifier : public Listenable {
public:
    void notifyListeners();
    void addListener(const std::shared_ptr<VoidCallback>& listener) override;
    void removeListener(const std::shared_ptr<VoidCallback>& listener) override;
    std::string toString() const override;

private:
    std::set<std::shared_ptr<VoidCallback>> _systemFontsCallbacks;
};

class PaintingBinding : virtual public ServicesBinding {
public:
    static PaintingBinding& instance();
    void initInstances() override;
    static std::unique_ptr<ShaderWarmUp> shaderWarmUp;
    std::shared_ptr<ImageCache> imageCache() { return _imageCache; }

protected:
    virtual std::unique_ptr<ImageCache> createImageCache();

    [[deprecated("Use instantiateImageCodecWithSize instead.")]]
    std::future<fml::RefPtr<Codec>> instantiateImageCodecFromBufferBind(
        fml::RefPtr<flutter::ImmutableBuffer> buffer,
        std::optional<int64_t> targetWidth = std::nullopt,
        std::optional<int64_t> targetHeight = std::nullopt,
        bool allowUpscaling = true);

    std::future<fml::RefPtr<Codec>> instantiateImageCodecWithSizeBind(
        fml::RefPtr<flutter::ImmutableBuffer> buffer,
        std::optional<TargetImageSizeCallback> getTargetSize =
            _getDefaultImageSize);

    void evict(const std::string& asset) override;

    void handleMemoryPressure() override;

    Listenable& systemFonts() { return _systemFonts; }

    Future<void> handleSystemMessage(const std::map<std::string, std::string>& systemMessage) override;

private:
    static PaintingBinding* _instance;
    std::shared_ptr<ImageCache> _imageCache;
    _SystemFontsNotifier _systemFonts;
};

std::shared_ptr<ImageCache> imageCache();

}  // namespace keels

#endif  // PAINTING_BINDING_H