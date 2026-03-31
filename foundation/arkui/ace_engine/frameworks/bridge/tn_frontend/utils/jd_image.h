//
// Created on 2024/5/29.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#ifndef JDIMAGEHARMONY_ImageWrapper_H
#define JDIMAGEHARMONY_ImageWrapper_H

#include <arkui/native_type.h>
#include <memory>
#include <multimedia/image_framework/image_pixel_map_mdk.h>
#include <string>
#include <functional>

namespace JDImageHarmony {

// 图像加载成功时的回调函数
using OnImageLoadListener = std::function<void(float height, float width)>;
// 图像加载成功时的回调函数（带DrawableDescriptor）
using OnImageLoadWithDescriptorListener = std::function<void(float height, float width, ArkUI_DrawableDescriptor *result_DrawableDescriptor)>;
// 图像加载失败时的回调函数
using OnImageErrorListener = std::function<void(std::string errorMsg)>;

class __attribute__((visibility("default"))) ImageWrapper {
public:
    // 工厂方法创建 ImageWrapper 实例
    __attribute__((visibility("default"))) static std::shared_ptr<ImageWrapper> create();
    // 析构函数
    __attribute__((visibility("default"))) ~ImageWrapper();

    // 设置图像源目前仅支持网络图片url，可以同时传入控件宽高(单位vp)用于优化解码及缓存策略
    __attribute__((visibility("default"))) ImageWrapper &setSrc(const std::string &src, const double height = 0.0, const double width = 0.0, bool lazyLoad = false);
    
    __attribute__((visibility("default"))) ImageWrapper &setPixelMap(ArkUI_DrawableDescriptor *bitmap);
    
    // 设置占位图 uri为 resource://+资源相对路径 如：resource://base/media/background.png
    __attribute__((visibility("default"))) ImageWrapper &setAlt(const std::string &uri);
    // 设置图像加载失败占位图
    __attribute__((visibility("default"))) ImageWrapper &setErrorHolder(const std::string &uri);
    // 设置refer参数
    __attribute__((visibility("default"))) ImageWrapper &setRefer(const std::string &refer);
    // 设置areaId参数
    __attribute__((visibility("default"))) ImageWrapper &setAreaId(const std::string &areaId);
    // 设置source参数
    __attribute__((visibility("default"))) ImageWrapper &setSource(const std::string &source);
    // 设置keepPixelMap参数
    __attribute__((visibility("default"))) ImageWrapper &setKeepPixelMap(bool keepPixelMap);
    // 设置延迟清理参数
    __attribute__((visibility("default"))) ImageWrapper &setCleanupDelayTime(int64_t cleanupDelayTime);
    // 设置强制刷新参数
    __attribute__((visibility("default"))) ImageWrapper &setForceRefresh(bool forceRefresh);
    // 设置图像显示模式
    __attribute__((visibility("default"))) ImageWrapper &setMode(const std::string &mode);
    //设置滤波器颜色
    __attribute__((visibility("default"))) ImageWrapper &setTintColor(const std::string &mode);
    //设置拉伸位置坐标 float单位px string 百分比
    __attribute__((visibility("default"))) ImageWrapper &setCapWidthAndHeight(const std::optional< std::variant<float, std::string>> &width,
                                                 const std::optional< std::variant<float, std::string>> &height);
    // 设置图像缩放后的目标尺寸
    __attribute__((visibility("default"))) ImageWrapper &setTargetSize(float width, float height);
    // 设置图像加载成功监听
    __attribute__((visibility("default"))) ImageWrapper &onLoad(OnImageLoadListener &&onImageLoadListener);
    // 设置图像加载成功监听（带DrawableDescriptor）
    __attribute__((visibility("default"))) ImageWrapper &onLoadWithDescriptor(OnImageLoadWithDescriptorListener &&onImageLoadWithDescriptorListener);
    // 设置图像加载失败监听
    __attribute__((visibility("default"))) ImageWrapper &onError(OnImageErrorListener &&onImageErrorListener);
    // 设置图像加载失败监听
    __attribute__((visibility("default"))) ImageWrapper &reset();
    
    __attribute__((visibility("default"))) ImageWrapper &release();
    
    // 标记节点为脏状态（业务层在 disposeNode 时调用，防止后续访问野指针）
    // 调用此方法后，Image 对象将不再访问节点句柄，避免野指针崩溃
    __attribute__((visibility("default"))) void markDirty();
    
    // 获取底层 ArkUI ArkUI_NodeHandle
    __attribute__((visibility("default"))) ArkUI_NodeHandle getArkUINode() const;
    
    // 禁用移动拷贝
    ImageWrapper(const ImageWrapper &) = delete;
    ImageWrapper &operator=(const ImageWrapper &) = delete;
    ImageWrapper(ImageWrapper &&) = delete;
    ImageWrapper &operator=(ImageWrapper &&) = delete;
};

// 定义加载请求选项结构体
__attribute__((visibility("default"))) 
struct LoadRequestOptions {
    std::string url;     // 图片URL
    double width = 0;    // 图片宽度，单位 vp
    double height = 0;   // 图片高度，单位 vp
    bool keepPixelMap = false;
    // 新增业务字段
    std::string refer = "";      // 业务来源标识
    std::string areaId = "";     // 区域标识
    std::string source = "";     // 环境来源 (native/webview/tn/xuanji/taro)
};

// 定义Buffer输入结构体
__attribute__((visibility("default")))
struct BufferInputOptions {
    const char* buffer;      // 图片数据buffer指针
    size_t bufferSize;       // buffer大小
    double width = 0;        // 期望解码宽度，单位 vp (0表示原始尺寸)
    double height = 0;       // 期望解码高度，单位 vp (0表示原始尺寸)
};

// 定义图片尺寸信息结构体
__attribute__((visibility("default")))
struct ImageSizeInfo {
    uint32_t width = 0;      // 图片宽度，单位 px
    uint32_t height = 0;     // 图片高度，单位 px
    int32_t format = -1;     // 图片格式 (ImageFormat枚举值)
};

// 定义结果图片信息结构体
__attribute__((visibility("default")))
struct ResultImageInfo {
    std::string url;     // 图片URL
    ArkUI_DrawableDescriptor *result_DrawableDescriptor;  // 鸿蒙图片DrawableDescriptor
    uint32_t width = 0;   // 图片宽度,单位 px
    uint32_t height = 0;  // 图片高度,单位 px
};

// 定义结果图片信息结构体
__attribute__((visibility("default"))) struct ErrorImageInfo {
    std::string url;                // 图片URL
    bool isUnsupportedType = false; // 是否为不支持的格式
    int errorCode = -1;             // 错误码
};

// 定义图片请求回调函数类型
using ImageRequestCallback = std::function<void(const std::variant<ResultImageInfo, ErrorImageInfo>)>;

__attribute__((visibility("default"))) 
class JDImageLoadHelper {
public:
    // 加载图片，返回值为 requestKey,用于取消请求
    __attribute__((visibility("default"))) 
    static std::string loadImage(const LoadRequestOptions &options, ImageRequestCallback &&onCallback) noexcept;
    
    // 同步加载本地图片
    __attribute__((visibility("default"))) 
    static std::variant<ResultImageInfo, ErrorImageInfo> loadLocalImageSync(const LoadRequestOptions &options) noexcept;
    
    // 仅从内存缓存中同步加载图片，如果内存缓存未命中则返回错误
    __attribute__((visibility("default"))) 
    static std::variant<ResultImageInfo, ErrorImageInfo> loadFromMemoryCacheSync(const LoadRequestOptions &options) noexcept;
    
    // 取消图片加载
    __attribute__((visibility("default")))
    static void cancelLoadImage(std::string key) noexcept;
    
    // 通过Buffer同步解码图片
    __attribute__((visibility("default")))
    static std::variant<ResultImageInfo, ErrorImageInfo> decodeImageFromBuffer(const BufferInputOptions &options) noexcept;
    
    // 通过Buffer同步获取图片尺寸信息
    __attribute__((visibility("default")))
    static std::variant<ImageSizeInfo, ErrorImageInfo> getImageSizeFromBuffer(const char* buffer, size_t bufferSize) noexcept;

};

} // namespace JDImageHarmony
#endif // JDIMAGEC_JDIMAGE_H