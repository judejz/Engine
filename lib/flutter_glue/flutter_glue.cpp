#include "flutter_glue.h"

#include <malloc.h>
#include <stdio.h>
#include <limits>
#include <list>
#include <optional>
#include <string>

#include <cangjie/include/Cangjie.h>

#define LOG_DOMAIN 0x03D00
#define LOG_TAG "flutter_glue"
#include <hilog/log.h>

// Initialize the node processors map
std::unordered_map<std::string, NodeProcessor> nodeProcessors = {
    {"root", processRootNode},     {"Text", processTextNode},       {"Column", processColumnNode},
    {"Row", processRowNode},       {"Image", processImageNode},     {"IfElse", processIfElseNode},
    {"Button", processButtonNode}, {"Divider", processDividerNode}, {"LazyForEach", processLazyForEachNode}};

DART_API void registerSetDepth(void (*callback)(int32_t depth))
{
    OH_LOG_INFO(LOG_APP, "registerSetDepth cpp");
    setDepth = callback;
}

DART_API void registerCreateText(void (*callback)(TextAttributes textAttributes))
{
    OH_LOG_INFO(LOG_APP, "registerCreateText cpp");
    createTextRec = callback;
}

DART_API void registerCreateDivider(void (*callback)(DividerAttributes dividerAttributes))
{
    OH_LOG_INFO(LOG_APP, "registerCreateText cpp");
    createDividerRec = callback;
}

DART_API void registerCreateColumn(void (*callback)(ColumnAttributes columnAttributes))
{
    OH_LOG_INFO(LOG_APP, "registerCreateColumn cpp");
    createColumnRec = callback;
}

DART_API void registerCreateRow(void (*callback)(RowAttributes rowAttributes))
{
    OH_LOG_INFO(LOG_APP, "registerCreateRow cpp");
    createRowRec = callback;
}

DART_API void registerCreateImage(void (*callback)(ImageAttributes imageAttributes))
{
    OH_LOG_INFO(LOG_APP, "registerCreateImage cpp");
    createImageRec = callback;
}

DART_API void registerCreateIfElse(void (*callback)(IfElseAttributes IfElseAttributes))
{
    OH_LOG_INFO(LOG_APP, "registerCreateIfElse cpp");
    createIfElseRec = callback;
}

DART_API void registerSetIfElseBranch(void (*callback)(int32_t nodeId, int32_t branch))
{
    OH_LOG_INFO(LOG_APP, "registerCreateIfElse cpp");
    setIfElseBranchRec = callback;
}

DART_API void registerCreateButton(void (*callback)(ButtonAttributes buttonAttributes))
{
    OH_LOG_INFO(LOG_APP, "registerCreateButton cpp");
    createButtonRec = callback;
}

DART_API void registerCreateLazyForEach(void (*callback)(LazyForEachAttributes lazyForEachAttributes))
{
    OH_LOG_INFO(LOG_APP, "registerCreateLazyForEach cpp");
    createLazyForEachRec = callback;
}

DART_API void registerCreateRoot(void (*callback)())
{
    OH_LOG_INFO(LOG_APP, "registerCreateRoot cpp");
    createRootRec = callback;
}

void createFlutterText(TextAttributes textAttributes)
{
    if (createTextRec != nullptr) {
        createTextRec(textAttributes);
    }
}

void createFlutterDivider(DividerAttributes dividerAttributes)
{
    if (createDividerRec != nullptr) {
        createDividerRec(dividerAttributes);
    }
}

void createFlutterColumn(ColumnAttributes columnAttributes)
{
    if (createColumnRec != nullptr) {
        createColumnRec(columnAttributes);
    }
}

void createFlutterRow(RowAttributes rowAttributes)
{
    if (createRowRec != nullptr) {
        createRowRec(rowAttributes);
    }
}

void createFlutterImage(ImageAttributes imageAttributes)
{
    if (createImageRec != nullptr) {
        createImageRec(imageAttributes);
    }
}

void createFlutterIfElse(IfElseAttributes ifElseAttributes)
{
    if (createIfElseRec != nullptr) {
        createIfElseRec(ifElseAttributes);
    }
}

void createFlutterButton(ButtonAttributes buttonAttributes)
{
    if (createButtonRec != nullptr) {
        createButtonRec(buttonAttributes);
    }
}

void createFlutterLazyForEach(LazyForEachAttributes lazyForEachAttributes)
{
    if (createLazyForEachRec != nullptr) {
        createLazyForEachRec(lazyForEachAttributes);
    }
}

void createFlutterRoot()
{
    if (createRootRec != nullptr) {
        createRootRec();
    }
}

// Process child nodes recursively
void processChildNodes(const RefPtr<UINode> &node, int32_t depth)
{
    if (node->GetTag() == "Button") {
        return;
    }
    const auto &children = node->GetChildren();
    for (auto iter = children.begin(); iter != children.end(); ++iter) {
        OH_LOG_INFO(LOG_APP, "Create child");
        createFlutterRenderNode(*iter, depth + 1);
    }
}

// Process root node
void processRootNode(const RefPtr<UINode> &node)
{
    createFlutterRoot();
}

// Process text node
void processTextNode(const RefPtr<UINode> &node)
{
    auto frameNode = AceType::DynamicCast<FrameNode>(node);
    auto textLayoutProperty = frameNode->GetLayoutProperty<TextLayoutProperty>();
    TextAttributes textAttributes;
    textAttributes.framenodeId = frameNode->GetId();
    std::string utf8_string = UtfUtils::Str16ToStr8(textLayoutProperty->GetContentValue());
    textAttributes.textStr = utf8_string.c_str();
    textAttributes.fontSize = textLayoutProperty->GetFontSizeValue(Dimension(14.0f)).Value();
    textAttributes.fontColor = textLayoutProperty->GetTextColorValue(Color::BLACK).GetValue();
    createFlutterText(textAttributes);
}

// Process divider node
void processDividerNode(const RefPtr<UINode> &node)
{
    auto frameNode = AceType::DynamicCast<FrameNode>(node);
    auto layoutProperty = frameNode->GetLayoutProperty();
    std::optional<CalcLength> height = std::nullopt;
    std::optional<CalcLength> width = std::nullopt;
    auto &&layoutConstraint = layoutProperty->GetCalcLayoutConstraint();
    if (layoutConstraint && layoutConstraint->selfIdealSize) {
        height = layoutConstraint->selfIdealSize->Height();
        width = layoutConstraint->selfIdealSize->Width();
    }
    double userWidth = 0;
    double userHeight = 0;
    if (height == std::nullopt) {
        userHeight = 10.0;
    } else {
        userHeight = height.value().GetDimension().Value();
    }
    if (width == std::nullopt) {
        userWidth = std::numeric_limits<double>::max();
    } else {
        userWidth = width.value().GetDimension().Value();
    }
    auto dividerLayoutProperty = frameNode->GetLayoutProperty<DividerLayoutProperty>();
    DividerAttributes dividerAttributes;
    dividerAttributes.framenodeId = frameNode->GetId();
    dividerAttributes.height = userHeight;
    dividerAttributes.width = userWidth;
    dividerAttributes.thickness = dividerLayoutProperty->GetStrokeWidthValue(Dimension(2.0f)).Value();
    dividerAttributes.color = Color::BLACK.GetValue();
    createFlutterDivider(dividerAttributes);
}

// Process column node
void processColumnNode(const RefPtr<UINode> &node)
{
    auto frameNode = AceType::DynamicCast<FrameNode>(node);
    auto layoutProperty = frameNode->GetLayoutProperty();
    std::optional<CalcLength> height = std::nullopt;
    std::optional<CalcLength> width = std::nullopt;
    auto &&layoutConstraint = layoutProperty->GetCalcLayoutConstraint();
    if (layoutConstraint && layoutConstraint->selfIdealSize) {
        height = layoutConstraint->selfIdealSize->Height();
        width = layoutConstraint->selfIdealSize->Width();
    }
    double userWidth = 0;
    double userHeight = 0;
    if (height == std::nullopt) {
        userHeight = std::numeric_limits<double>::max();
    } else {
        userHeight = height.value().GetDimension().Value();
    }
    if (width == std::nullopt) {
        userWidth = std::numeric_limits<double>::max();
    } else {
        userWidth = width.value().GetDimension().Value();
    }
    auto linearLayoutProperty = frameNode->GetLayoutProperty<LinearLayoutProperty>();
    FlexAlign mainAxisAlign = linearLayoutProperty->GetMainAxisAlignValue(FlexAlign::CENTER);
    FlexAlign crossAxisAlign = linearLayoutProperty->GetCrossAxisAlignValue(FlexAlign::CENTER);
    ColumnAttributes columnAttributes;
    columnAttributes.framenodeId = frameNode->GetId();
    columnAttributes.width = userWidth;
    columnAttributes.height = userHeight;
    columnAttributes.backgroundColor = 0;
    if (mainAxisAlign == FlexAlign::FLEX_START) {
        columnAttributes.mainAxisAlignStr = "Start";
    } else if (mainAxisAlign == FlexAlign::CENTER) {
        columnAttributes.mainAxisAlignStr = "Center";
    } else if (mainAxisAlign == FlexAlign::FLEX_END) {
        columnAttributes.mainAxisAlignStr = "End";
    } else if (mainAxisAlign == FlexAlign::SPACE_BETWEEN) {
        columnAttributes.mainAxisAlignStr = "SpaceBetween";
    } else if (mainAxisAlign == FlexAlign::SPACE_AROUND) {
        columnAttributes.mainAxisAlignStr = "SpaceAround";
    } else if (mainAxisAlign == FlexAlign::SPACE_EVENLY) {
        columnAttributes.mainAxisAlignStr = "SpaceEvenly";
    } else {
        columnAttributes.mainAxisAlignStr = "Center";
    }
    createFlutterColumn(columnAttributes);
}

// Process row node
void processRowNode(const RefPtr<UINode> &node)
{
    auto frameNode = AceType::DynamicCast<FrameNode>(node);
    auto layoutProperty = frameNode->GetLayoutProperty();
    std::optional<CalcLength> height = std::nullopt;
    std::optional<CalcLength> width = std::nullopt;
    auto &&layoutConstraint = layoutProperty->GetCalcLayoutConstraint();
    if (layoutConstraint && layoutConstraint->selfIdealSize) {
        height = layoutConstraint->selfIdealSize->Height();
        width = layoutConstraint->selfIdealSize->Width();
    }
    double userWidth = 0;
    double userHeight = 0;
    if (height == std::nullopt) {
        userHeight = std::numeric_limits<double>::max();
    } else {
        userHeight = height.value().GetDimension().Value();
    }
    if (width == std::nullopt) {
        userWidth = std::numeric_limits<double>::max();
    } else {
        userWidth = width.value().GetDimension().Value();
    }
    auto linearLayoutProperty = frameNode->GetLayoutProperty<LinearLayoutProperty>();
    FlexAlign mainAxisAlign = linearLayoutProperty->GetMainAxisAlignValue(FlexAlign::CENTER);
    RowAttributes rowAttributes;
    rowAttributes.framenodeId = frameNode->GetId();
    rowAttributes.width = userWidth;
    rowAttributes.height = userHeight;
    rowAttributes.backgroundColor = 0;
    if (mainAxisAlign == FlexAlign::FLEX_START) {
        rowAttributes.mainAxisAlignStr = "Start";
    } else if (mainAxisAlign == FlexAlign::CENTER) {
        rowAttributes.mainAxisAlignStr = "Center";
    } else if (mainAxisAlign == FlexAlign::FLEX_END) {
        rowAttributes.mainAxisAlignStr = "End";
    } else if (mainAxisAlign == FlexAlign::SPACE_BETWEEN) {
        rowAttributes.mainAxisAlignStr = "SpaceBetween";
    } else if (mainAxisAlign == FlexAlign::SPACE_AROUND) {
        rowAttributes.mainAxisAlignStr = "SpaceAround";
    } else if (mainAxisAlign == FlexAlign::SPACE_EVENLY) {
        rowAttributes.mainAxisAlignStr = "SpaceEvenly";
    } else {
        rowAttributes.mainAxisAlignStr = "Center";
    }
    createFlutterRow(rowAttributes);
}

// Process image node
void processImageNode(const RefPtr<UINode> &node)
{
    auto frameNode = AceType::DynamicCast<FrameNode>(node);
    auto imageLayoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    std::optional<CalcLength> height = std::nullopt;
    std::optional<CalcLength> width = std::nullopt;
    auto &&layoutConstraint = imageLayoutProperty->GetCalcLayoutConstraint();
    if (layoutConstraint && layoutConstraint->selfIdealSize) {
        height = layoutConstraint->selfIdealSize->Height();
        width = layoutConstraint->selfIdealSize->Width();
    }
    double userWidth = 0;
    double userHeight = 0;
    if (height == std::nullopt) {
        userHeight = std::numeric_limits<double>::max();
    } else {
        userHeight = height.value().GetDimension().Value();
    }
    if (width == std::nullopt) {
        userWidth = std::numeric_limits<double>::max();
    } else {
        userWidth = width.value().GetDimension().Value();
    }
    ImageAttributes imageAttributes;
    imageAttributes.framenodeId = frameNode->GetId();
    imageAttributes.width = userWidth;
    imageAttributes.height = userHeight;
    imageAttributes.imageSource =
        imageLayoutProperty->GetImageSourceInfoValue(ImageSourceInfo("images/icon.png", "", "")).GetSrc().c_str();
    createFlutterImage(imageAttributes);
}

// Process IfElse node
void processIfElseNode(const RefPtr<UINode> &node)
{
    auto ifElseNode = AceType::DynamicCast<IfElseNode>(node);
    IfElseAttributes ifElseAttributes;
    ifElseAttributes.framenodeId = ifElseNode->GetId();
    ifElseAttributes.branch = ifElseNode->GetBranchId();
    createFlutterIfElse(ifElseAttributes);
}

// Set IfElse branch node
void processIfElseBranchNode(int nodeId)
{
    auto node = ElementRegister::GetInstance()->GetSpecificItemById<IfElseNode>(nodeId);
    const auto &children = node->GetChildren();
    if (node == nullptr) {
        return;
    }
    int depth = 0;
    for (auto iter = children.begin(); iter != children.end(); ++iter) {
        OH_LOG_INFO(LOG_APP, "Create IfElse branch node");
        createFlutterRenderNode(*iter, depth);
    }
    // setting current depth to provide correct depth for branch changing
    setDepth(0);
}

std::unordered_map<int, std::function<void()>> onClickFuncMap;

// Process button node
void processButtonNode(const RefPtr<UINode> &node)
{
    auto buttonNode = AceType::DynamicCast<FrameNode>(node);
    ButtonAttributes buttonAttributes;
    buttonAttributes.framenodeId = buttonNode->GetId();

    auto buttonLayoutProperty = buttonNode->GetLayoutPropertyPtr<ButtonLayoutProperty>();
    buttonAttributes.textStr = buttonLayoutProperty->GetLabelValue("Default").c_str();
    createFlutterButton(buttonAttributes);
}

DART_API void buttonOnClick(int nodeId)
{
    auto frameNode = ElementRegister::GetInstance()->GetSpecificItemById<FrameNode>(nodeId);
    if (frameNode == nullptr || frameNode->GetTag() != "Button") {
        return;
    }
    auto gestureHub = frameNode->GetEventHub<EventHub>()->GetGestureEventHub();
    auto onClickFunc = gestureHub->GetUserOnClick();
    GestureEvent gestureEvent;
    if (onClickFunc != nullptr) {
        onClickFunc->operator()(gestureEvent);
    }
}

// Process LazyForEach node
void processLazyForEachNode(const RefPtr<UINode> &node)
{
    auto lazyForEachNode = AceType::DynamicCast<LazyForEachNode>(node);
    LazyForEachAttributes lazyForEachAttributes;
    lazyForEachAttributes.framenodeId = lazyForEachNode->GetId();
    createFlutterLazyForEach(lazyForEachAttributes);
}

// Refactored createFlutterRenderNode using map and function pointers
void createFlutterRenderNode(const RefPtr<UINode> &node, int32_t depth)
{
    processChildNodes(node, depth);
    setDepth(depth);

    // Get the node's tag and process it using the map
    std::string tag = node->GetTag();
    OH_LOG_INFO(LOG_APP, "createFlutterRenderNode: depth: %{public}d, tag: %{public}s", depth, tag.c_str());
    auto it = nodeProcessors.find(tag);
    if (it != nodeProcessors.end()) {
        it->second(node); // Call the corresponding processor function
    } else {
        OH_LOG_INFO(LOG_APP, "Unknown node type: %{public}s", tag.c_str());
    }
}

void createFlutterRenderTree()
{
    auto rootNode = ElementRegister::GetInstance()->GetSpecificItemById<UINode>(0);
    createFlutterRenderNode(rootNode, 0);
}

DART_API void createLazyForEachChild(int32_t nodeId, int32_t index)
{
    auto rootNode = ElementRegister::GetInstance()->GetSpecificItemById<LazyForEachNode>(nodeId);
    auto childNode = rootNode->GetFrameChildByIndex(index, true);
    createFlutterRenderNode(childNode, 0);
}

constexpr const char *CJ_LIB_PATH = "libsimple_ui.so";
constexpr const char *CJ_FUNC = "BuildMyView";
constexpr const char *RE_RENDER = "Rerender";

DART_API void init_and_load()
{
    RuntimeParam param = {};
    if (InitCJRuntime(&param) != E_OK) {
        OH_LOG_INFO(LOG_APP, "failed to init");
    }
    if (LoadCJLibraryWithInit(CJ_LIB_PATH) != E_OK) {
        OH_LOG_INFO(LOG_APP, "failed to load");
    }
}

DART_API void finish_and_unload()
{
    UnloadCJLibrary(CJ_LIB_PATH);
    FiniCJRuntime();
}

DART_API void startup()
{
    void *cj_func = FindCJSymbol(CJ_LIB_PATH, CJ_FUNC);
    if (cj_func == nullptr) {
        OH_LOG_INFO(LOG_APP, "empty cj_func\n");
    }
    ((void (*)())cj_func)();

    createFlutterRenderTree();
    createFlutterRoot();
}

DART_API void rerender()
{
    OH_LOG_INFO(LOG_APP, "flutter_glue rerender");
    void *cj_func = FindCJSymbol(CJ_LIB_PATH, RE_RENDER);
    if (cj_func == nullptr) {
        OH_LOG_INFO(LOG_APP, "failed to find.\n");
    }
    ((void (*)())cj_func)();
}