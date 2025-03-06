#include "binding.h"
#include "flutter/shell/common/shell.h"
#include "flutter/lib/ui/painting/image_descriptor.h"
#include "flutter/lib/ui/ui_dart_state.h"
namespace keels {
void _SystemFontsNotifier::notifyListeners() {
    for (const auto& callback : _systemFontsCallbacks) {
        callback.callback();
    }
}

PaintingBinding& PaintingBinding::getInstance() {
    static std::unique_ptr<PaintingBinding> instance;
    if (!instance) {
        instance = std::make_unique<PaintingBinding>();
        instance->initInstances();
        instance->initServiceExtensions();
        BindingBase::checkInstance(instance);
    }
    return *instance;
}

void PaintingBinding::initInstances() {
   BindingBase::initInstances();
    _imageCache = createImageCache();
    auto state = flutter::UIDartState::Current();
    
    auto runners = state->GetTaskRunners();
    auto io_manager = state->GetIOManager();
    auto cTaskRunner = state->GetConcurrentTaskRunner();

    image_decoder_ = std::make_unique<flutter::ImageDecoderSkia>(
        runners,
        cTaskRunner,
        io_manager
    );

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

std::future<flutter::Codec> PaintingBinding::instantiateImageCodecFromBuffer(
    flutter::ImmutableBuffer buffer,
    int cacheWidth,
    int cacheHeight,
    bool allowUpscaling) 
{
    auto promise = std::make_shared<std::promise<flutter::Codec>>();
    // sk_sp<SkData> sk_data = buffer.data();
    // auto generator = flutter::BuiltinSkiaCodecImageGenerator::MakeFromData(sk_data);
    // auto descriptor = fml::MakeRefCounted<flutter::ImageDescriptor>(
    //     std::move(sk_data), std::move(generator));
    // image_decoder_->Decode(
    //     descriptor,
    //     static_cast<uint32_t>(cacheWidth),
    //     static_cast<uint32_t>(cacheHeight),
    //     [promise](sk_sp<flutter::DlImage> image, const std::string& error) {
    //         if (image) {
    //             // 将DlImage转换为SkImage
    //             sk_sp<SkImage> sk_image = image->skia_image();
    //             auto codec = flutter::Codec::MakeFromImage(sk_image);
    //             promise->set_value(std::move(codec));
    //         }
    //     }
    // );
    return promise->get_future();
}

// std::future<flutter::Codec> PaintingBinding::instantiateImageCodecWithSize(
//     flutter::ImmutableBuffer buffer,
//     std::function<TargetImageSize(const Size&)> getTargetSize) 
// {
//     sk_sp<SkData> sk_data = buffer.data();
    
//     auto generator = flutter::BuiltinSkiaCodecImageGenerator::MakeFromData(sk_data);
//     auto descriptor = flutter::ImageDescriptor::Make(std::move(generator));
    
//     SkISize raw_size = descriptor->get_info().dimensions();
//     Size source_size{
//         static_cast<double>(raw_size.width()),
//         static_cast<double>(raw_size.height())
//     };
    
//     auto target_size = getTargetSize(source_size);
    
//     return image_decoder_->Decode(
//         std::move(descriptor),
//         static_cast<uint32_t>(target_size.width),
//         static_cast<uint32_t>(target_size.height),
//         [](flutter::SkiaGPUObject<SkImage> image) {
//             return image.skia_object();
//         }
//     );
// }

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
    if (systemMessage == "fontsChange") {
        _systemFonts.notifyListeners();
    }
    return std::async(std::launch::async, []() {});
}

std::atomic_size_t _SystemFontsNotifier::_nextId{0};

void _SystemFontsNotifier::addListener(const std::shared_ptr<std::function<void()>>& listener) {
    _systemFontsCallbacks.push_back({_nextId++, listener});
}

void _SystemFontsNotifier::removeListener(const std::shared_ptr<std::function<void()>>& listener) {
    // _systemFontsCallbacks.erase(
    //     std::remove_if(_systemFontsCallbacks.begin(), _systemFontsCallbacks.end(),
    //         [&](const auto& item) {
    //             return item.callback.target_type() == listener.target_type();
    //         }),
    //     _systemFontsCallbacks.end()
    // );
}

// [TODO]: need info
std::string _SystemFontsNotifier::toString() const {
    return "";
}

std::shared_ptr<ShaderWarmUp> PaintingBinding::shaderWarmUp = nullptr;
} // namespace keels