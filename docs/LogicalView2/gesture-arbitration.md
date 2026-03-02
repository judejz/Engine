# 手势仲裁算法 (Gesture Arbitration Algorithms)

> **上游文档**：[L1 arkui.md §3.2 手势冲突仲裁](../LogicalView1/arkui.md) 描述了 `GestureReferee` 的架构角色和识别器类型；本文档深入触摸测试、仲裁决策和识别器状态机的算法逻辑。
>
> **关键源码路径**：
> - `foundation/arkui/ace_engine/frameworks/core/components_ng/gestures/`
> - `foundation/arkui/ace_engine/frameworks/core/common/event_manager.h`

---

## 1. 概述 (Overview)

用户触摸屏幕后，引擎需要解决三个问题：

1. **触摸测试 (Hit-Test)**：确定哪些 UI 节点被触碰
2. **手势识别**：每个节点的手势识别器根据触摸序列判断手势类型
3. **手势仲裁**：多个识别器同时 claim 时，决定谁获胜

```mermaid
flowchart LR
    A["TouchEvent"] --> B["Hit-Test<br/>递归树遍历"]
    B --> C["hitNodes[]<br/>按 Z-Order 排序"]
    C --> D["各节点 GestureRecognizer<br/>接收事件"]
    D --> E["GestureReferee<br/>仲裁冲突"]
    E --> F["Winner<br/>触发回调"]
```

---

## 2. 递归触摸测试 (Recursive Hit-Test)

### 问题定义

给定触摸点坐标和 UI 节点树根节点，找到所有包含该坐标的节点，按 Z-Order 排序（最上层优先）。

### 算法描述

```mermaid
flowchart TD
    S["TouchTest(point, rootNode)"] --> A["TouchTestRecursive(point, root, offset=0)"]
    A --> B["计算 node 的全局 bounds<br/>= localBounds + parentOffset"]
    B --> C{"point 在 bounds 内?"}
    C -->|"否"| D["返回（剪枝整棵子树）"]
    C -->|"是"| E["将 node 加入 hitNodes[]"]
    E --> F["对 node.children 按逆序遍历<br/>(Z-Order 高的先)"]
    F --> G["TouchTestRecursive(point, child, node.offset)"]
    G --> F
    F -->|"所有子节点完成"| H["返回"]
```

```
FUNCTION TouchTest(point, rootNode):
    hitNodes = []
    TouchTestRecursive(point, rootNode, Offset(0,0), hitNodes)
    SortHitNodesByZOrder(hitNodes)  // Z-Order 降序
    返回 hitNodes

FUNCTION TouchTestRecursive(point, node, parentOffset, hitNodes):
    globalBounds = node.bounds + parentOffset
    
    若 NOT globalBounds.Contains(point):
        返回  // 剪枝：点不在此节点内，跳过整棵子树
    
    hitNodes.append(node)
    
    // 逆序遍历子节点（高 Z-Order 优先）
    对 child in reverse(node.children):
        TouchTestRecursive(point, child, globalBounds.offset, hitNodes)
```

### 关键性质

- **剪枝**：点不在父节点内时整棵子树跳过，平均复杂度远低于 $O(N)$
- **逆序遍历**：子节点列表尾部 Z-Order 最高（后添加的覆盖先添加的），逆序保证最上层节点先被测试
- **复杂度**：$O(D)$（D = 树深度 × 每层匹配分支数），典型 UI 树深度 < 20

---

## 3. 手势仲裁器 (Gesture Referee)

### 问题定义

多个手势识别器（Tap、Pan、Pinch、LongPress 等）可能同时监听同一触摸序列。当两个以上识别器进入 `DETECTED` 状态时，需要决定哪个获胜。

### 识别器状态

```mermaid
stateDiagram-v2
    [*] --> READY
    READY --> POSSIBLE : 收到 TouchDown
    POSSIBLE --> DETECTED : 满足识别条件
    POSSIBLE --> FAILED : 违反约束（超距/超时）
    DETECTED --> ACCEPTED : Referee 判定获胜
    DETECTED --> REJECTED : Referee 判定失败
    ACCEPTED --> [*] : 手势完成
    REJECTED --> [*]
    FAILED --> [*]
```

### 仲裁规则

```
FUNCTION HandleGestureConflict(candidates[]):
    // 1. 按优先级排序
    sorted = SortByPriority(candidates)
    
    // 2. 优先级规则（高 → 低）：
    //    a. Exclusive 手势 > Parallel 手势 > Sequential 手势
    //    b. 同级内：子节点 > 父节点（内层优先）
    //    c. 同节点内：按注册顺序（先注册优先）
    
    winner = sorted[0]
    
    // 3. 通知结果
    winner.Accept()
    对每个 loser in sorted[1:]:
        loser.Reject()
```

```
FUNCTION SortByPriority(recognizers[]):
    返回 recognizers 排序 by:
        1. gestureMode: EXCLUSIVE(3) > PARALLEL(2) > SEQUENTIAL(1)
        2. nodeDepth: 深度大（内层）优先
        3. registrationOrder: 先注册优先
```

### 仲裁决策流程

```mermaid
flowchart TD
    A["收到 TouchDown"] --> B["所有 hitNode 的<br/>recognizer → POSSIBLE"]
    B --> C["后续 TouchMove/TouchUp<br/>分发给所有 POSSIBLE recognizer"]
    C --> D{"有 recognizer<br/>进入 DETECTED?"}
    D -->|"仅一个"| E["直接 Accept"]
    D -->|"多个"| F["HandleGestureConflict"]
    D -->|"无（全部 FAILED）"| G["无手势响应"]
    F --> H["Winner Accept<br/>Others Reject"]
    
    C --> I{"有 recognizer<br/>进入 FAILED?"}
    I -->|"是"| J["从候选列表移除"]
    J --> C
```

---

## 4. Tap 手势识别器状态机 (Tap Recognizer State Machine)

### 约束参数

| 参数 | 值 | 含义 |
|------|-----|------|
| `MOVE_THRESHOLD` | 10 px | 触摸移动超过此距离则判定失败 |
| `MIN_TAP_DURATION` | 50 ms | 触摸时间短于此值判定失败（防误触） |
| `MAX_TAP_DURATION` | 500 ms | 触摸时间超过此值判定失败（转为长按） |

### 状态机

```mermaid
stateDiagram-v2
    [*] --> READY

    READY --> POSSIBLE : TouchDown<br/>记录 startTime, startPoint

    POSSIBLE --> FAILED : TouchMove<br/>distance(current, start) > 10px

    POSSIBLE --> RECOGNIZED : TouchUp<br/>50ms ≤ duration ≤ 500ms
    POSSIBLE --> FAILED : TouchUp<br/>duration < 50ms 或 > 500ms

    RECOGNIZED --> [*] : FireOnTapEvent()
    FAILED --> [*]
```

```
FUNCTION OnTouchDown(event):
    startTime = now()
    startPoint = (event.x, event.y)
    state = POSSIBLE

FUNCTION OnTouchMove(event):
    若 state ≠ POSSIBLE: 返回
    distance = sqrt((event.x - startPoint.x)² + (event.y - startPoint.y)²)
    若 distance > MOVE_THRESHOLD:
        state = FAILED

FUNCTION OnTouchUp(event):
    若 state ≠ POSSIBLE: 返回
    duration = now() - startTime
    若 MIN_TAP_DURATION ≤ duration ≤ MAX_TAP_DURATION:
        state = RECOGNIZED
        FireOnTapEvent()
    否则:
        state = FAILED
```

### 多击 (Multi-Tap) 扩展

对于双击/三击，识别器维护一个 `tapCount` 计数器和 `lastTapTime`：

```
FUNCTION OnTapRecognized():
    若 now() - lastTapTime ≤ MULTI_TAP_INTERVAL:
        tapCount += 1
    否则:
        tapCount = 1
    lastTapTime = now()
    
    若 tapCount == requiredTapCount:
        FireOnMultiTapEvent(tapCount)
        tapCount = 0
```

---

## 5. 参考 (References)

- **L1 上游**：[arkui.md §3.2 手势冲突仲裁](../LogicalView1/arkui.md)、[multimodalinput.md §3 输入事件完整链路](../LogicalView1/multimodalinput.md)
- **源码**：
  - `foundation/arkui/ace_engine/frameworks/core/components_ng/gestures/gesture_referee.h`
  - `foundation/arkui/ace_engine/frameworks/core/components_ng/gestures/recognizers/tap_gesture_recognizer.h`
  - `foundation/arkui/ace_engine/frameworks/core/common/event_manager.h`
- **外部参考**：
  - [W3C Pointer Events](https://www.w3.org/TR/pointerevents3/) — 触摸事件模型
  - [Android GestureDetector](https://developer.android.com/reference/android/view/GestureDetector) — 类似的仲裁思路
