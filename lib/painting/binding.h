#ifndef PAINTING_BINDING_H
#define PAINTING_BINDING_H

#include "flutter/lib/foundation/binding.h"
#include "flutter/lib/services/binding.h"
#include "image_cache.h"
#include "shader_warm_up.h"
#include "flutter/lib/base/future.h"
#include "flutter/lib/foundation/change_notifier.h"
#include "flutter/lib/ui/painting.h"
#include <memory>
#include <set>
#include <map>
#include <string>
#include <cassert>
#include <functional>

namespace keels {

// 系统字体通知类
class _SystemFontsNotifier : public Listenable {
public:
    void notifyListeners();
    void addListener(const std::shared_ptr<VoidCallback>& listener) override;
    void removeListener(const std::shared_ptr<VoidCallback>& listener) override;
    std::string toString() const override;

private:
    std::set<std::shared_ptr<VoidCallback>> _systemFontsCallbacks;
};

// PaintingBinding 类
class PaintingBinding : public ServicesBinding {
public:
    // 获取静态实例
    static PaintingBinding& instance();

    // 初始化实例
    void initInstances() override;

    // 静态成员：着色器预热
    static std::unique_ptr<ShaderWarmUp> shaderWarmUp;

    // 获取图像缓存
    ImageCache& imageCache() { return *_imageCache; }

protected:
    // 创建图像缓存的虚函数
    virtual std::unique_ptr<ImageCache> createImageCache();

    // 已废弃的图像解码方法
    [[deprecated("Use instantiateImageCodecWithSize instead.")]]
    std::future<fml::RefPtr<Codec>> instantiateImageCodecFromBufferBind(
        fml::RefPtr<flutter::ImmutableBuffer> buffer,
        std::optional<int64_t> targetWidth = std::nullopt,
        std::optional<int64_t> targetHeight = std::nullopt,
        bool allowUpscaling = true);

    // 新的图像解码方法
    std::future<fml::RefPtr<Codec>> instantiateImageCodecWithSizeBind(
        fml::RefPtr<flutter::ImmutableBuffer> buffer,
        std::optional<TargetImageSizeCallback> getTargetSize =
            _getDefaultImageSize);

    // 移除资源
    void evict(const std::string& asset) override;

    // 处理内存压力
    void handleMemoryPressure() override;

    // 获取系统字体通知器
    Listenable& systemFonts() { return _systemFonts; }

    // 处理系统消息
    Future<void> handleSystemMessage(const std::map<std::string, std::string>& systemMessage) override;

private:
    static PaintingBinding* _instance;           // 静态实例
    std::unique_ptr<ImageCache> _imageCache;     // 图像缓存
    _SystemFontsNotifier _systemFonts;           // 系统字体通知器
};

// 全局函数：获取图像缓存
ImageCache& imageCache();

}  // namespace keels

#endif  // PAINTING_BINDING_H