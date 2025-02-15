#ifndef LIB_BASE_ASIO_H
#define LIB_BASE_ASIO_H
#include <asio.hpp>
// IMPORTANT: Redefinition of asio::detail::throw_exception as requested by user.
// Be aware this might suppress exceptions from asio and is generally NOT recommended
// unless you have a specific reason to disable asio's exception handling.
#include "asio/detail/throw_exception.hpp"
template <typename Exception>
void asio::detail::throw_exception(
    const Exception &e ASIO_SOURCE_LOCATION_DEFAULTED_PARAM) {
    // Do something (currently empty as per user request)
}
#endif // LIB_BASE_ASIO_H