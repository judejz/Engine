# 看门狗与 ANR 检测 (Watchdog & ANR Detection)

> **父文档**: [ProcessView.md](../ProcessView.md) §8
>
> 本文档详细描述 `WatchDog` 架构、`ThreadWatcher` 状态机、
> ANR 专用线程以及 VSync 超时检查机制。

---

## 1. WatchDog 架构 (WatchDog Architecture)

**源文件**：`foundation/arkui/ace_engine/frameworks/core/common/watch_dog.h`

`WatchDog` 监控 **UI 线程**和 **JS 线程**的响应性，由 `AceEngine` 单例管理：

```
AceEngine
    └── watchDog_ (WatchDog)
        └── watchMap_: { instanceId → Watchers{jsWatcher, uiWatcher} }
```

---

## 2. ThreadWatcher 状态机 (ThreadWatcher State Machine)

**源文件**：`foundation/arkui/ace_engine/frameworks/core/common/watch_dog.cpp`

```mermaid
stateDiagram-v2
    [*] --> NORMAL
    NORMAL --> WARNING : 3s 无响应
    WARNING --> FREEZE : 2s 仍无响应
    FREEZE --> NORMAL : 线程恢复响应
    FREEZE --> ANR : 输入阻塞 > 5s
```

| 常量 | 值 | 说明 |
|------|----|------|
| `NORMAL_CHECK_PERIOD` | 3s | 正常状态检查间隔 |
| `WARNING_CHECK_PERIOD` | 2s | 警告状态检查间隔 |
| `FREEZE_CHECK_PERIOD` | 1s | 冻结状态检查间隔 |
| `ANR_INPUT_FREEZE_TIME` | 5000ms | 输入冻结 ANR 阈值 |
| `ANR_DIALOG_BLOCK_TIME` | 20s | ANR 对话框阻塞超时 |

**检测算法**：
1. 向监控线程投递 `TagIncrease` 任务，递增 `loopTime_`
2. 检查 `threadTag_` 是否推进——未推进表示线程卡死
3. 状态转换：`NORMAL → WARNING → FREEZE`
4. FREEZE 时检查是否有输入挂起 > 5s，触发 ANR 弹窗

---

## 3. ANR 专用线程 (ANR Dedicated Thread)

**源文件**：`foundation/arkui/ace_engine/frameworks/core/common/anr_thread.h`

`AnrThread` 运行名为 `"anr"` 的独立线程，确保看门狗检测不受 UI/JS 线程卡死影响。

| API | 行为 |
|-----|------|
| `Start()` | 创建 ANR 检测线程 |
| `Stop()` | 停止 ANR 检测 |
| `PostTaskToTaskRunner(task, delay, name)` | 向 ANR 线程投递延迟检测任务 |

---

## 4. VSync 超时检查 (VSync Timeout Check)

`AceChecker::GetVsyncTimeout()`（`foundation/arkui/ace_engine/frameworks/base/log/ace_checker.h`）提供可配置的 VSync 超时阈值，配合 `VSYNC_TIMEOUT_CHECK` 编译宏启用。
