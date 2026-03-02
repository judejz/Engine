# 过程视图 — 详细子文档 (Process View — Detail Sub-Documents)

本目录存放过程视图的详细深入文档。概览级内容见父文档
[ProcessView.md](../ProcessView.md)。

## 文档索引

| 文档 | 内容 |
|------|------|
| [FlushVsyncPhases.md](FlushVsyncPhases.md) | FlushVsync 18 阶段详解、UITaskScheduler 脏节点调度、帧率管理 |
| [WatchdogANR.md](WatchdogANR.md) | WatchDog 架构、ThreadWatcher 状态机、ANR 检测线程、VSync 超时检查 |
| [PerformanceMonitoring.md](PerformanceMonitoring.md) | JankFrameReport、FrameReport、PerfMonitor、ArkUIPerfMonitor 等帧调度与性能监控 |
| [KeyFileReference.md](KeyFileReference.md) | 过程视图涉及的关键源文件索引 |

## 阅读建议

- 先阅读 [ProcessView.md](../ProcessView.md) 获取完整的运行时并发模型概览
- 仅在需要特定主题的实现细节时加载对应子文档
- 不要一次加载整个目录
