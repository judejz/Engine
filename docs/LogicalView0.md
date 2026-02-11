# CJMP 引擎逻辑视图 (Logical View)

## 1. 概述 (Overview)

逻辑视图描述了 CJMP 引擎（一个跨平台 UI 渲染引擎）的静态结构。它详细介绍了分层架构、核心组件关系、UI 组件系统以及渲染管线设计。

该引擎遵循“第一性原理”方法，重点关注：
*   **高性能 (High Performance)**：高效的渲染管线和优化策略。
*   **低内存 (Low Memory)**：优化的内存使用和资源管理。
*   **代码体积 (Code Size Footprint)**：模块化设计以保持二进制体积小巧。

## 2. 分层架构 (Layered Architecture)

CJMP 引擎采用五层架构模型，确保关注点分离和平台独立性。

```mermaid
graph TD
    subgraph AppLayer ["应用层 (Application Layer)"]
        Taro["京东 Taro Native 应用"]
        CJMP["CJMP 应用"]
        Card["卡片应用"]
        RN["其他 RN 应用"]
    end

    subgraph FrontendLayer ["前端框架层 (Frontend Framework Layer)"]
        ArkTS["ArkTS (传统)"]
        JS["JavaScript (传统)"]
        CJUI["仓颉 UI (声明式)"]
        RN_FW["React Native"]
        
        Bridge["桥接层: CJ Bridge / NAPI"]
    end

    subgraph CoreLayer ["框架核心层 (Framework Core Layer)"]
        Pipeline["管线上下文 (Pipeline Context)"]
        Component["组件系统 (Component System)"]
        Layout["布局引擎 (Layout Engine)"]
        Animation["动画系统 (Animation System)"]
        Event["事件/输入管理器 (Event/Input Manager)"]
        Access["无障碍 (Accessibility)"]
        Infra["基础设施 (Base): 资源, 国际化, 任务调度器"]
    end

    subgraph RenderLayer ["渲染服务层 (Render Service Layer)"]
        Rosen["Rosen 渲染"]
        Skia["绘图 (Skia)"]
        Effect["特效模块 (Effect Module)"]
        Typo["排版引擎 (Typography Engine)"]
        
        RenderFeat["特性: RS 动画, VSync, 合成, GPU 内存"]
    end

    subgraph PlatformLayer ["平台适配层 (Platform Adaptation Layer - OSAL)"]
        OHOS["OpenHarmony"]
        Android["Android"]
        iOS["iOS"]
        Preview["预览 (Preview)"]
    end

    %% 层级连接
    CJMP --> CJUI
    CJUI --> Bridge
    Bridge --> Pipeline
    Pipeline --> Rosen
    Rosen --> OHOS
```

### 关键特性 (Key Characteristics)
- **分层解耦**：每层职责单一，便于维护和扩展。
- **跨平台抽象**：通过平台适配层提供统一接口。
- **多前端支持**：主要支持仓颉 UI 和类 React Native 方案 (TaroNative)；传统支持 ArkTS/JS。
- **高性能渲染**：基于 Skia 的自渲染引擎。
- **模块化设计**：组件化架构，支持按需集成。

---

## 3. 框架核心层 (Framework Core Layer)

该层包含 UI 框架的业务逻辑，管理 UI 树、布局、事件和动画。

### 3.1 管线上下文 (渲染管线) (Pipeline Context)

`PipelineContext` 是引擎的中央协调器，管理渲染生命周期和数据流。

**核心职责**：
- 管理渲染管线生命周期。
- 协调模块间的数据流。
- 处理 UI 状态变更和更新调度。
- 维护组件树和渲染树之间的关系。

**六阶段渲染流程**：
由 VSync (`PipelineContext::FlushVsync`) 触发，管线分六个阶段执行：

```cpp
// foundation/arkui/ace_engine/frameworks/core/pipeline_ng/pipeline_context.cpp
void PipelineContext::FlushVsync(uint64_t nanoTimestamp, uint32_t frameCount)
{
    window_->Lock();
    
    // 1. 动画与预处理阶段 (Animation & Pre-processing Phase)
    ProcessDelayTasks();
    DispatchDisplaySync(nanoTimestamp);
    FlushAnimation(nanoTimestamp);
    FlushFrameCallback(nanoTimestamp);
    
    // 2. 构建阶段 (Build Phase) - 处理 UI 更新
    FlushBuild();
    
    // 3. 布局阶段 (Layout Phase) - 计算组件位置和尺寸
    taskScheduler_->StartRecordFrameInfo();
    // FlushTask() 内部处理布局计算
    
    // 4. 绘制阶段 (Paint Phase) - 生成绘制命令
    UIObserverHandler::GetInstance().HandleLayoutDoneCallBack();
    taskScheduler_->FlushPersistAfterLayoutTask();
    taskScheduler_->FinishRecordFrameInfo();
    
    // 5. 动画收尾与修饰器绘制阶段 (Animation Closure & Modifier Draw Phase)
    FlushAnimationClosure();
    window_->FlushModifier();
    
    // 6. 显示阶段 (Display Phase) - 提交至 GPU
    FlushFrameRate();
    FlushMessages();
    
    window_->Unlock();
}
```

### 3.2 组件系统 (Component System)

组件系统定义了 UI 元素的结构和行为。

**层级结构**：
```mermaid
classDiagram
    class UINode {
        +ID, Tag, Visibility (可见性)
        +AddChild() (添加子节点)
        +RemoveChild() (移除子节点)
    }
    class FrameNode {
        +Layout Properties (布局属性)
        +Style Properties (样式属性)
        +Render Properties (渲染属性)
    }
    class Pattern {
        +OnAttachToMainTree() (挂载到主树)
        +OnDetachFromMainTree() (从主树卸载)
    }
    UINode <|-- FrameNode
    FrameNode *-- Pattern
```

**生命周期管理**：
引擎实现了三层生命周期系统 (UI_NODE, FRAME_NODE, PATTERN)。

*   **创建 (Creation)**: `FrameNode::CreateFrameNode`
*   **初始化 (Initialization)**: `FrameNode::InitializePatternAndContext`
*   **挂载/显示 (Attach/Visible)**: `FrameNode::OnAttachToMainTree` -> `pattern_->OnAttachToMainTree()`
*   **卸载/隐藏 (Detach/Hidden)**: `FrameNode::OnDetachFromMainTree` -> `pattern_->OnDetachFromMainTree()`
*   **销毁 (Destruction)**: `FrameNode::~FrameNode`

**属性系统**：
使用基于宏的系统以确保类型安全和高效的变更检测。

```cpp
// foundation/arkui/ace_engine/frameworks/core/components_ng/property/property.h
class ACE_EXPORT Property : public virtual AceType {
    // ...
    PropertyChangeFlag propertyChangeFlag_ = PROPERTY_UPDATE_NORMAL;
};

// 更新标志 (Update Flags)
PROPERTY_UPDATE_MEASURE         // 需要重新测量 (Requires Remeasure)
PROPERTY_UPDATE_LAYOUT          // 需要重新布局 (Requires Relayout)
PROPERTY_UPDATE_RENDER          // 需要重新绘制 (Requires Repaint)
```

### 3.3 布局引擎 (Layout Engine)

布局引擎计算 UI 的几何信息。它支持 Flex、Grid、绝对定位 (Absolute)、相对定位 (Relative) 和约束布局 (Constraint)。

**核心实现**：
```cpp
// foundation/arkui/ace_engine/frameworks/core/components_ng/layout/layout_wrapper_node.h
class ACE_EXPORT LayoutWrapperNode : public LayoutWrapper {
public:
    // 核心测量和布局方法 (Core Measure and Layout methods)
    void Measure(const std::optional<LayoutConstraintF>& parentConstraint = std::nullopt);
    void Layout(const std::optional<OffsetF>& parentOffset = std::nullopt);
    
    RefPtr<GeometryNode> geometryNode_;
    RefPtr<LayoutProperty> layoutProperty_;
};
```

### 3.4 动画系统 (Animation System)

支持物理动画 (Spring)、插值器和复杂的动画组。

**物理动画引擎**：
```cpp
// foundation/arkui/ace_engine/frameworks/core/animation/motion.h
class SpringMotion : public Motion {
public:
    // 核心弹簧物理算法 (Core Spring Physics Algorithm)
    double CalculateVelocity(double displacement, double velocity, double dt) override {
        // 胡克定律 (Hooke's Law): F = -kx
        const double springForce = -displacement * omega_ * omega_;
        // 阻尼 (Damping): F = -cv
        const double dampingForce = -velocity * 2 * dampingRatio_ * omega_;
        return velocity + (springForce + dampingForce) * dt;
    }
};
```

**插值器系统**：
支持线性 (Linear)、缓入 (EaseIn)、缓出 (EaseOut)、弹跳 (Bounce)、弹性 (Elastic) 和三次贝塞尔 (Cubic Bezier) 插值器。

### 3.5 事件与输入管理器 (Event & Input Manager)

处理触摸、手势、键盘和鼠标事件。

**手势仲裁**：
`GestureReferee` 管理多个手势之间的冲突解决。

```cpp
// foundation/arkui/ace_engine/frameworks/core/components_ng/gestures/gesture_referee.h
class GestureReferee {
public:
    void AddGestureRecognizer(const RefPtr<GestureRecognizer>& recognizer);
    
    // 仲裁决策 (Arbitration Decision)
    bool ShouldAcceptGesture(const RefPtr<GestureRecognizer>& recognizer);
    bool ShouldRejectGesture(const RefPtr<GestureRecognizer>& recognizer);
    
    void HandleGestureConflict(const std::vector<RefPtr<GestureRecognizer>>& candidates);
};
```

### 3.6 基础设施 (资源管理) (Infrastructure - Resource Management)

位于 `frameworks/base`，处理资源、国际化 (i18n) 和任务调度。

**资源管理器**：
支持多级资源查找 (主题 > 区域 > 密度)。

```cpp
// utils/global/resource_management/interfaces/inner_api/include/resource_manager.h
class ResourceManager {
public:
    std::string GetResource(ResourceType type, const std::string& name,
                           const std::string& locale = "", 
                           const std::string& theme = "",
                           const std::string& density = "");
};
```

---

## 4. 渲染服务层 (Render Service Layer)

该层处理实际的绘制命令，由 Rosen 引擎和 Skia 支持。

### 4.1 渲染优化 (Rendering Optimization)

**脏区域追踪**：
通过追踪和合并更新区域来减少过度绘制。

```cpp
// foundation/graphic/graphic_2d/rosen/modules/render_service_base/include/pipeline/rs_dirty_region_manager.h
class RSDirtyRegionManager {
public:
    enum class DirtyRegionType {
        UPDATE_DIRTY_REGION,
        OVERLAY_RECT,
        FILTER_RECT,
        // ...
    };
    
    void MergeDirtyRegions(); // 合并区域以最小化绘制调用 (Merges regions to minimize draw calls)
};
```

**批量绘制**：
合并相邻或相交的绘制命令。

```cpp
// foundation/graphic/graphic_2d/rosen/modules/2d_graphics/src/drawing/recording/draw_cmd_list.h
class DrawCmdList {
    // ...
    // 合并绘制区域算法 (Merge Draw Areas Algorithm)
    std::vector<RectI> MergeDrawAreas(const std::vector<RectI>& areas);
};
```

**GPU 上下文管理**：
高效管理 GPU 上下文生命周期和池化。

```cpp
// foundation/graphic/graphic_2d/rosen/modules/2d_graphics/src/render_context/render_context.h
class RenderContext {
    class GPUContextPool {
        // 获取/释放上下文以避免创建开销 (Acquire/Release Contexts to avoid creation overhead)
        std::shared_ptr<Drawing::GPUContext> AcquireContext(const std::string& identifier);
    };
};
```

### 4.2 排版引擎 (Typography Engine)

基于 Texgine 和 Skia，提供高质量的文本布局和渲染。

```cpp
// foundation/graphic/graphic_2d/rosen/modules/texgine/export/texgine/typography.h
class Typography {
public:
    void Layout(double width);
    // ...
    void SetTextEngine(TextEngine engine); // 支持 Texgine/Skia/Txt
};
```

### 4.3 特效模块 (Effect Module)

提供运行时着色器特效、滤镜和图像处理（例如 Kawase 模糊）。

```cpp
// foundation/graphic/graphic_2d/rosen/modules/graphics_effect/runtime_effect.h
class RuntimeEffect : public virtual AceType {
    static RefPtr<RuntimeEffect> CreateForShader(const std::string& sksl);
    // ...
};
```

---

## 5. 平台适配层 (Platform Adaptation Layer - OSAL)

平台适配层使用**适配器模式 (Adapter Pattern)** 屏蔽了上层对操作系统差异的感知。

### 5.1 架构 (Architecture)

*   **接口**：定义在 `frameworks/core` (例如 `ResourceAdapter`, `FontPlatform`)。
*   **实现**：位于 `adapter/{platform}` (Android, iOS, OpenHarmony)。

### 5.2 实现示例 (Implementation Examples)

**资源适配器**：
```cpp
// foundation/arkui/ace_engine/frameworks/core/components/theme/resource_adapter.h
class ResourceAdapter : public virtual AceType {
    virtual Color GetColor(uint32_t resId) = 0;
    virtual std::string GetString(uint32_t resId) = 0;
};
```

**平台视图 (Android)**：
```java
// foundation/arkui/ace_engine/adapter/android/capability/java/src/ohos/ace/adapter/capability/platformview/AcePlatformViewAosp.java
public void setPlatformView(IPlatformView platformView) {
    synchronized (PLATFORM_VIEW_LOCK) {
        this.platformView = platformView;
    }
}
```

---

## 6. 基础设施与工具 (Infrastructure & Utilities)

### 6.1 内存管理 (Memory Management)

CJMP 引擎使用自定义的引用计数系统 (`AceType`)，该系统针对性能进行了优化，相较于 `std::shared_ptr`，在单线程场景下避免了原子操作。

```cpp
// foundation/arkui/ace_engine/frameworks/base/memory/ref_counter.h
class ThreadUnsafeCounter final {
    int32_t count_ { 0 }; // 非原子 int 以提高性能 (Non-atomic int for performance)
};
```

### 6.2 设计模式 (Design Patterns)

*   **单例容器 (Singleton Container)**：管理全局实例。
*   **插件服务器 (Plugin Server)**：管理动态能力。
*   **工厂模式 (Factory Pattern)**：广泛用于组件和属性的创建 (`Pattern::CreatePaintProperty`)。

---

*有关特定模块的深度实现细节，请参阅各部分中提供的代码引用。*
