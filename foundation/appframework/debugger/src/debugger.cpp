#include "server.h"

#ifdef WINDOWS_PLATFORM
#define EXPORT __declspec(dllexport)
#else
#define EXPORT __attribute__((visibility("default")))
#endif

extern "C" EXPORT bool InitDebuggerServer();
extern "C" EXPORT void DestroyDebuggerServer();


namespace debugger {
static Server &GetServerInstance() {
    static Server server;
    return server;
}
};

bool InitDebuggerServer() {
    return debugger::GetServerInstance().Start();
}

void DestroyDebuggerServer() {
    debugger::GetServerInstance().Stop();
}