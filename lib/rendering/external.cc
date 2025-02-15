#include "external.h"

PlatformDispatcher& PlatformDispatcher::getInstance() {
    static PlatformDispatcher platformDispatcher;
    return platformDispatcher;
}