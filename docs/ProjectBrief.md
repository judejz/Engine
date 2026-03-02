本项目是一个跨平台的UI渲染引擎，为了支持跨平台UI框架，目前主要是模版容器TaroNative和Cangjie UI框架，未来还希望支持类RN的UI框架，本渲染引擎基于 ArkUI-X 发展而来。
目前本项目支持自渲染，通过skia完成渲染。

2026 主要目标：
1. 轻量化，提高渲染效率，降低engine包体积，内存占用
2. 融合渲染，使用将 CJMP render tree 转换成原生的render tree来降低内存开销，提升渲染性能
3. 引擎成熟度能支撑商业应用推广，包括Cangjie UI DSL能力补全组件和UI能力，同时保障TN UI能力健全