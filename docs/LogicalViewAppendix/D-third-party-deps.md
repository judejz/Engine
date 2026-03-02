# 附录 D：第三方依赖详细目录 (Third-Party Library Detail)

> 本文件从 [LogicalViewAppendix.md](../LogicalViewAppendix.md) 拆分而来。

仓库 `third_party/` 下包含 31 个第三方库。[L0 文档](../LogicalView0.md) 中仅列出分类汇总；以下为每个库的路径、功能及消费方详表。

## D.1 图形与渲染 (Graphics & Rendering)

| 库名 | 路径 | 功能 | 消费方 |
|------|------|------|--------|
| **skia** | `third_party/skia/` | Google 2D 图形渲染引擎 | `graphic::graphic_2d::2d_graphics`, `render_service_base`, `texgine`, `graphics_effect`, `multimedia::image_framework` |
| **flutter** | `third_party/flutter/` | Flutter 引擎 (渲染/txt 文本引擎/Skia 集成/GLFW) | `graphic::graphic_2d`, `multimedia::image_framework` |

## D.2 文本与国际化 (Text & i18n)

| 库名 | 路径 | 功能 | 消费方 |
|------|------|------|--------|
| **icu** | `third_party/icu/` | Unicode 国际化组件 | `graphic::graphic_2d::texgine`, `utils::resource_management`, `appframework::icu_data`, `arkui::ace_engine` |
| **libphonenumber** | `third_party/libphonenumber/` | 电话号码解析/格式化 | `arkui::ace_engine` |

## D.3 网络与安全 (Network & Security)

| 库名 | 路径 | 功能 | 消费方 |
|------|------|------|--------|
| **curl** | `third_party/curl/` | HTTP 客户端库 | `arkui::ace_engine` |
| **openssl** | `third_party/openssl/` | TLS/SSL 密码学 | `arkui::ace_engine`, `graphic::graphic_2d` |
| **nghttp2** | `third_party/nghttp2/` | HTTP/2 C 库 | `arkui::ace_engine` |
| **libwebsockets** | `third_party/libwebsockets/` | WebSocket 协议库 | `arkui::ace_engine` |

## D.4 图像编解码 (Image Codecs)

| 库名 | 路径 | 功能 | 消费方 |
|------|------|------|--------|
| **libpng** | `third_party/libpng/` | PNG 编解码 | `graphic::graphic_2d`, `multimedia::image_framework` |
| **ffmpeg** | `third_party/ffmpeg/` | 音视频编解码框架 | `multimedia::image_framework` |
| **giflib** | `third_party/giflib/` | GIF 编解码 | `multimedia::image_framework` |
| **libexif** | `third_party/libexif/` | EXIF 元数据解析 | `multimedia::image_framework` |

## D.5 数据格式 (Data Formats)

| 库名 | 路径 | 功能 | 消费方 |
|------|------|------|--------|
| **cJSON** | `third_party/cJSON/` | 轻量 C JSON 解析器 | `arkui::ace_engine`, `distributeddatamgr::udmf`, `graphic::graphic_2d::texgine`, `utils::resource_management` |
| **json** | `third_party/json/` | nlohmann JSON for Modern C++ | `multimedia::image_framework` |
| **jsoncpp** | `third_party/jsoncpp/` | JSON C++ 库 | `graphic::graphic_2d::render_frame_trace`, `graphic::graphic_2d::texgine` |
| **libxml2** | `third_party/libxml2/` | XML 解析器 | `arkui::ace_engine`, `graphic::graphic_2d` |
| **protobuf** | `third_party/protobuf/` | Google Protocol Buffers | 通用序列化 |
| **sqlite** | `third_party/sqlite/` | 嵌入式 SQL 数据库 | 数据持久化 |

## D.6 运行时与脚本 (Runtime & Scripting)

| 库名 | 路径 | 功能 | 消费方 |
|------|------|------|--------|
| **node** | `third_party/node/` | Node.js 运行时 | `arkui::ace_engine::bridge::declarative`, `utils::hilog` |
| **typescript** | `third_party/typescript/` | TypeScript 编译器 | 前端工具链 |
| **jsframework** | `third_party/jsframework/` | JavaScript UI 框架 | `arkui::ace_engine::bridge::declarative` |
| **libuv** | `third_party/libuv/` | 异步 I/O 库 (事件循环) | `arkui::ace_engine`, `graphic::graphic_2d::platform` |
| **parse5** | `third_party/parse5/` | HTML 解析器 | `arkui::ace_engine` |
| **weex-loader** | `third_party/weex-loader/` | Weex 模块加载器 | `arkui::ace_engine` |

## D.7 压缩与安全 (Compression & Safety)

| 库名 | 路径 | 功能 | 消费方 |
|------|------|------|--------|
| **zlib** | `third_party/zlib/` | 通用压缩库 | `arkui::ace_engine`, `multimedia::image_framework`, `utils::hilog`, `appframework::resource_management_adapter` |
| **bounds_checking_function** | `third_party/bounds_checking_function/` | 安全 C 库函数 (缓冲区溢出保护) | 几乎所有模块 |

## D.8 其他 (Others)

| 库名 | 路径 | 功能 | 消费方 |
|------|------|------|--------|
| **googletest** | `third_party/googletest/` | Google Test / Mock 框架 | `utils::c_utils`, 所有单元测试 |
| **qrcodegen** | `third_party/qrcodegen/` | QR 码生成器 | `arkui::ace_engine` (qrcode 组件) |
| **abseil-cpp** | `third_party/abseil-cpp/` | Google C++ 公共库 | 通用基础 |
| **jinja2** | `third_party/jinja2/` | Python 模板引擎 (代码生成) | 构建系统 |
| **markupsafe** | `third_party/markupsafe/` | Python 安全字符串标记 (jinja2 依赖) | 构建系统 |

---

*返回 [附录索引](README.md)*
