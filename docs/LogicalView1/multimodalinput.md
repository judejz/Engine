# multimodalinput — 多模态输入

> 返回 [L1 索引](README.md) · 上级 [L0 总览](../LogicalView0.md)

---

## 1. 内部逻辑视图

```mermaid
graph TD
    IF["interfaces/native/innerkits<br/>(InputEvent · PointerEvent · KeyEvent)"]
    FW["frameworks/proxy<br/>(事件代理与分发)"]
    UT["util/common<br/>(坐标变换 · 时间戳 · 设备类型)"]
    OS["平台适配<br/>(Android · iOS · OHOS_KEELS)"]

    IF --> FW
    UT --> FW
    OS --> FW
```

---

## 2. 核心数据结构

### 2.1 输入事件继承体系

```mermaid
classDiagram
    class InputEvent {
        <<事件基类>>
        +GetId() int32_t
        +GetActionTime() int64_t
        +GetDeviceId() int32_t
        +GetSourceType() int32_t
        +GetAction() int32_t
    }

    class PointerEvent {
        <<触摸 / 鼠标 / 触控笔>>
        +GetPointerId() int32_t
        +GetPointerAction() int32_t
        +GetPointerItem(id) PointerItem
        +GetPointerCount() int32_t
        +GetButtonId() int32_t
    }

    class KeyEvent {
        <<键盘事件>>
        +GetKeyCode() int32_t
        +GetKeyAction() int32_t
        +GetPressedKeys() vector
        +IsKey(keyCode) bool
    }

    class AxisEvent {
        <<轴事件 (滚轮等)>>
        +GetAxisValue() double
        +GetAxisType() int32_t
    }

    class PointerItem {
        <<单个触点信息>>
        +GetGlobalX() / GetGlobalY()
        +GetLocalX() / GetLocalY()
        +GetPressure() float
        +GetToolType() int32_t
    }

    InputEvent <|-- PointerEvent
    InputEvent <|-- KeyEvent
    InputEvent <|-- AxisEvent
    PointerEvent o-- PointerItem : 包含多个触点
```

**各类型职责：**

| 类型 | 职责 | 设计要点 |
|------|------|----------|
| `InputEvent` | 所有输入事件的基类，承载时间戳/设备ID/动作类型 | 继承 `Parcelable`，可跨进程传输 |
| `PointerEvent` | 统一触摸/鼠标/触控笔事件，支持多触点 | 最大的事件类型（~1600 行头文件），涵盖所有指针类输入 |
| `KeyEvent` | 键盘按键事件，支持组合键查询 | 维护当前按下键列表 |
| `AxisEvent` | 轴类输入（鼠标滚轮等） | 独立于 Pointer 的轴事件 |
| `PointerItem` | 单个指针/触点的位置、压力、工具类型 | 嵌套在 PointerEvent 中，一个事件可含多个 Item |

### 2.2 PointerEvent Action 常量

| 常量 | 值 | 含义 |
|------|-----|------|
| `POINTER_ACTION_UNKNOWN` | 0 | 未知 |
| `POINTER_ACTION_CANCEL` | 1 | 取消 |
| `POINTER_ACTION_DOWN` | 2 | 按下 |
| `POINTER_ACTION_MOVE` | 3 | 移动 |
| `POINTER_ACTION_UP` | 4 | 抬起 |
| `POINTER_ACTION_AXIS_BEGIN` | 5 | 轴事件开始 |
| `POINTER_ACTION_AXIS_UPDATE` | 6 | 轴事件更新 |
| `POINTER_ACTION_AXIS_END` | 7 | 轴事件结束 |

---

## 3. 关键工作流：输入事件完整链路

```mermaid
sequenceDiagram
    participant HW as 硬件 / 平台输入源
    participant PA as Platform Adapter<br/>(Android/iOS/OHOS)
    participant PX as InputProxy (frameworks/proxy)
    participant IE as PointerEvent
    participant PC as PipelineContext (ArkUI)
    participant HT as HitTest
    participant GEH as GestureEventHub
    participant GR as GestureRecognizer

    HW->>PA: 原始触摸/键盘/鼠标事件
    PA->>PX: 平台事件 → 统一格式转换
    PX->>IE: 构建 PointerEvent (含多个 PointerItem)

    IE->>PC: DispatchTouchEvent(pointerEvent)
    PC->>HT: HitTest → 确定目标 FrameNode
    HT-->>PC: 命中节点列表

    PC->>GEH: HandleTouchEvent(event)
    GEH->>GR: 分发到已注册的 Recognizer
    GR->>GR: 状态推进<br/>(Ready → Detecting → Accepted/Rejected)
    Note over GR: GestureReferee 仲裁冲突<br/>(详见 arkui.md §3.2)
```

**平台适配映射：**

| 平台 | 原始事件 | 转换目标 |
|------|---------|---------|
| Android | `MotionEvent` | `PointerEvent` |
| iOS | `UITouch` 序列 | `PointerEvent` |
| OHOS Keels | MMI 原生事件 | `PointerEvent` |

---

## 4. 内部子模块关系

```mermaid
graph TD
    subgraph interfaces["interfaces"]
        INNER["innerkits<br/>(InputEvent · PointerEvent<br/>KeyEvent · AxisEvent)"]
    end

    subgraph frameworks["frameworks"]
        PROXY["proxy<br/>(InputEventProxy · 事件转发)"]
        CONV["事件格式转换"]
    end

    subgraph util["util"]
        COMMON["common<br/>(坐标变换 · 时间戳<br/>设备类型判断)"]
    end

    subgraph platform["平台适配"]
        AND["Android<br/>(MotionEvent → PointerEvent)"]
        IOS["iOS<br/>(UITouch → PointerEvent)"]
        OH["OHOS_KEELS<br/>(MMI 原生接入)"]
    end

    INNER --> PROXY
    COMMON --> PROXY
    AND --> CONV
    IOS --> CONV
    OH --> CONV
    CONV --> PROXY
```

---

## 5. 外部接口

### 5.1 对外暴露的接口

| 接口类别 | 关键类型 | 头文件/目录位置 |
|----------|---------|---------------|
| 基础事件 | `InputEvent` | `multimodalinput/input/interfaces/native/innerkits/event/include/input_event.h` |
| 指针事件 | `PointerEvent`, `PointerItem` | `multimodalinput/input/interfaces/native/innerkits/event/include/pointer_event.h` |
| 键盘事件 | `KeyEvent` | `multimodalinput/input/interfaces/native/innerkits/event/include/key_event.h` |
| 消息类型 | `MmiMessageId` | `multimodalinput/input/interfaces/native/innerkits/event/include/` |
| 代理入口 | `InputEventConsumer` | `multimodalinput/input/frameworks/proxy/include/` |

### 5.2 主要外部依赖

| 外部模块 | 使用位置 |
|----------|---------|
| `utils::c_utils` | `Parcel`（事件跨进程序列化）, `RefBase` |
| `utils::hilog` | 日志 |

---

## 6. 命名空间

- `Keels::MMI` — InputEvent / PointerEvent / KeyEvent / AxisEvent 全套
