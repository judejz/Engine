# distributeddatamgr — 分布式数据管理 (UDMF)

> 返回 [L1 索引](README.md) · 上级 [L0 总览](../LogicalView0.md)

---

## 1. 内部逻辑视图

```mermaid
graph TD
    IF["interfaces<br/>(udmf_client · utd_client · libudmf)"]
    FW["framework<br/>(数据模型 · 类型系统 · 传输逻辑)"]
    ADP["adapter<br/>(OHOS · Android · iOS 适配)"]

    IF --> FW
    ADP --> FW
```

---

## 2. 核心数据结构

### 2.1 UnifiedData 与 UnifiedRecord

`UnifiedData` 是跨端数据交换的顶层容器，内含一组 `UnifiedRecord`。每条记录有明确的 `UDType` 类型标识。

```mermaid
classDiagram
    class UnifiedData {
        <<数据容器>>
        +AddRecord(record)
        +AddRecords(records)
        +GetRecords() vector
        +GetRecordAt(index) UnifiedRecord
        +HasType(type) bool
        +GetUDTypes() vector
        +SetProperties(props)
        +GetProperties() UnifiedDataProperties
        +IsEmpty() bool
        +IsValid() bool
    }

    class UnifiedRecord {
        <<abstract · 记录基类>>
        #type : UDType
        +GetType() UDType
        +GetSize() int64_t
    }

    class Text {
        +GetDetails() map
    }

    class PlainText {
        +GetContent() string
        +GetAbstract() string
    }

    class HTML {
        +GetHtmlContent() string
        +GetPlainContent() string
    }

    class Link {
        +GetUrl() string
        +GetDescription() string
    }

    class Image {
        +GetUri() string
    }

    class SystemDefinedRecord {
        <<系统预定义记录>>
    }

    class ApplicationDefinedRecord {
        <<应用自定义记录>>
        +GetApplicationDefinedType() string
        +GetRawData() vector~uint8_t~
    }

    class UnifiedDataProperties {
        +GetShareOption() ShareOption
        +GetTimestamp() int64_t
        +GetTag() string
    }

    UnifiedData o-- UnifiedRecord : 包含 1..N 条记录
    UnifiedData *-- UnifiedDataProperties
    UnifiedRecord <|-- Text
    UnifiedRecord <|-- Image
    UnifiedRecord <|-- SystemDefinedRecord
    UnifiedRecord <|-- ApplicationDefinedRecord
    Text <|-- PlainText
    Text <|-- HTML
    Text <|-- Link
```

### 2.2 UDType 类型体系

`UDType` 统一表达跨端交换数据的类型，分为三层：

| 层级 | 类型 | 用途 |
|------|------|------|
| **基础文本** | `TEXT`, `PLAIN_TEXT`, `HTML`, `HYPERLINK` | 文本交换 |
| **媒体** | `IMAGE`, `VIDEO`, `AUDIO`, `FILE`, `FOLDER` | 媒体/文件交换 |
| **系统预定义** | `SYSTEM_DEFINED_RECORD`, `SYSTEM_DEFINED_FORM`, `SYSTEM_DEFINED_APP_ITEM` | 卡片/桌面项交换 |
| **应用自定义** | `APPLICATION_DEFINED_RECORD` | 应用间自定义数据 |

最大数据尺寸限制：`MAX_DATA_SIZE = 200 MB`。

---

## 3. 关键工作流：典型场景数据流

### 拖拽场景

```mermaid
sequenceDiagram
    participant SRC as 源组件 (ArkUI)
    participant DM as DragDropManager
    participant UD as UnifiedData
    participant TGT as 目标组件 (ArkUI)

    SRC->>UD: 构建 UnifiedData
    Note over UD: 添加 Image + PlainText 记录

    SRC->>DM: StartDrag(unifiedData)
    DM->>DM: 拖拽手势追踪
    DM->>TGT: OnDrop(unifiedData)
    TGT->>UD: GetRecords()
    TGT->>UD: HasType(IMAGE) → 提取图片
    TGT->>UD: HasType(PLAIN_TEXT) → 提取文本
```

### 剪贴板场景

```mermaid
sequenceDiagram
    participant APP as 应用代码
    participant CLI as UdmfClient
    participant STORE as UDMF 存储
    participant APP2 as 其他应用

    APP->>CLI: SetData(unifiedData, CLIPBOARD)
    CLI->>STORE: 序列化存储

    APP2->>CLI: GetData(CLIPBOARD)
    CLI->>STORE: 读取反序列化
    STORE-->>APP2: UnifiedData
    APP2->>APP2: 解析 UnifiedRecord
```

---

## 4. 内部子模块关系

```mermaid
graph TD
    subgraph interfaces["interfaces"]
        UCLI["udmf_client<br/>(UnifiedDataHelper)"]
        UTDC["utd_client<br/>(UTD 类型查询)"]
        LIB["libudmf<br/>(C API 导出)"]
    end

    subgraph framework["framework"]
        DM["UnifiedData / UnifiedRecord"]
        TS["UDType (类型系统)"]
        TRANS["传输 / 存储逻辑"]
        SER["序列化 / 反序列化"]
    end

    subgraph adapter["adapter"]
        OHOS_A["OHOS"]
        AND_A["Android"]
        IOS_A["iOS"]
    end

    UCLI --> DM
    UTDC --> TS
    LIB --> DM
    DM --> TS
    DM --> TRANS
    TRANS --> SER
    OHOS_A --> TRANS
    AND_A --> TRANS
    IOS_A --> TRANS
```

---

## 5. 外部接口

### 5.1 对外暴露的接口

| 接口类别 | 关键类型 | 头文件/目录位置 |
|----------|---------|---------------|
| 数据模型 | `UnifiedData`, `UnifiedRecord`, `UnifiedDataProperties` | `distributeddatamgr/udmf/interfaces/innerkits/data/` |
| 记录类型 | `PlainText`, `HTML`, `Link`, `Image`, `SystemDefinedRecord`, `ApplicationDefinedRecord` | 同上 |
| 类型系统 | `UDType`, `UTDClient` | `distributeddatamgr/udmf/interfaces/innerkits/common/` |
| 客户端 API | `UnifiedDataHelper`, `UdmfClient` | `distributeddatamgr/udmf/interfaces/innerkits/client/` |
| C API | `OH_UdmfData`, `OH_UdmfRecord` | `distributeddatamgr/udmf/interfaces/ndk/` |

### 5.2 主要外部依赖

| 外部模块 | 使用位置 |
|----------|---------|
| `multimedia::image_framework` | `PixelMap` 用于 Image 类型记录 |
| `utils::c_utils` | `Parcelable` 序列化, `RefBase` |
| `utils::hilog` | 日志 |
| cJSON（三方） | JSON 序列化 |

---

## 6. 命名空间

- `Keels::UDMF` — UnifiedData / UnifiedRecord / UDType 全套
