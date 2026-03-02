# 附录 C：NG 组件模式完整清单 (Component NG Pattern Inventory)

> 本文件从 [LogicalViewAppendix.md](../LogicalViewAppendix.md) 拆分而来。

`arkui::ace_engine::core::components_ng::pattern/` 包含所有 NG 组件实现，按功能分类如下：

## C.1 容器组件 (Container)

| Pattern | 功能 |
|---------|------|
| `flex` | Flex 弹性布局容器 |
| `stack` | 堆叠布局容器 |
| `grid` | 网格布局容器 |
| `grid_row` / `grid_col` | 栅格行/列 |
| `grid_container` | 栅格容器 |
| `list` | 列表容器 (含 lazy loading) |
| `waterflow` | 瀑布流容器 |
| `scroll` | 滚动视图 |
| `scroll_bar` | 滚动条 |
| `scrollable` | 可滚动基础类 |
| `swiper` | 轮播/翻页容器 |
| `tabs` | 标签页容器 |
| `relative_container` | 相对布局容器 |
| `linear_layout` | 线性布局 |
| `linear_split` | 线性分割 |
| `folder_stack` | 折叠设备堆叠 |
| `side_bar` | 侧边栏容器 |
| `container_modal` | 容器模态 |
| `root` | 根节点 |

## C.2 显示组件 (Display)

| Pattern | 功能 |
|---------|------|
| `text` | 文本显示 |
| `image` | 图片显示 |
| `image_animator` | 帧动画 |
| `marquee` | 跑马灯 |
| `loading_progress` | 加载进度 |
| `progress` | 进度条 |
| `gauge` | 仪表盘 |
| `data_panel` | 数据面板 |
| `badge` | 标记/角标 |
| `blank` | 空白占位 |
| `divider` | 分割线 |
| `qrcode` | 二维码 |
| `shape` | 矢量图形 |
| `symbol` | 符号图标 |
| `text_clock` | 文本时钟 |
| `texttimer` | 文本计时器 |
| `rich_editor` | 富文本编辑器 |
| `effect_component` | 特效组件 |
| `particle` | 粒子效果 |

## C.3 输入组件 (Input)

| Pattern | 功能 |
|---------|------|
| `button` | 按钮 |
| `text_field` | 文本输入框 |
| `text_input` | 文本输入 |
| `text_area` | 多行文本输入 |
| `search` | 搜索框 |
| `checkbox` / `checkboxgroup` | 复选框/复选组 |
| `radio` | 单选按钮 |
| `toggle` | 切换开关 |
| `slider` | 滑动条 |
| `rating` | 评分 |
| `counter` | 计数器 |
| `stepper` | 步进器 |
| `patternlock` | 图案锁 |
| `select` | 下拉选择 |
| `picker` | 选择器 |
| `text_picker` | 文本选择器 |
| `time_picker` | 时间选择器 |
| `calendar_picker` | 日历选择器 |

## C.4 导航组件 (Navigation)

| Pattern | 功能 |
|---------|------|
| `navigation` | 导航容器 |
| `navigator` | 导航器 |
| `navrouter` | 导航路由 |
| `indexer` | 字母索引条 |
| `app_bar` | 应用栏 |
| `menu` | 菜单 |
| `option` | 菜单选项 |

## C.5 媒体与 Web 组件 (Media & Web)

| Pattern | 功能 |
|---------|------|
| `video` | 视频播放 |
| `web` | Web 视图 |
| `xcomponent` | 外部组件 (NDK Surface) |
| `canvas` | 画布 |
| `platformview` | 平台原生视图嵌入 |
| `model` | 3D 模型 |

## C.6 弹层与覆盖组件 (Overlay)

| Pattern | 功能 |
|---------|------|
| `dialog` | 对话框 |
| `action_sheet` | 操作面板 |
| `bubble` | 气泡提示 |
| `toast` | 轻提示 |
| `panel` | 面板 |
| `overlay` | 覆盖层 |
| `select_overlay` / `select_content_overlay` | 选择覆盖层 |
| `refresh` | 下拉刷新 |
| `remote_window` | 远程窗口 |
| `window_scene` | 窗口场景 |

## C.7 功能组件 (Utility)

| Pattern | 功能 |
|---------|------|
| `animator` | 动画控制器 |
| `gesture` | 手势组件 |
| `custom` | 自定义组件 |
| `custom_frame_node` | 自定义帧节点 |
| `common_view` | 通用视图 |
| `node_container` | 节点容器 |
| `render_node` | 渲染节点 |
| `recycle_view` | 回收视图 |
| `stage` | Stage 容器 |
| `form` / `form_link` | 卡片/卡片链接 |
| `hyperlink` | 超链接 |
| `security_component` | 安全组件 |
| `ui_extension` | UI 扩展 |
| `plugin` | 插件 |
| `calendar` | 日历 |
| `preview_mock` | 预览模拟 |
| `view_context` | 视图上下文 |
| `text_drag` / `rich_editor_drag` | 文本/富文本拖拽 |

## C.8 NG 组件框架内部子系统 (Components NG Internals)

除 `pattern/` 外，`components_ng/` 还包含以下核心子系统：

| 子模块 | 路径 | 功能 |
|--------|------|------|
| **base** | `components_ng/base/` | 核心节点树 — `UINode`, `FrameNode`, `GeometryNode`, `Modifier`, `Inspector`, `ViewAbstract`, `ViewStack`, `DistributedUI`, `ExtensionHandler`, `ObserverHandler` |
| **event** | `components_ng/event/` | NG 事件系统 — ClickEvent, DragEvent, FocusHub, GestureEventHub, InputEventHub, LongPressEvent, PanEvent, ScrollableEvent, TouchEvent, StateStyle, ResponseControl |
| **gestures** | `components_ng/gestures/` | NG 手势识别器 — Tap, Pan, Pinch, Rotation, Swipe, LongPress, GestureGroup, GestureReferee |
| **layout** | `components_ng/layout/` | NG 布局系统 — `LayoutAlgorithm`, `LayoutProperty`, `LayoutWrapper`, `LayoutWrapperBuilder`, `BoxLayoutAlgorithm` |
| **render** | `components_ng/render/` | NG 渲染 — Painters (border_image, circle, divider, ellipse, image, line, polygon, rect, shape), `RenderContext`, `PaintWrapper`, `PaintProperty` |
| **property** | `components_ng/property/` | NG 属性系统 — accessibility, border, calc_length, constraint, flex, geometry, gradient, grid, layout_constraint, measure, overlay, position, safe_area, transition |
| **image_provider** | `components_ng/image_provider/` | NG 图片加载 — ImageObject (animated/SVG/pixelmap/static), LoadingContext, StateMachine |
| **svg** | `components_ng/svg/` | SVG DOM 解析与渲染 |
| **syntax** | `components_ng/syntax/` | 构建语法节点 — `ForEach`, `LazyForEach`, `IfElse`, `Repeat`, `RepeatVirtualScroll`, `ContentSlot`, `ShallowBuilder` |
| **animation** | `components_ng/animation/` | NG 动画 — 几何过渡, 可动画算术, 渐变算术 |
| **manager** | `components_ng/manager/` | NG 管理器 — display_sync, drag_drop, focus, frame_rate, full_screen, navigation, post_event, privacy_sensitive, safe_area, select_overlay, shared_overlay |

---

*返回 [附录索引](README.md)*
