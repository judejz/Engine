#include FLUTTER_LIB_FOUNDATION_CONSOLIDATE_RESPONSE_H_
#define FLUTTER_LIB_FOUNDATION_CONSOLIDATE_RESPONSE_H_

#include <optional>
#include <functional>

namespace keels {
    // Signature for getting notified when chunks of bytes are received while consolidating the bytes of an [HttpClientResponse] into a [Uint8List].
    using BytesReceivedCallback = std::function<void(const int cumulative, const std::optional<int>& total)>;

    // TODO implement http handler
    // std::future<std::vector<uint8_t>> consolidateHttpClientResponseBytes();

} // namespace keels
#endif // FLUTTER_LIB_FOUNDATION_CONSOLIDATE_RESPONSE_H_