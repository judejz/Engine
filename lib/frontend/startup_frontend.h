#ifndef STARTUP_FRONTEND_H
#define STARTUP_FRONTEND_H

#define FRONTEND_EXPORT extern "C" __attribute__((visibility("default"))) __attribute__((used))

namespace keels {
FRONTEND_EXPORT void StartupFrontend();
} // namespace keels

#endif // STARTUP_FRONTEND_H