# 逻辑视图 (Logical View)

## 概述

逻辑视图描述了 CJMP Engine 跨平台 UI 渲染引擎的静态结构，包括系统的分层架构、核心组件关系、UI 组件系统、渲染管线设计等关键逻辑架构元素。

## 分层架构设计

### 五层架构模型

```
┌─────────────────────────────────────────────────────────────┐
│                    应用层 (Application Layer)                 │
│  ┌─────────────┬─────────────┬─────────────┬─────────────┐  │
│  │  京东Taro   │   CJMP       │    卡片     │  其他RN应用  │  │
│  │  Native应用 │  应用         │    应用     │             │  │
│  │  (TaroNative)│            │             │             │  │
│  └─────────────┴─────────────┴─────────────┴─────────────┘  │
├─────────────────────────────────────────────────────────────┤
│                  前端框架层 (Frontend Framework Layer)       │
│  ┌─────────────┬─────────────┬─────────────┬─────────────┐  │
│  │   ArkTS     │ JavaScript  │   仓颉UI    │  React      │  │
│  │ (Legacy)    │ (Legacy)    │  (声明式)   │  Native     │  │
│  └──────┬──────┴──────┬──────┴──────┬──────┴──────┬──────┘  │
│         │   JS Bridge │  CJ Bridge  │  JSI/NAPI   │         │
│         └─────────────┴─────────────┴─────────────┘         │
├─────────────────────────────────────────────────────────────┤
│                                   框架核心层 (Framework Core Layer)          │
│  ┌─────────────┬─────────────┬─────────────┬─────────────┐  │
│  │  Pipeline   │  Component  │   Layout    │  Animation  │  │
│  │   Context   │   System    │   Engine    │   System    │  │
│  ├─────────────┼─────────────┼─────────────┼─────────────┤  │
│  │ Event/Input │Accessibility│ Focus Mgr   │ Window Mgr  │  │
│  ├─────────────┴─────────────┴─────────────┴─────────────┤  │
│  │        Infrastructure (Base)                          │  │
│  │ Resource | i18n | Task Scheduler | Asset | Log/Trace  │  │
│  └───────────────────────────────────────────────────────┘  │
├─────────────────────────────────────────────────────────────┤
│                  渲染服务层 (Render Service Layer)          │
│  ┌─────────────┬─────────────┬─────────────┬─────────────┐  │
│  │   Rosen     │   Drawing   │   Effect    │ Typography  │  │
│  │  Render     │   (Skia)    │   Module    │   Engine    │  │
│  ├─────────────┼─────────────┼─────────────┼─────────────┤  │
│  │ RS Animation│ Display Sync│ Composition │ GPU Memory  │  │
│  │ (Server-Side)│   (Vsync)   │  (Pipeline) │   Manager   │  │
│  └─────────────┴─────────────┴─────────────┴─────────────┘  │
├─────────────────────────────────────────────────────────────┤
│                  平台适配层 (Platform Adaptation Layer)     │
│                     (OSAL - OS Abstraction Layer)           │
│  ┌─────────────┬─────────────┬─────────────┬─────────────┐  │
│  │  OpenHarmony│   Android   │     iOS     │   Preview   │  │
│  │   Platform  │   Platform  │   Platform  │             │  │
│  └─────────────┴─────────────┴─────────────┴─────────────┘  │
└─────────────────────────────────────────────────────────────┘
```

### 架构完善说明

为确保架构模型的全面性，补充了以下关键子系统：

1.  **Bridge Layer (桥接层层)**:
    *   位于前端框架与核心层之间，负责多语言环境（JS, ArkTS, Cangjie）与 C++ 引擎核心的高效通信。
    *   包含 JS Bridge (NAPI/JSI) 和 CJ Bridge (Cangjie Frontend)。

2.  **Framework Core Infrastructure (核心基础设施)**:
    *   **Infrastructure (Base)**: 包含资源管理 (Resource Manager)、国际化 (i18n)、任务调度 (Task Scheduler/Thread Model) 等基础能力，位于 `frameworks/base`。
    *   **Event & Accessibility**: 独立于 Pipeline 的输入事件分发系统 (Event Manager) 和无障碍服务 (Accessibility Manager)。

3.  **OSAL (操作系统抽象层)**:
    *   平台适配层的具体实现形式，通过 `adapter` 目录下的 `osal` 层屏蔽不同操作系统 (Android, iOS, OpenHarmony) 的差异。

### 架构特点

- **分层解耦**：每层职责单一，便于维护和扩展
- **跨平台抽象**：平台适配层提供统一的跨平台接口
- **多前端支持**：重点支持仓颉UI和类React Native方案（如TaroNative），ArkTS和JavaScript范式为legacy支持
- **高性能渲染**：基于 Skia 的自渲染引擎
- **模块化设计**：组件化架构，支持按需集成

---

## 第1层：应用层 (Application Layer)

### 层级职责

应用层是 CJMP Engine 的最顶层，负责承载各类基于引擎构建的应用程序。该层通过前端框架层与引擎核心进行交互，实现业务逻辑和UI展示。

### 核心组件

#### 1. Taro Native 应用
- **描述**：京东 Taro 框架的 Native 实现，支持 React/Vue 等前端框架
- **特点**：跨端开发能力，一套代码多端运行
- **集成方式**：通过 React Native 桥接层接入

#### 2. CJMP 应用
- **描述**：基于 CJMP Engine 构建的原生应用
- **特点**：直接使用引擎能力，性能最优
- **集成方式**：通过仓颉UI或直接API接入

#### 3. 卡片应用
- **描述**：轻量级卡片式应用
- **特点**：快速启动、低内存占用
- **集成方式**：通过 ArkTS 或 JavaScript 框架接入

#### 4. 其他 React Native 应用
- **描述**：第三方 React Native 应用
- **特点**：兼容 RN 生态
- **集成方式**：通过 JSI/NAPI 桥接层接入

### 应用生命周期管理

应用层通过容器模式管理应用生命周期：

```cpp
// 应用容器初始化
void AceContainer::CreateContainer(int32_t instanceId, FrontendType type, bool useNewPipeline)
{
    // 1. 创建容器实例
    auto aceContainer = AceType::MakeRefPtr<AceContainer>(instanceId, type, useNewPipeline);
    
    // 2. 注册到引擎
    AceEngine::Get().AddContainer(aceContainer->GetInstanceId(), aceContainer);
    
    // 3. 初始化管线
    aceContainer->Initialize();
    
    // 4. 前端状态更新
    auto front = aceContainer->GetFrontend();
    front->UpdateState(Frontend::State::ON_CREATE);
}
```

---

## 第2层：前端框架层 (Frontend Framework Layer)

### 层级职责

前端框架层负责提供多种前端开发范式，包括声明式UI、命令式UI等，并通过桥接层将前端代码转换为引擎可理解的指令。

### 核心组件

#### 1. ArkTS (Legacy)
- **描述**：OpenHarmony 原生开发语言
- **状态**：Legacy 支持
- **特点**：TypeScript 扩展，强类型约束

#### 2. JavaScript (Legacy)
- **描述**：传统 JavaScript 开发
- **状态**：Legacy 支持
- **特点**：灵活、生态丰富

#### 3. 仓颉UI (声明式)
- **描述**：基于仓颉语言的声明式UI框架
- **状态**：重点支持
- **特点**：
  - 原生性能
  - 类型安全
  - 编译时优化
  - 与 C++ 引擎无缝集成

#### 4. React Native
- **描述**：React Native 框架支持
- **状态**：重点支持
- **特点**：
  - RN 生态兼容
  - 虚拟DOM机制
  - 组件化开发

### 桥接层 (Bridge Layer)

桥接层位于前端框架与核心层之间，负责多语言环境与 C++ 引擎核心的高效通信。

#### JS Bridge (NAPI/JSI)

```cpp
// JSI/NAPI 桥接实现
class JSBridge {
public:
    // JS 到 C++ 的函数注册
    void RegisterFunction(const std::string& name, JSFunctionCallback callback);
    
    // C++ 到 JS 的函数调用
    void CallJSFunction(const std::string& name, const JSValue& args);
    
    // 对象绑定
    void BindObject(const std::string& name, JSObject* obj);
    
private:
    JSRuntime* runtime_;
    JSContext* context_;
};
```

**特点**：
- 高性能：JSI 提供零拷贝数据传输
- 类型安全：支持强类型绑定
- 内存管理：自动垃圾回收集成

#### CJ Bridge (Cangjie Frontend)

```cpp
// 仓颉前端桥接
class CJBridge {
public:
    // 仓颉到 C++ 的函数注册
    void RegisterCJFunction(const std::string& name, CJFunctionCallback callback);
    
    // C++ 到仓仓颉的函数调用
    void CallCJFunction(const std::string& name, const CJValue& args);
    
    // 类型转换
    template<typename T>
    T ConvertToCJType(const cpp_value_t& value);
    
private:
    CJRuntime* runtime_;
    CJContext* context_;
};
```

**特点**：
- 原生集成：与 C++ 引擎深度集成
- 编译时优化：类型信息在编译时确定
- 零开销抽象：无运行时性能损失

### 前端框架集成

#### React Native 集成

```cpp
// RN 组件注册
void RegisterRNComponents() {
    // 注册 RN 核心组件
    RegisterComponent("View", RNViewComponent::Create);
    RegisterComponent("Text", RNTextComponent::Create);
    RegisterComponent("Image", RNImageComponent::Create);
    RegisterComponent("ScrollView", RNScrollViewComponent::Create);
    
    // 注册 RN 模块
    RegisterModule("NativeModules", NativeModuleRegistry::GetInstance());
}
```

#### 仓颉UI 集成

```cpp
// 仓颉组件注册
void RegisterCJComponents() {
    // 注册仓颉核心组件
    RegisterComponent("Column", "CJColumnComponent::Create");
    RegisterComponent("Row", "CJRowComponent::Create");
    RegisterComponent("Text", "CJTextComponent::Create");
    RegisterComponent("Image", "CJImageComponent::Create");
    
    // 注册仓颉装饰器
    RegisterDecorator("@State", StateDecorator::Apply);
    RegisterDecorator("@Builder", BuilderDecorator::Apply);
}
```

---

## 第3层：框架核心层 (Framework Core Layer)

### 层级职责

框架核心层是 CJMP Engine 的核心，负责 UI 层次结构管理、布局计算、动画执行、事件处理等核心功能。

### 核心组件

#### 1. Pipeline Context（渲染管线上下文）

**核心职责**：
- 管理整个渲染流水线的生命周期
- 协调各模块之间的数据流转
- 处理 UI 状态变化和更新调度
- 维护组件树和渲染树的关系

**关键接口**：
- `FlushVsync()` - Vsync 驱动的渲染入口
- `AddDirtyLayoutNode()` - 添加布局脏节点
- `AddDirtyRenderNode()` - 添加渲染脏节点
- `RequestFrame()` - 请求下一帧渲染

#### 2. Component System（组件系统）

**核心职责**：
- 定义 UI 元素的结构和行为
- 管理组件生命周期
- 处理属性更新和状态管理

**核心类**：
- `FrameNode` - UI 树的基本单元，代表可见的渲染节点
- `Pattern` - 组件行为模式，定义测量、布局、绘制行为
- `UINode` - UI 节点基类

#### 3. Layout Engine（布局引擎）

**核心职责**：
- 计算 UI 元素的几何信息
- 支持多种布局算法（Flex、Grid、Absolute、Relative、Constraint）

**核心类**：
- `LayoutAlgorithm` - 布局算法基类，负责测量和布局计算
- `LayoutWrapperNode` - 布局包装器，封装布局计算过程
- `LayoutProperty` - 布局属性管理
- `GeometryNode` - 几何信息管理

#### 4. Animation System（动画系统）

**核心职责**：
- 执行属性动画和物理动画
- 管理动画生命周期和插值器

**核心类**：
- `Animator` - 动画器，管理动画播放和插值
- `Scheduler` - 调度器，与 Vsync 同步
- `Interpolator` - 插值器，计算动画中间值

#### 5. Event/Input Manager（事件/输入管理器）

**核心职责**：
- 处理触摸、手势、键盘、鼠标事件
- 管理事件分发和手势仲裁

**核心类**：
- `EventManager` - 事件管理器，处理用户输入事件
- `EventHub` - 事件中心，分发事件到组件
- `GestureRecognizer` - 手势识别器

#### 6. Accessibility（无障碍服务）

**核心职责**：
- 提供无障碍功能支持
- 管理焦点和辅助功能

#### 7. Focus Manager（焦点管理器）

**核心职责**：
- 管理键盘导航和焦点移动
- 处理焦点事件

#### 8. Window Manager（窗口管理器）

**核心职责**：
- 管理窗口生命周期
- 处理窗口事件和属性

#### 9. Infrastructure (Base)（基础设施）

**核心职责**：
- 资源管理 (Resource Manager)
- 国际化 (i18n)
- 任务调度 (Task Scheduler/Thread Model)
- 资产管理 (Asset)
- 日志和追踪 (Log/Trace)

### 组件交互关系

```mermaid
graph TB
    subgraph "渲染管线核心"
        PC[PipelineContext<br/>管线上下文]
        UTS[UITaskScheduler<br/>任务调度器]
    end
    
    subgraph "UI节点树"
        FN[FrameNode<br/>框架节点]
        PT[Pattern<br/>行为模式]
        UIN[UINode<br/>UI节点基类]
    end
    
    subgraph "布局系统"
        LA[LayoutAlgorithm<br/>布局算法]
        LWN[LayoutWrapperNode<br/>布局包装器]
    end
    
    subgraph "事件系统"
        EM[EventManager<br/>事件管理器]
        EH[EventHub<br/>事件中心]
    end
    
    subgraph "动画系统"
        AN[Animator<br/>动画器]
        SCH[Scheduler<br/>调度器]
    end
    
    subgraph "外部输入"
        VSYNC[Vsync信号]
        INPUT[用户输入<br/>触摸/键盘/鼠标]
    end
    
    VSYNC -->|FlushVsync| PC
    INPUT -->|OnTouchEvent/OnKeyEvent| PC
    
    PC -->|持有| UTS
    PC -->|持有| EM
    PC -->|持有| AN
    
    FN -->|继承| UIN
    FN -->|持有| PT
    FN -->|实现| LWN
    
    PT -->|创建| LA
    LWN -->|使用| LA
    
    UTS -->|调度| FN
    FN -->|创建任务| UTS
    
    FN -->|持有| EH
    EM -->|分发事件| FN
    
    AN -->|持有| SCH
    SCH -->|驱动| AN
```

### 数据流转

#### Vsync 驱动的渲染流程

```mermaid
sequenceDiagram
    participant VSYNC as Vsync信号
    participant PC as PipelineContext
    participant UTS as UITaskScheduler
    participant FN as FrameNode
    participant LWN as LayoutWrapperNode
    participant LA as LayoutAlgorithm
    participant AN as Animator
    
    VSYNC->>PC: FlushVsync(nanoTimestamp)
    PC->>PC: DispatchDisplaySync()
    PC->>PC: FlushAnimation()
    PC->>PC: FlushTouchEvents()
    PC->>PC: FlushBuild()
    
    PC->>UTS: FlushTask()
    UTS->>UTS: FlushLayoutTask()
    loop 每个脏节点
        UTS->>FN: CreateLayoutTask()
        FN->>LWN: Measure()
        LWN->>LA: MeasureContent()
        LWN->>LA: Measure()
        FN->>LWN: Layout()
        LWN->>LA: Layout()
    end
    
    UTS->>UTS: FlushRenderTask()
    loop 每个脏节点
        UTS->>FN: CreateRenderTask()
    end
    
    PC->>PC: FlushAnimationClosure()
    PC->>PC: FlushModifier()
    PC->>PC: FlushMessages()
```

#### 布局计算流程

```mermaid
sequenceDiagram
    participant UTS as UITaskScheduler
    participant participant FN as FrameNode
    participant LWN as LayoutWrapperNode
    participant LP as LayoutProperty
    participant GN as GeometryNode
    participant LA as LayoutAlgorithm
    participant PT as Pattern
    
    UTS->>FN: CreateLayoutTask()
    FN->>LWN: Measure(parentConstraint)
    LWN->>LP: BuildGridProperty()
    LWN->>LP: UpdateContentConstraint()
    LWN->>GN: UpdateMargin()
    LWN->>GN: UpdatePaddingWithBorder()
    LWN->>LA: MeasureContent(contentConstraint)
    LWN->>LA: Measure(this)
    
    FN->>LWN: Layout()
    LWN->>LA: Layout(this)
    
    Note over LWN: 子节点递归处理
    LWN->>LWN: 子节点Measure/Layout
```

#### 事件处理流程

```mermaid
sequenceDiagram
    participant INPUT as 用户输入
    participant PC as PipelineContext
    participant EM as EventManager
    participant FN as FrameNode
    participant EH as EventHub
    participant GR as GestureRecognizer
    
    INPUT->>PC: OnTouchEvent(touchEvent)
    PC->>EM: TouchTest(touchEvent, rootNode_)
    EM->>FN: 递归命中测试
    FN->>FN: 子节点TouchTest
    
    EM->>EM: DispatchTouchEvent(touchEvent)
    EM->>EH: 分发到命中节点
    EH->>GR: 手势识别
    GR->>EH: 触发回调
```

#### 动画驱动流程

```mermaid
sequenceDiagram
    participant VSYNC as Vsync
    participant PC as PipelineContext
    participant AN as Animator
    participant SCH as Scheduler
    participant INT as Interpolator
    participant PT as PropertyAnimation
    
    VSYNC->>PC: FlushVsync()
    PC->>AN: FlushAnimation()
    
    loop 每个活跃动画
        SCH->>AN: OnFrame(duration)
        AN->>INT: NotifyInterpolator(playedTime)
        INT->>PT: OnNormalizedTimestampChanged()
        PT->>FN: 更新属性值
        FN->>PC: MarkDirtyNode()
    end
    
    PC->>UTS: FlushTask()
    Note over UTS: 触发重新布局和渲染
```

---

## 第4层：渲染服务层 (Render Service Layer)

### 层级职责

渲染服务层负责实际的图形渲染操作，基于 Rosen 引擎和 Skia 实现。

### 核心组件

#### 1. Rosen Render（Rosen 渲染）

**核心职责**：
- 管理渲染管线和渲染上下文
- 处理渲染命令队列
- 协调多进程渲染

**核心类**：
- `RSContext` - 渲染上下文管理
- `RSCommand` - 渲染命令处理

#### 2. Drawing (Skia)（绘图引擎）

**核心职责**：
- 基于 Skia 的 2D 绘图
- 提供绘图 API 和图形操作
- 支持硬件加速

#### 3. Effect Module（特效模块）

**核心职责**：
- 提供运行时着色器效果
- 支持滤镜和图像处理
- 实现 Kawase 模糊等特效

#### 4. Typography Engine（排版引擎）

**核心职责**：
- 基于 Texgine 和 Skia 的文本排版
- 提供高质量的文本布局和渲染
- 支持多语言和复杂文本

#### 5. RS Animation (Server-Side)（服务端动画）

**核心职责**：
- 在渲染服务端执行动画
- 减少主线程负载
- 提供流畅的动画效果

#### 6. Display Sync (Vsync)（显示同步）

**核心职责**：
- 与显示器刷新率同步
- 触发渲染管线执行
- 管理垂直同步信号

#### 7. Composition (Pipeline)（合成管线）

**核心职责**：
- 合成多个渲染层
- 处理层叠和混合
- 优化渲染性能

#### 8. GPU Memory Manager（GPU 内存管理器）

**核心职责**：
- 管理 GPU 内存分配和释放
- 优化内存使用和缓存策略
- 处理纹理和缓冲区管理

---

## 第5层：平台适配层 (Platform Adaptation Layer / OSAL)

### 层级职责

平台适配层（操作系统抽象层）屏蔽不同操作系统的差异，为上层提供统一的跨平台接口。

### 核心组件

#### 1. OpenHarmony Platform

**核心职责**：
- 适配 OpenHarmony 平台
- 实现 HarmonyOS 特定的系统调用
- 提供 HarmonyOS 资源访问

#### 2. Android Platform

**核心职责**：
- 适配 Android 平台
- 实现 Android 特定的系统调用
- 提供 Android 资源访问

#### 3. iOS Platform

**核心职责**：
- 适配 iOS 平台
- 实现 iOS 特定的系统调用
- 提供 iOS 资源访问

#### 4. Preview

**核心职责**：
- 提供预览环境支持
- 支持桌面预览和调试
- 模拟平台行为

### OSAL 设计

平台适配层采用 OSAL（操作系统抽象层）设计模式：

```mermaid
graph TB
    subgraph "上层接口"
        UI[UI Framework]
        RS[Render Service]
    end
    
    subgraph "OSAL 抽象层"
        OSAL[OSAL Interface]
        Window[Window Interface]
        Input[Input Interface]
        Resource[Resource Interface]
    end
    
    subgraph "平台实现"
        OHOS[OpenHarmony Adapter]
        AND[Android Adapter]
        IOS[iOS Adapter]
    end
    
    subgraph "系统调用"
        OHOS_SYS[HarmonyOS API]
        AND_SYS[Android API]
        IOS_SYS[iOS API]
    end
    
    UI -->|调用| OSAL
    RS -->|调用| OSAL
    
    OSAL -->|继承| Window
    OSAL -->|继承| Input
    OSAL -->|继承| Resource
    
    Window -->|实现| OHOS
    Window -->|实现| AND
    Window -->|实现| IOS
    
    OHOS -->|调用| OHOS_SYS
    AND -->|调用| AND_SYS
    IOS -->|调用| IOS_SYS
```

### 架构特点

- **适配器模式**：使用适配器模式屏蔽平台差异
- **统一接口**：为上层提供统一的跨平台接口
- **平台隔离**：平台相关代码集中在适配层
- **易于扩展**：支持新平台添加

---

## 架构设计原则

### 1. 分层解耦

每层职责单一，通过清晰的接口进行交互，实现了高度的模块化和可维护性。

### 2. 跨平台抽象

平台适配层提供统一的跨平台接口，屏蔽不同操作系统的差异，实现"一次编写，多处运行"。

### 3. 多前端支持

重点支持仓颉UI和类React Native方案（如TaroNative），同时保留对ArkTS和JavaScript范式的legacy支持。

### 4. 高性能渲染

基于 Skia 的自渲染引擎，通过脏节点标记机制实现增量更新，避免全量重绘，保证高性能渲染。

### 5. 模块化设计

组件化架构，支持按需集成，降低耦合度，提高代码复用性。

---

## 总结

CJMP Engine 的五层架构模型提供了清晰的分层设计：

1. **应用层**：承载各类应用程序
2. **前端框架层**：提供多种前端开发范式和桥接机制
3. **框架核心层**：实现 UI 框架的核心功能
4. **渲染服务层**：处理图形渲染和特效
5. **平台适配层**：屏蔽平台差异，提供跨平台支持

每层职责单一，通过清晰的接口进行交互，实现了高度的模块化和可维护性。整个系统通过**脏节点标记**机制实现增量更新，避免全量重绘，保证了高性能渲染。
