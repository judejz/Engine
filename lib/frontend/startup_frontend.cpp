#include "startup_frontend.h"

#include <malloc.h>
#include <stdio.h>
#include <limits>
#include <list>
#include <optional>
#include <string>

#include "cangjie_include/Cangjie.h"
#include "hilog/keels_log.h"

constexpr const char *CJ_LIB_PATH = "libsimple_ui.so";
constexpr const char *CJ_FUNC = "BuildMyView";
constexpr const char *RE_RENDER = "Rerender";

void init_and_load()
{
    LOGI("init_and_load");
    RuntimeParam param = {};
    if (InitCJRuntime(&param) != E_OK) {
        LOGF("failed to init");
    }
    if (LoadCJLibraryWithInit(CJ_LIB_PATH) != E_OK) {
        LOGF("failed to load");
    }
}

void finish_and_unload()
{
    LOGI("finish_and_unload");
    UnloadCJLibrary(CJ_LIB_PATH);
    FiniCJRuntime();
}

void startup()
{
    LOGI("startup");
    void *cj_func = FindCJSymbol(CJ_LIB_PATH, CJ_FUNC);
    if (cj_func == nullptr) {
        LOGF("empty cj_func\n");
    }
    ((void (*)())cj_func)();

    // createFlutterRenderTree();
    // createFlutterRoot();
}

void rerender()
{
    LOGI("rerender");
    void *cj_func = FindCJSymbol(CJ_LIB_PATH, RE_RENDER);
    if (cj_func == nullptr) {
        LOGF("failed to find.\n");
    }
    ((void (*)())cj_func)();
}

void StartupFrontend() {
    init_and_load();
    startup();
}