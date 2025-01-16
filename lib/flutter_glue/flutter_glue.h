#ifndef FLUTTER_GLUE_H
#define FLUTTER_GLUE_H

#include <stdint.h>

#define DART_API extern "C" __attribute__((visibility("default"))) __attribute__((used))

typedef struct {
    int32_t framenodeId;
    double width;
    double height;
    uint32_t backgroundColor;
} ColumnAttributes;

typedef struct {
    int32_t framenodeId;
    double width;
    double height;
    uint32_t backgroundColor;
} RowAttributes;

typedef struct {
    int32_t framenodeId;
    const char *textStr;
    double fontSize;
    uint32_t fontColor;
} TextAttributes;

extern "C" {
void (*setDepth)(int32_t depth);
void (*createTextRec)(TextAttributes textAttributes);
void (*createColumnRec)(ColumnAttributes columnAttributes);
void (*createRowRec)(RowAttributes rowAttributes);
void (*createRootRec)();

DART_API void registerSetDepth(void (*callback)(int32_t depth));
DART_API void registerCreateText(void (*callback)(TextAttributes textAttributes));
DART_API void registerCreateColumn(void (*callback)(ColumnAttributes columnAttributes));
DART_API void registerCreateRow(void (*callback)(RowAttributes rowAttributes));
DART_API void registerCreateRoot(void (*callback)());

void createFlutterText(TextAttributes textAttributes);
void createFlutterColumn(ColumnAttributes columnAttributes);
void createFlutterRow(RowAttributes rowAttributes);
void createFlutterRoot();

DART_API void startup();
DART_API void rerender();
DART_API void init_and_load();
DART_API void finish_and_unload();
}

#endif