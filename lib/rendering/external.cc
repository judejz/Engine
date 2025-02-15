#include "external.h"
namespace keels {
PlatformDispatcher& PlatformDispatcher::getInstance() {
    static PlatformDispatcher platformDispatcher;
    return platformDispatcher;
}
} // namespace keels