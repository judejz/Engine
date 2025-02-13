#ifndef IMAGE_DECODER_H
#define IMAGE_DECODER_H

#include <memory>
#include <vector>
#include <cstdint>
#include <functional>  // For callbacks
#include <asio.hpp>     // Include Asio

// Error codes
enum class DecodeResult {
    Success,
    InvalidData,
    OutOfMemory,
    OtherError,
    // Add more specific error codes as needed
};

// Forward declarations
namespace ui {
    class ImmutableBuffer;
    class Codec;
    class Image;
    class FrameInfo;
}

// Callback type for asynchronous decoding
using DecodeCallback = std::function<void(DecodeResult, std::unique_ptr<ui::Image>)>;

namespace ui {

class ImmutableBuffer {
public:
    static std::unique_ptr<ImmutableBuffer> fromUint8List(const std::vector<uint8_t>& bytes);
    virtual ~ImmutableBuffer() = default;
    virtual std::unique_ptr<ImmutableBuffer> clone() const = 0; // Pure virtual for cloning.
};

class Codec {
public:
    // Now takes an io_context and uses a callback.
    virtual void asyncDecode(DecodeCallback callback) = 0;
    virtual ~Codec() = default;
};

class Image {
public:
    virtual ~Image() = default;
};

class FrameInfo {
public:
    std::unique_ptr<Image> image;

    FrameInfo(std::unique_ptr<Image> img) : image(std::move(img)) {}
    ~FrameInfo() = default;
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

#endif // IMAGE_DECODER_H