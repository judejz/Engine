# GPU 抽象层架构 (GPU Abstraction Architecture)

> 返回 [L1 索引](README.md) · 上级 [graphic](graphic.md) · 关联 [PhysicalView §6](../PhysicalView.md) · [ProcessView §2 GPU 线程](../ProcessView.md)

---

## 1. 概述 (Overview)

GPU 抽象层位于 `graphic::graphic_2d` 子系统的 `render_service_base/render_backend/` 模块内，负责屏蔽不同平台和不同 GPU API 的差异，为上层渲染管线提供统一的 GPU 上下文创建、Surface 管理、帧提交接口。

核心设计目标：

- **后端可切换**：通过工厂模式在 GLES / Vulkan / Raster 三种后端之间选择
- **平台可扩展**：`PlatformName` 枚举支持 OHOS、Android、iOS、Windows、Darwin 五个平台
- **生命周期统一**：所有后端实现同一套 `RenderContextBase` 虚接口

**命名空间**：`Keels::Rosen`

**关键源码路径**：
- `foundation/graphic/graphic_2d/rosen/modules/render_service_base/include/render_backend/` — 接口与枚举定义
- `foundation/graphic/graphic_2d/rosen/modules/render_service_base/src/render_backend/` — 工厂与后端实现
- `foundation/graphic/graphic_2d/rosen/modules/2d_graphics/src/render_context/` — 高层 GPU 上下文与内存管理
- `foundation/graphic/graphic_2d/graphic_config.gni` — 构建开关

---

## 2. 后端选择 — 工厂模式 (Backend Selection — Factory Pattern)

### 2.1 RenderContextBaseFactory

纯静态工厂类，根据 `RenderType` 和运行时系统属性创建对应的 `RenderContextBase` 实例。

**文件**：`render_service_base/include/render_backend/render_context_factory.h`

```cpp
// Keels::Rosen
class RenderContextBaseFactory {
public:
    static std::shared_ptr<RenderContextBase> CreateRenderContext(
        RenderType renderType = RenderType::GLES);
};
```

### 2.2 选择逻辑

工厂内部分派逻辑（`#if defined(ROSEN_OHOS)` 编译期限定）：

| 条件 | 创建实例 |
|------|---------|
| `renderType == RenderType::GLES` | `RenderContextOhosGl` |
| `renderType == RenderType::RASTER` | `RenderContextOhosRaster` |
| 其它 + `RS_ENABLE_VK` 已定义 + `RSSystemProperties::GetGpuApiType()` 为 `VULKAN` 或 `DDGR` | `RenderContextOhosVk` |

创建后统一设置平台标识：

```cpp
renderContext->SetPlatformName(PlatformName::OHOS);
renderContext->SetRenderType(renderType);
```

### 2.3 运行时 GPU API 类型

`GpuApiType` 枚举（`2d_graphics/include/utils/system_properties.h`）：

```cpp
enum class GpuApiType {
    OPENGL = 0,
    VULKAN,
    DDGR,     // Drawing Direct GPU Rendering 优化路径
};
```

`RSSystemProperties::GetGpuApiType()` 在运行时查询系统属性决定当前设备使用的 GPU API。

### 2.4 RenderContextFactory（2d_graphics 层）

`2d_graphics` 模块有独立的单例工厂 `RenderContextFactory`，管理高层 `RenderContext`（持有 `Drawing::GPUContext`、EGL 初始化和 Shader Cache）。

**文件**：`2d_graphics/src/render_context/render_context.h`

```cpp
class RenderContextFactory {
public:
    static RenderContextFactory& GetInstance();
    RenderContext* CreateEngine();     // 单例
    RenderContext* CreateNewEngine();
};
```

### 2.5 调用方

`RSRenderThread`（客户端渲染线程）通过 `RenderContextBaseFactory` 创建上下文：

```cpp
// render_service_client/core/pipeline/rs_render_thread.cpp
renderContext_ = RenderContextBaseFactory::CreateRenderContext();
```

---

## 3. RenderContext 接口契约 (RenderContext Interface Contract)

### 3.1 RenderContextBase — 基类接口

**文件**：`render_service_base/include/render_backend/render_context_base.h`

```cpp
class RenderContextBase {
public:
    virtual void    Init() = 0;
    virtual bool    IsContextReady();
    virtual void    MakeCurrent(void* curSurface, void* curContext);
    virtual void*   CreateContext(bool share = false);
    virtual bool    CreateSurface(const std::shared_ptr<RSRenderSurfaceFrame>& frame);
    virtual void    DestroySurface(const std::shared_ptr<RSRenderSurfaceFrame>& frame);
    virtual void    DamageFrame(const std::shared_ptr<RSRenderSurfaceFrame>& frame);
    virtual int32_t GetBufferAge();
    virtual void    SwapBuffers(const std::shared_ptr<RSRenderSurfaceFrame>& frame);
    virtual void    Destroy();

    void SetPlatformName(const PlatformName&);
    void SetRenderType(const RenderType&);
protected:
    std::shared_ptr<RSRenderSurfaceFrame> frame_;
    PlatformName platformName_ = PlatformName::OHOS;
    RenderType   renderType_   = RenderType::GLES;
};
```

### 3.2 枚举定义

**文件**：`render_service_base/include/render_backend/rs_render_surface_frame.h`

```cpp
enum PlatformName { OHOS, ANDROID, IOS, WINDOWS, DARWIN };
enum RenderType   { RASTER, GLES, VULKAN };
```

### 3.3 各后端实现差异

| 方法 | `RenderContextOhosGl` | `RenderContextOhosVk` | `RenderContextOhosRaster` |
|------|----------------------|----------------------|--------------------------|
| `Init()` | EGL Display/Context，`eglChooseConfig` GLES3 | `VulkanWindow::InitializeVulkan()` | 空实现 |
| `IsContextReady()` | `eglContext_ != EGL_NO_DISPLAY` | `vulkanWindow_ != nullptr` | 基类默认 `false` |
| `MakeCurrent()` | `eglMakeCurrent()` | 未覆写（基类空） | 未覆写 |
| `CreateContext()` | `eglCreateContext()`，`share=true` 时传入共享上下文并加锁 | 未覆写 | 未覆写 |
| `CreateSurface()` | `eglCreateWindowSurface()` + NativeWindowHandleOpt | `VulkanNativeSurfaceOHOS` + `VulkanWindow` | `producer->RequestBuffer()` + CPU `Map()` |
| `DamageFrame()` | `eglSetDamageRegionKHR()` 脏区域矩形列表 | 日志标记"不支持" | TBD |
| `GetBufferAge()` | `eglQuerySurface(EGL_BUFFER_AGE_KHR)` | 返回 -1（不支持） | 基类默认 0 |
| `SwapBuffers()` | `eglSwapBuffers()` | `vulkanWindow_->SwapBuffers()` | `producer->FlushBuffer()` |

**头文件路径**：

| 后端 | 头文件 |
|------|--------|
| GL | `render_backend/ohos/render_context_ohos_gl.h` |
| Vulkan | `render_backend/ohos/render_context_ohos_vk.h` |
| Raster | `render_backend/ohos/render_context_ohos_raster.h` |

### 3.4 线程亲和性 (Thread Affinity)

GPU 上下文操作必须在 GPU 线程执行（priority = -10）。`TaskExecutor::TaskType::GPU` 对应 `gpuRunner_`，由 `ThreadModelImpl` 控制：

| `hasGpuThread` | 行为 |
|---------------|------|
| `true` | 创建独立 `<N>.gpu` 线程 |
| `false` | GPU runner 退化为 UI runner（合并到 UI 线程） |

参见 `ace_engine/frameworks/core/common/thread_model_impl.cpp`。

---

## 4. 资源生命周期 (Resource Lifecycle)

### 4.1 Surface 生命周期

```
CreateSurface() → [配置 NativeWindow] → MakeCurrent() → 渲染循环 → SwapBuffers() → DestroySurface()
```

GL 后端 `CreateSurface()` 流程：
1. 从 `SurfaceConfig::producer` 创建 `NativeWindow`
2. 通过 `NativeWindowHandleOpt` 设置像素格式、Buffer 尺寸、色域、UI 时间戳
3. 可选启用 AFBC 压缩（`RS_ENABLE_AFBC` + `RSSystemProperties::GetAFBCEnabled()`）
4. 创建 `EGLSurface` 并 `MakeCurrent`

Vulkan 后端 `CreateSurface()` 流程：
1. 创建 `NativeWindow` 并配置属性（格式、AFBC、尺寸、色域、时间戳）
2. 创建 `VulkanNativeSurfaceOHOS` → `VulkanWindow`

### 4.2 Buffer Age 与增量渲染 (Incremental Rendering)

Buffer Age 是三重缓冲机制下判断当前 Back Buffer 陈旧程度的关键数据，用于计算最小重绘区域。

- **GL**：`eglQuerySurface(EGL_BUFFER_AGE_KHR)`
- **Vulkan**：返回 -1（尚未支持）
- **Raster**：基类默认 0

`RSDirtyRegionManager::MergeHistory(age, rect)` 将当前帧脏区域与历史 `age` 帧脏区域合并，详见 [L2 渲染优化算法 §2](../LogicalView2/rendering-optimization.md)。

### 4.3 DamageFrame — 脏区域提交

`DamageFrame()` 通过 `eglSetDamageRegionKHR()`（GL）将脏区域矩形列表提交给 EGL，通知合成器仅合成变化区域。支持 `GetPixelAlignedRect()` 做 `ALIGNED_BITS`（32）像素对齐优化。

---

## 5. GPU 内存管理 (GPU Memory Management)

### 5.1 MemoryHandler — 冗余资源清理

**文件**：`2d_graphics/src/render_context/memory_handler.h`

```cpp
class MemoryHandler {
public:
    static void ConfigureContext(Drawing::GPUContextOptions* context,
        const char* identity, const size_t size,
        const std::string& cacheFilePath, bool isUni = true);
    static void ClearRedundantResources(Drawing::GPUContext* gpuContext);
};
```

`ClearRedundantResources()` 策略：
1. `gpuContext->Flush()` 刷新 GPU 命令
2. `gpuContext->PerformDeferredCleanup(std::chrono::seconds(10))` — 清理 10 秒内未使用的 GPU 资源

### 5.2 ShaderCache — 着色器缓存

**文件**：`2d_graphics/src/render_context/shader_cache.h`

实现 `Drawing::GPUContextOptions::PersistentCache` 接口，磁盘持久化着色器编译结果。

- 通过 `MemoryHandler::ConfigureContext()` 配置到 `GPUContext`
- 缓存路径（统一渲染模式）：`/data/service/el0/render_service`
- 支持运行时查询 (`QuerryShaderSize()`) 和清理 (`CleanAllShaders()`)

### 5.3 Skia / Drawing GPU 上下文

高层 `RenderContext` 持有 `Drawing::GPUContext`（对 Skia `GrDirectContext` 的封装）：

- `SetUpGpuContext()` — 初始化 GPU 绘图上下文
- `ClearRedundantResources()` — 委托给 `MemoryHandler`
- `AbandonContext()` — Vulkan 上下文丢失时放弃 GPU 资源引用

### 5.4 后台线程 GPU 上下文共享

`RSBackgroundThread` 和 `RSRecordingThread` 通过 `CreateShareGPUContext()` / `CreateShareGrContext()` 创建共享 `Drawing::GPUContext`，根据 `GpuApiType` 选择 GL 或 Vulkan 初始化路径。

### 5.5 Malloc Cache 清理

`BackgroundTaskExecutor` 空闲时调用 `PurgeMallocCache()` 回收 CPU 侧由 Skia allocator 占用的内存。iOS 端 `AceContainerSG` 在 GC 触发时同样调用。

---

## 6. 平台适配矩阵 (Platform Adaptation Matrix)

| 平台 | 默认后端 | 可选后端 | GPU 上下文类型 | 特性守卫 |
|------|---------|---------|--------------|---------|
| OHOS (`ohos_keels`) | GLES (`EGL_OPENGL_ES3_BIT`) | Vulkan / DDGR（phone/pc/tablet/wearable 自动启用） | EGL + `EGL_PLATFORM_OHOS_KHR` | `ROSEN_OHOS`, `RS_ENABLE_VK`, `RS_ENABLE_GL` |
| Android | GLES | Vulkan（opt-in） | EGL | `ACE_ENABLE_GL`, `ACE_ENABLE_VK` |
| iOS | GLES（EGL shim） | — | EGL（通过 ANGLE 或平台 shim） | `ROSEN_IOS` |
| Preview | GLES | — | EGL | `ROSEN_CROSS_PLATFORM` |
| Windows / Darwin | GLES | — | EGL | `is_cross_platform = true` |

> **注**：iOS 使用 EGL 兼容层（参见 `render_context_egl_defines.h` 在 `ROSEN_IOS` 下的替换）。Metal 后端尚未在代码中体现。

---

## 7. 构建配置 (Build Configuration)

所有 GPU 相关 GN 开关定义于 `foundation/graphic/graphic_2d/graphic_config.gni`。

### 7.1 主要开关

| 开关 | 默认值 | 影响 | C++ define |
|------|-------|------|-----------|
| `graphic_2d_feature_ace_enable_gpu` | `true` | 主 GPU 总开关 | `ACE_DISABLE_GL`（关闭时） |
| `graphic_2d_feature_enable_vulkan` | `false`（phone/pc/tablet/wearable 时 `true`） | Vulkan 后端 | `ACE_ENABLE_VK`, `RS_ENABLE_VK` |
| `graphic_2d_feature_enable_opengl` | `true` | OpenGL ES 后端 | `ACE_ENABLE_GL`, `RS_ENABLE_GL` |
| `graphic_2d_feature_enable_ddgr` | `false` | Drawing Direct GPU Rendering | `ENABLE_DDGR_OPTIMIZE` |
| `use_new_render_context` | `false` | 新 RenderContext 实现 | 影响 BUILD.gn 源码选择 |

### 7.2 辅助开关

| 开关 | 默认值 | 影响 |
|------|-------|------|
| `graphic_2d_feature_enable_afbc` | `false` | ARM AFBC 帧缓冲压缩 → `RS_ENABLE_AFBC` |
| `graphic_2d_feature_parallel_render_enable` | `true` | 并行 RS 渲染 |
| `graphic_2d_feature_parallel_upload_enable` | `true` | 并行纹理上传 |
| `graphic_2d_feature_enable_stack_culling` | `false`（phone/pc/tablet/wearable 时 `true`） | 栈式遮挡剔除 → `RS_ENABLE_STACK_CULLING` |
| `graphic_2d_feature_enable_opinc` | `false`（phone/tablet 时 `true`） | 增量绘制优化 → `DDGR_ENABLE_FEATURE_OPINC` |
| `graphic_2d_feature_enable_filter_cache` | `true` | 滤镜缓存 |
| `graphic_2d_feature_rs_enable_uni_render` | `false` | 统一渲染模式 |

### 7.3 产品自动升级规则

`graphic_config.gni` 中根据 `graphic_2d_feature_product` 自动设置组合开关：

```
phone / pc / tablet / wearable → enable_vulkan = true, enable_stack_culling = true
phone / tablet                 → enable_opinc = true
```

---

## 8. 约束与规则 (Constraints & Rules)

### 8.1 五层架构约束

参见 [ProjectRule.md §2–3](../ProjectRule.md)：

- **无上向依赖**：Render Service 层不得调用 Framework Core 或 Frontend DSL
- **无跨层调用**：Frontend 不得直接操作 RenderContext
- **平台隔离**：GPU 平台特定代码限于 `render_backend/ohos/` 目录，通过 `RenderContextBase` 虚接口解耦

### 8.2 GPU 线程规则

- `MakeCurrent()`、`SwapBuffers()`、`CreateSurface()` 等操作必须在 GPU 线程（`TaskType::GPU`）执行
- GPU 线程 priority = -10，低于 UI 线程 (-15)
- `hasGpuThread=false` 时 GPU runner 退化为 UI runner

### 8.3 VSync 期间禁止阻塞

`FlushVsync` 六阶段内禁止堆分配、禁止阻塞调用（[ProjectRule.md §3](../ProjectRule.md)）。GPU 资源清理（`ClearRedundantResources()`）应在帧间空闲期执行。

### 8.4 资源清理安全规则

- `Destroy()` / `DestroySurface()` 前须确保上下文不再被任何线程引用
- GL 销毁序列：`eglMakeCurrent(NO_SURFACE, NO_CONTEXT)` → `eglDestroyContext()` → `eglDestroySurface()` → `eglTerminate()` → `eglReleaseThread()`
- Vulkan 上下文丢失时通过 `AbandonContext()` 放弃引用，避免 double-free
