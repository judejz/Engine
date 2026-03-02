> **⚠️ 本文件已归档**：内容已重构至 [LogicalView2/ 目录](LogicalView2/README.md)，按主题组织为算法文档（伪代码 + Mermaid 图）。
>
> | 原章节 | 新位置 |
> |-------|--------|
> | §1 布局算法 | [LogicalView2/layout-algorithms.md](LogicalView2/layout-algorithms.md) |
> | §2 渲染优化 + §10 性能优化 + §12 特效模块 | [LogicalView2/rendering-optimization.md](LogicalView2/rendering-optimization.md) |
> | §3 动画系统 | [LogicalView2/animation-interpolation.md](LogicalView2/animation-interpolation.md) |
> | §4 手势识别 | [LogicalView2/gesture-arbitration.md](LogicalView2/gesture-arbitration.md) |
> | §5,§7,§8,§9,§11,§13,§14 | 架构内容已在 [LogicalView1/](LogicalView1/README.md) 覆盖，不再单独维护 |
> | §6 六阶段管线 | 精简版并入 [rendering-optimization.md](LogicalView2/rendering-optimization.md) §1 |
>
> 以下内容保留供历史参考，不再更新。

---

## 深度技术实现 (Deep Technical Implementation)

本章节包含CJMP Engine核心模块的详细实现代码，供深入理解引擎内部机制参考。

### 1. 布局算法系统深度实现 (Layout Algorithm System Deep Dive)

CJMP引擎的布局算法系统支持多种布局方式，包括Flex、Grid、绝对定位等，每种布局都有专门的算法实现。

#### Flex布局算法

```cpp
// 文件：foundation/arkui/ace_engine/frameworks/core/components_ng/layout/flex_layout_algorithm.h
class FlexLayoutAlgorithm : public LayoutAlgorithm {
public:
    struct FlexItem {
        float flexGrow = 0.0f;      // 扩展比例
        float flexShrink = 1.0f;    // 收缩比例
        float flexBasis = 0.0f;     // 基础大小
        float mainSize = 0.0f;      // 主轴大小
        float crossSize = 0.0f;     // 交叉轴大小
        bool isFrozen = false;      // 是否冻结
    };
    
    // Flex布局主算法 - 基于CSS Flexbox规范
    void PerformLayout(const RefPtr<LayoutWrapper>& wrapper) override {
        auto flexItems = CollectFlexItems(wrapper);  // 收集flex项目
        auto containerSize = GetContainerSize(wrapper);  // 获取容器大小
        
        // 1. 确定主轴和交叉轴
        FlexDirection direction = GetFlexDirection(wrapper);
        bool isRow = (direction == FlexDirection::ROW || direction == FlexDirection::ROW_REVERSE);
        
        // 2. 计算基础大小
        CalculateBaseSizes(flexItems, containerSize, isRow);
        
        // 3. 收集flex行
        auto flexLines = CollectFlexLines(flexItems, containerSize.mainSize, isRow);
        
        // 4. 处理flex增长和收缩
        for (auto& line : flexLines) {
            ProcessFlexGrow(line, containerSize.mainSize);  // 处理扩展
            ProcessFlexShrink(line, containerSize.mainSize); // 处理收缩
        }
        
        // 5. 对齐和定位
        AlignItems(flexLines, containerSize, isRow);
        PositionItems(flexLines, containerSize, isRow);
    }
    
private:
    void ProcessFlexGrow(std::vector<FlexItem>& line, float containerSize) {
        float totalFlexGrow = 0.0f;
        float remainingSpace = containerSize - GetTotalMainSize(line);
        
        if (remainingSpace <= 0) return;  // 没有剩余空间
        
        // 计算总扩展比例
        for (const auto& item : line) {
            if (!item.isFrozen) {
                totalFlexGrow += item.flexGrow;
            }
        }
        
        if (totalFlexGrow == 0) return;
        
        // 按比例分配剩余空间
        for (auto& item : line) {
            if (!item.isFrozen && item.flexGrow > 0) {
                float growRatio = item.flexGrow / totalFlexGrow;
                item.mainSize += remainingSpace * growRatio;
            }
        }
    }
    
    void ProcessFlexShrink(std::vector<FlexItem>& line, float containerSize) {
        float totalFlexShrink = 0.0f;
        float overflow = GetTotalMainSize(line) - containerSize;
        
        if (overflow <= 0) return;  // 没有溢出
        
        // 计算总收缩比例
        for (const auto& item : line) {
            if (!item.isFrozen) {
                totalFlexShrink += item.flexShrink * item.flexBasis;
            }
        }
        
        if (totalFlexShrink == 0) return;
        
        // 按比例收缩
        for (auto& item : line) {
            if (!item.isFrozen && item.flexShrink > 0) {
                float shrinkRatio = (item.flexShrink * item.flexBasis) / totalFlexShrink;
                item.mainSize -= overflow * shrinkRatio;
                item.mainSize = std::max(item.mainSize, 0.0f);  // 确保非负
            }
        }
    }
    
    void AlignItems(std::vector<std::vector<FlexItem>>& flexLines, 
                   const SizeF& containerSize, bool isRow) {
        Align align = GetAlignItems();
        float crossSize = isRow ? containerSize.Height() : containerSize.Width();
        
        for (auto& line : flexLines) {
            float lineCrossSize = GetMaxCrossSize(line);
            float remainingCrossSpace = crossSize - lineCrossSize;
            
            switch (align) {
                case Align::FLEX_START:
                    // 默认对齐，不需要额外处理
                    break;
                case Align::CENTER:
                    OffsetCrossPosition(line, remainingCrossSpace / 2);
                    break;
                case Align::FLEX_END:
                    OffsetCrossPosition(line, remainingCrossSpace);
                    break;
                case Align::STRETCH:
                    StretchItemsCrossSize(line, crossSize);
                    break;
            }
        }
    }
};
```

#### 网格布局算法

```cpp
// 文件：foundation/arkui/ace_engine/frameworks/core/components_ng/layout/grid_layout_algorithm.h
class GridLayoutAlgorithm : public LayoutAlgorithm {
public:
    struct GridItem {
        int32_t rowStart = 0;      // 起始行
        int32_t rowEnd = 1;        // 结束行
        int32_t columnStart = 0;   // 起始列
        int32_t columnEnd = 1;     // 结束列
        float width = 0.0f;        // 计算宽度
        float height = 0.0f;       // 计算高度
    };
    
    // CSS Grid布局算法实现
    void PerformLayout(const RefPtr<LayoutWrapper>& wrapper) override {
        auto gridItems = CollectGridItems(wrapper);  // 收集网格项目
        auto containerSize = GetContainerSize(wrapper);  // 获取容器大小
        
        // 1. 解析网格模板
        auto rowTemplate = ParseGridTemplate(GetRowTemplate(wrapper));
        auto columnTemplate = ParseGridTemplate(GetColumnTemplate(wrapper));
        
        // 2. 计算轨道大小
        CalculateTrackSizes(rowTemplate, containerSize.Height(), true);
        CalculateTrackSizes(columnTemplate, containerSize.Width(), false);
        
        // 3. 放置网格项目
        for (auto& item : gridItems) {
            PlaceGridItem(item, rowTemplate, columnTemplate);
        }
        
        // 4. 处理自动放置
        ProcessAutoPlacement(gridItems, rowTemplate, columnTemplate);
    }
    
private:
    void CalculateTrackSizes(std::vector<GridTrack>& tracks, float containerSize, bool isRow) {
        float fixedSize = 0.0f;      // 固定大小总和
        float flexibleFraction = 0.0f;  // flex分数总和
        int autoTrackCount = 0;     // auto轨道数量
        
        // 1. 计算固定大小
        for (auto& track : tracks) {
            switch (track.type) {
                case GridTrackType::PIXEL:
                    track.computedSize = track.value;
                    fixedSize += track.computedSize;
                    break;
                case GridTrackType::PERCENT:
                    track.computedSize = containerSize * track.value / 100.0f;
                    fixedSize += track.computedSize;
                    break;
                case GridTrackType::FLEX:
                    flexibleFraction += track.value;
                    break;
                case GridTrackType::AUTO:
                    autoTrackCount++;
                    break;
            }
        }
        
        // 2. 计算剩余空间
        float remainingSize = containerSize - fixedSize;
        if (remainingSize <= 0) return;
        
        // 3. 处理flex轨道
        if (flexibleFraction > 0) {
            float flexUnitSize = remainingSize / flexibleFraction;
            for (auto& track : tracks) {
                if (track.type == GridTrackType::FLEX) {
                    track.computedSize = flexUnitSize * track.value;
                }
            }
        } else if (autoTrackCount > 0) {
            // 4. 处理auto轨道 - 平均分配剩余空间
            float autoSize = remainingSize / autoTrackCount;
            for (auto& track : tracks) {
                if (track.type == GridTrackType::AUTO) {
                    track.computedSize = autoSize;
                }
            }
        }
    }
    
    void PlaceGridItem(GridItem& item, const std::vector<GridTrack>& rows,
                      const std::vector<GridTrack>& columns) {
        // 计算项目位置和大小
        float x = 0.0f;
        float y = 0.0f;
        
        // 计算起始位置
        for (int i = 0; i < item.columnStart && i < columns.size(); i++) {
            x += columns[i].computedSize;
        }
        for (int i = 0; i < item.rowStart && i < rows.size(); i++) {
            y += rows[i].computedSize;
        }
        
        // 计算大小
        item.width = 0.0f;
        for (int i = item.columnStart; i < item.columnEnd && i < columns.size(); i++) {
            item.width += columns[i].computedSize;
        }
        
        item.height = 0.0f;
        for (int i = item.rowStart; i < item.rowEnd && i < rows.size(); i++) {
            item.height += rows[i].computedSize;
        }
        
        // 设置最终位置和大小
        item.x = x;
        item.y = y;
    }
};
```

### 2. 渲染优化系统深度实现 (Rendering Optimization System Deep Dive)

CJMP引擎的渲染优化系统通过多层次的优化策略，确保高性能的UI渲染体验。

#### 脏区域跟踪和合并

```cpp
// 文件：foundation/graphic/graphic_2d/rosen/modules/render_service_base/include/pipeline/rs_dirty_region_manager.h
class RSDirtyRegionManager {
public:
    enum class DirtyRegionType {
        UPDATE_DIRTY_REGION = 0,      // UI更新脏区域
        OVERLAY_RECT,                 // 覆盖层脏区域
        FILTER_RECT,                  // 滤镜效果脏区域
        SHADOW_RECT,                  // 阴影脏区域
        CANVAS_NODE_SKIP_RECT,        // 画布节点跳过区域
        FORCE_REDRAW_RECT,            // 强制重绘区域
        DRAG_RECT,                    // 拖拽区域
        ROTATE_RECT,                  // 旋转区域
        ARKTS_CARD_DISMISS_RECT,      // ArkTS卡片关闭区域
        DIRTY_REGION_TYPE_MAX
    };
    
    // 脏区域合并算法 - 减少过度绘制
    void MergeDirtyRegions() {
        std::vector<RectI> mergedRects;
        
        // 1. 收集所有脏区域
        std::vector<RectI> allDirtyRects;
        for (int type = 0; type < static_cast<int>(DirtyRegionType::DIRTY_REGION_TYPE_MAX); type++) {
            auto& regions = dirtyRegions_[type];
            allDirtyRects.insert(allDirtyRects.end(), regions.begin(), regions.end());
        }
        
        // 2. 区域合并算法 - 相交区域合并，不相交区域保持独立
        std::vector<bool> merged(allDirtyRects.size(), false);
        
        for (size_t i = 0; i < allDirtyRects.size(); i++) {
            if (merged[i]) continue;
            
            RectI currentRect = allDirtyRects[i];
            bool hasIntersection = true;
            
            // 迭代合并直到没有相交区域
            while (hasIntersection) {
                hasIntersection = false;
                
                for (size_t j = i + 1; j < allDirtyRects.size(); j++) {
                    if (merged[j]) continue;
                    
                    if (currentRect.Intersect(allDirtyRects[j])) {
                        currentRect.Join(allDirtyRects[j]);  // 合并相交区域
                        merged[j] = true;
                        hasIntersection = true;
                    }
                }
            }
            
            mergedRects.push_back(currentRect);
        }
        
        // 3. 优化合并结果 - 去除被包含的小区域
        finalDirtyRegions_.clear();
        for (const auto& rect : mergedRects) {
            bool isContained = false;
            
            for (const auto& other : mergedRects) {
                if (&rect != &other && other.Contains(rect)) {
                    isContained = true;
                    break;
                }
            }
            
            if (!isContained) {
                finalDirtyRegions_.push_back(rect);
            }
        }
    }
    
    // 基于脏区域的渲染优化决策
    bool ShouldSkipRender(const RectI& bounds) const {
        // 检查是否与任何脏区域相交
        for (const auto& dirtyRect : finalDirtyRegions_) {
            if (bounds.Intersect(dirtyRect)) {
                return false;  // 需要渲染
            }
        }
        
        return true;  // 可以跳过渲染
    }
    
private:
    std::vector<RectI> dirtyRegions_[static_cast<int>(DirtyRegionType::DIRTY_REGION_TYPE_MAX)];
    std::vector<RectI> finalDirtyRegions_;  // 合并后的最终脏区域
};
```

#### GPU上下文生命周期管理

```cpp
// 文件：foundation/graphic/graphic_2d/rosen/modules/2d_graphics/src/render_context/render_context.h
class RenderContext {
public:
    // GPU上下文复用机制 - 避免重复创建开销
    class GPUContextPool {
    public:
        static GPUContextPool& GetInstance() {
            static GPUContextPool instance;
            return instance;
        }
        
        // 获取或创建GPU上下文
        std::shared_ptr<Drawing::GPUContext> AcquireContext(const std::string& identifier) {
            std::lock_guard<std::mutex> lock(mutex_);
            
            // 查找现有上下文
            auto it = contextPool_.find(identifier);
            if (it != contextPool_.end() && !it->second.expired()) {
                return it->second.lock();
            }
            
            // 创建新上下文
            auto context = CreateGPUContext(identifier);
            contextPool_[identifier] = context;
            
            return context;
        }
        
        // 释放上下文回池
        void ReleaseContext(const std::string& identifier, 
                           std::shared_ptr<Drawing::GPUContext> context) {
            std::lock_guard<std::mutex> lock(mutex_);
            
            // 清理过期上下文
            CleanupExpiredContexts();
            
            // 如果池大小超过阈值，销毁上下文
            if (contextPool_.size() > MAX_POOL_SIZE) {
                contextPool_.erase(identifier);
            }
        }
        
    private:
        void CleanupExpiredContexts() {
            for (auto it = contextPool_.begin(); it != contextPool_.end();) {
                if (it->second.expired()) {
                    it = contextPool_.erase(it);
                } else {
                    ++it;
                }
            }
        }
        
        std::shared_ptr<Drawing::GPUContext> CreateGPUContext(const std::string& identifier) {
            // 基于标识符创建特定配置的GPU上下文
            Drawing::GPUContextOptions options;
            options.cacheMaxSize = 16 * 1024 * 1024;  // 16MB缓存
            options.persistentCache = ShaderCache::GetInstance();
            
            return std::make_shared<Drawing::GPUContext>(options);
        }
        
        static constexpr size_t MAX_POOL_SIZE = 8;  // 最大池大小
        std::unordered_map<std::string, std::weak_ptr<Drawing::GPUContext>> contextPool_;
        std::mutex mutex_;
    };
    
    // 渲染上下文状态管理
    struct RenderState {
        std::shared_ptr<Drawing::Canvas> canvas;
        RectI clipBounds;
        float alpha = 1.0f;
        Matrix transform;
        std::vector<Drawing::Layer> layerStack;
    };
    
    // 状态保存和恢复优化
    void SaveState() {
        RenderState state;
        state.canvas = currentCanvas_;
        state.clipBounds = currentClipBounds_;
        state.alpha = currentAlpha_;
        state.transform = currentTransform_;
        
        stateStack_.push_back(state);
    }
    
    void RestoreState() {
        if (!stateStack_.empty()) {
            auto& state = stateStack_.back();
            currentCanvas_ = state.canvas;
            currentClipBounds_ = state.clipBounds;
            currentAlpha_ = state.alpha;
            currentTransform_ = state.transform;
            
            stateStack_.pop_back();
        }
    }
    
private:
    std::shared_ptr<Drawing::Canvas> currentCanvas_;
    RectI currentClipBounds_;
    float currentAlpha_ = 1.0f;
    Matrix currentTransform_;
    std::vector<RenderState> stateStack_;
};
```

#### 批量绘制优化

```cpp
// 文件：foundation/graphic/graphic_2d/rosen/modules/2d_graphics/src/drawing/recording/draw_cmd_list.h
class DrawCmdList {
public:
    // 批量绘制命令收集
    void AddDrawCommand(std::unique_ptr<DrawOpItem> command) {
        commands_.push_back(std::move(command));
        
        // 合并相似命令优化
        if (commands_.size() > 1) {
            auto& lastCmd = commands_[commands_.size() - 2];
            auto& currentCmd = commands_.back();
            
            if (lastCmd->GetType() == currentCmd->GetType() && 
                lastCmd->CanMergeWith(*currentCmd)) {
                lastCmd->MergeWith(*currentCmd);
                commands_.pop_back();  // 移除合并后的命令
            }
        }
    }
    
    // 批量执行绘制命令
    void Execute(Drawing::Canvas* canvas) {
        // 预计算绘制区域 - 减少canvas状态切换
        std::vector<RectI> drawAreas;
        for (const auto& cmd : commands_) {
            drawAreas.push_back(cmd->GetBounds());
        }
        
        // 合并相邻绘制区域
        auto mergedAreas = MergeDrawAreas(drawAreas);
        
        // 按区域分组执行命令
        for (const auto& area : mergedAreas) {
            canvas->Save();
            canvas->ClipRect(area.ToDrawingRect());
            
            // 执行该区域内的所有命令
            for (const auto& cmd : commands_) {
                if (area.Intersect(cmd->GetBounds())) {
                    cmd->Execute(canvas);
                }
            }
            
            canvas->Restore();
        }
    }
    
private:
    std::vector<std::unique_ptr<DrawOpItem>> commands_;
    
    // 绘制区域合并算法
    std::vector<RectI> MergeDrawAreas(const std::vector<RectI>& areas) {
        std::vector<RectI> merged;
        std::vector<bool> mergedFlags(areas.size(), false);
        
        for (size_t i = 0; i < areas.size(); i++) {
            if (mergedFlags[i]) continue;
            
            RectI current = areas[i];
            bool mergedAny = true;
            
            // 迭代合并直到无法继续
            while (mergedAny) {
                mergedAny = false;
                
                for (size_t j = i + 1; j < areas.size(); j++) {
                    if (mergedFlags[j]) continue;
                    
                    // 检查是否相邻或相交
                    if (IsAdjacentOrIntersecting(current, areas[j])) {
                        current.Join(areas[j]);
                        mergedFlags[j] = true;
                        mergedAny = true;
                    }
                }
            }
            
            merged.push_back(current);
        }
        
        return merged;
    }
    
    bool IsAdjacentOrIntersecting(const RectI& a, const RectI& b) {
        // 扩展边界检查相邻关系
        const int ADJACENT_THRESHOLD = 1;
        RectI expandedA = a;
        expandedA.Inflate(ADJACENT_THRESHOLD, ADJACENT_THRESHOLD);
        return expandedA.Intersect(b);
    }
};
```

### 3. 动画系统深度实现 (Animation System Deep Dive)

CJMP引擎的动画系统支持物理动画、插值器系统和复杂的动画组合，基于Spring物理模型实现真实的动画效果。

#### 物理动画引擎

```cpp
// 文件：foundation/arkui/ace_engine/frameworks/core/animation/motion.h
class SpringMotion : public Motion {
public:
    SpringMotion(double response, double dampingRatio, double blendPercentage);
    
    // Spring物理模型核心算法
    double CalculateVelocity(double displacement, double velocity, double dt) override {
        // 基于Hooke定律的弹簧物理模型
        const double springForce = -displacement * omega_ * omega_;  // 弹簧力 F = -kx
        const double dampingForce = -velocity * 2 * dampingRatio_ * omega_;  // 阻尼力 F = -cv
        
        const double acceleration = springForce + dampingForce;  // 加速度 a = F/m
        return velocity + acceleration * dt;  // 更新速度 v = v0 + at
    }
    
    double CalculateDisplacement(double displacement, double velocity, double dt) override {
        const double newVelocity = CalculateVelocity(displacement, velocity, dt);
        return displacement + newVelocity * dt;  // 更新位移 s = s0 + vt
    }
    
    bool IsAtRest(double displacement, double velocity) const override {
        // 判断动画是否停止（位移和速度都小于阈值）
        return std::abs(displacement) < restDisplacementThreshold_ && 
               std::abs(velocity) < restVelocityThreshold_;
    }
    
private:
    double omega_;  // 角频率 ω = √(k/m)
    double dampingRatio_;  // 阻尼比 ζ = c/(2√(mk))
    double restDisplacementThreshold_ = 0.001;  // 位移停止阈值
    double restVelocityThreshold_ = 0.001;     // 速度停止阈值
};

// 插值器系统
class Interpolator : public virtual AceType {
public:
    enum class Type {
        LINEAR,      // 线性插值
        EASE_IN,     // 缓入
        EASE_OUT,    // 缓出  
        EASE_IN_OUT, // 缓入缓出
        BOUNCE,      // 弹跳
        ELASTIC,     // 弹性
        CUBIC_BEZIER // 三次贝塞尔
    };
    
    virtual double Interpolate(double input) = 0;
    
    // 工厂方法创建插值器
    static RefPtr<Interpolator> CreateInterpolator(Type type);
    static RefPtr<Interpolator> CreateCubicBezierInterpolator(double x1, double y1, 
                                                             double x2, double y2);
};

// 三次贝塞尔插值器实现
class CubicBezierInterpolator : public Interpolator {
public:
    CubicBezierInterpolator(double x1, double y1, double x2, double y2) {
        // 计算贝塞尔系数
        cx_ = 3.0 * x1;
        bx_ = 3.0 * (x2 - x1) - cx_;
        ax_ = 1.0 - cx_ - bx_;
        
        cy_ = 3.0 * y1;
        by_ = 3.0 * (y2 - y1) - cy_;
        ay_ = 1.0 - cy_ - by_;
    }
    
    double Interpolate(double t) override {
        // 牛顿-拉夫逊方法求解贝塞尔方程
        return SampleCurveY(SolveCurveX(t));
    }
    
private:
    double ax_, bx_, cx_;  // X轴系数
    double ay_, by_, cy_;  // Y轴系数
    
    double SampleCurveX(double t) const {
        return ((ax_ * t + bx_) * t + cx_) * t;  // x(t) = ax*t³ + bx*t² + cx*t
    }
    
    double SampleCurveY(double t) const {
        return ((ay_ * t + by_) * t + cy_) * t;  // y(t) = ay*t³ + by*t² + cy*t
    }
    
    double SolveCurveX(double x) const {
        // 牛顿迭代法求解t值
        double t2 = x;
        for (int i = 0; i < 8; i++) {
            double x2 = SampleCurveX(t2) - x;
            if (std::abs(x2) < 0.0001) return t2;
            double d2 = (3.0 * ax_ * t2 + 2.0 * bx_) * t2 + cx_;
            if (std::abs(d2) < 0.000001) break;
            t2 = t2 - x2 / d2;
        }
        return t2;
    }
};
```

#### 动画组合和管理

```cpp
// 文件：foundation/arkui/ace_engine/frameworks/core/animation/animator_group.h
class AnimatorGroup : public Animator {
public:
    enum class PlayMode {
        SEQUENTIAL,  // 顺序播放
        PARALLEL     // 并行播放
    };
    
    void AddAnimator(const RefPtr<Animator>& animator);
    void SetPlayMode(PlayMode mode) { playMode_ = mode; }
    
    void Start() override {
        if (playMode_ == PlayMode::SEQUENTIAL) {
            StartSequential();  // 顺序启动动画
        } else {
            StartParallel();    // 并行启动动画
        }
    }
    
private:
    void StartSequential() {
        if (animators_.empty()) return;
        
        // 递归启动动画，当前动画完成后启动下一个
        animators_[0]->SetStopCallback([this, index = 0]() mutable {
            if (++index < animators_.size()) {
                animators_[index]->Start();
            }
        });
        animators_[0]->Start();
    }
    
    void StartParallel() {
        // 并行启动所有动画
        for (auto& animator : animators_) {
            animator->Start();
        }
    }
    
    std::vector<RefPtr<Animator>> animators_;
    PlayMode playMode_ = PlayMode::SEQUENTIAL;
};
```

### 4. 手势识别系统深度实现 (Gesture Recognition System Deep Dive)

CJMP引擎的手势识别系统支持复杂的多点触控手势识别和仲裁机制，确保手势冲突的正确处理。

#### 手势仲裁器

```cpp
// 文件：foundation/arkui/ace_engine/frameworks/core/components_ng/gestures/gesture_referee.h
class GestureReferee {
public:
    // 手势识别器注册
    void AddGestureRecognizer(const RefPtr<GestureRecognizer>& recognizer);
    void RemoveGestureRecognizer(const RefPtr<GestureRecognizer>& recognizer);
    
    // 手势仲裁决策
    bool ShouldAcceptGesture(const RefPtr<GestureRecognizer>& recognizer);
    bool ShouldRejectGesture(const RefPtr<GestureRecognizer>& recognizer);
    
    // 处理手势冲突
    void HandleGestureConflict(const std::vector<RefPtr<GestureRecognizer>>& candidates);
    
private:
    // 手势优先级排序
    std::vector<RefPtr<GestureRecognizer>> SortByPriority(
        const std::vector<RefPtr<GestureRecognizer>>& recognizers);
    
    // 基于手势类型和上下文的仲裁决策
    GestureDisposal DecideGestureWinner(
        const std::vector<RefPtr<GestureRecognizer>>& candidates);
    
    std::set<RefPtr<GestureRecognizer>> activeRecognizers_;  // 活跃的手势识别器
    RefPtr<GestureRecognizer> winner_;  // 当前获胜的手势识别器
};

// 具体的手势识别器实现
class TapGestureRecognizer : public GestureRecognizer {
public:
    void OnTouchDown(const TouchEvent& event) override {
        startTime_ = GetTickCount();
        touchPoint_ = Point(event.x, event.y);
        state_ = GestureRecognizerState::POSSIBLE;
    }
    
    void OnTouchMove(const TouchEvent& event) override {
        if (state_ != GestureRecognizerState::POSSIBLE) return;
        
        // 检查移动距离是否超出阈值
        Point currentPoint(event.x, event.y);
        double distance = (currentPoint - touchPoint_).Distance();
        
        if (distance > MOVE_THRESHOLD) {
            state_ = GestureRecognizerState::FAILED;  // 移动距离过大，识别失败
        }
    }
    
    void OnTouchUp(const TouchEvent& event) override {
        if (state_ != GestureRecognizerState::POSSIBLE) return;
        
        // 检查时间是否在有效范围内
        int64_t duration = GetTickCount() - startTime_;
        if (duration >= MIN_TAP_DURATION && duration <= MAX_TAP_DURATION) {
            state_ = GestureRecognizerState::RECOGNIZED;
            FireOnTapEvent();  // 触发点击事件
        } else {
            state_ = GestureRecognizerState::FAILED;
        }
    }
    
private:
    static constexpr double MOVE_THRESHOLD = 10.0;      // 移动阈值（像素）
    static constexpr int64_t MIN_TAP_DURATION = 50;   // 最小点击时间（毫秒）
    static constexpr int64_t MAX_TAP_DURATION = 500; // 最大点击时间（毫秒）
    
    Point touchPoint_;      // 触摸点坐标
    int64_t startTime_ = 0; // 触摸开始时间
};
```

#### 触摸测试算法

```cpp
// 文件：foundation/arkui/ace_engine/frameworks/core/common/event_manager.h
class EventManager {
public:
    // 触摸测试主入口
    bool TouchTest(const TouchEvent& touchPoint, const RefPtr<NG::FrameNode>& rootNode,
                   TouchRestrict& touchRestrict, const Offset& offset = Offset(),
                   float viewScale = 1.0f, bool needAppend = false);
    
private:
    // 递归触摸测试
    bool TouchTestRecursive(const TouchEvent& touchPoint, const RefPtr<NG::FrameNode>& node,
                           TouchRestrict& touchRestrict, const Offset& parentOffset,
                           float viewScale, std::vector<RefPtr<NG::FrameNode>>& hitNodes);
    
    // 节点触摸测试
    bool HitTest(const TouchEvent& touchPoint, const RefPtr<NG::FrameNode>& node,
                const Offset& parentOffset, float viewScale);
    
    // 基于渲染层级的排序
    void SortHitNodesByZOrder(std::vector<RefPtr<NG::FrameNode>>& hitNodes);
    
    // 处理触摸事件分发
    bool DispatchTouchEventToNode(const TouchEvent& event, const RefPtr<NG::FrameNode>& node);
    
    std::vector<RefPtr<NG::FrameNode>> touchTestResults_;  // 触摸测试结果
    RefPtr<NG::FrameNode> currentTouchTarget_;           // 当前触摸目标
};
```

### 5. 资源管理系统深度实现 (Resource Management System Deep Dive)

CJMP引擎的资源管理系统支持多级资源管理、动态资源配置和跨平台资源适配。

#### 多级资源管理

```cpp
// 文件：utils/global/resource_management/interfaces/inner_api/include/resource_manager.h
class ResourceManager {
public:
    // 资源类型枚举
    enum class ResourceType {
        COLOR,      // 颜色资源
        STRING,     // 字符串资源
        DIMENSION,  // 尺寸资源
        DRAWABLE,   // 可绘制资源
        ANIMATION,  // 动画资源
        THEME       // 主题资源
    };
    
    // 多级资源查找
    std::string GetResource(ResourceType type, const std::string& name,
                           const std::string& locale = "", 
                           const std::string& theme = "",
                           const std::string& density = "");
    
    // 动态资源配置
    void UpdateTheme(const std::string& themeName);
    void UpdateLocale(const std::string& locale);
    void UpdateDensity(float density);
    
private:
    // 资源查找优先级：主题 > 区域 > 密度 > 默认
    std::vector<ResourcePath> GetResourceSearchPaths(const std::string& locale,
                                                      const std::string& theme,
                                                      const std::string& density);
    
    // 资源缓存机制
    struct ResourceCache {
        std::unordered_map<std::string, std::string> colorCache;
        std::unordered_map<std::string, std::string> stringCache;
        std::unordered_map<std::string, float> dimensionCache;
        std::unordered_map<std::string, RefPtr<Drawing::Image>> drawableCache;
    };
    
    ResourceCache cache_;
    std::string currentTheme_;
    std::string currentLocale_;
    float currentDensity_ = 1.0f;
};

// 平台特定资源适配器
class PlatformResourceAdapter : public ResourceAdapter {
public:
    std::string GetColorResource(const std::string& name) override {
        // Android平台颜色资源解析
        #ifdef __ANDROID__
        return GetAndroidColorResource(name);
        #elif defined(__APPLE__)
        return GetIOSColorResource(name);
        #else
        return GetDefaultColorResource(name);
        #endif
    }
    
    RefPtr<Drawing::Image> GetDrawableResource(const std::string& name) override {
        // 跨平台图片资源加载
        std::string resourcePath = GetResourcePath(name);
        
        // 检查缓存
        if (auto cached = drawableCache_.find(name); cached != drawableCache_.end()) {
            return cached->second;
        }
        
        // 加载并缓存图片
        auto image = Drawing::Image::MakeFromFile(resourcePath);
        if (image) {
            drawableCache_[name] = image;
        }
        
        return image;
    }
    
private:
    std::unordered_map<std::string, RefPtr<Drawing::Image>> drawableCache_;
};
```

#### 动态字体加载

```cpp
// 文件：foundation/arkui/ace_engine/frameworks/core/components/theme/resource_adapter.h
class FontResourceAdapter {
public:
    // 动态字体注册
    bool RegisterFont(const std::string& familyName, const std::string& fontPath);
    bool RegisterFontFromAsset(const std::string& familyName, const std::string& assetPath);
    
    // 字体回退机制
    std::vector<std::string> GetFontFallbackList(const std::string& familyName);
    
    // 主题字体切换
    void UpdateThemeFonts(const std::string& themeName);
    
private:
    // 扫描系统字体目录
    void ScanSystemFontDirectories();
    
    // 字体匹配算法
    std::string MatchFont(const std::string& familyName, const FontStyle& style);
    
    struct FontInfo {
        std::string path;
        FontWeight weight;
        FontStyle style;
        bool isSystemFont;
    };
    
    std::unordered_map<std::string, std::vector<FontInfo>> fontRegistry_;
    std::unordered_map<std::string, std::vector<std::string>> themeFontMappings_;
};
```

### 6. 六阶段渲染流程深度实现 (Six-Stage Rendering Pipeline Deep Dive)

CJMP Engine 的核心渲染入口点是 `PipelineContext::FlushVsync()`，每帧由 VSync 信号触发，实现完整的六阶段渲染流程。

#### 核心渲染入口点

```cpp
// 文件：foundation/arkui/ace_engine/frameworks/core/pipeline_ng/pipeline_context.cpp
void PipelineContext::FlushVsync(uint64_t nanoTimestamp, uint32_t frameCount)
{
    window_->Lock();
    
    // 1. 动画和预处理阶段
    ProcessDelayTasks();
    DispatchDisplaySync(nanoTimestamp);
    FlushAnimation(nanoTimestamp);
    FlushFrameCallback(nanoTimestamp);
    
    // 2. 构建阶段 - 处理UI更新
    FlushBuild();
    
    // 3. 布局阶段 - 计算组件位置和尺寸
    taskScheduler_->StartRecordFrameInfo();
    // FlushTask() 内部包含布局计算
    
    // 4. 绘制阶段 - 生成绘制命令
    // FlushTask() 内部包含渲染任务
    UIObserverHandler::GetInstance().HandleLayoutDoneCallBack();
    taskScheduler_->FlushPersistAfterLayoutTask();
    taskScheduler_->FinishRecordFrameInfo();
    
    // 5. 动画收尾与修饰器绘制阶段
    FlushAnimationClosure();
    window_->FlushModifier();
    
    // 6. 最终显示阶段
    FlushFrameRate();
    FlushMessages();  // 提交到GPU
    
    window_->Unlock();
}
```

#### 1. 构建阶段 (Build Phase)

```cpp
// 文件：foundation/arkui/ace_engine/frameworks/core/pipeline_ng/pipeline_context.cpp
void PipelineContext::FlushBuild()
{
    if (vsyncListener_ != nullptr) {
        ACE_SCOPED_TRACE("arkoala build");
        vsyncListener_();
    }
    FlushOnceVsyncTask();
    isRebuildFinished_ = false;
    FlushDirtyNodeUpdate();  // 核心构建逻辑
    isRebuildFinished_ = true;
    FlushBuildFinishCallbacks();
}
```

#### 2. 布局阶段 (Layout Phase)

```cpp
// 文件：foundation/arkui/ace_engine/frameworks/core/pipeline_ng/ui_task_scheduler.cpp
void UITaskScheduler::FlushLayoutTask(bool forceUseMainThread)
{
    ACE_FUNCTION_TRACE();
    if (dirtyLayoutNodes_.empty() && syncGeometryNodeTasks_.empty()) {
        return;
    }
    
    isLayouting_ = true;
    auto dirtyLayoutNodes = std::move(dirtyLayoutNodes_);
    PageDirtySet dirtyLayoutNodesSet(dirtyLayoutNodes.begin(), dirtyLayoutNodes.end());
    
    // 优先级任务创建
    for (auto&& node : dirtyLayoutNodesSet) {
        if (!node || node->IsInDestroying()) {
            continue;
        }
        node->CreateLayoutTask(forceUseMainThread);  // 核心布局计算
    }
    FlushSyncGeometryNodeTasks();
    isLayouting_ = false;
}
```

#### 3. 绘制阶段 (Paint Phase)

```cpp
// 文件：foundation/arkui/ace_engine/frameworks/core/pipeline_ng/ui_task_scheduler.cpp
void UITaskScheduler::FlushRenderTask(bool forceUseMainThread)
{
    if (FrameReport::GetInstance().GetEnable()) {
        FrameReport::GetInstance().BeginFlushRender();
    }
    auto dirtyRenderNodes = std::move(dirtyRenderNodes_);
    
    // 优先级任务创建
    for (auto&& pageNodes : dirtyRenderNodes) {
        for (auto&& node : pageNodes.second) {
            if (!node || node->IsInDestroying()) {
                continue;
            }
            auto task = node->CreateRenderTask(forceUseMainThread);  // 核心绘制任务
            if (task) {
                if (forceUseMainThread || (task->GetTaskThreadType() == MAIN_TASK)) {
                    (*task)();  // 执行绘制
                }
            }
        }
    }
}
```

#### 4. 动画收尾与修饰器绘制阶段 (Animation Closure & Modifier Draw Phase)

```cpp
// 文件：foundation/arkui/ace_engine/frameworks/core/pipeline_ng/pipeline_context.cpp
void PipelineContext::FlushAnimationClosure()
{
    if (animationClosuresList_.empty()) {
        return;
    }
    window_->->Lock();
    taskScheduler_->FlushTask();
    
    decltype(animationClosuresList_) temp(std::move(animationClosuresList_));
    for (const auto& animation : temp) {
        animation();  // 执行动画闭包
    }
    window_->Unlock();
}

void PipelineContext::FlushModifier()
{
    window_->FlushModifier();  // 执行修饰器绘制操作
}
```

#### 5. 显示阶段 (Display Phase)

```cpp
// 文件：foundation/arkui/ace_engine/frameworks/core/pipeline_ng/pipeline_context.cpp
void PipelineContext::FlushMessages()
{
    ACE_FUNCTION_TRACE();
    if (IsFreezeFlushMessage()) {
        SetIsFreezeFlushMessage(false);
        LOGI("Flush message is freezed.");
        return;
    }
    window_->FlushTasks();  // 提交到GPU显示
}
```

#### 任务调度器架构

```cpp
// 文件：foundation/arkui/ace_engine/frameworks/core/pipeline_ng/ui_task_scheduler.h
class ACE_EXPORT UITaskScheduler final {
public:
    void FlushTask(bool triggeredByImplicitAnimation = false);
    void FlushLayoutTask(bool forceUseMainThread = false);
    void FlushRenderTask(bool forceUseMainThread = false);
    
private:
    std::list<RefPtr<FrameNode>> dirtyLayoutNodes_;
    std::list<RefPtr<FrameNode>> layoutNodes_;
    RootDirtyMap dirtyRenderNodes_;
    // ... 其他任务队列
};
```

### 7. UI组件系统架构深度实现 (UI Component System Architecture Deep Dive)

CJMP Engine 实现了基于三层架构的完整组件生命周期系统和属性系统。

#### 组件层次结构

```
UINode (基础抽象类)
├── 基础属性：ID、Tag、Visibility、Enabled
├── 事件处理：Click、Touch、Focus、Key
└── 子节点管理：AddChild、RemoveChild、GetChild

    ↓

FrameNode (UI 组件基类)
├── 布局属性：Width、Height、Margin、Padding
├── 样式属性：Background、Border、Shadow
├── 变换属性：Transform、Opacity、Clip
└── 渲染属性：RenderType、Z-Index

    ↓

ContainerNode (容器组件)
├── Row (水平排列)
├── Column (垂直排列)
├── Stack (层叠排列)
├── List (列表容器)
└── Grid (网格容器)

LeafNode (叶子组件)
├── TextNode (文本组件)
├── ImageNode (图片组件)
├── ButtonNode (按钮组件)
├── InputNode (输入框组件)
└── CustomNode (自定义组件)
```

#### 核心生命周期架构

**基础层 - UI_NODE**
- 文件：`foundation/arkui/ace_engine/frameworks/core/components_ng/base/ui_node.h`
- 提供基础生命周期钩子：`OnAttachToMainTree()`, `OnDetachFromMainTree()`

**框架层 - FRAME_NODE** 
- 文件：`foundation/arkui/ace_engine/frameworks/core/core/components_ng/base/frame_node.h`
- 扩展生命周期：`OnWindowShow()`, `OnWindowHide()`, `OnWindowFocused()`, `OnWindowUnfocused()`

**模式层 - PATTERN**
- 文件：`foundation/arkui/ace_engine/frameworks/core/components_ng/pattern/pattern.h`
- 提供组件特定生命周期：`OnActive()`, `OnInActive()`, `OnAttachToMainTree()`, `OnDetachFromMainTree()`

#### 实际生命周期阶段实现

**创建阶段 (Created)**
```cpp
// 在 FrameNode::CreateFrameNode() 中实现
static RefPtr<FrameNode> FrameNode::CreateFrameNode(
    const std::string& tag, int32_t nodeId, const RefPtr<Pattern>& pattern, bool isRoot = false);
```

**初始化阶段 (Initialized)**
```cpp
// 在 FrameNode::InitializePatternAndContext() 中实现
void FrameNode::InitializePatternAndContext() {
    pattern_->AttachToFrameNode(WeakClaim(this));
    pattern_->OnAttachToFrameNode();
}
```

**布局阶段 (Layout)**
```cpp
// 在 Pattern::OnDirtyLayoutWrapperSwap() 中实现
virtual bool OnDirtyLayoutWrapperSwap(
    const RefPtr<LayoutWrapper>& dirty, const DirtySwapConfig& changeConfig) {
    return false;
}
```

**绘制阶段 (Draw)**
```cpp
// 在 Pattern::CreateNodePaintMethod() 中实现
virtual RefPtr<NodePaintMethod> CreateNodePaintMethod() {
    return nullptr;
}
```

**显示/隐藏阶段 (Visible/Hidden)**
```cpp
// 在 FrameNode::OnAttachToMainTree() 中实现
void FrameNode::OnAttachToMainTree(bool recursive) {
    eventHub_->FireOnAttach();
    eventHub_->FireOnAppear();  // Visible 阶段
    renderContext_->OnNodeAppear(recursive);
    pattern_->OnAttachToMainTree();
}

// 在 FrameNode::OnDetachFromMainTree() 中实现  
void FrameNode::OnDetachFromMainTree(bool recursive) {
    pattern_->OnDetachFromMainTree();
    eventHub_->FireOnDetach();
    eventHub_->FireOnDisappear();  // Hidden 阶段
    renderContext_->OnNodeDisappear(recursive);
}
```

**销毁阶段 (Destroyed)**
```cpp
// 在 FrameNode 析构函数中实现
FrameNode::~FrameNode() {
    // 清理资源和回调
}
```

#### 具体组件生命周期示例 - XComponent

```cpp
// 文件：foundation/arkui/ace_engine/frameworks/core/components_ng/pattern/xcomponent/xcomponent_pattern.cpp

void XComponentPattern::OnAttachToMainTree() {
    if (isTypedNode_ && surfaceCallbackMode_ == SurfaceCallbackMode::DEFAULT) {
        HandleSurfaceCreated();  // 创建阶段
    }
}

void XComponentPattern::OnDetachFromMainTree() {
    if (isTypedNode_ && surfaceCallbackMode_ == SurfaceCallbackMode::DEFAULT) {
        HandleSurfaceDestroyed();  // 销毁阶段
    }
}

void XComponentPattern::OnWindowShow() {
    if (!hasXComponentInit_ || !hasReleasedSurface_ ||
        (type_ != XComponentType::SURFACE && type_ != XComponentType::TEXTURE)) {
        return;
    }
    NativeSurfaceShow();  // 显示阶段
    hasReleasedSurface_ = false;
}

void XComponentPattern::OnWindowHide() {
    if (!hasXComponentInit_ || hasReleasedSurface_ ||
        (type_ != XComponentType::SURFACE && type_ != XComponentType::TEXTURE)) {
        return;
    }
    NativeSurfaceHide();  // 隐藏阶段
    hasReleasedSurface_ = true;
}
```

#### 事件系统生命周期

```cpp
// 文件：foundation/arkui/ace_engine/frameworks/core/components_ng/event/event_hub.cpp

void EventHub::FireOnAppear() {
    if (onAppear_) {
        auto onAppear = onAppear_;
        onAppear();  // 触发用户注册的 onAppear 事件
    }
}

void EventHub::FireOnDisappear() {
    if (onDisappear_) {
        auto onDisappear = onDisappear_;
        onDisappear();  // 触发用户注册的 onDisappear 事件
    }
}
```

#### 属性系统架构

CJMP Engine 的属性系统基于类型安全、高效变更检测和动画支持的核心架构：

**核心属性基类**

```cpp
// 文件：foundation/arkui/ace_engine/frameworks/core/components_ng/property/property.h
class ACE_EXPORT Property : public virtual AceType {
    DECLARE_ACE_TYPE(Property, AceType);

public:
    Property() = default;
    ~Property() override = default;

    PropertyChangeFlag GetPropertyChangeFlag() const {
        return propertyChangeFlag_;
    }

    void CleanDirty() {
        propertyChangeFlag_ = PROPERTY_UPDATE_NORMAL;
    }

    void UpdatePropertyChangeFlag(PropertyChangeFlag propertyChangeFlag) {
        propertyChangeFlag_ = propertyChangeFlag_ | propertyChangeFlag;
    }

protected:
    PropertyChangeFlag propertyChangeFlag_ = PROPERTY_UPDATE_NORMAL;
};
```

**属性定义宏系统**

```cpp
// 属性组定义宏
#define ACE_DEFINE_PROPERTY_GROUP(group, type) \
public: \
    const std::unique_ptr<type>& GetOrCreate##group() { \
        if (!prop##group##_) { \
            prop##group##_ = std::make_unique<type>(); \
        } \
        return prop##group##_; \
    } \
    const std::unique_ptr<type>& Get##group() const { \
        return prop##group##_; \
    } \
    std::unique_ptr<type> Clone##group() const { \
        if (prop##group##_) { \
            return std::make_unique<type>(*prop##group##_); \
        } \
        return nullptr; \
    } \
    void Reset##group() { \
        return prop##group##_.reset(); \
    } \
protected: \
    std::unique_ptr<type> prop##group##_;

// 属性项定义宏
#define ACE_DEFINE_PROPERTY_ITEM_WITHOUT_GROUP(name, type, changeFlag) \
    ACE_DEFINE_PROPERTY_ITEM_WITHOUT_GROUP_GET(name, type) \
public: \
    void Update##name(const type& value) { \
        if (prop##name##_.has_value()) { \
            if (NearEqual(prop##name##_.value(), value)) { \
                return; \
            } \
        } \
        prop##name##_ = value; \
        UpdatePropertyChangeFlag(changeFlag); \
    }
```

**动画属性系统**

```cpp
// 文件：foundation/arkui/ace_engine/frameworks/core/animation/animatable_properties.h
class AnimatableProperties : public virtual AceType {
    DECLARE_ACE_TYPE(AnimatableProperties, AceType);

public:
    void UpdatePropAnimation(const PropAnimationMap& propAnimations);

private:
    void SetPropWidth(const Dimension& width);
    Dimension GetPropWidth() const;
    void SetPropHeight(const Dimension& height);
    Dimension GetPropHeight() const;
    void SetPropBgColor(const Color& color);
    Color GetPropBgColor() const;
    void SetPropOpacity(float opacity);
    float GetPropOpacity() const;
    // ... 其他属性方法
};
```

**组件特定属性实现**

```cpp
// 文件：foundation/arkui/ace_engine/frameworks/core/components_ng/pattern/button/button_layout_property.h
class ACE_EXPORT ButtonLayoutProperty : public LayoutProperty {
    DECLARE_ACE_TYPE(ButtonLayoutProperty, LayoutProperty);

public:
    // 使用宏定义属性
    ACE_DEFINE_PROPERTY_ITEM_WITHOUT_GROUP(Type, ButtonType, PROPERTY_UPDATE_MEASURE);
    ACE_DEFINE_PROPERTY_ITEM_WITHOUT_GROUP(FontSize, Dimension, PROPERTY_UPDATE_NORMAL);
    ACE_DEFINE_PROPERTY_ITEM_WITHOUT_GROUP(FontWeight, Ace::FontWeight, PROPERTY_UPDATE_NORMAL);
    ACE_DEFINE_PROPERTY_ITEM_WITHOUT_GROUP(FontColor, Color, PROPERTY_UPDATE_NORMAL);
    ACE_DEFINE_PROPERTY_ITEM_WITHOUT_GROUP(BorderRadius, NG::BorderRadiusProperty, PROPERTY_UPDATE_MEASURE);
    // ... 其他属性
};

// 文件：foundation/arkui/ace_engine/frameworks/core/components_ng/pattern/text/text_layout_property.h
class ACE_EXPORT TextLayoutProperty : public LayoutProperty {
    DECLARE_ACE_TYPE(TextLayoutProperty, LayoutProperty);

public:
    // 属性组定义
    ACE_DEFINE_PROPERTY_GROUP(FontStyle, FontStyle);
    ACE_DEFINE_PROPERTY_ITEM_WITH_GROUP(FontStyle, FontSize, Dimension, PROPERTY_UPDATE_MEASURE);
    ACE_DEFINE_PROPERTY_ITEM_WITH_GROUP(FontStyle, TextColor, Color, PROPERTY_UPDATE_MEASURE_SELF);
    ACE_DEFINE_PROPERTY_ITEM_WITH_GROUP(FontStyle, FontWeight, FontWeight, PROPERTY_UPDATE_MEASURE);
    // ... 其他属性组和项
};
```

**属性变更标志系统**

```cpp
// 系统使用位标志来跟踪属性变更类型
PROPERTY_UPDATE_NORMAL           // 正常更新
PROPERTY_UPDATE_MEASURE         // 需要重新测量
PROPERTY_UPDATE_LAYOUT          // 需要重新布局
PROPERTY_UPDATE_RENDER          // 需要重新渲染
PROPERTY_UPDATE_MEASURE_SELF    // 仅自身需要重新测量
PROPERTY_UPDATE_MEASURE_SELF_AND_PARENT  // 自身和父节点需要重新测量
```

**Rosen 渲染服务属性系统**

```cpp
// 文件：foundation/graphic/graphic_2d/rosen/modules/render_service_client/core/modifier/rs_property.h
class RSC_EXPORT RSPropertyBase : public std::enable_shared_from_this<RSPropertyBase> {
public:
    RSPropertyBase();
    virtual ~RSPropertyBase() = default;

    PropertyId GetId() const { { return id_; }
    virtual void SetThresholdType(ThresholdType thresholdType) {}
    virtual float GetThreshold() const { { return 0.0f; }
    
protected:
    PropertyId id_;
    RSModifierType type_ { RSModifierType::INVALID };
    std::weak_ptr<RSNode> target_;
    std::weak_ptr<RSModifier> modifier_;
};

// 模板属性类
template<typename T>
class RSProperty : public RSPropertyBase {
    static_assert(std::is_base_of_v<RSArithmetic<T>, T> || supports_arithmetic<T>::value);

public:
    RSProperty() : RSPropertyBase() {}
    explicit RSProperty(const T& value) : RSPropertyBase() {
        stagingValue_ = value;
    }

    virtual T Get() const {
        return stagingValue_;
    }

protected:
    T stagingValue_;
};
```

### 8. 数据流和控制流深度实现 (Data Flow and Control Flow Deep Dive)

CJMP Engine 实现了精细的控制流管理，包括状态管理、事件分发、初始化序列和完整的销毁流程。

#### 状态管理实现

```cpp
// foundation/arkui/ace_engine/frameworks/core/components_ng/event/state_style_manager.cpp
void StateStyleManager::UpdateCurrentUIState(UIState state)
{
    auto temp = currentState_ | state;
    if (temp != currentState_) {
        currentState_ = temp;
        FireStateFunc(false);  // 触发状态变更回调
    }
}

// 状态定义
inline constexpr UIState UI_STATE_NORMAL = 0;
inline constexpr UIState UI_STATE_PRESSED = 1;
inline constexpr UIState UI_STATE_FOCUSED = 1 << 1;
inline constexpr UIState UI_STATE_DISABLED = 1 << 2;
inline constexpr UIState UI_STATE_SELECTED = 1 << 3;
```

#### 事件分发实现

```cpp
// foundation/arkui/ace_engine/frameworks/core/common/event_manager.cpp
bool EventManager::DispatchTouchEvent(const TouchEvent& point)
{
    // 1. 触摸测试确定目标组件
    TouchTest(point, frameNode, touchRestrict);
    
    // 2. 手势识别处理
    refereeNG_->CheckEventTypeChange(point.sourceType);
    
    // 3. 事件分发到目标组件
    for (auto& item : hitTestResult) {
        if (item->DispatchEvent(point)) {
            // 事件被处理
            break;
        }
    }
}
```

#### 初始化序列实现

```cpp
// foundation/arkui/ace_engine/adapter/preview/entrance/ace_container.cpp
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

#### 销毁控制流详细实现

基于实际代码分析，CJMP Engine 的销毁流程包含详细的清理步骤：

**1. UIContentImpl 触发销毁**

```cpp
// foundation/arkui/ace_engine/adapter/ohos_keels/stage/uicontent/ui_content_impl.cpp
void UIContentImpl::Destroy()
{
    LOGI("UIContentImpl: window destroy");
    auto container = AceEngine::Get().GetContainer(instanceId_);
    CHECK_NULL_VOID(container);
    Platform::AceContainerSG::DestroyContainer(instanceId_);  // 完整容器销毁
    ContainerScope::RemoveAndCheck(instanceId_);  // 移除容器作用域
}
```

**2. AceContainerSG 完整销毁（多线程安全）**

```cpp
// foundation/arkui/ace_engine/adapter/ohos_keels/stage/uicontent/ace_container_sg.cpp
void AceContainerSG::DestroyContainer(int32_t instanceId, const std::function<void()>& destroyCallback)
{
    auto container = AceEngine::Get().GetContainer(instanceId);
    CHECK_NULL_VOID(container);
    
    container->Destroy();  // 1. 销毁容器
    AceEngine::Get().UnRegisterFromWatchDog(instanceId);  // 2. 从看门狗注销
    
    auto taskExecutor = container->GetTaskExecutor();
    if (taskExecutor) {
        // 3. 等待UI线程任务完成
        taskExecutor->PostSyncTask([] { LOGI("Wait UI thread..."); }, 
                                   TaskExecutor::TaskType::UI);
        // 4. 等待JS线程任务完成  
        taskExecutor->PostSyncTask([] { LOGI("Wait JS thread..."); }, 
                                   TaskExecutor::TaskType::JS);
    }
    
    container->DestroyView();  // 5. 销毁视图并停止所有线程
    AceEngine::Get().RemoveContainer(instanceId);  // 6. 从引擎移除容器
}
```

**3. PipelineContext 组件树销毁（UI线程执行）**

```cpp
// foundation/arkui/ace_engine/frameworks/core/pipeline_ng/pipeline_context.cpp
void PipelineContext::Destroy()
{
    CHECK_RUN_ON(UI);
    SetDestroyed();  // 设置销毁标志
    
    rootNode_->DetachFromMainTree();  // 1. 从主树分离根节点
    rootNode_->FireCustomDisappear();  // 2. 触发自定义消失事件
    taskScheduler_->CleanUp();  // 3. 清理任务调度器
    
    // 4. 清理各种管理器
    scheduleTasks_.clear();
    dirtyNodes_.clear();
    rootNode_.Reset();
    accessibilityManagerNG_.Reset();
    stageManager_.Reset();
    overlayManager_.Reset();
    focusManager_.Reset();
    selectOverlayManager_.Reset();
    fullScreenManager_.Reset();
    
    // 5. 清理事件和回调
    touchEvents_.clear();
    buildFinishCallbacks_.clear();
    onWindowStateChangedCallbacks_.clear();
}
```

**4. RSRenderThread 渲染线程停止**

```cpp
// foundation/graphic/graphic_2d/rosen/modules/render_service_client/core/pipeline/rs_render_thread.cpp
void RSRenderThread::Stop()
{
    running_.store(false);  // 设置运行标志为false
    
    if (handler_) {
        handler_->RemoveAllEvents();  // 移除所有事件
        handler_ = nullptr;
    }
    if (runner_) {
        runner_->Stop();  // 停止运行器
    }
    
    if (thread_ != nullptr && thread_->joinable()) {
        thread_->join();  // 等待线程结束
    }
    thread_ = nullptr;
}
```

**5. 平台资源清理**

```cpp
// foundation/arkui/ace_engine/frameworks/base/subwindow/subwindow_manager.cpp
void SubwindowManager::RemoveSubwindow(int32_t instanceId)
{
    std::lock_guard<std::mutex> lock(subwindowMutex_);
    subwindowMap_.erase(instanceId);  // 从映射中移除子窗口
}

// foundation/arkui/ace_engine/frameworks/core/common/ace_engine.cpp
void AceEngine::RemoveContainer(int32_t instanceId)
{
    size_t num = containerMap_.erase(instanceId);  // 从容器映射中移除
    if (watchDog_) {
        watchDog_->Unregister(instanceId);  // 从看门狗注销
    }
}
```

**销毁控制流特点**：
- **多线程安全**：UI线程、JS线程、Platform线程协调销毁
- **依赖管理**：按依赖顺序清理，避免野指针
- **资源完整性**：确保所有资源都被正确释放
- **日志追踪**：完整的销毁流程日志，便于调试

### 9. 跨平台适配架构深度实现 (Cross-Platform Adaptation Architecture Deep Dive)

CJMP Engine 采用**模块化适配器架构**，按功能模块进行平台抽象。

#### 1. 资源适配器 (ResourceAdapter)

**基础接口**：
```cpp
// foundation/arkui/ace_engine/frameworks/core/components/theme/resource_adapter.h
class ResourceAdapter : public virtual AceType {
public:
    virtual Color GetColor(uint32_t resId) = 0;
    virtual Dimension GetDimension(uint32_t resId) = 0;
    virtual std::string GetString(uint32_t resId) = 0;
    virtual std::string GetMediaPath(uint32_t resId) = 0;
    virtual RefPtr<ThemeStyle> GetTheme(int32_t themeId) = 0;
};
```

**平台实现**：
- **Android**: `adapter/android/osal/resource_adapter_impl.h`
- **iOS**: `adapter/ios/osal/resource_adapter_impl.h`
- **OpenHarmony**: `adapter/ohos_keels/osal/resource_adapter_impl.h`

#### 2. 字体平台适配器 (FontPlatform)

**基础接口**：
```cpp
// foundation/arkui/ace_engine/frameworks/core/common/font/font_platform.h
class FontPlatform : public virtual AceType {
public:
    virtual void GetSystemFontList(std::vector<std::string>& fontList) = 0;
    virtual bool GetFont(const std::string& familyName, FontInfo& fontInfo) = 0;
};
```

#### 3. UI 内容适配器 (UIContentImpl)

**生命周期管理**：
```cpp
// adapter/{platform}/stage/uicontent/ui_content_impl.h
class UIContentImpl : public UIContent {
public:
    void Initialize(Window* window, const std::string& url) override;
    void Foreground() override;
    void Background() override;
    void Destroy() override;
    bool ProcessPointerEvent(const PointerEvent& event) override;
};
```

#### 适配策略

**1. 编译时适配 (Compile-time Adaptation)**

```cpp
#ifdef OHOS_PLATFORM
    using PlatformAdapter = OpenHarmonyAdapter;
#elif defined(ANDROID_PLATFORM)
    using PlatformAdapter = AndroidAdapter;
#elif defined(IOS_PLATFORM)
    using PlatformAdapter = IOSAdapter;
#endif
```

**2. 运行时适配 (Runtime Adaptation)**

基于实际的平台特定适配器实现：

```cpp
// 文件：foundation/arkui/ace_engine/adapter/android/capability/java/jni/font/font_platform_impl.cpp
void FontPlatformImpl::GetSystemFontList(std::vector<std::string>& fontList)
{
    SystemFontManager systemFontManager;
    systemFontManager.GetSystemFontList(fontList);
}

bool FontPlatformImpl::GetSystemFont(const std::string& fontName, FontInfo& fontInfo)
{
    SystemFontManager systemFontManager;
    return systemFontManager.GetSystemFont(fontName, fontInfo);
}

// 文件：foundation/arkui/ace_engine/adapter/ios/capability/platformview/IPlatformView.h
@protocol IPlatformView <NSObject>
- (UIView*)view;
- (void) onDispose;
- (NSString*)getPlatformViewID;
@end

// 文件：foundation/arkui/ace_engine/adapter/android/capability/java/src/ohos/ace/adapter/capability/platformview/AcePlatformViewAosp.java
public void setPlatformView(IPlatformView platformView) {
    synchronized (PLATFORM_VIEW_LOCK) {
        this.platformView = platformView;
    }
}

@Override
public void release() {
    runAsync(() -> {
        synchronized (PLATFORM_VIEW_LOCK) {
            if (platformView != null) {
                runOnUIThread(() -> {
                    platformView.onDispose();
                    platformView = null;
                });
            }
        }
    });
}
```

#### 3. 平台适配架构特点

**模块化设计**：
- **资源能力**: 主题、颜色、尺寸、字符串、媒体资源访问
- **字体能力**: 系统字体列表、字体信息获取
- **UI能力**: 窗口管理、事件处理、生命周期管理
- **平台能力**: 插件管理、桥接接口

**目录结构**：
```
adapter/
├── android/          # Android平台实现
├── ios/             # iOS平台实现  
├── ohos_keels/      # OpenHarmony平台实现
└── preview/         # 预览模式实现
```

**实现模式**：
- **工厂模式**: 通过ResourceAdapter::Create()创建平台实例
- **运行时多态**: 通过虚函数实现运行时平台选择
- **编译时优化**: 每个平台只编译对应的适配器实现

### 10. 性能优化架构深度实现 (Performance Optimization Architecture Deep Dive)

CJMP Engine 实现了多层次的性能优化架构，包括渲染上下文优化、智能指针内存管理、图层属性优化和批量绘制系统。

#### 1. 渲染上下文优化 (Render Context Optimization)

CJMP Engine 实现了多层次的渲染上下文缓存和优化机制，显著提升渲染性能：

**核心优化策略**：

```cpp
// 文件：foundation/graphic/graphic_2d/rosen/modules/2d_graphics/src/render_context/render_context.h
class RenderContext {
    // GPU上下文生命周期管理 - 避免重复创建开销
    std::shared_ptr<Drawing::GPUContext> gpuContext_;
    
    // 共享上下文机制 - 多线程环境下的上下文复用
    std::shared_ptr<Drawing::SharedContext> sharedContext_;
    
    // EGL表面管理和上下文切换优化
    std::unique_ptr<Drawing::EGLSurface> eglSurface_;
};

// 文件：foundation/graphic/graphic_2d/rosen/modules/2d_graphics/src/render_context/memory_handler.h
class MemoryHandler {
public:
    // 上下文配置优化 - 减少GPU内存分配
    static void ConfigureContext(Drawing::GPUContextOptions* context, const char* identity, 
                                const size_t size, const std::string& cacheFilePath);
    
    // 冗余资源清理 - 及时释放未使用资源
    static void ClearRedundantResources(Drawing::GPUContext* gpuContext);
};

// 文件：foundation/graphic/graphic_2d/rosen/modules/2d_graphics/src/render_context/shader_cache.h
class ShaderCache : public Drawing::GPUContextOptions::PersistentCache {
private:
    size_t bufferSize_ = 16 * 1024;  // 16KB着色器缓存
    bool cacheDirty_ = false;
    
    // 持久化着色器缓存 - 避免重复编译开销
    static constexpr size_t MAX_TOTAL_SIZE = MAX_VALUE_SIZE * 4;
    static constexpr size_t MAX_UNIRENDER_SIZE = MAX_VALUE_SIZE * 10;
};
`````

**脏区域跟踪优化**：

```cpp
// 文件：foundation/graphic/graphic_2d/rosen/modules/render_service_base/include/pipeline/rs_dirty_region_manager.h
class RSDirtyRegionManager {
    // 多类型脏区域分类跟踪 - 精确到组件级别的更新检测
    enum DirtyRegionType {
        UPDATE_DIRTY_REGION = 0,      // UI更新脏区域
        OVERLAY_RECT,                 // 覆盖层脏区域
        FILTER_RECT,                  // 滤镜效果脏区域
        SHADOW_RECT,                  // 阴影脏区域
        CANVAS_NODE_SKIP_RECT,        // 画布节点跳过区域
        // ... 共10种类型
    };
    
    // 历史脏区域合并算法 - 减少重绘区域
    RectI MergeHistory(unsigned int age, RectI rect) const;
    
    // 像素对齐优化 - 提高GPU渲染效率
    static RectI GetPixelAlignedRect(const RectI& rect, int32_t alignedBits = ALIGNED_BITS);
};
```

**过滤器缓存管理**：

```cpp
// 文件：foundation/graphic/graphic_2d/rosen/modules/render_service_base/include/property/rs_filter_cache_manager.h
class RSFilterCacheManager {
    // 基于哈希值的缓存有效性验证
    void UpdateCacheStateWithFilterHash(const std::shared_ptr<RSFilter>& filter);
    
    // 脏区域与缓存区域交集检测 - 避免不必要的缓存更新
    bool UpdateCacheStateWithDirtyRegion(const RSDirtyRegionManager& dirtyManager);
    
    // 多类型缓存支持（快照+过滤快照）
    enum CacheType : uint8_t {
        CACHE_TYPE_SNAPSHOT = 1,              // 普通快照缓存
        CACHE_TYPE_FILTERED_SNAPSHOT = 2,     // 过滤快照缓存
        CACHE_TYPE_BOTH = 3,                  // 双重缓存
    };
};
```

**性能优化原理**：
- **上下文复用**：通过GPU上下文生命周期管理和共享机制，避免重复的上下文创建和销毁开销
- **脏区域跟踪**：实现多类型脏区域分类跟踪，精确检测需要重绘的区域，避免不必要的全屏绘制
- **缓存机制**：着色器和过滤器结果缓存，避免重复编译和计算，提升渲染管线效率
- **内存优化**：智能缓存管理和资源清理策略，优化GPU内存使用模式

#### 2. 智能指针内存管理

基于 AceType 引用计数系统：

```cpp
// 继承 TypeInfoBase 和 Referenced 来支持 DynamicCast 和引用计数管理
class AceType : public virtual TypeInfoBase, public virtual Referenced {
    DECLARE_ACE_TYPE(AceType, TypeInfoBase);

public:
    ~AceType() override = default;

};

class Referenced {
public:
    // 引用计数管理
    void IncRefCount();
    
    void DecRefCount();
    
    int32_t RefCount() const;

protected:
    explicit Referenced(bool threadSafe = true)
        : refCounter_(threadSafe ? ThreadSafeRef::Create() : ThreadUnsafeRef::Create())
    {
    }

private:
    RefCounter* refCounter_ { nullptr };
};
```

#### 2.1 非原子计数器性能优势

CJMP Engine 的引用计数系统通过 `ThreadUnsafeCounter` 实现了显著的性能优化：

```cpp
// 文件：foundation/arkui/ace_engine/frameworks/base/memory/ref_counter.h
class ThreadUnsafeCounter final {
public:
    void Increase();
    
    int32_t Decrease();
    
private:
    int32_t count_ { 0 };  // 普通int，非原子类型
};
```

**性能对比分析**：
- **std::shared_ptr**: 默认使用原子操作，即使单线程也有内存屏障开销
- **CJMP RefCounter**: 运行时选择线程安全模式，单线程环境避免原子操作开销
- **内存布局**: 避免shared_ptr的控制块分配，引用计数直接嵌入对象中
- **缓存友好**: 引用计数与对象数据保持更好的局部性，减少缓存未命中

#### 3. 图层属性优化 (Layer Property Optimization)

通过智能检测属性状态变化，避免不必要的 Canvas 保存/恢复操作，减少绘制开销：

基于 RSPropertyDrawable 优化系统：

```cpp
// 文件：foundation/graphic/graphic_2d/rosen/modules/render_service_base/src/property/rs_property_drawable.cpp
void OptimizeBoundsSaveRestore(RSRenderContent& content, RSPropertyDrawable::DrawableVec& drawableVec, uint8_t flags)
{
    // 智能检测需要保存/恢复的属性状态
    if (flags & DrawableVecStatus::CLIP_TO_BOUNDS) {
        drawableVec[static_cast<size_t>(RSPropertyDrawableSlot::CLIP_TO_BOUNDS)] =
            RSClipBoundsDrawable::Generate(content);
        return;
    }
    
    // 背景和前景都有边界属性，使用双重保存/恢复优化
    if ((flags & DrawableVecStatus::BG_BOUNDS_PROPERTY) && 
        (flags & DrawableVecStatus::FG_BOUNDS_PROPERTY)) {
        SaveRestoreHelper(drawableVec, RSPropertyDrawableSlot::BG_SAVE_BOUNDS,
            RSPropertyDrawableSlot::BG_RESTORE_BOUNDS, RSPaintFilterCanvas::kCanvas);
        drawableVec[static_cast<size_t>(RSPropertyDrawableSlot::CLIP_TO_BOUNDS)] =
            RSClipBoundsDrawable::Generate(content);
    }
}
```

#### 4. 批量绘制系统 (Batch Drawing System)

通过合并相邻绘制操作和优化绘制区域，减少 GPU 调用次数，提升渲染效率：

基于 DrawCmdList 和 DrawOpItem 架构：

```cpp
// 文件：foundation/graphic/graphic_2d/rosen/modules/2d_graphics/src/drawing/recording/draw_cmd_list.cpp
class DrawCmdList {
    // 支持立即和延迟两种批量模式
    enum enum UnmarshalMode { IMMEDIATE, DEFERRED };
    
    // 批量操作替换机制，优化内存布局
    std::vector<std::pair<uint32_t, uint32_t>> replacedOpListForBuffer_;
    std::vector<std::pair<int, std::shared_ptr<DrawOpItem>>> replacedOpListForVector_;
    
public:
    void MarshallingDrawOps();  // 序列化绘制操作
    void UnmarshallingDrawOps(); // 反序列化并执行批量操作
};

// 文件：foundation/graphic/graphic_2d/rosen/modules/2d_graphics/src/drawing/engine_adapter/skia_adapter/skia_canvas_autocache.cpp
void MergeDrawAreaRects()
{
    // 相交区域合并为单个矩形，不相交区域保持独立
    for (uint32_t i = 0; i < drawAreaRects.size(); i++) {
        for (uint32_t j = 0; j < drawAreaRects.size(); j++) {
            if (i != j && drawAreaRects[i].intersects(drawAreaRects[j])) {
                drawAreaRects[i].join(drawAreaRects[j]);  // 合并相交区域
                drawAreaRects[j] = drawAreaRects[i];
            }
        }
    }
    // 去重和排序优化，减少重绘区域
    std::sort(drawAreaRects.begin(), drawAreaRects.end(), CmpSkRectLTRB);
    drawAreaRects.erase(std::unique(drawAreaRects.begin(), drawAreaRects.end()), 
                       drawAreaRects.end());
}
```

### 11. 排版引擎深度实现 (Typography Engine Deep Dive)

CJMP 引擎的排版引擎基于 Texgine 和 Skia 双引擎架构，提供高质量的文本布局、字体管理和渲染功能。

#### 核心排版系统

```cpp
// 文件：foundation/graphic/graphic_2d/rosen/modules/texgine/export/texgine/typography.h
class Typography {
public:
    // 文本布局核心接口
    void Layout(double width);  // 执行文本布局计算
    double GetMaxWidth();      // 获取最大布局宽度
    double GetHeight();        // 获取布局高度
    double GetLongestLine();   // 获取最长行宽度
    size_t GetLineCount();     // 获取行数
    
    // 文本定位和选择
    bool GetGlyphPositionAtCoordinate(double x, double y, size_t* position);
    bool GetGlyphPositionAtCoordinateRelative(double x, double y, size_t* position);
    bool GetRectForRange(size_t start, size_t end, Rect& rect);
    
    // 多引擎支持
    void SetTextEngine(TextEngine engine);  // 选择文本引擎（Texgine/Skia/Txt）
    TextEngine GetTextEngine() const;
};

// 排版构建器
class TypographyCreate {
public:
    void SetText(const std::u16string& text);                    // 设置文本内容
    void SetTypographyStyle(const TypographyStyle& style);      // 设置排版样式
    void SetFontProviders(const std::shared_ptr<FontProviders>& providers);  // 设置字体提供器
    void SetFontManager(const std::shared_ptr<FontManager>& fontManager);   // 设置字体管理器
    void SetParagraphStyle(const ParagraphStyle& style);        // 设置段落样式
    
    std::unique_ptr<Typography> CreateTypography();  // 创建排版对象
};
```

#### 字体管理系统

```cpp
// 文件：foundation/graphic/graphic_2d/rosen/modules/texgine/export/texgine/font_manager.h
class FontManager {
public:
    static FontManager& GetInstance();  // 单例模式
    
    // 字体注册和查询
    void RegisterFont(const std::string& familyName, const std::string& filePath);
    void RegisterFontFromAsset(const std::string& familyName, const std::string& assetPath);
    bool GetFontPath(const std::string& familyName, std::string& fontPath);
    
    // 字体匹配和回退
    std::shared_ptr<Typeface> MatchFont(const FontDescription& description);
    std::shared_ptr<Typeface> MatchFallbackFont(const std::string& familyName, 
                                                 const std::vector<std::string>& fallbackList);
    
    // 系统字体管理
    void LoadSystemFonts();
    std::vector<std::string> GetSystemFontFamilies();
    
private:
    std::mutex fontMutex_;  // 线程安全的字体管理
    std::unordered_map<std::string, std::string> fontRegistry_;  // 字体注册表
    std::vector<std::shared_ptr<SystemFontProvider>> systemProviders_;  // 系统字体提供器
};
```

#### 系统字体提供器

```cpp
// 文件：foundation/graphic/graphic_2d/rosen/modules/texgine/export/texgine/system_font_provider.h
class SystemFontProvider {
public:
    virtual ~SystemFontProvider() = default;
    
    // 平台相关字体枚举
    virtual std::vector<std::string> GetFontFamilies() = 0;
    virtual bool GetFontDescriptor(const std::string& familyName, FontDescriptor& descriptor) = 0;
    virtual std::shared_ptr<Typeface> GetTypeface(const std::string& familyName) = 0;
    
    // 字体匹配优先级
    virtual int32_t GetPriority() const { { return 0; }
};

// 平台特定实现
#ifdef __ANDROID__
class AndroidFontProvider : public SystemFontProvider {
public:
    std::vector<std::string> GetFontFamilies() override;
    bool GetFontDescriptor(const std::string& familyName, FontDescriptor& descriptor) override;
    
private:
    void ScanSystemFonts();  // 扫描/system/fonts目录
    std::map<std::string, std::string> systemFontMap_;  // 系统字体映射
};
#endif
```

### 12. 特效模块深度实现 (Effect Module Deep Dive)

CJMP 引擎的特效模块提供丰富的视觉特效支持，包括着色器特效、滤镜系统和高级图像处理算法。

#### 着色器特效系统

```cpp
// 文件：foundation/graphic/graphic_2d/rosen/modules/graphics_effect/runtime_effect.h
class RuntimeEffect : public virtual AceType {
public:
    // 运行时着色器编译
    static RefPtr<RuntimeEffect> CreateForShader(const std::string& sksl);
    static RefPtr<RuntimeEffect> CreateForColorFilter(const std::string& sksl);
    static RefPtr<RuntimeEffect> CreateForBlender(const std::string& sksl);
    
    // 着色器参数管理
    struct Uniform {
        std::string name;
        UniformType type;
        size_t offset;
        size_t size;
    };
    
    const std::vector<Uniform>& GetUniforms() const { { return uniforms_; } }
    const std::vector<std::string>& GetChildren() const { { return children_; } }
    
    // 创建着色器特效
    RefPtr<ShaderEffect> MakeShader(const std::vector<float>& uniforms,
                                    const std::vector<RefPtr<ShaderEffect>>& children);
    
private:
    std::vector<Uniform> uniforms_;      // uniform变量定义
    std::vector<std::string> children_;  // 子着色器引用
    std::string skslCode_;               // Skia着色器语言代码
};
```

#### 滤镜系统

```cpp
// 文件：foundation/graphic/graphic_2d/rosen/modules/graphics_effect/filter.h
class Filter : public virtual AceType {
public:
    // 颜色滤镜
    static RefPtr<ColorFilter> CreateColorMatrixFilter(const float matrix[20]);
    static RefPtr<ColorFilter> CreateBlendModeFilter(const Color& color, BlendMode mode);
    static RefPtr<ColorFilter> CreateLightingFilter(const Color& mul, const Color& add);
    
    // 图像滤镜
    static RefPtr<ImageFilter> CreateBlurFilter(float sigmaX, float sigmaY);
    static RefPtr<ImageFilter> CreateDilateFilter(float radiusX, float radiusY);
    static RefPtr<ImageFilter> CreateErodeFilter(float radiusX, float radiusY);
    static RefPtr<ImageFilter> CreateDropShadowFilter(float dx, float dy, float sigma, const Color& color);
    
    // 遮罩滤镜
    static RefPtr<MaskFilter> CreateBlurMaskFilter(BlurStyle style, float sigma);
    static RefPtr<MaskFilter> CreateTableMaskFilter(const uint8_t table[256]);
};

// 高级 Kawase 模糊算法
class GEKawaseBlurShaderFilter : public Drawing::GEShaderFilter {
public:
    GEKawaseBlurShaderFilter(float radius, float sigma);
    
    // Kawase 模糊核心算法 - 双线性采样优化
    void ApplyKawaseBlur(Drawing::Canvas* canvas, const Drawing::Rect& rect) override {
        const int iterations = CalculateIterations(radius_);  // 根据半径计算迭代次数
        const float offset = CalculateOffset(sigma_);       // 计算采样偏移
        
        // 多通道降采样和上采样
        for (int i = 0; i < iterations; i++) {
            // 降采样 pass - 减少分辨率但保持质量
            DownsamplePass(canvas, rect, offset * (i + 1));
            // 上采样 pass - 恢复分辨率并应用模糊
            UpsamplePass(canvas, rect, offset * (iterations - i));
        }
    }
    
private:
    float radius_;
    float sigma_;
    
    int CalculateIterations(float radius) { { return static_cast<int>(radius * 0.3f + 1); } }
    float CalculateOffset(float sigma) { { return sigma * 0.5f; } }
};
```

#### 运行时特效编译

```cpp
// 文件：foundation/graphic/graphic_2d/rosen/modules/graphics_effect/runtime_effect.cpp
RefPtr<RuntimeEffect> RuntimeEffect::CreateForShader(const std::string& sksl) {
    // Skia着色器语言编译
    auto effect = SkRuntimeEffect::MakeForShader(SkString(sksl));
    if (!effect.effect) {
        LOGE("RuntimeEffect: Failed to compile shader: %s", effect.error.c_str());
        return nullptr;
    }
    
    // 解析 uniform 变量和子着色器
    auto runtimeEffect = MakeRefPtr<RuntimeEffect>();
    runtimeEffect->skslCode_ = sksl;
    
    // 提取 uniform 变量定义
    for (const auto& uniform : effect.effect->uniforms()) {
        Uniform u;
        u.name = uniform.name;
        u.type = ConvertSkType(uniform.type);
        u.offset = uniform.offset;
        u.size = uniform.sizeInBytes();
        runtimeEffect->uniforms_.push_back(u);
    }
    
    // 提取子着色器引用
    for (const auto& child : effect.effect->children()) {
        runtimeEffect->children_.push_back(child.name);
    }
    
    return runtimeEffect;
}
```

### 13. 内存优化深度实现 (Memory Optimization Deep Dive)

#### 1. 纹理压缩 (Texture Compression)

基于 ASTC 纹理压缩实现：

```cpp
// 文件：foundation/multimedia/image_framework/plugins/common/libs/image/libextplugin/src/texture_encode/astc_codec.h
class AstcCodec {
public:
    uint32_t ASTCEncode();
    uint32_t AstcSoftwareEncode(TextureEncodeOptions& param, bool enableQualityCheck, 
                                int32_t blocksNum, uint8_t* outBuffer, int32_t outSize);
};
```

**ASTC 实现特性**：
- **软件编码为主**: 主要使用 CPU 进行 ASTC 压缩，确保跨平台兼容性
- **自适应块大小**: 支持 4x4 到 12x12 多种块大小，平衡质量与压缩率
- **质量检查**: 可选的压缩质量验证机制，确保编码准确性
- **平台限制**: 在 iOS、Android 和 Keels 平台上 ASTC 编码被禁用，主要用于桌面平台

### 14. 设计模式深度实现 (Design Patterns Deep Dive)

CJMP Engine 使用多种设计模式来构建可维护、可扩展的架构。

#### 1. 单例容器模式 (Singleton Container Pattern)

```cpp
// foundation/appframework/window_manager/utils/include/singleton_container.h
class SingletonContainer {
    WM_DECLARE_SINGLE_INSTANCE_BASE(SingletonContainer);

public:
    template<class T>
    static T& Get() {
        std::string nameT = __PRETTY_FUNCTION__;
        nameT = nameT.substr(nameT.find("T = "));
        nameT = nameT.substr(sizeof("T ="), nameT.length() - sizeof("T = "));
        if (SingletonContainer::GetInstance().GetSingleton(nameT) == nullptr) {
            return T::GetInstance();
        }
        return *(reinterpret_cast<T*>(SingletonContainer::GetInstance().GetSingleton(nameT)));
    }

    template<class T>
    static void Set(T& instance) {
        std::string nameT = __PRETTY_FUNCTION__;
        nameT = nameT.substr(nameT.find("T = "));
        nameT = nameT.substr(sizeof("T ="), nameT.length() - sizeof("T = "));
        SingletonContainer::GetInstance().SetSingleton(nameT, &instance);
    }
};
```

#### 2. 插件服务器模式 (Plugin Server Pattern)

```cpp
// foundation/multimedia/image_framework/plugins/manager/include/plugin_server.h
class PluginServer final : public NoCopyable {
public:
    template<typename T>
    inline T* CreateObject(const std::string& className, uint32_t& errorCode) {
        uint16_t interfaceID = GetInterfaceId<T>();
        return ConvertToServiceInterface<T>(CreateObject(interfaceID, className, errorCode));
    }

    template<typename T>
    inline T* CreateObject(uint16_t serviceType, uint32_t& errorCode) {
        uint16_t interfaceID = GetInterfaceId<T>();
        std::map<std::string, AttrData> emptyCapabilities;
        PriorityScheme emptyPriScheme;
        return ConvertToServiceInterface<T>(
            CreateObject(interfaceID, serviceType, emptyCapabilities, emptyPriScheme, errorCode));
    }

    DECLARE_DELAYED_REF_SINGLETON(PluginServer);
};
```

#### 3. 组件模式工厂 (Component Pattern Factory)

```cpp
// foundation/arkui/ace_engine/frameworks/core/components_ng/pattern/pattern.h
class Pattern : public virtual AceType {
public:
    virtual RefPtr<AccessibilityProperty> CreateAccessibilityProperty() {
        return MakeRefPtr<AccessibilityProperty>();
    }

    virtual RefPtr<PaintProperty> CreatePaintProperty() {
        return MakeRefPtr<PaintProperty>();
    }

    virtual RefPtr<LayoutProperty> CreateLayoutProperty() {
        return MakeRefPtr<LayoutProperty>();
    }

    virtual RefPtr<LayoutAlgorithm> CreateLayoutAlgorithm() {
        return MakeRefPtr<BoxLayoutAlgorithm>();
    }

    virtual RefPtr<NodePaintMethod> CreateNodePaintMethod() {
        return nullptr;
    }

    virtual RefPtr<EventHub> CreateEventHub() {
        return MakeRefPtr<EventHub>();
    }
};
```
```