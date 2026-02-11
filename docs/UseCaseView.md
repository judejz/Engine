# 用例视图 (Use Case View)

## 概述

CJMP Engine 是一个基于 ArkUI-X 优化拓展的跨平台 UI 渲染引擎，支持在鸿蒙（OpenHarmony）、Android 和 iOS 设备上运行，并提供对仓颉 UI 前端和京东 Taro Native 框架的支持。本视图描述了该引擎的核心使用场景和业务价值。

## 核心使用场景

### 1. 京东 Taro Native 框架

#### 场景描述
为京东 Taro Native 框架提供高性能渲染能力
Taro Native 是一种模版框架，用户通过定义tml文件来描述UI界面，通过工具转换成JSON文件（包含了UI和逻辑），运行时将JSON描述转换成CJMP engine支持的组件，再走渲染流程，呈现UI。
支持动态更新UI，当数据源发生变化时，能够自动触发UI刷新。

### 2. 仓颉跨平台 UI 框架

#### 场景描述
通过仓颉 DSL 运行时构造、组合 CJMP engine 支持的组件，再走渲染流程，呈现UI。
仓颉 DSL 是一种声明式UI描述语言，与遵循了鸿蒙ArkUI的范式，可以认为是一种仓颉版的ArkUI。
支持动态更新UI，当数据源发生变化时，能够自动触发UI刷新。

#### Cangjie DSL 示例
```cangjie
@Entry
@Component
class EntryView {
    @State
    var message: String = "Hello Cangjie"
    func build() {
        Row {
            Column {
                Button(message).onClick {
                    evt => AppLog.info("Hello Cangjie")
                }.fontSize(40).height(80)
            }.width(100.percent)
        }.height(100.percent)
    }
}
```

### 3. 实际应用场景案例

#### 3.1 电商应用
**场景**：京东 App 使用 Taro Native 搜索页，物流页