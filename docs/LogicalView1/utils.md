# utils — 基础设施与工具

> 返回 [L1 索引](README.md) · 上级 [L0 总览](../LogicalView0.md)

---

## 1. 内部逻辑视图

```mermaid
graph TD
    CU["c_utils<br/>(Parcel · RefBase · ThreadPool<br/>SafeBlockQueue · RWLock · Timer...)"]
    HL["hilog<br/>(HiLog API · hilogd · hilogtool)"]
    RM["resource_management<br/>(Locale · HAP 资源解析)"]
    SR["system_resources<br/>(系统字体 · 颜色 · 主题)"]
    TL["tools<br/>(deps_guard · fotff · startup_guard)"]

    CU --> HL
    CU --> RM
    HL --> RM
    SR --> RM
    TL -.工具链支持.-> CU
```

---

## 2. 核心数据结构

### 2.1 RefBase / sptr / wptr — 对象生命周期管理

`RefBase` 是引擎中 C++ 对象的引用计数基类，几乎所有需要共享所有权的对象都继承自它。

```mermaid
classDiagram
    class RefBase {
        <<引用计数基类>>
        +IncStrongRef(id)
        +DecStrongRef(id)
        +GetRefCount() int32_t
        +ExtendObjectLifetime(flag)
        #RefPtrCallback()
    }

    class sptr~T~ {
        <<强引用智能指针>>
        +operator*() T&
        +operator->() T*
    }

    class wptr~T~ {
        <<弱引用智能指针>>
        +promote() sptr~T~
    }

    RefBase <.. sptr : 持有强引用
    RefBase <.. wptr : 持有弱引用
```

**关键语义：**

| 概念 | 说明 |
|------|------|
| 强引用（`sptr`） | 引用计数归零时销毁对象，默认行为 |
| 弱引用（`wptr`） | 不影响对象生命周期，通过 `promote()` 尝试获取强引用 |
| `ExtendObjectLifetime()` | 将生命周期扩展为由弱引用控制（弱引用归零才销毁） |
| `RefPtrCallback()` | 引用计数归零时的回收钩子，支持自定义内存管理 |

> **与 RSNode 的区别**：graphic 子系统的 RSNode 使用 `std::shared_ptr` 而非 `RefBase`，这是两个独立的生命周期管理体系。

### 2.2 Parcel / Parcelable — 序列化协议

`Parcel` 提供二进制序列化能力，`Parcelable` 是可序列化对象的接口。二者共同构成引擎的 IPC/数据传输基础。

```mermaid
classDiagram
    class Parcel {
        <<二进制序列化缓冲>>
        +WriteInt32(value) bool
        +WriteInt64(value) bool
        +WriteString(value) bool
        +WriteParcelable(obj) bool
        +ReadInt32() int32_t
        +ReadInt64() int64_t
        +ReadString() string
        +ReadParcelable~T~() T*
        +GetDataSize() size_t
    }

    class Parcelable {
        <<abstract · 可序列化接口>>
        +Marshalling(parcel)* bool
        +Unmarshalling(parcel)* Parcelable$
    }

    Parcelable ..> Parcel : 序列化到
    Parcelable --|> RefBase : 继承
```

**使用场景：**

| 场景 | 说明 |
|------|------|
| IPC 通信 | 跨进程传输对象（如 PixelMap、InputEvent） |
| RSTransaction 命令打包 | 渲染命令序列化后传给 Render Service |
| 数据持久化 | UDMF 数据的存储与恢复 |

> `Parcelable` 继承自 `RefBase`，所以可序列化对象同时具有引用计数能力。

### 2.3 ThreadPool / SafeBlockQueue — 并发原语

| 类型 | 职责 | 关键方法 |
|------|------|---------|
| `ThreadPool` | 通用线程池，管理工作线程和任务队列 | `Start(threadNum)`, `Stop()`, `AddTask(task)`, `SetMaxTaskNum(num)` |
| `SafeBlockQueue<T>` | 线程安全阻塞队列（生产者-消费者模型） | `Push(value)`, `Pop()`, `Size()` |
| `RWLock` | 读写锁 | `ReadLock()`, `WriteLock()`, `Unlock()` |
| `Timer` | 定时器 | `Setup()`, `Register(callback, interval)`, `Unregister()` |
| `Semaphore` | 信号量 | `Wait()`, `Post()` |

### 2.4 c_utils 完整能力索引

`utils/c_utils/base/include/` 提供 20+ 个头文件：

| 头文件 | 能力 |
|--------|------|
| `refbase.h` | `RefBase`, `sptr`, `wptr` 引用计数 |
| `parcel.h` | `Parcel`, `Parcelable` 序列化 |
| `thread_pool.h` | `ThreadPool` 线程池 |
| `safe_block_queue.h` | `SafeBlockQueue` 阻塞队列 |
| `safe_map.h` | `SafeMap` 线程安全映射 |
| `safe_queue.h` | `SafeQueue` 线程安全队列 |
| `rwlock.h` | `RWLock` 读写锁 |
| `timer.h` | `Timer` 定时器 |
| `semaphore_ex.h` | `Semaphore` 信号量 |
| `singleton.h` | `Singleton` 模板 |
| `nocopyable.h` | `NoCopyable` 禁拷贝基类 |
| `errors.h` | 错误码定义 |
| `string_ex.h` | 字符串工具 |
| `file_ex.h` | 文件操作工具 |
| `directory_ex.h` | 目录操作工具 |
| `thread_ex.h` | 线程工具 |
| `unique_fd.h` | RAII 文件描述符 |
| `sorted_vector.h` | 有序向量 |
| `mapped_file.h` | 内存映射文件 |
| `flat_obj.h` | 平坦化对象 |
| `datetime_ex.h` | 日期时间工具 |
| `ashmem.h` | 匿名共享内存 |
| `observer.h` | 观察者模式 |
| `io_event_handler.h`, `io_event_reactor.h` | IO 事件反应器 |

### 2.5 HiLog — 日志系统

| 组件 | 职责 |
|------|------|
| HiLog API | `HILOG_DEBUG` / `HILOG_INFO` / `HILOG_WARN` / `HILOG_ERROR` 宏，带域 ID 和标签 |
| hilogd | 日志守护进程，收集和存储日志 |
| hilogtool | 命令行日志查询工具 |

### 2.6 资源管理

| 组件 | 职责 |
|------|------|
| `ResourceManager` | 多语言/多配置资源加载入口，匹配最优配置 |
| `ResConfig` | 语言/地区/屏幕密度/方向等配置描述 |
| `system_resources` | 系统级字体文件和颜色/主题资源定义 |

---

## 3. 内部子模块关系

```mermaid
graph TD
    subgraph c_utils["c_utils"]
        REF["RefBase / sptr / wptr"]
        PARCEL["Parcel / Parcelable"]
        TP["ThreadPool"]
        SBQ["SafeBlockQueue / SafeMap"]
        RWL["RWLock / Semaphore / Timer"]
        STR["String / File / Directory Utils"]
        FD["UniqueFd / Ashmem"]
    end

    subgraph hilog["hilog"]
        API["HiLog API 宏"]
        DAEMON["hilogd 守护"]
        TOOL["hilogtool CLI"]
    end

    subgraph resmgr["resource_management"]
        LOC["Locale 解析"]
        HAP["HAP Resource Parser"]
        RMGR["ResourceManager 入口"]
    end

    subgraph sysres["system_resources"]
        FONTS["系统字体"]
        COLORS["系统颜色/主题"]
    end

    subgraph tools["tools"]
        DEPS["deps_guard"]
        FOTFF["fotff"]
        STARTUP["startup_guard"]
    end

    REF --> PARCEL
    TP --> SBQ
    API --> DAEMON
    DAEMON --> TOOL
    LOC --> HAP
    HAP --> RMGR
    FONTS --> RMGR
    COLORS --> RMGR
```

---

## 4. 外部接口

### 4.1 对外暴露的接口

| 接口类别 | 关键类型 | 头文件/目录位置 |
|----------|---------|---------------|
| 引用计数 | `RefBase`, `sptr<T>`, `wptr<T>` | `utils/c_utils/base/include/refbase.h` |
| 序列化 | `Parcel`, `Parcelable` | `utils/c_utils/base/include/parcel.h` |
| 并发 | `ThreadPool`, `SafeBlockQueue<T>`, `RWLock`, `Timer` | `utils/c_utils/base/include/` |
| 日志 | `HiLog`, `HiLogLabel` | `utils/hiviewdfx/hilog/interfaces/native/innerkits/include/` |
| 资源管理 | `ResourceManager`, `ResConfig` | `utils/global/resource_management/interfaces/inner_api/include/` |
| 系统资源 | 字体/颜色/主题定义 | `utils/global/system_resources/` |
| 工具链 | `deps_guard`, `fotff`, `startup_guard` | `utils/tools/` |

### 4.2 主要外部依赖

| 外部模块 | 使用位置 |
|----------|---------|
| `bounds_checking_function`（三方） | 安全内存操作 |
| `icu`（三方） | Unicode / Locale |
| `zlib`（三方） | 压缩 |
| `cJSON`（三方） | JSON 解析 |
| `googletest`（三方） | 单元测试 |

---

## 5. 命名空间

- `Keels` — RefBase / Parcel / Parcelable 等全局基础类型（顶层命名空间）
- `Keels::HiviewDFX` — HiLog 日志系统
- `Keels::Global::Resource` — ResourceManager / ResConfig
