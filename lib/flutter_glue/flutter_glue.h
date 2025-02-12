#ifndef FLUTTER_GLUE_H
#define FLUTTER_GLUE_H

#include <stdint.h>
#include <string>
#include <unordered_map>

#include "base/utils/utf_helper.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/ui_node.h"
#include "core/components_ng/pattern/button/button_layout_property.h"
#include "core/components_ng/pattern/custom/custom_node.h"
#include "core/components_ng/pattern/image/image_layout_property.h"
#include "core/components_ng/pattern/text/text_layout_property.h"
#include "core/components_ng/pattern/divider/divider_layout_property.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_property.h"
#include "core/components_ng/syntax/if_else_node.h"
#include "core/components_ng/syntax/lazy_for_each_node.h"
#include "core/components_v2/inspector/inspector_constants.h"
#include "core/pipeline/base/element_register.h"

using namespace OHOS::Ace;
using namespace OHOS::Ace::NG;

#define DART_API extern "C" __attribute__((visibility("default"))) __attribute__((used))

typedef struct {
    int32_t framenodeId;
    double width;
    double height;
    uint32_t backgroundColor;
    int32_t mainAxisAlignType;
} ColumnAttributes;

typedef struct {
    int32_t framenodeId;
    double width;
    double height;
    uint32_t backgroundColor;
    int32_t mainAxisAlignType;
} RowAttributes;

typedef struct {
    int32_t framenodeId;
    const char *textStr;
    double fontSize;
    uint32_t fontColor;
} TextAttributes;

typedef struct {
    int32_t framenodeId;
    double width;
    double height;
    double thickness;
    uint32_t color;
} DividerAttributes;

typedef struct {
    int32_t framenodeId;
    const char *imageSource;
    double width;
    double height;
} ImageAttributes;

typedef struct {
    int32_t framenodeId;
    int32_t branch;
} IfElseAttributes;

typedef struct {
    int32_t framenodeId;
    const char *textStr;
} ButtonAttributes;

typedef struct {
    int32_t framenodeId;
} LazyForEachAttributes;

extern "C" {
void (*setDepth)(int32_t depth);
void (*createTextRec)(TextAttributes textAttributes);
void (*createDividerRec)(DividerAttributes dividerAttributes);
void (*createColumnRec)(ColumnAttributes columnAttributes);
void (*createRowRec)(RowAttributes rowAttributes);
void (*createImageRec)(ImageAttributes imageAttributes);
void (*createIfElseRec)(IfElseAttributes ifElseAttributes);
void (*setIfElseBranchRec)(int32_t nodeId, int32_t branch);
void (*createButtonRec)(ButtonAttributes buttonAttributes);
void (*createLazyForEachRec)(LazyForEachAttributes lazyForEachAttributes);
void (*createRootRec)();

DART_API void registerSetDepth(void (*callback)(int32_t depth));
DART_API void registerCreateText(void (*callback)(TextAttributes textAttributes));
DART_API void registerCreateDivider(void (*callback)(DividerAttributes dividerAttributes));
DART_API void registerCreateColumn(void (*callback)(ColumnAttributes columnAttributes));
DART_API void registerCreateRow(void (*callback)(RowAttributes rowAttributes));
DART_API void registerCreateImage(void (*callback)(ImageAttributes imageAttributes));
DART_API void registerCreateIfElse(void (*callback)(IfElseAttributes ifElseAttributes));
DART_API void registerSetIfBranchElse(void (*callback)(int32_t nodeId, int32_t branch));
DART_API void registerCreateButton(void (*callback)(ButtonAttributes buttonAttributes));
DART_API void buttonOnClick(int nodeId);
DART_API void registerCreateLazyForEach(void (*callback)(LazyForEachAttributes lazyForEachAttributes));
DART_API void registerCreateRoot(void (*callback)());

void createFlutterText(TextAttributes textAttributes);
void createFlutterDivider(DividerAttributes dividerAttributes);
void createFlutterColumn(ColumnAttributes columnAttributes);
void createFlutterRow(RowAttributes rowAttributes);
void createFlutterImage(ImageAttributes imageAttributes);
void createFlutterIfElse(IfElseAttributes ifElseAttributes);
void createFlutterButton(ButtonAttributes buttonAttributes);
void createFlutterLazyForEach(LazyForEachAttributes lazyForEachAttributes);
void createFlutterRoot();

void processChildNodes(const RefPtr<UINode> &frameNode, int32_t depth);
void processRootNode(const RefPtr<UINode> &node);
void processTextNode(const RefPtr<UINode> &node);
void processDividerNode(const RefPtr<UINode> &node);
void processColumnNode(const RefPtr<UINode> &node);
void processRowNode(const RefPtr<UINode> &node);
void processImageNode(const RefPtr<UINode> &frameNode);
void processIfElseNode(const RefPtr<UINode> &node);
DART_API void processIfElseBranchNode(int nodeId);
void processButtonNode(const RefPtr<UINode> &node);
void processLazyForEachNode(const RefPtr<UINode> &node);
void createFlutterRenderNode(const RefPtr<UINode> &frameNode, int32_t depth);

// Map and function pointer type for node processing
using NodeProcessor = std::function<void(const RefPtr<UINode> &)>;
extern std::unordered_map<std::string, NodeProcessor> nodeProcessors;

DART_API void createLazyForEachChild(int32_t nodeId, int32_t index);

DART_API void startup();
DART_API void rerender();
DART_API void init_and_load();
DART_API void finish_and_unload();
}

#endif