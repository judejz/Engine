#ifndef PAINTING_BINDING_H
#define PAINTING_BINDING_H


#include <string>
#include <future>
#include <memory>
#include <set>
#include <map>
#include <functional>
#include <cassert>
#include <asio.hpp>
#include <optional>
#include "flutter/lib/ui/painting/codec.h"
// #include "flutter/lib/foundation/binding_base.h"
// #include "flutter/lib/services/services_binding.h"
#include "image_cache.h"
#include "shader_warm_up.h"
namespace keels {
namespace ui {
class Codec;
class ImmutableBuffer;
using TargetImageSizeCallback = std::function<void(int, int)>;
}

class Listenable {
public:
  virtual ~Listenable() = default;
  virtual void addListener(std::function<void()> listener) = 0;
  virtual void removeListener(std::function<void()> listener) = 0;
};

class _SystemFontsNotifier : public Listenable {
public:
  void notifyListeners();
  void addListener(std::function<void()> listener) override;
  void removeListener(std::function<void()> listener) override;

private:
  std::set<std::function<void()>> _systemFontsCallbacks;
};

class PaintingBinding : public BindingBase, public ServicesBinding {
public:
  PaintingBinding(asio::io_context& io_context);

  void initInstances() override;

  static PaintingBinding* getInstance();

  void setShaderWarmUp(std::unique_ptr<ShaderWarmUp> warmUp);

  ImageCache* getImageCache();

protected:
  std::unique_ptr<ImageCache> createImageCache();

  std::shared_ptr<ui::Codec> instantiateImageCodecFromBuffer(
      std::shared_ptr<ui::ImmutableBuffer> buffer,
      std::optional<int> cacheWidth,
      std::optional<int> cacheHeight,
      bool allowUpscaling);

    std::shared_ptr<ui::Codec> instantiateImageCodecWithSize(
        std::shared_ptr<ui::ImmutableBuffer> buffer,
        std::optional<ui::TargetImageSizeCallback> getTargetSize
    );

  void evict(const std::string& asset) override;

  void handleMemoryPressure() override;

  Listenable* getSystemFonts();

  std::future<void> handleSystemMessage(const std::map<std::string, std::string>& systemMessage);

private:
  asio::io_context& io_context_;
  static PaintingBinding* _instance;
  std::unique_ptr<ShaderWarmUp> shaderWarmUp;
  std::unique_ptr<ImageCache> _imageCache;
  _SystemFontsNotifier _systemFonts;
};

// Helper function (similar to the Dart global function).
ImageCache* getImageCache();
}
#endif // PAINTING_BINDING_H