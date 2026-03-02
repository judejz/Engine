# 动画与插值算法 (Animation & Interpolation Algorithms)

> **上游文档**：[L1 arkui.md §3.3 动画系统](../LogicalView1/arkui.md) 描述了动画调度架构和 `Animator` 类层次；本文档深入物理模型和数学求解器的计算逻辑。
>
> **关键源码路径**：`foundation/arkui/ace_engine/frameworks/core/animation/`

---

## 1. 概述 (Overview)

CJMP 引擎的动画系统提供两类动画曲线和一套组合调度机制：

| 类别 | 实现 | 数学基础 |
|------|------|---------|
| **物理动画** | `SpringMotion` | 阻尼谐振子微分方程 |
| **插值动画** | `CubicBezierInterpolator` | 三次贝塞尔参数曲线 + Newton-Raphson 求根 |
| **组合调度** | `AnimatorGroup` | 顺序/并行执行状态机 |

```mermaid
graph TD
    A["Animator 基类"] --> B["SpringMotion<br/>物理模型驱动"]
    A --> C["Interpolator 子树"]
    C --> C1["LinearInterpolator"]
    C --> C2["CubicBezierInterpolator"]
    C --> C3["EaseIn / EaseOut / ..."]
    A --> D["AnimatorGroup<br/>组合容器"]
    D --> A
```

---

## 2. 弹簧物理模型 (Spring Physical Model)

### 问题定义

模拟弹簧-质量-阻尼器系统：给定初始位移 $x_0$ 和初始速度 $v_0$，计算每帧的位移 $x(t)$ 和速度 $v(t)$，直到系统静止。

### 数学模型

二阶常微分方程（阻尼谐振子）：

$$m\ddot{x} + c\dot{x} + kx = 0$$

引擎参数化为：

| 参数 | 定义 | 公式 |
|------|------|------|
| $\omega$ | 角频率 (angular frequency) | $\omega = \sqrt{k/m}$ |
| $\zeta$ | 阻尼比 (damping ratio) | $\zeta = \frac{c}{2\sqrt{mk}}$ |

**阻尼比决定动画行为**：

| $\zeta$ 范围 | 行为 | 典型用途 |
|--------------|------|---------|
| $\zeta < 1$ | 欠阻尼（振荡衰减） | 弹性回弹动画 |
| $\zeta = 1$ | 临界阻尼（最快无振荡收敛） | 平滑过渡 |
| $\zeta > 1$ | 过阻尼（缓慢无振荡收敛） | 较少使用 |

### 离散时间积分 (Euler 方法)

引擎使用显式 Euler 积分按帧步进：

```
FUNCTION CalculateVelocity(x, v, dt):
    springForce = -x × ω²              // 弹簧力 F_spring = -kx
    dampingForce = -v × 2 × ζ × ω     // 阻尼力 F_damping = -cv
    acceleration = springForce + dampingForce
    返回 v + acceleration × dt           // v_new = v + a·dt

FUNCTION CalculateDisplacement(x, v, dt):
    v_new = CalculateVelocity(x, v, dt)
    返回 x + v_new × dt                  // x_new = x + v·dt
```

### 静止检测

```
FUNCTION IsAtRest(x, v):
    返回 |x| < ε_displacement AND |v| < ε_velocity
    // ε_displacement = 0.001, ε_velocity = 0.001
```

当位移和速度同时低于阈值时，动画停止。避免无限接近零但永不结束。

### 状态机

```mermaid
stateDiagram-v2
    [*] --> Idle
    Idle --> Running : Start(x₀, v₀)
    Running --> Running : 每帧 Tick(dt)
    Running --> Idle : IsAtRest() == true
    Running --> Idle : Stop()
```

### 关键性质

- **Euler 积分误差**：$O(dt)$ per step — 对 UI 动画的 16ms 步长精度足够，不需要 RK4
- **确定性**：相同参数下动画轨迹完全确定，适合测试验证

---

## 3. 三次贝塞尔插值 (Cubic Bezier Interpolation)

### 问题定义

给定控制点 $(x_1, y_1)$, $(x_2, y_2)$（起点固定为 $(0,0)$，终点固定为 $(1,1)$），对输入进度值 $p \in [0,1]$，求输出缓动值 $y(p)$。

关键难点：输入 $p$ 对应 x 轴，但贝塞尔方程 $x(t)$ 中的参数是 $t$，需**反求** $t$ 使得 $x(t) = p$。

### 贝塞尔系数推导

从四个控制点 $(0,0), (x_1,y_1), (x_2,y_2), (1,1)$ 展开三次贝塞尔：

$$x(t) = a_x t^3 + b_x t^2 + c_x t$$
$$y(t) = a_y t^3 + b_y t^2 + c_y t$$

系数计算：

```
c_x = 3 × x₁
b_x = 3 × (x₂ - x₁) - c_x
a_x = 1 - c_x - b_x

c_y = 3 × y₁
b_y = 3 × (y₂ - y₁) - c_y
a_y = 1 - c_y - b_y
```

### Newton-Raphson 求根

给定进度 $p$，求 $t$ 使得 $x(t) = p$：

```
FUNCTION SolveCurveX(p):
    t = p  // 初始猜测：t ≈ p（线性近似）
    
    对 i = 0 到 7:  // 最多 8 次迭代
        residual = SampleCurveX(t) - p
        若 |residual| < 0.0001: 返回 t   // 收敛
        
        derivative = 3×a_x×t² + 2×b_x×t + c_x
        若 |derivative| < 0.000001: 跳出  // 导数接近零，避免除零
        
        t = t - residual / derivative      // Newton 更新
    
    返回 t

FUNCTION Interpolate(p):
    t = SolveCurveX(p)
    返回 SampleCurveY(t)  // = a_y×t³ + b_y×t² + c_y×t
```

### 收敛分析

```mermaid
flowchart LR
    A["输入 p ∈ [0,1]"] --> B["初始猜测 t₀ = p"]
    B --> C["Newton 迭代<br/>tₙ₊₁ = tₙ - f(tₙ)/f'(tₙ)"]
    C --> D{"|f(tₙ)| < ε?"}
    D -->|"是"| E["返回 t"]
    D -->|"否, i<8"| C
    D -->|"否, i=8"| F["返回最后 t<br/>(近似)"]
```

**关键性质**：
- 对于 UI 缓动曲线，$x(t)$ 严格单调递增（$x_1, x_2 \in [0,1]$），保证 Newton 方法 **二次收敛**
- 8 次迭代足以达到亚像素精度（误差 < 0.01%）
- 系数在构造时一次性计算，`Interpolate()` 每帧只做 8 次乘法 + 几次除法

### 常见预设

| 预设 | 控制点 |
|------|--------|
| `ease` | $(0.25, 0.1, 0.25, 1.0)$ |
| `ease-in` | $(0.42, 0, 1.0, 1.0)$ |
| `ease-out` | $(0, 0, 0.58, 1.0)$ |
| `ease-in-out` | $(0.42, 0, 0.58, 1.0)$ |

---

## 4. 动画组合调度 (Animation Composition Scheduling)

### 问题定义

将多个 `Animator` 组合为顺序或并行执行的组，支持嵌套。

### 状态机

```mermaid
stateDiagram-v2
    [*] --> Idle

    state "Sequential Mode" as Seq {
        [*] --> Playing_0
        Playing_0 --> Playing_1 : anim[0] 完成
        Playing_1 --> Playing_2 : anim[1] 完成
        Playing_2 --> [*] : 最后一个完成
    }

    state "Parallel Mode" as Par {
        [*] --> AllPlaying
        AllPlaying --> [*] : 所有动画完成
    }

    Idle --> Seq : Start(SEQUENTIAL)
    Idle --> Par : Start(PARALLEL)
    Seq --> Idle : 全部完成
    Par --> Idle : 全部完成
```

### 顺序模式调度

```
FUNCTION StartSequential():
    若 animators 为空: 返回
    
    // 链式回调：每个动画完成后启动下一个
    index = 0
    animators[0].SetStopCallback(λ:
        index += 1
        若 index < animators.size:
            animators[index].Start()
    )
    animators[0].Start()
```

### 并行模式调度

```
FUNCTION StartParallel():
    对每个 animator in animators:
        animator.Start()
    // 所有动画同时运行，各自独立 Tick
```

**嵌套**：`AnimatorGroup` 本身继承 `Animator`，可作为子项加入另一个 `AnimatorGroup`，实现任意深度的组合。

---

## 5. 参考 (References)

- **L1 上游**：[arkui.md §3.3 动画系统](../LogicalView1/arkui.md)
- **源码**：
  - `foundation/arkui/ace_engine/frameworks/core/animation/motion.h` (SpringMotion)
  - `foundation/arkui/ace_engine/frameworks/core/animation/interpolator.h` (CubicBezierInterpolator)
  - `foundation/arkui/ace_engine/frameworks/core/animation/animator_group.h` (AnimatorGroup)
- **外部参考**：
  - [CSS Easing Functions Level 2](https://www.w3.org/TR/css-easing-2/) — cubic-bezier 定义
  - 经典力学：阻尼谐振子 (Damped Harmonic Oscillator)
