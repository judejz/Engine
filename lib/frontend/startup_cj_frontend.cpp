#include "startup_frontend.h"

#include "cangjie_include/Cangjie.h"
#include "hilog/keels_log.h"
#include "frame_node_visitor.h"

constexpr const char *CJ_LIB_PATH = "libsimple_ui.so";
constexpr const char *CJ_FUNC = "BuildMyView";
constexpr const char *RE_RENDER = "Rerender";

namespace keels {
static void InitAndLoadCJ()
{
    LOGI("InitAndLoadCJ");
    RuntimeParam param = {};
    if (InitCJRuntime(&param) != E_OK) {
        LOGF("failed to init");
    }
    if (LoadCJLibraryWithInit(CJ_LIB_PATH) != E_OK) {
        LOGF("failed to load");
    }
}

static void UnloadAndFinishCJ()
{
    LOGI("UnloadAndFinishCJ");
    UnloadCJLibrary(CJ_LIB_PATH);
    FiniCJRuntime();
}

static void StartUpCJ()
{
    LOGI("StartUpCJ");
    void *cj_func = FindCJSymbol(CJ_LIB_PATH, CJ_FUNC);
    if (cj_func == nullptr) {
        LOGF("empty cj_func\n");
    }
    ((void (*)())cj_func)();
}

static void Rerender()
{
    LOGI("Rerender");
    void *cj_func = FindCJSymbol(CJ_LIB_PATH, RE_RENDER);
    if (cj_func == nullptr) {
        LOGF("failed to find.\n");
    }
    ((void (*)())cj_func)();
}

FRONTEND_EXPORT void StartupFrontend()
{
    InitAndLoadCJ();
    StartUpCJ();
    FrameNodeTreeVisitor visitor{};
    visitor.Visit();
}
}