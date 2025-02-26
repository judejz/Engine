#ifndef STARTUP_FRONTEND_H
#define STARTUP_FRONTEND_H

#define KEELS_EXPORT extern "C" __attribute__((visibility("default"))) __attribute__((used))

namespace keels {
KEELS_EXPORT void StartupFrontend();
} // namespace keels

#endif // STARTUP_FRONTEND_H