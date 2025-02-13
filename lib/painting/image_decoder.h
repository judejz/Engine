#ifndef IMAGE_DECODER_H
#define IMAGE_DECODER_H

#include <memory>
#include <vector>
#include <cstdint>
#include <functional>  // For callbacks
#include "asio.h"     // Include Asio
#include "image_stream.h"
namespace keels {
// Error codes
enum class DecodeResult {
    Success,
    InvalidData,
    OutOfMemory,
    OtherError,
    // Add more specific error codes as needed
};

// Callback type for asynchronous decoding
using DecodeCallback = std::function<void(DecodeResult, std::unique_ptr<ui::Image>)>;

namespace ui {

class ImmutableBuffer {
public:
    static std::unique_ptr<ImmutableBuffer> fromUint8List(const std::vector<uint8_t>& bytes);
    virtual ~ImmutableBuffer() = default;
    virtual std::unique_ptr<ImmutableBuffer> clone() const = 0; // Pure virtual for cloning.
};
} // namespace ui

class PaintingBinding {
public:
    static PaintingBinding& getInstance();

    // Now takes an io_context.
    virtual std::unique_ptr<ui::Codec> instantiateImageCodecWithSize(
        asio::io_context& io_context,
        const std::unique_ptr<ui::ImmutableBuffer>& buffer) = 0;
    virtual ~PaintingBinding() = default;

private:
    PaintingBinding() = default;
    PaintingBinding(const PaintingBinding&) = delete;
    PaintingBinding& operator=(const PaintingBinding&) = delete;
};

// Asynchronous decoding function (no exceptions, uses Asio)
void decodeImageFromList(asio::io_context& io_context, const std::vector<uint8_t>& bytes, DecodeCallback callback);
} // namespace keels
#endif // IMAGE_DECODER_H