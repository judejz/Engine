# multimedia — 多媒体（图像编解码）

> 返回 [L1 索引](README.md) · 上级 [L0 总览](../LogicalView0.md)

---

## 1. 内部逻辑视图

```mermaid
graph TD
    IF["interfaces<br/>(image_native · pixelmap<br/>image_source · image_packer)"]
    FW["frameworks<br/>(ImageSource · ImagePacker<br/>PixelMap · ImageReceiver)"]
    PLG["plugins<br/>(JPEG · PNG · GIF · WebP<br/>HEIF · SVG · RAW · ASTC)"]

    IF --> FW
    PLG --> FW
```

---

## 2. 核心数据结构

### 2.1 图像处理核心三角

```mermaid
classDiagram
    class ImageSource {
        <<解码入口>>
        +CreateImageSource(pathName)$
        +CreateImageSource(fd)$
        +CreateImageSource(data, size)$
        +CreateImageSource(istream)$
        +CreateIncrementalImageSource()$
        +CreatePixelMap(opts) PixelMap
        +CreateIncrementalPixelMap() PixelMap
        +GetImageInfo() ImageInfo
        +GetSupportedFormats() vector
        +IsASTC() bool
    }

    class PixelMap {
        <<像素图抽象 · 可序列化>>
        +Create()$ PixelMap
        +GetWidth() +GetHeight()
        +GetPixelFormat() +GetAlphaType()
        +GetPixels() +GetRowBytes()
        +ReadPixels(buffer) +WritePixels(buffer)
        +Scale(x, y) +Crop(rect)
        +Rotate(degrees)
        +Flip(horizontal, vertical)
        +GetPixel32(x, y) uint32_t
        +Marshalling(parcel) bool
        +Unmarshalling(parcel) PixelMap$
    }

    class ImagePacker {
        <<编码输出>>
        +StartPacking(fd, opts)
        +StartPacking(buffer, opts)
        +AddImage(pixelMap)
        +AddImage(imageSource)
        +FinalizePacking()
    }

    ImageSource ..> PixelMap : 解码生成
    ImagePacker ..> PixelMap : 编码消费
    ImagePacker ..> ImageSource : 可直接编码
```

**各类型职责：**

| 类型 | 职责 | 设计要点 |
|------|------|----------|
| `ImageSource` | 图像解码入口，支持 4 种输入（路径/fd/内存/流）+ 增量解码 | 根据 magic bytes 自动选择解码插件；支持 ASTC 纹理格式 |
| `PixelMap` | 解码后的像素数据容器，可变换（缩放/裁剪/旋转/翻转） | 继承 `Parcelable`，可通过 IPC 传输；有唯一 ID 系统用于跨进程标识 |
| `ImagePacker` | 编码输出入口，支持 fd 或 buffer 两种目标 | 可从 PixelMap 或 ImageSource 编码，支持批量 AddImage |

### 2.2 图像流收发

| 类型 | 职责 |
|------|------|
| `ImageReceiver` | 接收图像流（关联 Surface），支持 `ReadNextImage()` / `ReadLatestImage()` + 缓冲区可用回调 |
| `ImageCreator` | 创建图像流（生产端） |
| `ImageReceiverManager` | 全局 ImageReceiver 注册与检索（按 keyId） |
| `PixelMapManager` | 全局 PixelMap 注册与检索（按 key） |

---

## 3. 关键工作流：编解码数据流

```mermaid
sequenceDiagram
    participant APP as 应用代码
    participant IS as ImageSource
    participant PLG as Plugin (JPEG/PNG/...)
    participant PM as PixelMap
    participant IP as ImagePacker
    participant OUT as 输出 (fd/buffer)

    APP->>IS: CreateImageSource(path/fd/buffer/istream)
    IS->>PLG: 根据 magic bytes 选择插件
    APP->>IS: CreatePixelMap(decodeOpts)
    IS->>PLG: Decode(input, opts)
    PLG-->>PM: 解码得到原始像素数据
    IS-->>APP: 返回 PixelMap

    Note over APP: 可选变换：Scale / Crop / Rotate / Flip

    APP->>IP: StartPacking(fd, packOpts)
    APP->>IP: AddImage(pixelMap)
    IP->>PLG: Encode(pixelMap, opts)
    PLG-->>OUT: 写入编码数据
    APP->>IP: FinalizePacking()
```

### 插件注册与调度

插件层按格式注册编解码能力，框架层通过文件头（magic bytes）自动匹配插件。支持的格式：

| 插件 | 解码 | 编码 |
|------|------|------|
| JPEG | ✓ | ✓ |
| PNG | ✓ | ✓ |
| GIF | ✓ | — |
| WebP | ✓ | ✓ |
| HEIF | ✓ | — |
| SVG | ✓ | — |
| RAW | ✓ | — |
| ASTC | ✓ | — |

---

## 4. 内部子模块关系

```mermaid
graph TD
    subgraph interfaces["interfaces"]
        NAPI_IMG["image_native (NAPI/CJ)"]
        NAPI_PM["pixelmap 接口"]
        NAPI_IS["image_source 接口"]
        NAPI_IP["image_packer 接口"]
    end

    subgraph frameworks["frameworks"]
        IS["ImageSource"]
        IP["ImagePacker"]
        PM["PixelMap"]
        IR["ImageReceiver"]
        IC["ImageCreator"]
    end

    subgraph plugins["plugins"]
        JPEG["JPEG"]
        PNG["PNG"]
        GIF["GIF"]
        WEBP["WebP"]
        HEIF["HEIF"]
        SVG["SVG"]
    end

    NAPI_IMG --> IS
    NAPI_PM --> PM
    NAPI_IS --> IS
    NAPI_IP --> IP

    IS --> JPEG
    IS --> PNG
    IS --> GIF
    IS --> WEBP
    IS --> HEIF
    IS --> SVG

    IP --> JPEG
    IP --> PNG
    IP --> WEBP

    IS -->|解码生成| PM
    IP -->|编码消费| PM
    IR -->|接收产出| PM
```

---

## 5. 外部接口

### 5.1 对外暴露的接口

| 接口类别 | 关键类型 | 头文件/目录位置 |
|----------|---------|---------------|
| 图像解码 | `ImageSource`, `DecodeOptions`, `SourceOptions` | `multimedia/image_framework/interfaces/innerkits/include/image_source.h` |
| 像素图 | `PixelMap`, `ImageInfo`, `PixelFormat`, `AlphaType` | `multimedia/image_framework/interfaces/innerkits/include/pixel_map.h` |
| 图像编码 | `ImagePacker`, `PackOption` | `multimedia/image_framework/interfaces/innerkits/include/image_packer.h` |
| 图像流 | `ImageReceiver`, `ImageCreator` | `multimedia/image_framework/interfaces/innerkits/include/` |
| Native API | `OH_ImageSource_*`, `OH_PixelMap_*`, `OH_ImagePacker_*` | `multimedia/image_framework/interfaces/kits/native/` |

### 5.2 主要外部依赖

| 外部模块 | 使用位置 |
|----------|---------|
| `graphic::graphic_2d` | 纹理上传 / Canvas 绘制 |
| `graphic::graphic_surface` | ImageReceiver 关联 Surface |
| `utils::c_utils` | `Parcelable`（PixelMap 序列化）, `RefBase` |
| `utils::hilog` | 日志 |
| Skia（三方） | GPU 纹理 |
| ffmpeg / libpng / libjpeg-turbo / libexif / zlib（三方） | 编解码实现 |

---

## 6. 命名空间

- `Keels::Media` — ImageSource / PixelMap / ImagePacker / ImageReceiver 全套
